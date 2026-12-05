/**
 * @file GDRegister_template.j2
 * @brief Jinja2 template for generating the global agent setup registry (generated_bdi_register.hpp).
 * 
 * This template generates the entry function `setup_agent_by_name`, used by C++ nodes
 * of the Godot plugin to dynamically link the agent name configured in the Godot Editor
 * to its corresponding C++ setup routine (`setup_agent_<name>`).
 * 
 * @param agents List of agents registered in the system.
 */
#ifndef GENERATED_BDI_REGISTER_HPP
#define GENERATED_BDI_REGISTER_HPP

#include "generated_agent_setup.hpp"
#include <string>

namespace bdi {
    class Agent;
}

namespace godot {
    class BDIAgentNative;
}

/**
 * @brief Configures a BDI agent according to the specified unique name.
 * 
 * This dispatch function selects and executes the generated setup function
 * corresponding to the agent name provided by the Godot engine.
 * 
 * @param name The name of the agent to configure (e.g. "cleaner_robot").
 * @param agent Pointer to the native BDI agent instance.
 * @param node Pointer to the associated Godot BDIAgentNative node.
 * @return true if the agent was found and initialized successfully, false otherwise.
 */
inline bool setup_agent_by_name(const std::string& name, bdi::Agent* agent, godot::BDIAgentNative* node) {
    if (name == "cleaner_robot") {
        setup_agent_cleaner_robot(agent, node);
        return true;
    }
    if (name == "smart_robot") {
        setup_agent_smart_robot(agent, node);
        return true;
    }
    return false;
}

#endif // GENERATED_BDI_REGISTER_HPP