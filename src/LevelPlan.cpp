#include "aicreator/LevelPlan.hpp"
namespace aicreator {
std::string toString(GameMode m) {
 switch(m) {
 case GameMode::Cube:return "Cube"; case GameMode::Ship:return "Ship";
 case GameMode::Ball:return "Ball"; case GameMode::UFO:return "UFO";
 case GameMode::Wave:return "Wave"; case GameMode::Robot:return "Robot";
 case GameMode::Spider:return "Spider"; case GameMode::Swing:return "Swing";
 } return "Cube";
}
std::string toString(SectionKind k) {
 switch(k) { case SectionKind::Intro:return "Intro"; case SectionKind::Gameplay:return "Gameplay";
 case SectionKind::Transition:return "Transition"; case SectionKind::Finale:return "Finale"; }
 return "Gameplay";
}
}
