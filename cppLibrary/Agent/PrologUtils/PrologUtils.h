#pragma once
#include <SWI-cpp2.h>
#include <vector>
#include <string>

class Fact;

/**
 * @brief Retrieves the IDs of facts matching the given fact in the Prolog engine.
 * 
 * @param fact A pointer to the fact object containing the matching criteria.
 * @param agentName The name of the agent whose belief base is being queried.
 * @param PlanBelief A boolean flag indicating whether to search plans (true) or beliefs (false).
 * @return std::vector<int> A vector containing the IDs of all matching facts.
 */
std::vector<int> GetFactId(std::shared_ptr<Fact> fact, std::string agentName, bool PlanBelief);