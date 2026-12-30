#pragma once
#include "LevelPlan.hpp"
#include <string>
namespace aicreator {
// Deterministic local planning layer; it is not an AI model and does not create editor objects.
class PromptPlanner { public: LevelPlan makePlan(std::string const& prompt) const; };
}
