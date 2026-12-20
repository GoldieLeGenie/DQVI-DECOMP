#pragma thumb on
#include "ov001/town/player/gimmick/TownGimmickManager.hpp"
#include "main/status/StageTemporary.hpp"

inline twn::TownGimmickTrap::TownGimmickTrap()
{
}

inline twn::TownGimmickIceKanb::TownGimmickIceKanb()
{
}

inline twn::TownGimmickSaint::TownGimmickSaint()
{
}

void twn::TownGimmickManager::initialize()
{
    for (int i = 0; i < GIMMICK_MAX; i++) {
        gimmick_[i] = 0;
    }
    current_ = -1;
}

void twn::TownGimmickManager::setTrap()
{
    trap_.setup();
    trap_.pushState(0x834);
    trap_.surfaceType_ = 16;
    trap_.setUid(0x59d8, 0x59d8);
    registGimmick(GIMMICK_TRAP, trap_);
    gimmick_[GIMMICK_TRAP]->putUp();
}

void twn::TownGimmickManager::saveBattleBefore()
{
    if (g_StageTemporary.oneFloorGimmick_ == 1) {
        g_StageTemporary.saveIceKanbGimmikInfo(ice_.flag_, ice_.lastUid_);
    }
}

void twn::TownGimmickManager::setIce()
{
    ice_.setup();
    ice_.pushState(0x1014);
    ice_.pushState(0x2074);
    ice_.surfaceType_ = 17;
    ice_.setUid(0x59d8, 0x59d8 + 0x88);
    registGimmick(GIMMICK_ICE, ice_);
    gimmick_[GIMMICK_ICE]->putUp();
}

void twn::TownGimmickManager::setSaint()
{
    saint_.setup();
    saint_.pushState(0x1044);
    saint_.pushState(0x1044);
    saint_.pushState(0x1044);
    saint_.pushState(0x1044);
    saint_.pushState(0x1044);
    saint_.pushState(0x1044);
    saint_.pushState(0x1044);
    saint_.pushState(0x6044);
    saint_.pushState(0x6044);
    saint_.setUid(510, 549);
    registGimmick(GIMMICK_SAINT, saint_);
    gimmick_[GIMMICK_SAINT]->putUp();
}

void twn::TownGimmickManager::execute()
{
    TownGimmickBase* gimmick = gimmick_[current_];
    if (gimmick != 0) {
        gimmick->execute();
    }
}

int twn::TownGimmickManager::isEnd()
{
    TownGimmickBase* gimmick = gimmick_[current_];
    if (gimmick != 0) {
        return gimmick->isEnd();
    }
    return 1;
}

int twn::TownGimmickManager::getNextAction()
{
    int ret = 0;
    for (int i = 0; i < GIMMICK_MAX; i++) {
        if (gimmick_[i] != 0) {
            ret = gimmick_[i]->isStart();
            if (ret != 0) {
                current_ = i;
                break;
            }
        }
    }
    return ret;
}

void twn::TownGimmickManager::registGimmick(TOWN_GIMMICK type, TownGimmickBase& gimmick)
{
    if (gimmick_[type] == 0) {
        gimmick_[type] = &gimmick;
    }
}

twn::TownGimmickManager& twn::TownGimmickManager::getSingleton()
{
    static TownGimmickManager instance;
    return instance;
}
