#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(AlwaysShowIconsPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        if (!m_mainLayer || m_mainLayer->getChildByID("always-show-icons-menu")) {
            return;
        }

        // Build the cube from the game's actual body and secondary-layer frames.
        auto icon = CCSprite::createWithSpriteFrameName("player_001.png");
        auto detail = CCSprite::createWithSpriteFrameName("player_2_001.png");

        if (!icon || !detail) {
            log::warn("AlwaysShowIcons: could not load the cube sprite frames");
            return;
        }

        icon->setColor({255, 220, 0});
        icon->setScale(0.85f);

        detail->setColor({255, 255, 255});
        detail->setPosition({
            icon->getContentSize().width / 2.f,
            icon->getContentSize().height / 2.f
        });
        icon->addChild(detail, 1);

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
