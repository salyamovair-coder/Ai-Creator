#pragma once
#include <string>
#include <functional>
#include <Geode/Geode.hpp>

namespace aicreator {
struct AIResponse {
    bool success = false;
    std::string text;
    std::string error;
};
class AIClient {
public:
    using Callback = std::function<void(AIResponse)>;
    static void generate(const std::string& prompt, Callback callback);
};
}
