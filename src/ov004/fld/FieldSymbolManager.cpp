#include "ov004/fld/FieldSymbolManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/FieldSymbol.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/StageInfo.hpp"
#include "ov001/leveldata/FurnitureParam.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldStage.hpp"
#include "ov004/fld/FieldWindowSystem.hpp"
extern "C" int abs(int);

#pragma thumb on

inline dq6::level::FieldSymbol* dq6::level::FieldSymbol::getRecord(int index)
{
    return (FieldSymbol*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int dq6::level::FieldSymbol::getArraySize()
{
    return binary_.record_;
}

inline unsigned short dq6::level::FieldSymbol::getUid()
{
    return uid;
}

inline char dq6::level::FieldSymbol::getWorld()
{
    return byte_1 & 7;
}

inline int dq6::level::FieldSymbol::getSymbol()
{
    return (byte_1 & 0x78) >> 3;
}

inline dq6::level::FurnitureParam* dq6::level::FurnitureParam::getRecord(int index)
{
    return (FurnitureParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

namespace dss {
    template <> int abs<int>(int a);
}

fld::FieldSymbolManager::FieldSymbolManager()
{
}

fld::FieldSymbolManager::~FieldSymbolManager()
{
}

fld::FieldSymbolManager& fld::FieldSymbolManager::getSingleton()
{
    static FieldSymbolManager instance;
    return instance;
}

void fld::FieldSymbolManager::initialize()
{
    resetFlag_ = 1;
    walkX_ = 0;
    walkX_ = 0;   // DQ V and DQ VI clear walkX_ twice
}

void fld::FieldSymbolManager::terminate()
{
}

void fld::FieldSymbolManager::nothingMessage(int index)
{
    ui_MsgSndSet(0x30);
    FieldWindowSystem::getSingleton()->openCommonMessage();
    FieldWindowSystem::getSingleton()->addCommonMessage(dq6::level::FurnitureParam::getRecord(index)->checkMsg);
    FieldWindowSystem::getSingleton()->addCommonMessage(dq6::level::FurnitureParam::getRecord(index)->nothingMsg);
}

int fld::FieldSymbolManager::searchSymbol(int& x, int& y)
{
    int found;
    int dist;
    int bestX = 0;
    int bestY = 0;
    dss::Fix32Vector3 playerPos = FieldPlayerManager::getSingleton().getPosition();
    if (resetFlag_ == 0) {
        x = walkX_;
        y = walkY_;
        return 1;
    }
    found = -1;
    for (unsigned int i = 0; i < dq6::level::FieldSymbol::getArraySize(); i++) {
        if (dq6::level::FieldSymbol::getRecord(i)->getSymbol() != 1 && dq6::level::FieldSymbol::getRecord(i)->getSymbol() - 1 != status::g_StageInfo.getFieldChangeIndex()) {
            continue;
        }
        int world = dq6::level::FieldSymbol::getRecord(i)->getWorld();
        int type = g_Global.getFieldType();
        if (type != world) {
            continue;
        }
        dss::Fix32Vector3 symbolPos = FieldStage::getSingleton()->getSymbolPosition(dq6::level::FieldSymbol::getRecord(i)->getUid());
        int dx = (playerPos.vx.value - symbolPos.vx.value) / 0x1000 / 0x10;
        int dy = (playerPos.vy.value - symbolPos.vy.value) / 0x1000 / 0x10;
        if (dx >= 0xe0) {
            dx = abs(dx) - 0x100;
        }
        if (dx <= -0xe0) {
            dx += 0x100;
        }
        if (dy >= 0xe0) {
            dy = abs(dy) - 0x100;
        }
        if (dy <= -0xe0) {
            dy += 0x100;
        }
        if (dss::abs<int>(dx) < 0x20 && dss::abs<int>(dy) < 0x20 && (dss::abs<int>(dx) > 7 || dss::abs<int>(dy) > 5)) {
            if (found < 0) {
                found = i;
                bestX = dx;
                bestY = dy;
            } else {
                dist = dss::abs<int>(bestX) + dss::abs<int>(bestY);
                if (dss::abs<int>(dx) + dss::abs<int>(dy) < dist) {
                    found = i;
                    bestX = dx;
                    bestY = dy;
                }
            }
        }
    }
    if (found < 0) {
        return 0;
    }
    x = bestX;
    y = bestY;
    walkX_ = bestX;
    walkY_ = bestY;
    resetFlag_ = 0;
    return 1;
}

bool fld::FieldSymbolManager::checkSymbol(int uid, int flag)
{
    index_ = -1;
    for (int i = 0; i < 0x180; i++) {
        if (uid == dq6::level::FieldSymbol::getRecord(i)->getUid()) {
            index_ = i;
            break;
        }
    }
    if (index_ < 0) {
        return false;
    }
    ui_MsgSndSet(0x30);
    FieldWindowSystem::getSingleton()->openCommonMessage();
    if (flag == true) {
        FieldWindowSystem::getSingleton()->addCommonMessage(0xc4c82);
    } else {
        FieldWindowSystem::getSingleton()->addCommonMessage(dq6::level::FieldSymbol::getRecord(index_)->message);
        cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
        talk.resetWalkPartyTalk();
        talk.setPreMessageNo(dq6::level::FieldSymbol::getRecord(index_)->message);
    }
    return true;
}
