#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/loader/GameEvent.hpp>
#include <string>
#include <vector>

using namespace geode::prelude;

namespace {
struct Option {
    char const* label;
    char const* setting;
};
struct Category {
    char const* name;
    std::vector<Option> options;
};
std::vector<Category> const& getCategories() {
    static std::vector<Category> const data = {
        {"Global", {{"Safe Mode", nullptr}, {"Compact Interface", "compact-interface"}, {"FPS Bypass", nullptr}, {"Physics Bypass", nullptr}, {"Speedhack", nullptr}, {"Pitch Shift", nullptr}, {"Audio Speed", nullptr}, {"Vertical Sync", nullptr}}},
        {"Level", {{"Practice Completion", nullptr}, {"Accurate Percentage", nullptr}, {"Platformer Tools", nullptr}, {"All Passable", nullptr}, {"Always Show Coins", nullptr}, {"Auto LDM", nullptr}, {"Auto Checkpoints", nullptr}, {"Instant Complete", nullptr}, {"Show Attempt Info", nullptr}}},
        {"Bypass", {{"Allow Low Volume", nullptr}, {"Character Filter Bypass", nullptr}, {"Character Limit Bypass", nullptr}, {"Checkpoint Limit", nullptr}, {"Quick Chests", nullptr}, {"Level Copy Bypass", nullptr}, {"Menu Gameplay", nullptr}, {"Music Customizer", nullptr}}},
        {"Player", {{"Always Show Trail", nullptr}, {"Ball Rotation Fix", nullptr}, {"Click Teleport", nullptr}, {"Custom Wave Trail", nullptr}, {"Force Ghost Trail", nullptr}, {"Hide Player", nullptr}, {"Jump Hack", nullptr}, {"Mute Audio on Death", nullptr}, {"No Respawn Flash", nullptr}, {"No Robot Fire", nullptr}}},
        {"Bot", {{"Record", nullptr}, {"Playback", nullptr}, {"Replays", nullptr}, {"Practice Fix Mode", nullptr}, {"Ignore Inputs", nullptr}}},
        {"Creator", {{"Custom Object Bypass", nullptr}, {"Default Song Bypass", nullptr}, {"Free Scroll", nullptr}, {"Hide Triggers", nullptr}, {"Hide UI", nullptr}, {"Show Editor Labels", nullptr}, {"No C Mark", nullptr}, {"Slider Limit", nullptr}, {"Smooth Editor Trail", nullptr}, {"Verify Bypass", nullptr}}},
        {"Labels", {{"Show Labels", nullptr}, {"Show in Editor", nullptr}, {"Cheat Indicator", nullptr}, {"FPS", nullptr}, {"Attempt", nullptr}, {"Percentage", nullptr}, {"Level Time", nullptr}, {"Best Run", nullptr}, {"Clock", nullptr}, {"CPS", nullptr}}},
        {"Interface", {{"Animate Windows", "animate-interface"}, {"Blur Background", nullptr}, {"Compact Layout", "compact-interface"}, {"Theme", nullptr}, {"Accent Color", nullptr}, {"Background Color", nullptr}, {"Font", nullptr}, {"Font Size", nullptr}, {"Language", nullptr}}},
        {"Keybinds", {{"Open Menu: Ctrl + Shift + M", nullptr}}},
        {"Screenshot", {{"Screenshot", nullptr}, {"Copy to Clipboard", nullptr}, {"Hide UI", nullptr}, {"Hide Player", nullptr}, {"Hide Other Players", nullptr}, {"Auto Screenshot", nullptr}}}
    };
    return data;
}
}

class AverageMenuPopup : public Popup<> {
    int m_category = 0;
    CCNode* m_rows = nullptr;

    bool init() {
        if (!Popup<>::init(430.f, 285.f)) return false;
        this->m_noElasticity = !Mod::get()->getSettingValue<bool>("animate-interface");
        this->setTitle("Average Mod Menu");
        auto size = m_mainLayer->getContentSize();

        auto subtitle = CCLabelBMFont::create("GENERAL SETTINGS HUB", "goldFont.fnt");
        subtitle->setScale(.38f);
        subtitle->setAnchorPoint({0.f, .5f});
        subtitle->setPosition({18.f, size.height - 38.f});
        m_mainLayer->addChild(subtitle);

        auto divider = CCLayerColor::create({145, 45, 160, 255}, 2.f, size.height - 65.f);
        divider->setPosition({112.f, 8.f});
        m_mainLayer->addChild(divider);

        auto tabs = CCMenu::create();
        tabs->setPosition({0.f, 0.f});
        m_mainLayer->addChild(tabs, 2);
        for (int i = 0; i < static_cast<int>(getCategories().size()); ++i) {
            auto text = CCLabelBMFont::create(getCategories()[i].name, "bigFont.fnt");
            text->setScale(.42f);
            auto item = CCMenuItemSpriteExtra::create(text, this, menu_selector(AverageMenuPopup::onSelectCategory));
            item->setTag(i);
            item->setPosition({57.f, size.height - 78.f - i * 21.f});
            tabs->addChild(item);
        }

        m_rows = CCNode::create();
        m_mainLayer->addChild(m_rows, 2);
        refreshRows();
        return true;
    }

