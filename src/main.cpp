#include <Geode/Geode.hpp>
#include <Geode/modify/GJGarageLayer.hpp>
#include <Geode/modify/GameLevelManager.hpp>
#include <sstream>
#include "utils.hpp"
#include "IconsManager.hpp"

class $modify(LockedIcons, GameLevelManager) {
    // HOOK
    void updateUserScore() {
        if (LockedIcons::isLocked()) {
            lockedUpdate();
        }
        else {
            GameLevelManager::updateUserScore();
        }
    }

    // OTHER
    static bool isLocked() {
        geode::Mod* mod = Mod::get();
        bool locked = mod->getSavedValue<bool>("locked", false);
        bool hasSavedProfile = mod->getSavedValue<bool>("hasSavedProfile", false);

        return locked && hasSavedProfile;
    }

    void lockedUpdate() {
        GameManager* gm = GameManager::get();
        Icons real = IconsManager::getFromGameManager(gm);

        IconsManager::applyToGameManager(gm, IconsManager::load());
        GameLevelManager::updateUserScore();
        IconsManager::applyToGameManager(gm, real);
    }
};

class $modify(LockedIconsGarageLayer, GJGarageLayer) {
    // HOOK
    bool init() {
        if (!GJGarageLayer::init()) {
            return false;
        }

        initLockToggle();
        return true;
    }

    // INIT
    void initLockToggle() {
        CCMenu* shardsMenu = getShardsMenu();
        if (shardsMenu == nullptr) {
            return;
        }

        CCMenu* toggleMenu = CCMenu::create();
        toggleMenu->setZOrder(100);
        toggleMenu->setID("locked-icons-toggle-menu"_spr);
        toggleMenu->setContentSize({ 37.0f, 37.0f });
        shardsMenu->addChild(toggleMenu);

        initToggleLabel(toggleMenu);
        initToggleBox(toggleMenu);

        shardsMenu->updateLayout();
    }

    void initToggleLabel(CCMenu* menu) {
        std::ostringstream text;
        text << "Lock" << std::endl << "icons";

        CCLabelBMFont* toggleLabel = CCLabelBMFont::create(text.str().c_str(), "bigFont.fnt");
        toggleLabel->setID("locked-icons-toggle-label"_spr);
        toggleLabel->setPosition({ 18.5, 28.4f });
        toggleLabel->setScale(0.22f);
        toggleLabel->setAlignment(kCCTextAlignmentCenter);
        menu->addChild(toggleLabel);
    }

    void initToggleBox(CCMenu* menu) {
        CCSprite* off = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
        CCSprite* on = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");

        CCMenuItemToggler* toggleBox = CCMenuItemToggler::create(off, on, this, menu_selector(LockedIconsGarageLayer::onToggleBoxChange));
        toggleBox->setID("locked-icons-toggle-box"_spr);
        toggleBox->setPosition({ 18.5, 10.0f });
        toggleBox->setScale(0.6f);
        toggleBox->toggle(Mod::get()->getSavedValue<bool>("locked", false));
        menu->addChild(toggleBox);
    }

    // EVENTS
    void onToggleBoxChange(CCObject* sender) {
        CCMenuItemToggler* toggleBox = static_cast<CCMenuItemToggler*>(sender);
        bool toggleBoxIsOn = !toggleBox->isToggled();

        if (toggleBoxIsOn) {
            onToggleBoxOn();
        }
        else {
            onToggleBoxOff();
        }

        GameLevelManager::get()->updateUserScore();
    }

    void onToggleBoxOn() {
        IconsManager::save(IconsManager::getFromGameManager(GameManager::get()));

        geode::Mod* mod = Mod::get();
        mod->setSavedValue("hasSavedProfile", true);
        mod->setSavedValue("locked", true);
    }

    void onToggleBoxOff() {
        geode::Mod* mod = Mod::get();
        mod->setSavedValue("locked", false);
    }

    // GETTERS
    CCMenu* getShardsMenu() {
        CCNode* shardsMenuNode = this->getChildByID("shards-menu");
        return typeinfo_cast<CCMenu*>(shardsMenuNode);
    }
};
