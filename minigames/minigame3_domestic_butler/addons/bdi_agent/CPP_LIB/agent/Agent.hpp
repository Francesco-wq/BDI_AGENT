/** 
 * @file Agent.hpp
 * @brief Define the BDI Agent that is the core of the BDI system
 * 
 * This file contains the definition of the "Agent" class that is the core of the BDI system. 
 * It is responsible for managing the agent's beliefs, intentions, and plans. 
 * It also handles the communication between agents and the environment.
 */

#ifndef BDI_AGENT_HPP
#define BDI_AGENT_HPP

#include "Message.hpp"
#include "BeliefBase.hpp"
#include "Event.hpp"
#include "Intention.hpp"
#include "Plan.hpp"
#include "../resolution/Resolution.hpp"

#include <algorithm>
#include <deque>
#include <vector>
#include <set>
#include <mutex>
#include <shared_mutex>
#include <memory>
#include <iostream>
#include <unordered_map>
#include <functional>

namespace bdi {

/**
 * @class Agent
 * @brief Rapresent a BDI agent into the environment.
 * 
 * The agent manages all the main subsystems of the BDI architecture:
 * - **Belief Base**: Manages agent beliefs, which are facts about the world.
 * - **Plan Library**: A catalog of `Plan` objects, which are strategies for responding to events.
 * - **Event Queue**: A FIFO queue of internal or external events to be processed.
 * - **Intentions**: The active state of execution of plans.
 * 
 * The main responsibility of `Agent` is to execute the `reasoningCycle()` method.
 */
class Agent {
    friend class Intention;

private:
    std::string name;                                                   ///< Agent name
    BeliefBase belief_base;                                             ///< Agent beliefs database
    std::vector<std::unique_ptr<Plan>> plan_library;                    ///< Plan library
    std::deque<Event> event_queue;                                      ///< Event queue
    mutable std::mutex event_queue_mutex;                               ///< Event queue mutex
    std::vector<std::unique_ptr<Intention>> intentions;                 ///< Active plan executions
    size_t next_intention_idx = 0;                                      ///< Round-robin index for intention selection
    std::unordered_map<std::string, CustomAction> custom_actions;       ///< Custom actions
    std::function<void(const std::string&, const std::vector<Term>&, Intention*)> env_action_callback; ///< Environmental action callback
    ResolutionEngine resolution_engine;                                 ///< Prolog-style logical resolution engine
    std::set<std::string> failed_goals;                                 ///< Failed goals
    std::deque<Message> mailbox;                                        ///< Message queue
    mutable std::mutex mailbox_mutex;                                   ///< Mutex for thread-safe access to the message queue

    static inline std::unordered_map<std::string, Agent*> directory;    ///< Global directory of agents
    static inline std::shared_mutex directory_mutex;                    ///< Mutex for thread-safe access to the directory

public:

    /**
     * @brief Constructor of the agent.
     * @param n The name of the agent.
     */
    Agent(std::string n) : name(std::move(n)) { 
        // Register the agent in the global directory of agents
        {
            std::unique_lock<std::shared_mutex> lock(directory_mutex);
            directory[name] = this; 
        }

        // Associate the resolution engine to the belief base and define
        // the callback for fact resolution
        belief_base.setResolutionEngine(&resolution_engine);
        resolution_engine.set_fact_query_cb([this](const Literal& lit, const Substitution& s) {
            return belief_base.query_facts(lit, s);
        });
    }

    /**
     * @brief Agent destructor.
     */
    ~Agent() {
        // Removes the agent from the global directory when it is destroyed
        std::unique_lock<std::shared_mutex> lock(directory_mutex);
        directory.erase(name);
    }

    /** 
     * @brief Retrieves an agent from the global directory by name. 
     * 
     * @param n The name of the agent to retrieve.
     * @return A pointer to the agent if found, nullptr otherwise.
     */
    static Agent* get_agent(const std::string& n) {
        std::shared_lock<std::shared_mutex> lock(directory_mutex);
        auto it = directory.find(n);
        return it != directory.end() ? it->second : nullptr;
    }

    /** 
     * @brief Sends an event in broadcast to all agents except the sender. 
     * @param e The event to send.
     * @param sender The sender of the event.
     */
    static void broadcast_event(const Event& e, const std::string& sender) {
        std::shared_lock<std::shared_mutex> lock(directory_mutex);
        for (auto& pair : directory) {
            if (pair.first != sender) pair.second->postEvent(e);
        }
    }

