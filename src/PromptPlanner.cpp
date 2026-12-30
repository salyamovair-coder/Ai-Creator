#include "aicreator/PromptPlanner.hpp"
#include <algorithm>
#include <cctype>
#include <initializer_list>
namespace aicreator { namespace {
std::string lower(std::string s) {
 std::transform(s.begin(),s.end(),s.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});
 // std::tolower is ASCII-only in the default C locale; normalize common Cyrillic capitals too.
 const std::pair<char const*, char const*> pairs[] = {
  {"А","а"},{"Б","б"},{"В","в"},{"Г","г"},{"Д","д"},{"Е","е"},{"Ё","ё"},
  {"Ж","ж"},{"З","з"},{"И","и"},{"Й","й"},{"К","к"},{"Л","л"},{"М","м"},
  {"Н","н"},{"О","о"},{"П","п"},{"Р","р"},{"С","с"},{"Т","т"},{"У","у"},
  {"Ф","ф"},{"Х","х"},{"Ц","ц"},{"Ч","ч"},{"Ш","ш"},{"Щ","щ"},{"Ъ","ъ"},
  {"Ы","ы"},{"Ь","ь"},{"Э","э"},{"Ю","ю"},{"Я","я"}
 };
 for (auto const& pair : pairs) {
  std::string from(pair.first), to(pair.second); std::size_t pos=0;
  while ((pos=s.find(from,pos))!=std::string::npos) { s.replace(pos,from.size(),to); pos+=to.size(); }
 }
 return s;
}
bool has(std::string const& s,std::initializer_list<char const*> words) { for(auto w:words) if(s.find(w)!=std::string::npos) return true; return false; }
}
LevelPlan PromptPlanner::makePlan(std::string const& prompt) const {
 const auto p=lower(prompt); LevelPlan plan; plan.prompt=prompt;
 if(has(p,{"space","cosmos","космос","звезд","галактик"})) plan.theme="Space";
 else if(has(p,{"fire","lava","огонь","лава","вулкан"})) plan.theme="Fire";
 else if(has(p,{"water","ocean","вода","океан","подвод"})) plan.theme="Underwater";
 else if(has(p,{"cyber","tech","робот","кибер","технолог"})) plan.theme="Cyber";
 else if(has(p,{"nature","forest","лес","природ"})) plan.theme="Nature";
 else plan.theme="Custom";
 if(has(p,{"easy","легк"})) plan.difficulty="Easy";
 else if(has(p,{"normal","норм"})) plan.difficulty="Normal";
 else if(has(p,{"hard demon","хард демон"})) plan.difficulty="Hard Demon";
 else if(has(p,{"demon","демон"})) plan.difficulty="Demon";
 else if(has(p,{"hard","сложн"})) plan.difficulty="Hard";
 else plan.difficulty="Unspecified";
 std::vector<GameMode> modes;
 if(has(p,{"cube","куб"})) modes.push_back(GameMode::Cube);
 if(has(p,{"ship","кораб"})) modes.push_back(GameMode::Ship);
 if(has(p,{"ball","шар"})) modes.push_back(GameMode::Ball);
 if(has(p,{"ufo","тарел"})) modes.push_back(GameMode::UFO);
 if(has(p,{"wave","волна"})) modes.push_back(GameMode::Wave);
 if(has(p,{"robot","робот"})) modes.push_back(GameMode::Robot);
 if(has(p,{"spider","паук"})) modes.push_back(GameMode::Spider);
 if(has(p,{"swing","свинг"})) modes.push_back(GameMode::Swing);
 if(modes.empty()) { modes={GameMode::Cube,GameMode::Ship,GameMode::Ball,GameMode::UFO,GameMode::Wave,GameMode::Robot,GameMode::Spider,GameMode::Swing}; plan.notes.push_back("No mode specified: proposed a varied 8-mode progression."); }
 Section intro; intro.kind=SectionKind::Intro; intro.mode=modes.front(); intro.length=220.f; plan.sections.push_back(intro);
 for(auto mode:modes) { Section s; s.kind=SectionKind::Gameplay; s.mode=mode; s.length=360.f; plan.sections.push_back(s); }
 if(has(p,{"long","длин"})) for(auto& s:plan.sections) s.length*=1.5f;
 if(has(p,{"short","корот"})) for(auto& s:plan.sections) s.length*=0.65f;
 Section end; end.kind=SectionKind::Finale; end.mode=modes.back(); end.length=240.f; plan.sections.push_back(end);
 plan.notes.push_back("Planning preview only: this build does not insert objects into the editor.");
 plan.notes.push_back("AI model connection, collision-safe layouts, triggers and save integration are not implemented.");
 return plan;
}
}
