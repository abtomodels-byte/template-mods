#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/ProfilePage.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    void onMyProfile(CCObject* sender) {
        auto gjam = GJAccountManager::sharedState();
        if (gjam->m_accountID == 0) {
            auto page = ProfilePage::create(0, true);
            page->show();
            return;
        }
        MenuLayer::onMyProfile(sender);
    }
};

class $modify(LocalProfilePage, ProfilePage) {
    bool init(int accountID, bool ownProfile) {
        if (!ProfilePage::init(accountID, ownProfile)) return false;

        if (accountID == 0 && ownProfile) {
            auto gsm = GameStatsManager::sharedState();
            auto gm = GameManager::sharedState();

            auto score = GJUserScore::create();
            score->m_userName = gm->m_playerName;
            score->m_stars = gsm->getStat("6");
            score->m_moons = gsm->getStat("28");
            score->m_diamonds = gsm->getStat("13");
            score->m_secretCoins = gsm->getStat("8");
            score->m_userCoins = gsm->getStat("12");
            score->m_demons = gsm->getStat("5");
            score->m_iconID = gm->getPlayerFrame();
            score->m_color1 = gm->getPlayerColor();
            score->m_color2 = gm->getPlayerColor2();

            this->loadPageFromUserInfo(score);
        }
        return true;
    }
};