    /** 
     * @brief Returns the name of the agent. 
     * @return The name of the agent.
     */
    std::string getName() const { return name; }
    
    /** 
     * @brief Registers a new plan in the plan library. 
     * @param p The plan to register.
     */
    void registerPlan(Plan* p) { plan_library.emplace_back(p); }

    /** 
     * @brief Inserts an event into the agent's FIFO queue. 
     * @param e Event to insert. 
     */
    void postEvent(const Event& e) {
        if (e.trigger_type == "+!" || e.trigger_type == "+?") {
            clearGoalFailed(e.literal.functor);
        }
        std::lock_guard<std::mutex> lock(event_queue_mutex);
        event_queue.push_back(e);
    }

    /** 
     * @brief Inserts a message into the agent's mailbox. 
     * @param msg Message to insert. 
     */
    void postMessage(const Message& msg) {
        std::lock_guard<std::mutex> lock(mailbox_mutex);
        mailbox.push_back(msg);
    }

    /** 
     * @brief Sends a message in broadcast to all agents. 
     * @param msg Message to send. 
     */
    static void broadcastMessage(const Message& msg) {
        std::shared_lock<std::shared_mutex> lock(directory_mutex);
        for (auto& pair : directory) {
            if (pair.first != msg.sender) pair.second->postMessage(msg);
        }
    }

    /** 
     * @brief Checks if the agent has an active goal. 
     * @param functor The name of the goal to check.
     * @param self Pointer to the current intention (to exclude oneself).
     * @return True if the agent has an active goal, false otherwise.
     */
    bool hasActiveGoal(const std::string& functor, const void* self = nullptr) const {
        // Check if the event queue contains the goal
        {
            std::lock_guard<std::mutex> lock(const_cast<std::mutex&>(event_queue_mutex));
            for (const auto& e : event_queue) {
                if (e.literal.functor == functor) return true;
            }
        }

        // Check if there is an active intention that matches the goal
        for (const auto& intention : intentions) {
            if (intention.get() != self && intention->triggering_event.literal.functor == functor) return true;
        }
        return false;
    }

    /** 
     * @brief Checks if the agent has a failed goal. 
     * @param functor The name of the goal to check.
     * @return True if the agent has a failed goal, false otherwise.
     */
    bool hasFailedGoal(const std::string& functor) const {
        std::lock_guard<std::mutex> lock(const_cast<std::mutex&>(event_queue_mutex));
        return failed_goals.find(functor) != failed_goals.end();
    }
    
    /** 
     * @brief Marks a goal as failed. 
     * @param functor The name of the goal to mark as failed.
     */
    void markGoalFailed(const std::string& functor) { failed_goals.insert(functor); }
    
    /** 
     * @brief Clears a failed goal. 
     * @param functor The name of the goal to clear.
     */
    void clearGoalFailed(const std::string& functor) { failed_goals.erase(functor); }

    /** 
     * @brief Returns the agent's belief base. 
     * @return The agent's belief base.
     */
    BeliefBase& getBeliefBase() { return belief_base; }

    /** 
     * @brief Returns the agent's resolution engine. 
     * @return The agent's resolution engine.
     */
    ResolutionEngine& getResolutionEngine() { return resolution_engine; }

    /** 
     * @brief Registers a new custom action. 
     * @param action_name The name of the custom action.
     * @param action The custom action to register.
     */
    void registerCustomAction(const std::string& action_name, CustomAction action) {
        custom_actions[action_name] = std::move(action);
    }

    /** 
     * @brief Sets the callback for environmental actions. 
     * @param cb The callback function.
     */
    void setEnvActionCallback(std::function<void(const std::string&, const std::vector<Term>&, Intention*)> cb) {
        env_action_callback = std::move(cb);
    }

    /** 
     * @brief Executes a custom action. 
     * @param action_name The name of the custom action.
     * @param ctx The agent context.
     * @param args The arguments of the custom action.
     * @param subst The substitution.
     * @return True if the custom action was executed successfully, false otherwise.
     */
    bool executeCustomAction(const std::string& action_name, AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
        auto it = custom_actions.find(action_name);
        if (it != custom_actions.end()) return it->second(ctx, args, subst); 
        std::cerr << "[Warning] Azione interna custom non trovata: " << action_name << std::endl;
        return false;
    }

