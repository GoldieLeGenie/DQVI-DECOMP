#include "ov012/casino/PokerAction.hpp"
#include "ov012/casino/CasinoPokerDraw.hpp"

inline void casino::CasinoPokerDraw::setCardAngle(int cardIndex, unsigned short angle)
{
    card[cardIndex].setAngle(angle);
}

inline void casino::CasinoPokerDraw::setCardPosition(int cardIndex, dss::Fix32Vector3 pos)
{
    card[cardIndex].setPosition(pos);
}

THUMB bool casino::PokerActionBase::isEnd()
{
    if (isEnd_ == true) {
        isEnd_ = false;
        return true;
    }
    return false;
}

THUMB void casino::PokerActionBase::hopCard(int cardIndex)
{
    CasinoPokerDraw* draw = CasinoPokerDraw::getSingleton();
    dss::Fix32Vector3 pos = draw->card[cardIndex].getPosition();
    if (gyre_[cardIndex] < 8) {
        distance_.value += 0x200;
    }
    if (gyre_[cardIndex] > 8) {
        distance_.value -= 0x200;
    }
    pos.vy = distance_.value;
    draw->setCardAngle(cardIndex, ang_[cardIndex]);
    draw->setCardPosition(cardIndex, pos);
}
