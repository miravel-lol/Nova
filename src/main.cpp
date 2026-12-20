
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class NOVAPopup : public Popup {
protected:
    CCLabelBMFont* m_pageLabel = nullptr;

    bool init() {
        if (!Popup::init(300.f, 205.f))
            return false;

        this->setTitle("NOVA");

        auto menu = CCMenu::create();
        menu->setPosition(CCPointZero);

        struct Tab {
            char const* title;
            SEL_MenuHandler callback;
            float x;
        };

        Tab tabs[] = {
            {"Tools", menu_selector(NOVAPopup::onTools), 34.f},
            {"Stats", menu_selector(NOVAPopup::onStats), 91.f},
            {"Game", menu_selector(NOVAPopup::onGame), 150.f},
            {"Theme", menu_selector(NOVAPopup::onTheme), 209.f},
            {"More", menu_selector(NOVAPopup::onMore), 266.f}
        };

        for (auto const& tab : tabs) {
            auto sprite = ButtonSprite::create(tab.title);
            auto button = CCMenuItemSpriteExtra::create(
                sprite, this, tab.callback
            );
            button->setScale(0.72f);
            button->setPosition({tab.x, 23.f});
            menu->addChild(button);
        }

        m_mainLayer->addChild(menu);

        showPage(
            "Welcome to NOVA v0.2.0!\n\n"
            "Choose a tab below."
        );

        return true;
    }

    void showPage(char const* text) {
        if (m_pageLabel) {
            m_pageLabel->removeFromParentAndCleanup(true);
            m_pageLabel = nullptr;
        }

        m_pageLabel = CCLabelBMFont::create(
            text, "bigFont.fnt"
        );

        if (!m_pageLabel)
            return;

        m_pageLabel->setScale(0.38f);
        m_pageLabel->setAlignment(kCCTextAlignmentCenter);
        m_pageLabel->setWidth(650.f);

        m_mainLayer->addChildAtPosition(
            m_pageLabel, Anchor::Center, {0.f, 8.f}
        );
    }

    void onTools(CCObject*) {
        showPage("QUICK TOOLS\n\nTools will be added here.");
    }

    void onStats(CCObject*) {
        showPage("STATISTICS\n\nStatistics will be added here.");
    }

    void onGame(CCObject*) {
        showPage("GAME SETTINGS\n\nSettings will be added here.");
    }

    void onTheme(CCObject*) {
        showPage("APPEARANCE\n\nAnimated gradient is planned.");
    }

    void onMore(CCObject*) {
        showPage("UTILITIES\n\nMore tools are coming.");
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
