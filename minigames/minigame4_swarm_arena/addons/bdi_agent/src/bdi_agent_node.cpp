#include "bdi_agent_node.hpp"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <chrono>
#include <cctype>

#include "../generated/generated_bdi_register.hpp"

namespace godot {

/**
 * @brief Converts a BDI term into a Godot Variant.
 * 
 * This function is used to convert BDI terms into Godot variants
 * so they can be used within the game engine.
 * @param term The BDI term to convert.
 * @return The Godot Variant equivalent to the BDI term.
*/
Variant bdi_term_to_variant(const bdi::Term& term) {
    
    // Convert according to the term type into a Godot Variant.
    switch (term.type) {
        case bdi::Type::STRING:
            return String(std::get<std::string>(term.value).c_str());
        case bdi::Type::NUMBER:
            return std::get<double>(term.value);
        case bdi::Type::VARIABLE:
            return String(term.to_string().c_str());
        case bdi::Type::LIST: {
            
            // Array in Godot
            // std::holds_alternative checks whether the term stored in term.value
            // is indeed an std::vector<bdi::Term>.
            // If so, the term is a list of terms and is converted to a Godot Array.
            Array arr;
            if (std::holds_alternative<std::vector<bdi::Term>>(term.value)) {
                const auto& vec = std::get<std::vector<bdi::Term>>(term.value);
                for (const auto& t : vec) {
                    arr.push_back(bdi_term_to_variant(t));
                }
            }
            return arr;
        }
        case bdi::Type::LIST_CONS: {
            
            // Case for Cons lists [Head|Tail]
            // Extracts the pointer to the ListCons structure and recursively converts
            // the head and tail, appending them to the Godot Array.
            Array arr;
            if (std::holds_alternative<std::shared_ptr<bdi::ListCons>>(term.value)) {
                const auto& lc = std::get<std::shared_ptr<bdi::ListCons>>(term.value);
                arr.push_back(bdi_term_to_variant(lc->head));
                arr.push_back(bdi_term_to_variant(lc->tail));
            }
            return arr;
        }
        case bdi::Type::COMPOUND: {
            
            // Case for compound terms or literals
            // Stored in a Godot Dictionary containing the functor name and argument list.
            Dictionary dict;
            if (std::holds_alternative<std::shared_ptr<bdi::Literal>>(term.value)) {
                const auto& lit = std::get<std::shared_ptr<bdi::Literal>>(term.value);
                dict["functor"] = String(lit->functor.c_str());
                Array args;
                for (const auto& arg : lit->args) {
                    args.push_back(bdi_term_to_variant(arg));
                }
                dict["args"] = args;
            }
            return dict;
        }
        default:
            return Variant();
    }
}

/**
 * @brief Converts a Godot Variant into a BDI term.
 * 
 * This function is used to convert Godot variants into BDI terms
 * for use within the BDI engine.
 * @param var The Godot Variant to convert.
 * @return The BDI term equivalent to the Godot Variant.
*/
bdi::Term variant_to_bdi_term(const Variant& var) {
    
    // Check if the Godot type is an integer or float;
    // if so, convert it to a numeric BDI term.
    if (var.get_type() == Variant::Type::INT || var.get_type() == Variant::Type::FLOAT) {
        return bdi::Term(double(var));
    } else if (var.get_type() == Variant::Type::STRING) {
        
        // If string, check first letter:
        // if uppercase, treat as logical variable,
        // otherwise as a string or simple atom.
        std::string s = String(var).utf8().get_data();
        if (!s.empty() && std::isupper(s[0])) {
            return bdi::Term(s, true);
        }
        return bdi::Term(s);
    } else if (var.get_type() == Variant::Type::ARRAY) {
        
        // If Godot data is an Array, loop through elements
        // and recursively convert them into a vector of BDI terms.
        Array arr = var;
        std::vector<bdi::Term> vec;
        for (int i = 0; i < arr.size(); ++i) {
            vec.push_back(variant_to_bdi_term(arr[i]));
        }
        return bdi::Term(vec);
    } else if (var.get_type() == Variant::Type::DICTIONARY) {
        
        // If Godot data is a Dictionary with functor and args,
        // construct a compound BDI literal.
        Dictionary dict = var;
        if (dict.has("functor") && dict.has("args")) {
            std::string functor = String(dict["functor"]).utf8().get_data();
            Array args_arr = dict["args"];
            std::vector<bdi::Term> args;
            for (int i = 0; i < args_arr.size(); ++i) {
                args.push_back(variant_to_bdi_term(args_arr[i]));
            }
            return bdi::Term(bdi::Literal(functor, args));
        }
    }
    return bdi::Term("");
}

/**
 * @brief Registers BDIActionHandle methods in ClassDB.
 * 
 * Exposes the complete and fail methods within Godot and to GDScript.
*/
void BDIActionHandle::_bind_methods() {
    ClassDB::bind_method(D_METHOD("complete"), &BDIActionHandle::complete);
    ClassDB::bind_method(D_METHOD("fail"), &BDIActionHandle::fail);
}

/**
 * @brief Initializes the handle for action management.
 * @param p_intention The intention associated with the action.
 * @param p_node The associated BDIAgentNative node.
*/
void BDIActionHandle::init(bdi::Intention* p_intention, BDIAgentNative* p_node) {
    intention = p_intention;
    agent_node = p_node;
    resolved = false;
}

/**
 * @brief Completes the action successfully.
 * 
 * Notifies the agent's intention that the requested external action
 * has been executed successfully.
*/
void BDIActionHandle::complete() {
    if (resolved || !intention) return;
    intention->set_action_completed(true);
    intention->set_action_failed(false);
    resolved = true;
}

/**
 * @brief Signals failure of the action.
 * 
 * Notifies the agent's intention that the external action
 * failed during execution.
*/
void BDIActionHandle::fail() {
    if (resolved || !intention) return;
    intention->set_action_completed(true);
    intention->set_action_failed(true);
    resolved = true;
}

/**
 * @brief Registers methods, properties, and signals of BDIAgentNative in ClassDB.
 * 
 * Configures the class for the Godot Inspector, registering agent properties
 * and the environment_action signal.
*/
void BDIAgentNative::_bind_methods() {
    // Register getters and setters for agent parameters
    ClassDB::bind_method(D_METHOD("set_agent_name", "name"), &BDIAgentNative::set_agent_name);
    ClassDB::bind_method(D_METHOD("get_agent_name"), &BDIAgentNative::get_agent_name);
    
    ClassDB::bind_method(D_METHOD("set_cycles_per_frame", "cycles"), &BDIAgentNative::set_cycles_per_frame);
    ClassDB::bind_method(D_METHOD("get_cycles_per_frame"), &BDIAgentNative::get_cycles_per_frame);
    
    ClassDB::bind_method(D_METHOD("set_active", "active"), &BDIAgentNative::set_active);
    ClassDB::bind_method(D_METHOD("is_active"), &BDIAgentNative::is_active);

    // Register methods callable from GDScript to manage beliefs and events
    ClassDB::bind_method(D_METHOD("add_belief", "functor", "args"), &BDIAgentNative::add_belief);
    ClassDB::bind_method(D_METHOD("remove_belief", "functor", "args"), &BDIAgentNative::remove_belief);
    ClassDB::bind_method(D_METHOD("check_belief", "functor", "args"), &BDIAgentNative::check_belief);
    ClassDB::bind_method(D_METHOD("post_event", "trigger_type", "functor", "args"), &BDIAgentNative::post_event);
    ClassDB::bind_method(D_METHOD("send_fipa_message", "receiver", "performative", "functor", "args"), &BDIAgentNative::send_fipa_message);

    // Register live debugging and telemetry introspection methods
    ClassDB::bind_method(D_METHOD("get_beliefs_list"), &BDIAgentNative::get_beliefs_list);
    ClassDB::bind_method(D_METHOD("get_events_list"), &BDIAgentNative::get_events_list);
    ClassDB::bind_method(D_METHOD("get_intentions_list"), &BDIAgentNative::get_intentions_list);
    ClassDB::bind_method(D_METHOD("get_last_cycle_usec"), &BDIAgentNative::get_last_cycle_usec);
    ClassDB::bind_method(D_METHOD("get_total_cycles"), &BDIAgentNative::get_total_cycles);
    ClassDB::bind_method(D_METHOD("step_cycle"), &BDIAgentNative::step_cycle);

    // Expose properties visible in the Godot Inspector
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "agent_name"), "set_agent_name", "get_agent_name");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "cycles_per_frame"), "set_cycles_per_frame", "get_cycles_per_frame");
    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "active"), "set_active", "is_active");

    // Signal emitted when the BDI engine requests a physical action in the environment
    ADD_SIGNAL(MethodInfo("environment_action", PropertyInfo(Variant::STRING, "action_name"), PropertyInfo(Variant::ARRAY, "args"), PropertyInfo(Variant::OBJECT, "action_handle")));
}

