#include "ov012/casino/PokerAction.hpp"
#include "ov012/casino/CasinoPokerDraw.hpp"

inline dss::Fix32 casino::CasinoPokerDraw::getSpace()
{
    return cardSpace_;
}

inline void casino::CasinoPokerDraw::setCardPosition(int cardIndex, dss::Fix32Vector3 pos)
{
    card[cardIndex].setPosition(pos);
}

THUMB void casino::PokerActionMove::setup()
{
}

THUMB void casino::PokerActionMove::execute()
{
    CasinoPokerDraw* draw = CasinoPokerDraw::getSingleton();
    dss::Fix32Vector3 pos = draw->card[index_].getPosition();
    dss::Fix32 space = draw->getSpace();
    switch (direction_) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        pos.vx.value -= 0x100;
        if (endPos_.vx.value >= pos.vx.value) {
            pos.vx.value = endPos_.vx.value;
            isEnd_ = true;
        }
        break;
    }
    draw->setCardPosition(index_, pos);
}
