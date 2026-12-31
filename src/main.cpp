#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AICreatorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto menu = CCMenu::create();
        menu->setPosition({28.f, 28.f});

        auto sprite = CCSprite::createWithSpriteFrameName(
            "GJ_infoIcon_001.png"
        );

        if (sprite) {
            auto button = CCMenuItemSpriteExtra::create(
                sprite,
                this,
                menu_selector(AICreatorEditorUI::onAICreator)
            );

            button->setID("ai-creator-open-button");
            menu->addChild(button);
        }

        this->addChild(menu, 1000);
        return true;
    }

    void onAICreator(CCObject*) {
        FLAlertLayer::create(
            "AI Creator",
            "AI Creator is connected to the level editor!",
            "OK"
        )->show();
    }
};

$execute {
    log::info("AI Creator loaded");
}
