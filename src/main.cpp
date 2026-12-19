#include <Geode/Geode.hpp>
#include <Geode/modify/SimplePlayer.hpp>
#include <Geode/modify/GJGarageLayer.hpp>
#include <Geode/ui/ColorPickPopup.hpp>

using namespace geode::prelude;

namespace {
    std::string colorKey(IconType type, int iconID, bool secondary) {
        return fmt::format(
            "icon/{}/{}/{}",
            static_cast<int>(type),
            iconID,
            secondary ? "secondary" : "primary"
        );
    }

    ccColor3B unpackColor(int packed) {
        auto value = static_cast<unsigned int>(packed);
        return ccColor3B{
            static_cast<GLubyte>((value >> 16) & 0xFF),
            static_cast<GLubyte>((value >> 8) & 0xFF),
            static_cast<GLubyte>(value & 0xFF)
        };
    }

    int packColor(ccColor4B const& color) {
        return (static_cast<int>(color.r) << 16)
             | (static_cast<int>(color.g) << 8)
             | static_cast<int>(color.b);
    }

    bool hasCustomColor(IconType type, int iconID, bool secondary) {
        return Mod::get()->getSavedValue<int>(
            colorKey(type, iconID, secondary), -1
        ) >= 0;
    }

    void applyCustomColors(SimplePlayer* player, int iconID, IconType type) {
        auto mod = Mod::get();
        auto primary = mod->getSavedValue<int>(colorKey(type, iconID, false), -1);
        auto secondary = mod->getSavedValue<int>(colorKey(type, iconID, true), -1);

        bool changed = false;
        if (primary >= 0) {
            player->setColor(unpackColor(primary));
            changed = true;
        }
        if (secondary >= 0) {
            player->setSecondColor(unpackColor(secondary));
            changed = true;
        }
        if (changed) {
            player->updateColors();
        }
    }
}

class PerIconColorPopup : public Popup {
protected:
    int m_iconID = 1;
    IconType m_type = IconType::Cube;
    CCLabelBMFont* m_status = nullptr;

    bool init(int iconID, IconType type) {
        if (!Popup::init(270.f, 165.f)) {
            return false;
        }

        m_iconID = iconID;
        m_type = type;

        this->setTitle("Per-Icon Colors");

        auto heading = CCLabelBMFont::create(
            fmt::format("Icon #{}  |  Type {}", m_iconID, static_cast<int>(m_type)).c_str(),
            "bigFont.fnt"
        );
        heading->setScale(0.42f);
        heading->setPosition({135.f, 112.f});
        m_mainLayer->addChild(heading);

        m_status = CCLabelBMFont::create("Choose a color to edit", "goldFont.fnt");
        m_status->setScale(0.42f);
        m_status->setPosition({135.f, 88.f});
        m_mainLayer->addChild(m_status);

        auto menu = CCMenu::create();
        menu->setPosition({135.f, 52.f});
        m_mainLayer->addChild(menu);

        auto primary = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Primary"),
            this,
            menu_selector(PerIconColorPopup::onPrimary)
        );
        primary->setPosition({-68.f, 0.f});
        menu->addChild(primary);

        auto secondary = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Secondary"),
            this,
            menu_selector(PerIconColorPopup::onSecondary)
        );
        secondary->setPosition({68.f, 0.f});
        menu->addChild(secondary);

        auto resetMenu = CCMenu::create();
        resetMenu->setPosition({135.f, 20.f});
        m_mainLayer->addChild(resetMenu);

        auto reset = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Reset this icon"),
            this,
            menu_selector(PerIconColorPopup::onReset)
        );
        resetMenu->addChild(reset);

        return true;
    }

    void openPicker(bool secondary) {
        auto picker = ColorPickPopup::create(ccColor3B{255, 255, 255});
        if (!picker) {
            return;
        }

        picker->setCallback([this, secondary](ccColor4B const& color) {
            auto key = colorKey(m_type, m_iconID, secondary);
            Mod::get()->setSavedValue<int>(key, packColor(color));

            if (m_status) {
                m_status->setString(
                    secondary ? "Secondary color saved" : "Primary color saved"
                );
            }

            // The new colors are applied the next time the game rebuilds this icon.
        });
        picker->show();
    }

    void onPrimary(CCObject*) {
        openPicker(false);
    }

    void onSecondary(CCObject*) {
        openPicker(true);
    }

    void onReset(CCObject*) {
        Mod::get()->setSavedValue<int>(colorKey(m_type, m_iconID, false), -1);
        Mod::get()->setSavedValue<int>(colorKey(m_type, m_iconID, true), -1);
        if (m_status) {
            m_status->setString("Custom colors cleared");
        }
        FLAlertLayer::create(
            "Per-Icon Colors",
            "The saved colors for this icon have been cleared. Reopen the garage preview to see the default colors.",
            "OK"
        )->show();
    }

public:
    static PerIconColorPopup* create(int iconID, IconType type) {
        auto ret = new PerIconColorPopup();
        if (ret->init(iconID, type)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

// Re-apply the saved colors after Geometry Dash rebuilds an icon sprite.
// The key is the combination of icon type + icon ID, not the currently equipped color.
class $modify(PerIconSimplePlayer, SimplePlayer) {
    void updatePlayerFrame(int id, IconType type) {
        SimplePlayer::updatePlayerFrame(id, type);
        applyCustomColors(this, id, type);
    }
};

// Adds an editor button to the garage for the currently highlighted icon.
class $modify(PerIconGarageLayer, GJGarageLayer) {
    bool init() {
        if (!GJGarageLayer::init()) {
            return false;
        }

        auto size = CCDirector::sharedDirector()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({size.width - 62.f, size.height - 42.f});

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Icon Colors"),
            this,
            menu_selector(PerIconGarageLayer::onOpenPerIconColors)
        );
        button->setScale(0.72f);
        menu->addChild(button);
        this->addChild(menu, 1000);

        return true;
    }

    void onOpenPerIconColors(CCObject*) {
        auto popup = PerIconColorPopup::create(m_iconID, m_selectedIconType);
        if (popup) {
            popup->show();
        }
    }
};
