#include "aicreator/AIClient.hpp"
#include "aicreator/PromptPlanner.hpp"
#include "aicreator/LevelPlan.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>

using namespace geode::prelude;

class AICreatorPopup : public Popup {
protected:
    CCTextInputNode* m_promptInput = nullptr;
    CCLabelBMFont* m_modeLabel = nullptr;
    std::string m_mode = "Cube";
    LevelEditorLayer* m_editorLayer = nullptr;
    AICreatorPopup(LevelEditorLayer* layer) : m_editorLayer(layer) {}

    bool init() {
        if (!Popup::init(300.f, 190.f))
            return false;

        this->setTitle("AI Creator");

        auto description = CCLabelBMFont::create(
            "Describe the level you want:",
            "bigFont.fnt"
        );
        description->setScale(0.42f);
        description->setPosition({150.f, 135.f});
        m_mainLayer->addChild(description);

        m_promptInput = CCTextInputNode::create(
            260, 30, "Enter your idea...", "bigFont.fnt"
        );
        m_promptInput->setPosition({150.f, 100.f});
        m_promptInput->setDelegate(this);
        m_mainLayer->addChild(m_promptInput);

        auto modeTitle = CCLabelBMFont::create(
            "Game mode:", "bigFont.fnt"
        );
        modeTitle->setScale(0.4f);
        modeTitle->setPosition({90.f, 60.f});
        m_mainLayer->addChild(modeTitle);

        m_modeLabel = CCLabelBMFont::create(
            "Cube", "goldFont.fnt"
        );
        m_modeLabel->setScale(0.5f);
        m_modeLabel->setPosition({190.f, 60.f});
        m_mainLayer->addChild(m_modeLabel);

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});

        auto modeButtonLabel = CCLabelBMFont::create(
            "Change", "goldFont.fnt"
        );
        modeButtonLabel->setScale(0.45f);

        auto modeButton = CCMenuItemLabel::create(
            modeButtonLabel,
            this,
            menu_selector(AICreatorPopup::onChangeMode)
        );
        modeButton->setPosition({245.f, 60.f});
        menu->addChild(modeButton);

        auto generateLabel = CCLabelBMFont::create(
            "Generate", "goldFont.fnt"
        );
        generateLabel->setScale(0.65f);

        auto generateButton = CCMenuItemLabel::create(
            generateLabel,
            this,
            menu_selector(AICreatorPopup::onGenerate)
        );
        generateButton->setPosition({150.f, 25.f});
        menu->addChild(generateButton);

        m_mainLayer->addChild(menu);

        return true;
    }

    void onChangeMode(CCObject*) {
        static std::vector<std::string> modes = {
            "Cube", "Ship", "Ball", "UFO",
            "Wave", "Robot", "Spider", "Swing"
        };

        auto it = std::find(modes.begin(), modes.end(), m_mode);
        if (it == modes.end() || ++it == modes.end())
            m_mode = modes.front();
        else
            m_mode = *it;

        m_modeLabel->setString(m_mode.c_str());
    }

    void onGenerate(CCObject*) {
        std::string prompt = m_promptInput->getString();

        if (prompt.empty()) {
            FLAlertLayer::create("AI Creator",
                "Сначала опиши уровень!", "OK")->show();
            return;
        }

        aicreator::AIClient::generate(
            prompt + " Mode: " + m_mode,
            [](aicreator::AIResponse response) {
                std::string message = response.success
                    ? response.text
                    : response.error;
                FLAlertLayer::create(
                    "AI Creator", message.c_str(), "OK"
                )->show();
            }
        );
    }

    void textChanged(CCTextInputNode*) override {}

public:
    static AICreatorPopup* create(LevelEditorLayer* layer) {
        auto ret = new AICreatorPopup(layer);
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};


class DraggableAICreatorIcon : public CCLayer {
    CCSprite* m_icon = nullptr;
    LevelEditorLayer* m_editorLayer = nullptr;
    CCPoint m_offset;
    CCPoint m_touchStart;
    bool m_dragging = false;
    bool m_moved = false;

public:
    static DraggableAICreatorIcon* create(LevelEditorLayer* layer) {
        auto ret = new DraggableAICreatorIcon();
        if (ret && ret->init(layer)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init(LevelEditorLayer* layer) {
        if (!CCLayer::init()) return false;
        m_editorLayer = layer;

        m_icon = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
        if (!m_icon) return false;
        this->addChild(m_icon);

        float x = Mod::get()->getSavedValue<float>("icon-x", 28.f);
        float y = Mod::get()->getSavedValue<float>("icon-y", 28.f);
        m_icon->setPosition({x, y});

        this->setTouchMode(kCCTouchesOneByOne);
        this->setTouchPriority(-500);
        this->setTouchEnabled(true);
        return true;
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent*) override {
        auto p = this->convertToNodeSpace(touch->getLocation());
        if (!m_icon->boundingBox().containsPoint(p)) return false;

        m_dragging = true;
        m_moved = false;
        m_touchStart = p;
        m_offset = m_icon->getPosition() - p;
        return true;
    }

    void ccTouchMoved(CCTouch* touch, CCEvent*) override {
        if (!m_dragging) return;
        auto p = this->convertToNodeSpace(touch->getLocation());
        float dx = p.x - m_touchStart.x;
        float dy = p.y - m_touchStart.y;
        if (dx * dx + dy * dy > 64.f) m_moved = true;
        m_icon->setPosition(p + m_offset);
    }

    void savePosition() {
        auto p = m_icon->getPosition();
        Mod::get()->setSavedValue("icon-x", p.x);
        Mod::get()->setSavedValue("icon-y", p.y);
    }

    void ccTouchEnded(CCTouch* touch, CCEvent*) override {
        if (!m_dragging) return;
        auto p = this->convertToNodeSpace(touch->getLocation());
        if (!m_moved && m_icon->boundingBox().containsPoint(p) && m_editorLayer)
            AICreatorPopup::create(m_editorLayer)->show();
        savePosition();
        m_dragging = false;
    }

    void ccTouchCancelled(CCTouch*, CCEvent*) override {
        savePosition();
        m_dragging = false;
    }
};

class $modify(AICreatorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto icon = DraggableAICreatorIcon::create(editorLayer);
        if (!icon) {
            log::error("AI Creator: не удалось создать значок");
            return false;
        }

        this->addChild(icon, 1000);
        return true;
    }
};

$execute {
    log::info("AI Creator loaded");
}
