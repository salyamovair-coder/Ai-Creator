#include "aicreator/AIClient.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace aicreator {

void AIClient::generate(
    const std::string& prompt,
    Callback callback
) {
    if (prompt.empty()) {
        callback({false, "", "Описание уровня пустое"});
        return;
    }

    log::info("AI request prepared: {}", prompt);

    callback({
        false,
        "",
        "AI-провайдер пока не подключён"
    });
}

}
