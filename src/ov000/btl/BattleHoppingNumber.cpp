#pragma ipa file
#include "ov000/btl/BattleHoppingNumber.hpp"
#include "main/btl/MonsterData.hpp"
#include "main/menu/BattleMenu.hpp"
#include "main/window/MapPoint.hpp"

namespace dss {
    template <> int abs<int>(int a);       // emitted by ScreenEffectTravelDoor (main)
}

#pragma thumb on

btl::BattleHoppingNumber::BattleHoppingNumber()
{
}

btl::BattleHoppingNumber::~BattleHoppingNumber()
{
}

btl::BattleHoppingNumber* btl::BattleHoppingNumber::getSingleton()
{
    static BattleHoppingNumber m_singleton;
    return &m_singleton;
}

void btl::BattleHoppingNumber::initialize()
{
    for (int i = 0; i < NUMBER_MAX; i++) {
        number_[i].enable_ = 0;
        for (int j = 0; j < DIGIT_MAX; j++) {
            number_[i].digit_[j] = -1;
        }
    }
}

void btl::BattleHoppingNumber::setNumber(int ctrl, int monster, int value)
{
    for (int i = 0; i < NUMBER_MAX; i++) {
        if (number_[i].enable_ == 0) {
            dss::Vector2<int> pos = getPosition(ctrl, monster);
            int x = pos.vx;
            int y = pos.vy;
            for (int j = 0; j < DIGIT_MAX; j++) {
                number_[i].digit_[j] = -1;
            }
            menu::BattleMenu_setHoppingNumber(x, y, value, 0, number_[i].digit_);
            number_[i].ctrl_ = ctrl;
            number_[i].monster_ = monster;
            number_[i].value_ = value;
            number_[i].enable_ = 1;
            return;
        }
    }
}

dss::Vector2<int> btl::BattleHoppingNumber::getPosition(int ctrl, int monster)
{
    dss::Vector2<int> pos;
    pos = *getProjectedPointScreenPos(ctrl);
    pos.vy -= dss::abs<int>(getMonsterTaiWidth(MonsterAtTaiData, monster));
    if (pos.vy <= 0x20) {
        pos.vy = 0x20;
    }
    return pos;
}

void btl::BattleHoppingNumber::terminate()
{
}

void btl::BattleHoppingNumber::execute()
{
    for (int i = 0; i < NUMBER_MAX; i++) {
        Number& number = number_[i];
        if (number.enable_) {
            dss::Vector2<int> pos = getPosition(number.ctrl_, number.monster_);
            int x = pos.vx;
            int y = pos.vy;
            for (int j = 0; j < DIGIT_MAX; j++) {
                if (number.digit_[j] >= 0) {
                    menu::BattleMenu_setHoppingDigitPosition(number.digit_[j], x, y, number.value_, j);
                }
            }
            int enable = 0;
            for (int j = 0; j < DIGIT_MAX; j++) {
                if (number.digit_[j] >= 0) {
                    if (!menu::BattleMenu_isHoppingDigitFree(number.digit_[j])) {
                        enable = 1;
                    } else {
                        number.digit_[j] = -1;
                    }
                }
            }
            number.enable_ = enable;
        }
    }
}
