#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

// The GUI. Empty for now.
class FrameWindowPopup : public geode::Popup {
protected:
    bool init() {
        if (!Popup::init(300.f, 200.f)) return false;
        this->setTitle("Frame Window Counter");
        return true;
    }

public:
    static FrameWindowPopup* create() {
        auto ret = new FrameWindowPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

// Adds the button to the pause menu.
class $modify(FrameWindowPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto sprite = ButtonSprite::create("FW");
        sprite->setScale(0.6f);

        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(FrameWindowPauseLayer::onFrameWindow)
        );

        auto menu = CCMenu::create();
        menu->addChild(button);
        menu->setPosition({ 40.f, 40.f });
        menu->setID("frame-window-menu"_spr);
        this->addChild(menu);
    }

    void onFrameWindow(CCObject*) {
        FrameWindowPopup::create()->show();
    }
};
