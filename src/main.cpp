
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class NOVAPopup : public Popup {
protected:
    CCLabelBMFont* m_pageLabel = nullptr;
    CCLayerColor* m_activeHighlight = nullptr;
    bool init() {
        if (!Popup::init(360.f, 220.f))
            return false;

        this->setTitle("NOVA");
        // Left navigation panel
auto sidebar = CCLayerColor::create(
    ccc4(32, 27, 49, 255),
    88.f, 170.f
);
sidebar->setPosition({10.f, 25.f});
m_mainLayer->addChild(sidebar, -1);

// Main content panel
auto contentPanel = CCLayerColor::create(
    ccc4(39, 35, 57, 255),
    240.f, 170.f
);
contentPanel->setPosition({105.f, 25.f});
m_mainLayer->addChild(contentPanel, -1);

        m_activeHighlight = CCLayerColor::create(
    ccc4(105, 75, 170, 255),
    76.f, 25.f
);

m_activeHighlight->setPosition({7.f, 147.f});
m_mainLayer->addChild(m_activeHighlight, 0);
        auto menu = CCMenu::create();
        menu->setPosition(CCPointZero);

        struct Tab {
            char const* title;
            SEL_MenuHandler callback;
            float y;
        };

Tab tabs[] = {
    {"Tools", menu_selector(NOVAPopup::onTools), 160.f},
    {"Stats", menu_selector(NOVAPopup::onStats), 128.f},
    {"Game", menu_selector(NOVAPopup::onGame), 96.f},
    {"Theme", menu_selector(NOVAPopup::onTheme), 64.f},
    {"More", menu_selector(NOVAPopup::onMore), 32.f}
};

        for (auto const& tab : tabs) {
            auto sprite = ButtonSprite::create(tab.title);

            auto button = CCMenuItemSpriteExtra::create(
                sprite, this, tab.callback
            );

            button->setScale(0.62f);
            button->m_baseScale = 0.62f;
            button->m_animationEnabled = false;
            button->m_scaleMultiplier = 1.0f;
            button->setPosition({45.f, tab.y});

            menu->addChild(button);
        }

        m_mainLayer->addChild(menu);

        showPage(
            "Welcome to NOVA v0.3.0!\n\n"
            "Choose a tab on the left."
        );

        return true;
    }

void setActiveTab(int index) {
    if (!m_activeHighlight)
        return;

    float positions[] = {
        160.f, 128.f, 96.f, 64.f, 32.f
    };

    m_activeHighlight->setPosition({
        7.f,
        positions[index] - 13.f
    });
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

        m_pageLabel->setScale(0.34f);
        m_pageLabel->setAlignment(kCCTextAlignmentLeft);
        m_pageLabel->setWidth(360.f);

        m_mainLayer->addChildAtPosition(
            m_pageLabel, Anchor::Center, {55.f, 0.f}
        );
    }

void onTools(CCObject*) {
    setActiveTab(0);
    showPage("QUICK TOOLS\n\nTools will be added here.");
}

void onStats(CCObject*) {
    setActiveTab(1);
    showPage("STATISTICS\n\nStatistics will be added here.");
}

void onGame(CCObject*) {
    setActiveTab(2);
    showPage("GAME SETTINGS\n\nSettings will be added here.");
}

void onTheme(CCObject*) {
    setActiveTab(3);
    showPage("APPEARANCE\n\nAnimated gradient is planned.");
}

void onMore(CCObject*) {
    setActiveTab(4);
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
