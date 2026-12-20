
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

// NOVA main window
class NOVAPopup : public Popup {
protected:
    bool init() {
        if (!Popup::init(260.f, 170.f))
            return false;

        this->setTitle("NOVA");

        auto label = CCLabelBMFont::create(
            "NOVA prototype is running!",
            "bigFont.fnt"
        );

        label->setScale(0.45f);
        m_mainLayer->addChildAtPosition(label, Anchor::Center);

        return true;
    }

public:
    static NOVAPopup* create() {
        auto ret = new NOVAPopup();

        if (ret->init()) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};

// NOVA button in the main menu
class $modify(NOVAMenuLayer, MenuLayer) {
    struct Fields {
        Ref<NOVAPopup> popup;
    };

    bool init() {
        if (!MenuLayer::init())
            return false;

        auto size = CCDirector::sharedDirector()->getWinSize();

        auto menu = CCMenu::create();
        menu->setPosition(CCPointZero);

        auto sprite = ButtonSprite::create("NOVA");

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(NOVAMenuLayer::onNOVAToggle)
        );

        button->setPosition({
            size.width - 55.f,
            size.height - 40.f
        });

        menu->addChild(button);
        this->addChild(menu, 1000);

        return true;
    }

    void onNOVAToggle(CCObject*) {
        if (m_fields->popup && m_fields->popup->getParent()) {
            m_fields->popup->removeFromParentAndCleanup(true);
            m_fields->popup = nullptr;
            return;
        }

        auto popup = NOVAPopup::create();

        if (!popup)
            return;

        m_fields->popup = popup;
        popup->show();
    }
};
