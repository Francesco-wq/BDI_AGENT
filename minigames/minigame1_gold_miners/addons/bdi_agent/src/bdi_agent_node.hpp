/**
 * @file bdi_agent_node.hpp
 * @brief C++ definitions for the Godot GDExtension native node 'BDIAgentNative' 
 * and action handling ('BDIActionHandle').
 */

#ifndef BDI_AGENT_NODE_HPP
#define BDI_AGENT_NODE_HPP

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/variant.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <string>
#include <memory>
#include <vector>

#include "../../TRANSPILER/CPP_LIB/bdi_core.hpp"

namespace godot {

class BDIAgentNative;

/**
 * @class BDIActionHandle
 * @brief Manages the comunication between the BDI agent and the game engine.
 * When a BDI plan requires an external action in the game world (e.g. move or clean), the agent's 
 * intention is suspended and an instance of BDIActionHandle is forwarded via signal to GDScript.
 * Once the 2D/3D animation is completed in Godot, GDScript calls `complete()`, allowing the 
 * agent to resume the BDI cycle.
 */
class BDIActionHandle : public RefCounted {
    GDCLASS(BDIActionHandle, RefCounted)

private:
    bdi::Intention* intention  = nullptr; ///< Pointer to the BDI intention suspended waiting for the action.
    BDIAgentNative* agent_node = nullptr; ///< Pointer to the native Godot agent node.
    bool resolved              = false;   ///< Flag indicating whether the action has already been resolved (completed or failed).

protected:
    /**
     * @brief Registers the methods of the BDIActionHandle class in Godot's ClassDB.
     */
    static void _bind_methods();

public:
    /** @brief Default constructor. */
    BDIActionHandle() = default;

    /**
     * @brief Initializes the action handle with the suspended intention and the reference node.
     * @param p_intention Pointer to the BDI intention to be completed.
     * @param p_node Pointer to the associated BDIAgentNative node.
     */
    void init(bdi::Intention* p_intention, BDIAgentNative* p_node);
    
    /**
     * @brief Notifies the BDI engine that the external action has been successfully completed.
     */
    void complete();

    /**
     * @brief Notifies the BDI engine that the external action has failed.
     */
    void fail();

    /**
     * @brief Checks if the action has been resolved.
     * @return true if completed or failed, false otherwise.
     */
    bool is_resolved() const { return resolved; }
};

/**
 * @class BDIAgentNative
 * @brief Native Godot node (derived from godot::Node) that encapsulates and executes a C++ BDI agent.
 * 
 * BDIAgentNative manages the dynamic instantiation of the registered BDI agent, 
 * executes the reasoning cycles at each game frame (_process), and exposes the API 
 * for manipulating beliefs and events from GDScript.
 */
class BDIAgentNative : public Node {
    GDCLASS(BDIAgentNative, Node)

private:
    String agent_name = "cleaner_robot"; ///< Unique name of the agent associated with the generated .asl files.
    int cycles_per_frame = 1;            ///< Number of BDI steps executed at each game loop tick (_process).
    bool active = true;                  ///< Activation state of the agent's reasoning.
    double last_cycle_usec = 0.0;        ///< Execution time in microseconds of the most recent reasoning cycle pass.
    int64_t total_cycles = 0;            ///< Total number of reasoning cycles executed by this native agent.

    bdi::Agent* agent = nullptr;         ///< Pointer to the underlying C++ BDI agent instance.

protected:
    /**
     * @brief Registers the methods of the BDIAgentNative class in Godot's ClassDB.
     */
    static void _bind_methods();

public:
    /** @brief Default constructor. */
    BDIAgentNative();

    /** @brief Destructor of the BDIAgentNative class. */
    ~BDIAgentNative();

    /**
     * @brief Callback invoked when the node enters the SceneTree.
     */
    void _ready() override;

    /**
     * @brief Callback invoked at each game frame to advance the BDI cycle.
     * @param delta Time elapsed since the last frame in seconds.
     */
    void _process(double delta) override;

    // Getters / Setters for Godot Inspector properties

    /**
     * @brief Sets the name of the BDI agent.
     * @param p_name Identifier name of the agent (e.g., "cleaner_robot").
     */
    void set_agent_name(const String& p_name);

    /**
     * @brief Returns the name of the BDI agent.
     * @return The name of the agent as godot::String.
     */
    String get_agent_name() const;

    /**
     * @brief Sets the number of BDI cycles per frame.
     * @param p_cycles Number of cycles to execute at each frame.
     */
    void set_cycles_per_frame(int p_cycles);

    /**
     * @brief Returns the number of BDI cycles per frame.
     * @return The number of cycles set.
     */
    int get_cycles_per_frame() const;

    /**
     * @brief Activates or pauses the BDI agent's reasoning.
     * @param p_active true to activate, false to pause.
     */
    void set_active(bool p_active);

    /**
     * @brief Checks if the agent's reasoning is active.
     * @return true if active, false if paused.
     */
    bool is_active() const;

    // API for interacting with the BDI agent from GDScript

    /**
     * @brief Adds a belief (fact) to the agent's memory from GDScript.
     * @param functor Name of the predicate (e.g., "dirty", "battery").
     * @param args List of associated arguments (e.g., ["cucina"]).
     */
    void add_belief(const String& functor, const Array& args);

    /**
     * @brief Removes a belief from the agent's memory from GDScript.
     * @param functor Name of the predicate to remove.
     * @param args Arguments of the predicate to remove.
     */
    void remove_belief(const String& functor, const Array& args);

    /**
     * @brief Checks for the presence of a belief in the agent's memory.
     * @param functor Name of the predicate.
     * @param args Arguments of the predicate.
     * @return true if present in the Belief Base, false otherwise.
     */
    bool check_belief(const String& functor, const Array& args);

    /**
     * @brief Sends a new event or goal to the agent's BDI queue.
     * @param trigger_type Type of trigger (e.g., "+!" for new goal).
     * @param functor Name of the event (e.g., "inspect").
     * @param args List of associated arguments.
     */
    void post_event(const String& trigger_type, const String& functor, const Array& args);

    /**
     * @brief Sends a FIPA-ACL message directly to another C++ BDI agent in the global directory.
     */
    void send_fipa_message(const String& receiver, const String& performative, const String& functor, const Array& args);

    /**
     * @brief Returns all current beliefs in the C++ BeliefBase as a Godot Array of Strings.
     */
    Array get_beliefs_list() const;

    /**
     * @brief Returns all pending events in the C++ Event Queue as a Godot Array of Strings.
     */
    Array get_events_list() const;

    /**
     * @brief Returns all active intentions (including Union-Find MGU bindings) as a Godot Array of Strings.
     */
    Array get_intentions_list() const;

    /**
     * @brief Returns the duration in microseconds of the last reasoning cycle pass.
     */
    double get_last_cycle_usec() const { return last_cycle_usec; }

    /**
     * @brief Returns the total number of reasoning cycles executed since _ready().
     */
    int64_t get_total_cycles() const { return total_cycles; }

    /**
     * @brief Executes a single manual reasoning cycle (for step-by-step debugging) and returns elapsed microseconds.
     */
    double step_cycle();

    /**
     * @brief Internally manages the emission of BDI external actions towards GDScript.
     * @param action Name of the action requested by the BDI plan.
     * @param args List of action arguments.
     * @param intention Pointer to the suspended intention.
     */
    void handle_env_action(const std::string& action, const std::vector<bdi::Term>& args, bdi::Intention* intention);
};

} // namespace godot

#endif // BDI_AGENT_NODE_HPP