    /** 
     * @brief Executes a single tick of the BDI reasoning cycle.
     */
    void reasoningCycle() {
        Message msg;
        bool has_msg = false;
        {
            /*
                Check if there are messages in the mailbox.
                If it is so, pop the first message and set the has_msg flag to true.
            */
            std::lock_guard<std::mutex> lock(mailbox_mutex);
            if (!mailbox.empty()) {
                msg = std::move(mailbox.front());
                mailbox.pop_front();
                has_msg = true;
            }
        }

        /*
            If there are messages in the mailbox, handle them.
            The trigger_type is determined by the performative of the message.
        */
        if (has_msg) {

            /*
                Check and select the trigger that the message 
                will activate.
                The trigger_type is determined by the performative of the message 
                and it are going to be exectued the next reasoning cycle.:w
            */
            std::string trigger_type = "+!";
            if (msg.performative == "tell") trigger_type = "+";
            else if (msg.performative == "untell") trigger_type = "-";
            else if (msg.performative == "unachieve") trigger_type = "-!";
            else if (msg.performative == "askOne" || msg.performative == "askHow") trigger_type = "+?";

            /*
                If the message is a tell message, add the belief to the belief base.
            */
            if (msg.performative == "tell") {
                std::string f;
                std::vector<Term> a;
                std::vector<Term> ann;
                if (msg.content.is_literal()) {
                    Literal lit = msg.content.as_literal();
                    f = lit.functor;
                    a = lit.args;
                    ann = lit.annotations;
                } else if (msg.content.is_string()) {
                    f = msg.content.as_string();
                }
                if (!f.empty()) {
                    bool has_src = false;
                    for (const auto& item : ann) {
                        if (item.is_literal() && item.as_literal().functor == "source") {
                            has_src = true; break;
                        }
                    }
                    if (!has_src) {
                        ann.push_back(Term(Literal("source", { Term(msg.sender) })));
                    }
                    belief_base.add(f, a, ann);
                    postEvent(Event("+", f, a, ann));
                }
            } 
            else if (msg.performative == "untell") {
                std::string f;
                std::vector<Term> a;
                std::vector<Term> ann;
                if (msg.content.is_literal()) {
                    Literal lit = msg.content.as_literal();
                    f = lit.functor;
                    a = lit.args;
                    ann = lit.annotations;
                } else if (msg.content.is_string()) {
                    f = msg.content.as_string();
                }
                if (!f.empty()) {
                    bool has_src = false;
                    for (const auto& item : ann) {
                        if (item.is_literal() && item.as_literal().functor == "source") {
                            has_src = true; break;
                        }
                    }
                    if (!has_src) {
                        ann.push_back(Term(Literal("source", { Term(msg.sender) })));
                    }
                    belief_base.remove(Literal(f, a, ann));
                    postEvent(Event("-", f, a, ann));
                }
            } 
            else if (msg.performative == "askOne") {
                if (msg.content.is_literal()) {
                    Literal query_lit = msg.content.as_literal();
                    auto solutions = belief_base.query(query_lit);
                    for (auto sol : solutions) {
                        Literal result_lit = query_lit;
                        for (size_t i = 0; i < result_lit.args.size(); ++i) {
                            result_lit.args[i] = find_root(result_lit.args[i], sol);
                        }
                        Agent* sender_agent = Agent::get_agent(msg.sender);
                        if (sender_agent) {
                            sender_agent->postMessage(Message{ name, msg.sender, "tell", Term(result_lit) });
                        }
                    }
                }
            }
            else if (msg.content.is_literal()) {
                Literal lit = msg.content.as_literal();
                std::vector<Term> ann = lit.annotations;
                bool has_src = false;
                for (const auto& item : ann) {
                    if (item.is_literal() && item.as_literal().functor == "source") {
                        has_src = true; break;
                    }
                }
                if (!has_src) {
                    ann.push_back(Term(Literal("source", { Term(msg.sender) })));
                }
                postEvent(Event(trigger_type, lit.functor, lit.args, ann));
            } else if (msg.content.is_string()) {
                std::string str = msg.content.as_string();
                std::vector<Term> ann = { Term(Literal("source", { Term(msg.sender) })) };
                postEvent(Event(trigger_type, str, {}, ann));
            }
        }

        // Event processing and plan selection
        Event e;
        bool has_event = false;
        {
            std::lock_guard<std::mutex> lock(event_queue_mutex);
            if (!event_queue.empty()) {
                e = std::move(event_queue.front());
                event_queue.pop_front();
                has_event = true;
            }
        }

        // If there is an event, we try to find a plan that matches it 
        // NB all the performative type of event (if we can consider it)
        // are in the format +!, -!, +?, -?, !? are already filtered when 
        // we match the plan with the event, so it's not necessary to 
        // filter them again like we do in the mailbox.
        if (has_event) {
            std::vector<std::pair<Plan*, Substitution>> rel_plans;
            
            // check if the plan_name with the trigger type 
            // exist inside the agent, if it so add to the relevant plan
            for (const auto& p : plan_library) {
                Substitution subst;
                if (p->match(e, subst)) {
                    rel_plans.push_back({p.get(), std::move(subst)});
                }
            }

            // check if the context is satisfied for the current event 
            // if it is, we create the intention and we break the loop
            // because we only need to trigger one plan for each event
            for (auto& pair : rel_plans) {
                Plan* p = pair.first;
                Substitution subst = pair.second;
                if (p->check_context(subst, belief_base)) {
                    {
                        std::lock_guard<std::mutex> lock(global_io_mutex);
                        std::cout << "[" << name << "] Triggered plan for: " << e.literal.functor << std::endl;
                    }
                    intentions.push_back(std::make_unique<Intention>(name, p->clone(), std::move(subst), this, e));
                    break;
                }
            }
        }

        // Execute intentions, if there are, in a round-robin fashion  
        // where we execute one step of an intention at a time 
        if (!intentions.empty()) {
            if (next_intention_idx >= intentions.size()) next_intention_idx = 0;
            auto& intention = intentions[next_intention_idx];
            
            ExecutionStatus status = intention->run_step();

            if (status == ExecutionStatus::SUCCESS || status == ExecutionStatus::FAILED) {
                if (status == ExecutionStatus::FAILED) {
                    markGoalFailed(intention->triggering_event.literal.functor);
                    if (intention->triggering_event.trigger_type == "+!") {
                        postEvent(Event("-!", intention->triggering_event.literal));
                    } else if (intention->triggering_event.trigger_type == "+?") {
                        postEvent(Event("-?", intention->triggering_event.literal));
                    }
                }
                intentions.erase(intentions.begin() + next_intention_idx);
            } else if (status == ExecutionStatus::RUNNING || status == ExecutionStatus::SUSPENDED) {
                next_intention_idx++;
            }
        }
    }

