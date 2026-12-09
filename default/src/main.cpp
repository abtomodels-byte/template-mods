#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/UILayer.hpp>

using namespace geode::prelude;

class $modify(KarambitPlayLayer, PlayLayer) {
    struct Fields {
        CCSprite* m_karambit = nullptr;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        if (m_isPlatformer && m_player1) {
            auto knife = CCSprite::create("1000002283.png"_spr);
            if (knife) {
                knife->setID("karambit-sprite"_spr);
                knife->setScale(0.32f);
                knife->setAnchorPoint({0.85f, 0.15f});
                knife->setFlipX(true);
                knife->setPosition({10.f, -2.f});
                m_player1->addChild(knife, 10);
                m_fields->m_karambit = knife;
            }
        }
        return true;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (m_fields->m_karambit && m_player1) {
            bool goingLeft = m_player1->m_isGoingLeft;
            m_fields->m_karambit->setFlipX(!goingLeft);
            m_fields->m_karambit->setAnchorPoint({goingLeft ? 0.85f : 0.15f, 0.15f});
            m_fields->m_karambit->setPosition({goingLeft ? -10.f : 10.f, -2.f});
        }
    }

    void spinKarambit() {
        if (!m_fields->m_karambit) return;
        m_fields->m_karambit->stopAllActions();
        float angle = m_player1 && m_player1->m_isGoingLeft ? -720.f : 720.f;
        m_fields->m_karambit->runAction(
            CCEaseExponentialOut::create(CCRotateBy::create(0.7f, angle))
        );
    }
};

class $modify(KarambitUILayer, UILayer) {
    bool init(GJBaseGameLayer* layer) {
        if (!UILayer::init(layer)) return false;

        auto playLayer = typeinfo_cast<KarambitPlayLayer*>(layer);
        if (playLayer && playLayer->m_isPlatformer) {
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            auto menu = CCMenu::create();
            menu->setPosition({0.f, 0.f});
            menu->setID("karambit-menu"_spr);

            auto btnSpr = CCSprite::create("1000002283.png"_spr);
            if (!btnSpr) btnSpr = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");
            btnSpr->setScale(0.45f);

            auto btn = CCMenuItemSpriteExtra::create(
                btnSpr,
                this,
                menu_selector(KarambitUILayer::onSpinClick)
            );
            btn->setPosition({winSize.width - 45.f, winSize.height / 2.f});
            menu->addChild(btn);
            this->addChild(menu, 100);
        }
        return true;
    }

    void onSpinClick(CCObject*) {
        if (auto playLayer = typeinfo_cast<KarambitPlayLayer*>(m_gameLayer)) {
            playLayer->spinKarambit();
        }
    }
};
