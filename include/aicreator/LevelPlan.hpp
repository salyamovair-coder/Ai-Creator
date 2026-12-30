#pragma once
#include <string>
#include <vector>
namespace aicreator {
enum class GameMode { Cube, Ship, Ball, UFO, Wave, Robot, Spider, Swing };
enum class SectionKind { Intro, Gameplay, Transition, Finale };
struct PlannedObject { int objectId = 0; float x = 0.f; float y = 0.f; float rotation = 0.f; float scale = 1.f; bool decoration = false; std::string role; };
struct Section { SectionKind kind = SectionKind::Gameplay; GameMode mode = GameMode::Cube; float length = 300.f; std::vector<PlannedObject> objects; };
struct LevelPlan { std::string prompt; std::string theme; std::string difficulty; std::vector<Section> sections; std::vector<std::string> notes; };
std::string toString(GameMode mode);
std::string toString(SectionKind kind);
}
