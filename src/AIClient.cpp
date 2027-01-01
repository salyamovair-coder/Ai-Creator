#include "aicreator/AIClient.hpp"
#include <Geode/Geode.hpp>
#include <Geode/utils/web.hpp>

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

    auto task = web::WebRequest()
        .get("https://api.geode-sdk.org/");

    log::info("AI Creator: WebRequest создан");

    callback({
        false,
        "",
        "Тестовый запрос отправлен. Подключение AI-провайдера ещё не настроено."
    });
}

}
