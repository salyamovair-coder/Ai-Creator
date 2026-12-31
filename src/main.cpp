#include <Geode/Geode.hpp>

using namespace geode::prelude;

class AICreatorPopup : public geode::Popup<> {
protected:
    bool setup() override {
        this->setTitle("AI Creator");

        auto label = CCLabelBMFont::create(
            "AI Creator is loading...",
            "goldFont.fnt"
        );
        label->setPosition(
            m_size.width / 2,
            m_size.height / 2
        );
        label->setScale(0.45f);
        m_mainLayer->addChild(label);

        return true;
    }

public:
    static AICreatorPopup* create() {
        auto ret = new AICreatorPopup();
        if (ret->initAnchored(280.f, 165.f)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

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
        AICreatorPopup::create()->show();
    }
};

$execute {
    log::info("AI Creator loaded");
}
