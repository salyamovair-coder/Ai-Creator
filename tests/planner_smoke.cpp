#include "aicreator/PromptPlanner.hpp"
#include <cassert>
int main(){ aicreator::PromptPlanner p; auto a=p.makePlan("long space level with ship and wave"); assert(a.theme=="Space"); assert(a.sections.size()>=4); auto b=p.makePlan("Подводный уровень с кубом"); assert(b.theme=="Underwater"); assert(!b.sections.empty()); }
