#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
using namespace geode::prelude;
class AICreatorPopup final : public Popup<> {
protected:
 bool setup() override {
  this->setTitle("AI Creator");
  auto a=CCLabelBMFont::create("AI Creator", "goldFont.fnt"); a->setScale(.52f); a->setPosition({m_size.width/2.f,m_size.height-38.f}); m_mainLayer->addChild(a);
  auto b=CCLabelBMFont::create("Local planning core: preview only", "bigFont.fnt"); b->setScale(.30f); b->setPosition({m_size.width/2.f,m_size.height/2.f+10.f}); m_mainLayer->addChild(b);
  auto c=CCLabelBMFont::create("No editor objects are inserted yet.", "bigFont.fnt"); c->setScale(.28f); c->setPosition({m_size.width/2.f,m_size.height/2.f-18.f}); m_mainLayer->addChild(c);
  return true;
 }
public:
 static AICreatorPopup* create(){ auto r=new AICreatorPopup(); if(r->initAnchored(280.f,165.f)){r->autorelease();return r;} delete r; return nullptr; }
};
class $modify(AICreatorLevelEditorLayer, LevelEditorLayer) {
 bool init(GJGameLevel* level, bool noEffects) {
  if(!LevelEditorLayer::init(level,noEffects)) return false;
  auto menu=CCMenu::create(); menu->setID("ai-creator-menu");
  auto sprite=ButtonSprite::create("AI",40,true,"goldFont.fnt","GJ_button_01.png",30.f,.7f);
  auto button=CCMenuItemSpriteExtra::create(sprite,this,menu_selector(AICreatorLevelEditorLayer::onAICreator));
  button->setID("ai-creator-open-button"); menu->addChild(button); menu->setPosition({28.f,28.f}); this->addChild(menu,1000); return true;
 }
 void onAICreator(CCObject*) { AICreatorPopup::create()->show(); }
};
