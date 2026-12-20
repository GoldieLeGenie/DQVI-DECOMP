#include "ov012/casino/PokerAction.hpp"
#include "ov012/casino/CasinoPokerDraw.hpp"
#include "ov012/casino/PokerManager.hpp"
#include "main/sound/SoundManager.hpp"

inline dss::Fix32 casino::CasinoPokerDraw::getDistance()
{
    return cardDistance_;
}

THUMB void casino::PokerActionTabulate::setup()
{
    for (int i = 0; i < 5; i++) {
        ang_[i] = 0x8000;
        gyre_[i] = 0;
    }
    distance_ = CasinoPokerDraw::getSingleton()->getDistance();
    isEnd_ = false;
    index_ = 0;
}

THUMB void casino::PokerActionTabulate::execute()
{
    hopCard(index_);
    gyre_[index_]++;
    ang_[index_] += 0x800;
    if (gyre_[index_] == 8) {
        PokerManager* manager = PokerManager::getSingleton();
        int no = 0;
        int type;
        if (doubleUp_ == 1) {
            if (manager->pokerTable_ == 0) {
                type = manager->getHighAndLowCardType(index_);
            } else {
                type = manager->getSelectCardType(index_);
            }
        } else {
            type = manager->gameCard_[index_].type_;
        }
        if (type != TYPE_JOKER) {
            if (doubleUp_ == 1) {
                if (manager->pokerTable_ == 0) {
                    no = manager->getHighAndLowCardNo(index_);
                } else {
                    no = manager->getSelectCardNo(index_);
                }
            } else {
                no = manager->gameCard_[index_].no_;
            }
        }
        CasinoPokerDraw::getSingleton()->setCardTexture(index_, type, no);
    }
    if (gyre_[index_] > 0x10) {
        gyre_[index_] = 0;
        ang_[index_] = 0x8000;
        SoundManager::playSe(0x155, 0);
        isEnd_ = true;
    }
}
