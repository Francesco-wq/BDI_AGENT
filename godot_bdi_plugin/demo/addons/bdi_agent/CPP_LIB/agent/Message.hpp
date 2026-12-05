#ifndef BDI_MESSAGE_HPP
#define BDI_MESSAGE_HPP

#include "../types/Term.hpp"
#include <string>

namespace bdi {

/**
 * @struct Message
 * @brief Represents a message exchanged between agents in the BDI system.
 * 
 * Follows the FIPA-ACL (Agent Communication Language) standard structure, 
 * enabling structured communication and cooperation among autonomous agents.
 */
struct Message {
    /**
     * @var sender 
     * @brief The agent that sends the message.
     */
    std::string sender;         
    
    /**
     * @var receiver 
     * @brief The agent that receives the message.
     */
    std::string receiver;       
    
    /**
     * @var performative 
     * @brief The communicative act
     */
    std::string performative;   
    
    /**
     * @var content 
     * @brief The payload of the message, represented as a logical term.
     * 
     * Can be a literal, a proposition, or a complex logical structure.
     */
    bdi::Term content;          
};

}

#endif // BDI_MESSAGE_HPP