    void refreshRows() {
        m_rows->removeAllChildrenWithCleanup(true);
        auto const& cat = getCategories()[m_category];

        auto heading = CCLabelBMFont::create(cat.name, "goldFont.fnt");
        heading->setScale(.62f);
        heading->setAnchorPoint({0.f, .5f});
        heading->setPosition({132.f, 204.f});
        m_rows->addChild(heading);

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        m_rows->addChild(menu);

        bool compact = Mod::get()->getSettingValue<bool>("compact-interface");
        float rowGap = compact ? 17.f : 20.f;
        float y = 180.f;
        int count = 0;
        for (auto const& option : cat.options) {
            if (count++ >= 9) break;
            auto label = CCLabelBMFont::create(option.label, "bigFont.fnt");
            label->setScale(compact ? .37f : .42f);
            label->setAnchorPoint({0.f, .5f});
            label->setPosition({134.f, y});
            m_rows->addChild(label);

            if (option.setting) {
                bool enabled = Mod::get()->getSettingValue<bool>(option.setting);
                auto state = CCLabelBMFont::create(enabled ? "ON" : "OFF", "bigFont.fnt");
                state->setScale(.46f);
                state->setColor(enabled ? ccc3(80, 225, 120) : ccc3(190, 190, 190));
                auto button = CCMenuItemSpriteExtra::create(state, this, menu_selector(AverageMenuPopup::onToggleOption));
                button->setTag(count - 1);
                button->setPosition({374.f, y});
                menu->addChild(button);
            } else {
                auto soon = CCLabelBMFont::create("SOON", "bigFont.fnt");
                soon->setScale(.34f);
                soon->setColor(ccc3(145, 145, 145));
                soon->setPosition({374.f, y});
                m_rows->addChild(soon);
            }

            auto line = CCLayerColor::create({70, 70, 80, 100}, 245.f, 1.f);
            line->setPosition({132.f, y - 10.f});
            m_rows->addChild(line);
            y -= rowGap;
        }

        auto footer = CCLabelBMFont::create("SOON = not implemented yet", "chatFont.fnt");
        footer->setScale(.48f);
        footer->setColor(ccc3(165, 165, 165));
        footer->setAnchorPoint({0.f, .5f});
        footer->setPosition({132.f, 16.f});
        m_rows->addChild(footer);
    }

    void onSelectCategory(CCObject* sender) {
        m_category = static_cast<CCNode*>(sender)->getTag();
        refreshRows();
    }

    void onToggleOption(CCObject* sender) {
        auto index = static_cast<CCNode*>(sender)->getTag();
        auto const& option = getCategories()[m_category].options[index];
        if (!option.setting) return;
        bool oldValue = Mod::get()->getSettingValue<bool>(option.setting);
        Mod::get()->setSettingValue<bool>(option.setting, !oldValue);
        refreshRows();
    }

public:
    static AverageMenuPopup* create() {
        auto ret = new AverageMenuPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(AverageMenuMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        if (auto menu = this->getChildByID("bottom-menu")) {
            auto label = CCLabelBMFont::create("AMM", "goldFont.fnt");
            label->setScale(.55f);
            auto button = CCMenuItemSpriteExtra::create(label, this, menu_selector(AverageMenuMenuLayer::onOpenMenu));
            button->setID("average-mod-menu-open"_spr);
            menu->addChild(button);
            menu->updateLayout();
        }
        return true;
    }
    void onOpenMenu(CCObject*) {
        AverageMenuPopup::create()->show();
    }
};

$on_game(Loaded) {
    listenForKeybindSettingPresses("open-menu-keybind", [](Keybind const&, bool down, bool repeat, double) {
        if (down && !repeat) AverageMenuPopup::create()->show();
    });
    log::info("Average Mod Menu loaded");
}
