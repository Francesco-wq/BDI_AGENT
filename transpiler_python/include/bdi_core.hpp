#ifndef BDI_CORE_HPP
#define BDI_CORE_HPP

#include <string>
#include <vector>
#include <map>
#include <variant>
#include <iostream>
#include <memory>
#include <algorithm>

namespace bdi {

using Term = std::variant<std::string, double>;
using Substitution = std::map<std::string, Term>;

enum class ExecutionStatus {
    RUNNING,
    SUCCESS,
    FAILED
};

struct Event {
    std::string trigger_type;
    std::string functor;
    std::vector<Term> args;
    Event(std::string t, std::string f, std::vector<Term> a) 
        : trigger_type(t), functor(f), args(a) {}
};

class AgentContext {
public:
    virtual ~AgentContext() = default;
    virtual void act_on_environment(const std::string& action, const std::vector<Term>& args) = 0;
    virtual bool is_action_started() = 0;
    virtual bool is_action_completed() = 0;
    virtual bool environment_action_failed() = 0;
    virtual void reset_action_status() = 0;
    virtual std::string get_agent_name() = 0;
};

class BeliefBase {
private:
    struct Fact {
        std::string functor;
        std::vector<Term> args;
    };
    std::vector<Fact> facts;
public:
    void add(const std::string& functor, const std::vector<Term>& args) {
        facts.push_back({functor, args});
    }
    bool contains(const std::string& functor, const std::vector<Term>& target_args) const {
        for (const auto& f : facts) {
            if (f.functor == functor && f.args.size() == target_args.size()) {
                bool match = true;
                for (size_t i = 0; i < target_args.size(); ++i) {
                    if (f.args[i] != target_args[i]) { match = false; break; }
                }
                if (match) return true;
            }
        }
        return false;
    }
};

class Plan {
public:
    virtual ~Plan() = default;
    virtual bool match(const Event& event, Substitution& subst) = 0;
    virtual bool check_context(const Substitution& subst, const BeliefBase& bb) = 0;
    virtual ExecutionStatus execute_step(Substitution& subst, AgentContext& ctx) = 0;
    virtual Plan* clone() const = 0;
};

struct Intention : public AgentContext {
    std::string agent_name;
    std::unique_ptr<Plan> plan;
    Substitution subst;
    bool action_started = false;
    bool action_completed = false;

    Intention(std::string name, Plan* p, const Substitution& s) 
        : agent_name(name), plan(p), subst(s) {}

    std::string get_agent_name() override { return agent_name; }

    void act_on_environment(const std::string& action, const std::vector<Term>& args) override {
        std::cout << "[" << agent_name << "] ENV Action: " << action << std::endl;
        action_started = true;
        action_completed = true; 
    }
    bool is_action_started() override { return action_started; }
    bool is_action_completed() override { return action_completed; }
    bool environment_action_failed() override { return false; }
    void reset_action_status() override { action_started = false; action_completed = false; }
};

class Agent {
private:
    std::string name;
    std::vector<std::unique_ptr<Plan>> planLibrary;
    std::vector<Event> eventQueue;
    std::vector<std::unique_ptr<Intention>> intentions;
    BeliefBase beliefBase;
public:
    Agent(std::string n) : name(n) {}
    std::string getName() const { return name; }
    void registerPlan(Plan* p) { planLibrary.push_back(std::unique_ptr<Plan>(p)); }
    void postEvent(const Event& e) { eventQueue.push_back(e); }
    BeliefBase& getBeliefBase() { return beliefBase; }

    void reasoningCycle() {
        if (!eventQueue.empty()) {
            Event e = eventQueue.front();
            eventQueue.erase(eventQueue.begin());
            for (const auto& p : planLibrary) {
                Substitution subst;
                if (p->match(e, subst)) {
                    if (p->check_context(subst, beliefBase)) {
                        intentions.push_back(std::make_unique<Intention>(name, p->clone(), subst));
                        break; 
                    }
                }
            }
        }
        for (auto it = intentions.begin(); it != intentions.end(); ) {
            ExecutionStatus status = (*it)->plan->execute_step((*it)->subst, *(*it));
            if (status == ExecutionStatus::SUCCESS) {
                it = intentions.erase(it);
            } else if (status == ExecutionStatus::FAILED) {
                it = intentions.erase(it);
            } else {
                ++it;
            }
        }
    }
};

} // namespace bdi
#endif