    /** 
     * @brief Delete the event with the given functor from the event queue.
     * @param functor The functor of the event to delete.
     */
    void dropEvent(const std::string& functor) {
        std::lock_guard<std::mutex> lock(event_queue_mutex);
        auto it = std::remove_if(event_queue.begin(), event_queue.end(), [&](const Event& e) {
            return e.literal.functor == functor;
        });
        event_queue.erase(it, event_queue.end());
    }

    /** 
     * @brief Delete the desire (goal) and the relative active intentions.
     * @param functor The functor of the desire to delete.
     */
    void dropDesire(const std::string& functor) {
        dropEvent(functor);
        belief_base.remove(Literal(functor, {}));
        auto it = std::remove_if(intentions.begin(), intentions.end(), [&](const std::unique_ptr<Intention>& inst) {
            return inst->triggering_event.literal.functor == functor;
        });
        intentions.erase(it, intentions.end());
    }

    /**
     * @brief Returns all active beliefs in the BeliefBase as strings for live debugging.
     */
    std::vector<std::string> getBeliefStrings() const {
        return belief_base.get_all_facts_strings();
    }

    /**
     * @brief Returns all pending events in the Event Queue as strings for live debugging.
     */
    std::vector<std::string> getEventQueueStrings() const {
        std::lock_guard<std::mutex> lock(event_queue_mutex);
        std::vector<std::string> out;
        out.reserve(event_queue.size());
        for (const auto& e : event_queue) {
            out.push_back(e.trigger_type + e.literal.to_string());
        }
        return out;
    }

