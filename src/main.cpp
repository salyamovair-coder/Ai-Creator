#include <Geode/Geode.hpp>

using namespace geode::prelude;

class AICreatorLevelEditorLayer : public CCNode {
public:
    bool init() {
        if (!CCNode::init()) return false;

        auto menu = CCMenu::create();
        menu->setPosition({28.f, 28.f});

        auto sprite = CCSprite::createWithSpriteFrameName(
            "GJ_infoIcon_001.png"
        );

        if (sprite) {
            auto button = CCMenuItemSpriteExtra::create(
                sprite,
                this,
                menu_selector(AICreatorLevelEditorLayer::onAICreator)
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
            "AI Creator interface",
            "OK"
        )->show();
    }
};

$execute {
    log::info("AI Creator loaded");
}