/**
 * @brief Constructor for the BDIAgentNative class.
*/
BDIAgentNative::BDIAgentNative() {
}

/**
 * @brief Destructor for the BDIAgentNative class.
 * 
 * Deallocates and frees memory associated with the native C++ BDI agent.
*/
BDIAgentNative::~BDIAgentNative() {
    if (agent) {
        delete agent;
        agent = nullptr;
    }
}

/**
 * @brief Node initialization when loading the scene.
 * 
 * Instantiates the C++ agent engine, applies plan configuration
 * automatically generated by the transpiler, and posts the initial +!start goal.
 * This method is called when the new node is created within the Godot environment.
*/
void BDIAgentNative::_ready() {
    
    // If inside the Godot Editor, do not start BDI logic
    if (Engine::get_singleton()->is_editor_hint()) { return; }

    // Instantiate the new BDI agent using the configured name
    std::string name_std = agent_name.utf8().get_data();
    agent = new bdi::Agent(name_std);

    // Configure plans and beliefs from the transpiler-generated file.
    // Supports numbered swarm instances (e.g. "miner_1" -> fallback template "miner").
    bool configured = setup_agent_by_name(name_std, agent, this);
    if (!configured) {
        size_t pos = name_std.find_last_of('_');
        if (pos != std::string::npos && pos + 1 < name_std.size()) {
            bool all_digits = true;
            for (size_t k = pos + 1; k < name_std.size(); ++k) {
                if (!std::isdigit(static_cast<unsigned char>(name_std[k]))) {
                    all_digits = false;
                    break;
                }
            }
            if (all_digits) {
                configured = setup_agent_by_name(name_std.substr(0, pos), agent, this);
            }
        }
    }
    if (!configured) {
        UtilityFunctions::printerr("[BDI Plugin] Unable to find generated configuration for agent: ", agent_name);
    }

    // Set callback to intercept environment actions and post initial +!start event
    agent->setEnvActionCallback([this](const std::string& action, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
        this->handle_env_action(action, args, intention);
    });

    agent->postEvent(bdi::Event("+!", "start", {}));
}

