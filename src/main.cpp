#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(AlwaysShowIconsPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        if (!m_mainLayer || m_mainLayer->getChildByID("always-show-icons-menu")) {
            return;
        }

        // Keep the known-working clickable sprite while we correct its artwork separately.
        auto icon = CCSprite::createWithSpriteFrameName("player_1_001.png");
        if (!icon) {
            log::warn("AlwaysShowIcons: could not load the cube icon sprite");
            return;
        }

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