    /**
     * @brief Returns all active intentions and their Union-Find bindings as strings for live debugging.
     */
    std::vector<std::string> getIntentionStrings() {
        std::vector<std::string> out;
        out.reserve(intentions.size());
        for (const auto& inten : intentions) {
            if (inten) out.push_back(inten->to_debug_string());
        }
        return out;
    }
};

inline void Intention::post_event(const Event& e) { owner->postEvent(e); }
inline bool Intention::check_belief(const Literal& query) const { return owner->getBeliefBase().contains(query); }
inline std::vector<Substitution> Intention::query_beliefs(const Literal& query) const { return owner->getBeliefBase().query(query); }

inline void Intention::add_belief(const std::string& functor, const std::vector<Term>& args, const std::vector<Term>& annots) { 
    owner->getBeliefBase().add(functor, args, annots); 
    owner->postEvent(Event("+", functor, args, annots));
}

inline void Intention::remove_belief(const std::string& functor, const std::vector<Term>& args, const std::vector<Term>& annots) { 
    owner->getBeliefBase().remove(Literal(functor, args, annots)); 
    owner->postEvent(Event("-", functor, args, annots));
}

inline bool Intention::execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) { 
    return owner->executeCustomAction(name, *this, args, subst); 
}
inline bool Intention::drop_event(const std::string& functor) { 
    if (owner) { owner->dropEvent(functor); return true; } 
    return false; 
}
inline bool Intention::drop_desire(const std::string& functor) { 
    if (owner) { owner->dropDesire(functor); return true; } 
    return false; 
}
inline bool Intention::has_active_goal(const std::string& functor, const void* self) const { 
    if (owner) return owner->hasActiveGoal(functor, self ? self : this); 
    return false; 
}
inline bool Intention::has_failed_goal(const std::string& functor) const { 
    if (owner) return owner->hasFailedGoal(functor); 
    return false; 
}

inline void Intention::act_on_environment(const std::string& action, const std::vector<Term>& args) {
    if (owner && owner->env_action_callback) {
        action_started = true;
        action_completed = false;
        action_failed = false;
        owner->env_action_callback(action, args, this);
    } else {
        {
            std::lock_guard<std::mutex> lock(global_io_mutex);
            std::cout << "[" << agent_name << "] Executing external action: " << action << std::endl;
        }
        action_started = true;
        action_completed = true;
        action_failed = false;
    }
}

/**
 * @brief Executes the AgentSpeak internal action: .send(Receiver, Performative, Content)
 * 
 * Implements direct asynchronous point-to-point communication between agents following
 * the FIPA-ACL protocol. Queries the global agent directory for the target recipient
 * and pushes the constructed Message into the target agent's mailbox queue.
 * 
 * @param ctx The calling agent context identifying the sender.
 * @param args Vector of terms: [Receiver, Performative, Content].
 * @param subst The current variable substitution environment.
 * @return true if the arguments are valid and message is dispatched; false otherwise.
 */
inline bool action_send(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Validate argument boundary constraints (requires Receiver, Performative, Content)
    if (args.size() < 3) return false;

    // Resolve root values for recipient name, performative, and payload content
    std::string receiver     = find_root(args[0], subst).as_string();
    std::string performative = find_root(args[1], subst).as_string();
    Term content             = find_root(args[2], subst);

    // Diagnostic logging of the outgoing communicative act
    {
        std::lock_guard<std::mutex> lock(global_io_mutex);
        std::cout << "[SEND] From: " << ctx.get_agent_name() << " To: " << receiver 
                  << " Perf: " << performative << " Content: " << content.to_string() << std::endl;
    }

    // Query directory to locate recipient agent instance and dispatch message
    Agent* target = Agent::get_agent(receiver);
    if (target) {
        Message msg{ ctx.get_agent_name(), receiver, performative, content };
        target->postMessage(msg);
    }
    return true;
}

/**
 * @brief Executes the AgentSpeak internal action: .broadcast(Performative, Content)
 * 
 * Implements broadcast communication to all currently registered active agents
 * in the system directory, delivering the message to every peer's mailbox queue.
 * 
 * @param ctx The calling agent context identifying the sender.
 * @param args Vector of terms: [Performative, Content].
 * @param subst The current variable substitution environment.
 * @return true if the arguments are valid and broadcast is dispatched; false otherwise.
 */
inline bool action_broadcast(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Validate argument boundary constraints (requires Performative and Content)
    if (args.size() < 2) return false;

    // Resolve root values for performative and payload content
    std::string performative = find_root(args[0], subst).as_string();
    Term content             = find_root(args[1], subst);

    // Diagnostic logging of broadcast dispatch
    {
        std::lock_guard<std::mutex> lock(global_io_mutex);
        std::cout << "[BROADCAST] From: " << ctx.get_agent_name() << " Perf: " << performative 
                  << " Content: " << content.to_string() << std::endl;
    }

    // Broadcast message across all registered agents in the global directory
    Message msg{ ctx.get_agent_name(), "", performative, content };
    Agent::broadcastMessage(msg);

    return true;
}

}

#endif // BDI_AGENT_HPP