/**
 * @brief Executed on every game frame.
 * 
 * Advances the BDI reasoning cycle for the number of cycles 
 * specified in the cycles_per_frame parameter.
 * @param delta Time elapsed since the last frame.
*/
void BDIAgentNative::_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
    if (!active || !agent) return;

    auto t0 = std::chrono::high_resolution_clock::now();
    // Execute agent reasoning cycles for each frame
    for (int i = 0; i < cycles_per_frame; ++i) {
        agent->reasoningCycle();
        total_cycles++;
    }
    auto t1 = std::chrono::high_resolution_clock::now();
    last_cycle_usec = std::chrono::duration<double, std::micro>(t1 - t0).count();
}

/**
 * @brief Sets the agent name.
 * @param p_name The new agent name.
*/
void BDIAgentNative::set_agent_name(const String& p_name) {
    agent_name = p_name;
}

/**
 * @brief Returns the agent name.
 * @return The name of the agent.
*/
String BDIAgentNative::get_agent_name() const {
    return agent_name;
}

/**
 * @brief Sets the number of cycles per frame.
 * @param p_cycles The number of cycles to execute per frame.
*/
void BDIAgentNative::set_cycles_per_frame(int p_cycles) {
    cycles_per_frame = p_cycles;
}

/**
 * @brief Returns the number of cycles per frame.
 * @return The configured number of cycles.
*/
int BDIAgentNative::get_cycles_per_frame() const {
    return cycles_per_frame;
}

/**
 * @brief Activates or deactivates the agent.
 * @param p_active Activation state.
*/
void BDIAgentNative::set_active(bool p_active) {
    active = p_active;
}

/**
 * @brief Checks if the agent is active.
 * @return true if active, false otherwise.
*/
bool BDIAgentNative::is_active() const {
    return active;
}

/**
 * @brief Adds a belief to the agent memory from GDScript.
 * @param functor The predicate functor name.
 * @param args The predicate argument list.
*/
void BDIAgentNative::add_belief(const String& functor, const Array& args) {
    if (!agent) return;
    std::string func_std = functor.utf8().get_data();
    std::vector<bdi::Term> terms;
    for (int i = 0; i < args.size(); ++i) {
        terms.push_back(variant_to_bdi_term(args[i]));
    }

    // Add belief to the agent memory
    std::vector<bdi::Term> annots = { bdi::Term(bdi::Literal("source", { bdi::Term("percept") })) };
    agent->getBeliefBase().add(func_std, terms, annots);

    // Add event to notify the memory change
    agent->postEvent(bdi::Event("+", func_std, terms, annots));
}

/**
 * @brief Removes a belief from the agent memory from GDScript.
 * @param functor The predicate functor name to remove.
 * @param args The predicate argument list to remove.
*/
void BDIAgentNative::remove_belief(const String& functor, const Array& args) {
    if (!agent) return;
    std::string func_std = functor.utf8().get_data();
    std::vector<bdi::Term> terms;
    for (int i = 0; i < args.size(); ++i) {
        terms.push_back(variant_to_bdi_term(args[i]));
    }
    bdi::Literal lit(func_std, terms);

    // Remove belief from the agent
    agent->getBeliefBase().remove(lit);

    // Add event to notify the memory change
    std::vector<bdi::Term> annots = { bdi::Term(bdi::Literal("source", { bdi::Term("percept") })) };
    agent->postEvent(bdi::Event("-", func_std, terms, annots));
}

