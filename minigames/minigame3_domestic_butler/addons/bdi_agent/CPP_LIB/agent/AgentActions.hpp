/**
 * @file AgentActions.hpp
 * @brief Forward declarations and prototypes for inter-agent communicative actions.
 * 
 * Defines prototypes for FIPA-ACL compliant internal actions:
 * - `.send`: Unicast point-to-point communication.
 * - `.broadcast`: Multicast communication across all registered agents.
 * 
 * Implementations are linked to `Agent.hpp` where global agent directory access is available.
 */

#ifndef BDI_AGENT_ACTIONS_HPP
#define BDI_AGENT_ACTIONS_HPP

#include "AgentContext.hpp"
#include "Message.hpp"
#include <iostream>
#include <vector>

namespace bdi {

// Forward declaration of Agent to resolve mutual dependency with AgentContext
class Agent;

/**
 * @brief Executes the internal action `.send` for point-to-point communication between agents.
 * 
 * Dispatches a FIPA-ACL communicative message to a designated target agent identified by name.
 * 
 * @param ctx The calling agent context providing sender identity.
 * @param args Vector of terms: [Receiver, Performative, Content].
 * @param subst Current substitution environment of the calling intention.
 * @return true if the message is successfully enqueued in the receiver's mailbox; false otherwise.
 */
inline bool action_send(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst);

/**
 * @brief Executes the internal action `.broadcast` for sending a message to all active agents.
 * 
 * Broadcasts a FIPA-ACL communicative message across all peer agents registered in the global directory.
 * 
 * @param ctx The calling agent context providing sender identity.
 * @param args Vector of terms: [Performative, Content].
 * @param subst Current substitution environment of the calling intention.
 * @return true if the message is successfully broadcasted; false otherwise.
 */
inline bool action_broadcast(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst);

}

#endif // BDI_AGENT_ACTIONS_HPP

