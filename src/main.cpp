#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(AlwaysShowIconsPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        if (!m_mainLayer || m_mainLayer->getChildByID("always-show-icons-menu")) {
            return;
        }

        // Use the game's full player-icon renderer so both cube layers load.
        auto icon = SimplePlayer::create(1);
        if (!icon) {
            log::warn("AlwaysShowIcons: could not create the cube icon");
            return;
        }

        icon->setColor({255, 220, 0});
        icon->setSecondColor({255, 255, 255});
        icon->setScale(0.65f);

        auto item = CCMenuItemSpriteExtra::create(
            icon,
            this,
            menu_selector(AlwaysShowIconsPauseLayer::onOpenIcons)
        );

        auto menu = CCMenu::create();
        menu->setID("always-show-icons-menu");
        menu->addChild(item);

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({winSize.width / 2.f, 33.f});
        menu->setZOrder(100);
        m_mainLayer->addChild(menu);
    }

    void onOpenIcons(CCObject*) {
        CCDirector::sharedDirector()->replaceScene(GJGarageLayer::scene());
    }
};
