#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

// Всплывающее окно с петухом (обновлено под Geode v5 / GD 2.2081)
class RoosterPopup : public geode::Popup {
protected:
    CCMenuItemSpriteExtra* m_roosterBtn = nullptr;

    bool init() {
        if (!Popup::init(300.f, 240.f)) return false;

        this->setTitle("Rooster");

        // Кукареканье при открытии окна
        FMODAudioEngine::sharedEngine()->playEffect("rooster.mp3"_spr);

        auto winSize = m_mainLayer->getContentSize();

        auto sprite = CCSprite::create("rooster.png"_spr);
        if (!sprite) {
            sprite = CCSprite::createWithSpriteFrameName("GJ_logo_001.png");
        }

        float targetHeight = 165.f;
        sprite->setScale(targetHeight / sprite->getContentSize().height);

        m_roosterBtn = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(RoosterPopup::onRoosterClick)
        );
        m_roosterBtn->setPosition({winSize.width / 2, winSize.height / 2 - 10.f});

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        menu->addChild(m_roosterBtn);
        m_mainLayer->addChild(menu);

        return true;
    }

    void onRoosterClick(CCObject*) {
        FMODAudioEngine::sharedEngine()->playEffect("rooster.mp3"_spr);
        
        m_roosterBtn->stopAllActions();
        m_roosterBtn->setScale(1.0f);
        m_roosterBtn->runAction(CCSequence::create(
            CCScaleTo::create(0.08f, 1.15f),
            CCScaleTo::create(0.08f, 1.0f),
            nullptr
        ));
    }

public:
    static RoosterPopup* create() {
        auto ret = new RoosterPopup();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

// Верёвка и табличка с петухом в правом верхнем углу главного меню
class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto rope = CCSprite::createWithSpriteFrameName("GJ_rope_001.png");
        if (rope) {
            rope->setPosition({winSize.width - 75.f, winSize.height - 25.f});
            rope->setZOrder(5);
            this->addChild(rope);
        }

        auto ticketBg = CCSprite::createWithSpriteFrameName("GJ_achBtn_001.png");
        if (!ticketBg) {
            ticketBg = CCSprite::createWithSpriteFrameName("GJ_square01.png");
            ticketBg->setContentSize({95.f, 55.f});
        }

        auto roosterSpr = CCSprite::create("rooster.png"_spr);
        if (!roosterSpr) {
            roosterSpr = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
        }

        auto bgSize = ticketBg->getContentSize();
        float scaleX = (bgSize.width - 12.f) / roosterSpr->getContentSize().width;
        float scaleY = (bgSize.height - 10.f) / roosterSpr->getContentSize().height;
        roosterSpr->setScale(std::min(scaleX, scaleY));
        roosterSpr->setPosition(bgSize / 2);

        ticketBg->addChild(roosterSpr);

        auto roosterBtn = CCMenuItemSpriteExtra::create(
            ticketBg,
            this,
            menu_selector(MyMenuLayer::onOpenRooster)
        );
        roosterBtn->setRotation(-8.f);
        roosterBtn->setID("rooster-rope-button"_spr);

        auto menu = CCMenu::create();
        menu->setPosition({winSize.width - 75.f, winSize.height - 65.f});
        menu->setZOrder(6);
        menu->addChild(roosterBtn);
        this->addChild(menu);

        return true;
    }

    void onOpenRooster(CCObject*) {
        RoosterPopup::create()->show();
    }
};