/**
 * @brief Checks if a belief exists in the agent memory.
 * @param functor The predicate functor name.
 * @param args The predicate argument list.
 * @return true if present in the belief base, false otherwise.
*/
bool BDIAgentNative::check_belief(const String& functor, const Array& args) {
    if (!agent) return false;
    std::vector<bdi::Term> terms;

    // Convert arguments from GDScript to bdi::Term and insert into vector
    for (int i = 0; i < args.size(); ++i) {
        terms.push_back(variant_to_bdi_term(args[i]));
    }

    // Check if belief is present in the agent memory and return result
    return agent->getBeliefBase().contains(bdi::Literal(functor.utf8().get_data(), terms));
}

/**
 * @brief Posts a new event to the BDI agent queue from GDScript.
 * @param trigger_type The trigger type (e.g., "+!").
 * @param functor The event functor name.
 * @param args The event argument list.
*/
void BDIAgentNative::post_event(const String& trigger_type, const String& functor, const Array& args) {
    
    // Check that C++ agent instance is valid
    if (!agent) return;
    
    // Convert Godot strings for trigger type and functor to UTF-8 std::string
    std::string tr_std = trigger_type.utf8().get_data();
    std::string func_std = functor.utf8().get_data();
    
    // Convert Godot Array arguments recursively into a vector of BDI terms
    std::vector<bdi::Term> terms;
    for (int i = 0; i < args.size(); ++i) {
        terms.push_back(variant_to_bdi_term(args[i]));
    }
    
    // Create and insert new event into the agent's Event Queue for next cycle processing
    agent->postEvent(bdi::Event(tr_std, func_std, terms));
}

void BDIAgentNative::send_fipa_message(const String& receiver, const String& performative, const String& functor, const Array& args) {
    if (!agent) return;
    std::string rec_std = receiver.utf8().get_data();
    std::string perf_std = performative.utf8().get_data();
    std::string func_std = functor.utf8().get_data();
    std::vector<bdi::Term> terms;
    for (int i = 0; i < args.size(); ++i) {
        terms.push_back(variant_to_bdi_term(args[i]));
    }
    bdi::Term content = bdi::Term(bdi::Literal(func_std, terms));
    if (rec_std == "*" || rec_std == "broadcast") {
        bdi::Message msg{ agent->getName(), "", perf_std, content };
        bdi::Agent::broadcastMessage(msg);
    } else {
        bdi::Agent* target = bdi::Agent::get_agent(rec_std);
        if (target) {
            bdi::Message msg{ agent->getName(), rec_std, perf_std, content };
            target->postMessage(msg);
        }
    }
}

Array BDIAgentNative::get_beliefs_list() const {
    Array arr;
    if (!agent) return arr;
    for (const auto& s : agent->getBeliefStrings()) {
        arr.push_back(String(s.c_str()));
    }
    return arr;
}

Array BDIAgentNative::get_events_list() const {
    Array arr;
    if (!agent) return arr;
    for (const auto& s : agent->getEventQueueStrings()) {
        arr.push_back(String(s.c_str()));
    }
    return arr;
}

Array BDIAgentNative::get_intentions_list() const {
    Array arr;
    if (!agent) return arr;
    for (const auto& s : agent->getIntentionStrings()) {
        arr.push_back(String(s.c_str()));
    }
    return arr;
}

double BDIAgentNative::step_cycle() {
    if (!agent) return 0.0;
    auto t0 = std::chrono::high_resolution_clock::now();
    agent->reasoningCycle();
    total_cycles++;
    auto t1 = std::chrono::high_resolution_clock::now();
    last_cycle_usec = std::chrono::duration<double, std::micro>(t1 - t0).count();
    return last_cycle_usec;
}

/**
 * @brief Handles external environment actions by emitting the Godot signal.
 * 
 * Converts action arguments from BDI terms to Godot Variants, 
 * creates the handle object, and emits the environment_action signal to GDScript.
 * @param action The requested action name.
 * @param args The action arguments.
 * @param intention The intention associated with the action.
*/
void BDIAgentNative::handle_env_action(const std::string& action, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
    
    // Convert C++ action arguments to a native Godot Array for GDScript
    Array godot_args;
    for (const auto& arg : args) {
        godot_args.push_back(bdi_term_to_variant(arg));
    }
    
    // Instantiate BDIActionHandle using Godot's Ref smart pointer
    Ref<BDIActionHandle> handle;
    handle.instantiate();
    
    // Initialize handle with current suspended intention and reference to this native node
    handle->init(intention, this);
    
    // Emit environment_action signal to GDScript with action name, args, and handle
    // which GDScript uses to resume the intention via .complete()
    emit_signal("environment_action", String(action.c_str()), godot_args, handle);
}

} // namespace godot
