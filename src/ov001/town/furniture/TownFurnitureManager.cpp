#pragma ipa file
#include "ov001/town/TownFurniture.hpp"
#include "ov001/town/TownFurnitureControl.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownExtraMapObjManager.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include "ov001/town/riseup/TownRiseupManager.hpp"
#include "ov001/leveldata/FurnitureData.hpp"
#include "ov001/leveldata/FurnitureParam.hpp"
#include "ov001/leveldata/MirrorMessage.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/leveldata/EncountData.hpp"
#include "main/leveldata/EncountSpecial.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/window/MenuStateControl.hpp"


inline dq6::level::EncountData* dq6::level::EncountData::getRecord(int index)
{
    return (EncountData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::EncountSpecial* dq6::level::EncountSpecial::getRecord(int index)
{
    return (EncountSpecial*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::FurnitureData* dq6::level::FurnitureData::getRecord(int index)
{
    return (FurnitureData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline char dq6::level::FurnitureData::getScript()
{
    return byte_1 & 1;
}

inline char dq6::level::FurnitureData::getHidden()
{
    return (byte_1 & 6) >> 1;
}

inline char dq6::level::FurnitureData::getSlot()
{
    return (byte_1 & 0x78) >> 3;
}

inline dq6::level::FurnitureParam* dq6::level::FurnitureParam::getRecord(int index)
{
    return (FurnitureParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline char dq6::level::FurnitureParam::getBroken()
{
    return byte_1 & 1;
}

inline dq6::level::MirrorMessage* dq6::level::MirrorMessage::getRecord(int index)
{
    return (MirrorMessage*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int dq6::level::MirrorMessage::getArraySize()
{
    return binary_.record_;
}

inline char dq6::level::MirrorMessage::getFlagSet()
{
    return byte_1 & 1;
}

inline char dq6::level::MirrorMessage::getCount()
{
    return (byte_1 & 6) >> 1;
}

inline char dq6::level::MirrorMessage::getVoice1()
{
    return (byte_1 & 0x18) >> 3;
}

inline char dq6::level::MirrorMessage::getVoice2()
{
    return (byte_1 & 0x60) >> 5;
}

inline char dq6::level::MirrorMessage::getVoice3()
{
    return byte_2 & 3;
}

inline int status::PlayerStatus::getPlayerKindIndex()
{
    return haveStatusInfo_.haveStatus_.playerKindIndex_;
}

inline void twn::TownStageManager::eraseObject(int uid, int flag)
{
    stage_.eraseObject(uid, flag);
}

static dss::Fix32Vector3 s_twinkleRot;
static dss::Fix32Vector3 s_twinkleScale(0.96f, 0.96f, 0.96f);
static GXBoxTestParam s_twinkleBox;
static dss::Fix32 s_twinkleRate((fx32)0x1000);

THUMB twn::TownFurnitureManager::TownFurnitureManager()
{
}

THUMB twn::TownFurnitureManager::~TownFurnitureManager()
{
}

THUMB twn::TownFurnitureManager* twn::TownFurnitureManager::getSingleton()
{
    static TownFurnitureManager m_singleton;
    return &m_singleton;
}

// unreferenced (dead-stripped): only reshapes the mwcc .bss object order
char TownFurnitureManager_unusedPad[4];

THUMB void twn::TownFurnitureManager::initialize()
{
    list_ = status::g_StageAttribute.furnitureIndex_;
    if (status::g_StageAttribute.furnitureIndex_ >= 0) {
        size_ = dq6::level::FurnitureData::getRecord(list_)->ListSize;
    } else {
        size_ = 0;
    }
    returnFurnitureEncount();
    for (int i = 0; i < size_; i++) {
        if (status::g_StageInfo.getFurnFlag(dq6::level::FurnitureData::getRecord(list_ + i)->flagIndex)
            && dq6::level::FurnitureData::getRecord(list_ + i)->type == 0x37) {
            TownStageManager::getSingleton()->setObjectDraw(dq6::level::FurnitureData::getRecord(list_ + i)->uid, 3, 1);
        }
        if (status::g_StageInfo.getDoorOpenFlag(dq6::level::FurnitureData::getRecord(list_ + i)->openIndex)) {
            TownStageManager::getSingleton()->eraseObject(dq6::level::FurnitureData::getRecord(list_ + i)->uid, 1);
        }
        if (status::g_StageInfo.getFurnBreakFlag(dq6::level::FurnitureData::getRecord(list_ + i)->furnIndex)) {
            TownStageManager::getSingleton()->eraseObject(dq6::level::FurnitureData::getRecord(list_ + i)->uid, 1);
        }
    }
    object_ = NULL;
    TownFurnitureControlManager::getSingleton().initialize();
    s_twinkleBox.x = 0;
    s_twinkleBox.y = 0;
    s_twinkleBox.z = 0;
    s_twinkleBox.width = 0x1000;
    s_twinkleBox.height = 0x1000;
    s_twinkleBox.depth = 0x1000;
    force_ = false;
    prevCheck_ = CHECK_NONE;
    phase_ = 0;
    remiIndex_ = -1;
}

THUMB void twn::TownFurnitureManager::terminate()
{
    object_ = NULL;
    TownFurnitureControlManager::getSingleton().terminate();
}

THUMB void twn::TownFurnitureManager::execute()
{
    TownFurnitureControlManager::getSingleton().execute();
    if (object_ != NULL) {
        object_->execute();
        if (object_->isFinish()) {
            object_ = NULL;
        }
    }
    if (remiIndex_ >= 0 && TownRiseupManager::getSingleton().isFinish(remiIndex_)) {
        remiIndex_ = -1;
    }
}

THUMB int twn::TownFurnitureManager::getFurnitureIndex(int uid)
{
    int index = -1;
    for (int i = 0; i < size_; i++) {
        if (uid == dq6::level::FurnitureData::getRecord(list_ + i)->uid) {
            index = list_ + i;
            break;
        }
    }
    return index;
}

THUMB void twn::TownFurnitureManager::draw()
{
    switch (phase_) {
    case 0:
        break;
    case 1:
        setTwinklePoint();
        phase_ = 2;
        break;
    case 2:
        setTwinklePoint();
        phase_ = 3;
        break;
    case 3:
        drawTwinklePoint();
        phase_ = 0;
        break;
    }
}

THUMB void twn::TownFurnitureManager::returnFurnitureEncount()
{
    if (g_StageTemporary.encountMapUid_ != 0 && status::g_BattleResult.playerVictory_ == 1) {
        status::g_StageInfo.setFurnFlag(dq6::level::FurnitureData::getRecord(getFurnitureIndex(g_StageTemporary.encountMapUid_))->flagIndex);
    }
    g_StageTemporary.encountMapUid_ = 0;
}

THUMB void twn::TownFurnitureManager::openDoor(int uid)
{
    int index = getFurnitureIndex(uid);
    if (index >= 0) {
        status::g_StageInfo.setDoorOpenFlag(dq6::level::FurnitureData::getRecord(index)->openIndex);
    }
}

THUMB void twn::TownFurnitureManager::closeDoor(int uid)
{
    int index = getFurnitureIndex(uid);
    if (index >= 0) {
        status::g_StageInfo.removeDoorOpenFlag(dq6::level::FurnitureData::getRecord(index)->openIndex);
    }
}

THUMB bool twn::TownFurnitureManager::isOpenDoor(int uid)
{
    int index = getFurnitureIndex(uid);
    if (index < 0) {
        return false;
    }
    return status::g_StageInfo.getDoorOpenFlag(dq6::level::FurnitureData::getRecord(index)->openIndex);
}

THUMB void twn::TownFurnitureManager::setFurnFlag(int uid, int flag)
{
    int index = getFurnitureIndex(uid);
    if (index >= 0) {
        if (flag) {
            status::g_StageInfo.setFurnFlag(dq6::level::FurnitureData::getRecord(index)->flagIndex);
        } else {
            status::g_StageInfo.removeFurnFlag(dq6::level::FurnitureData::getRecord(index)->flagIndex);
        }
    }
}

THUMB bool twn::TownFurnitureManager::checkObject(int uid, int search)
{
    int set = false;
    int index = getFurnitureIndex(uid);
    if (index < 0) {
        return false;
    }
    dq6::level::FurnitureData* data = dq6::level::FurnitureData::getRecord(index);
    if (data->getScript() && !force_) {
        return false;
    }
    force_ = false;
    if (data->type == 0) {
        return false;
    }
    dq6::level::FurnitureParam* param = dq6::level::FurnitureParam::getRecord(data->type);
    cmn::PartyTalk::getSingleton().resetPreMessage();
    if ((unsigned char)(data->type + 0xff) <= 3) {
        bootSlot(data->uid);
        return true;
    }
    if (data->type == 0x28) {
        bootMenu();
        return true;
    }
    if ((unsigned char)(data->type + 0xf0) <= 1) {
        return mirrorTalk();
    }
    if (param->getBroken() && !search) {
        status::g_StageInfo.setFurnBreakFlag(data->furnIndex);
    }
    if (data->item != 0 || data->gold != 0 || data->encount != 0) {
        if (status::g_StageInfo.getFurnFlag(data->flagIndex)) {
            set = true;
        }
    } else if (data->message == 0 && data->item == 0 && data->gold == 0 && data->encount == 0) {
        set = true;
    }
    if (set) {
        prevCheck_ = CHECK_NONE;
        object_ = &nothingObject_;
        object_->setup(data->uid, param->nothingMsg, data->type, param, search);
        if (data->type == 0x37) {
            if (!status::g_StageInfo.getFurnFlag(data->flagIndex)) {
                status::g_StageInfo.setFurnFlag(data->flagIndex);
                object_->furniture_.remove(TownFurnitureObject::CLOSE_ANIM_ENABLE);
            } else {
                object_->furniture_.remove(TownFurnitureObject::OPEN_ANIM_ENABLE | TownFurnitureObject::CLOSE_ANIM_ENABLE | TownFurnitureObject::CHECK_ANIM_FLAG);
            }
        }
    } else {
    if (data->message != 0) {
        prevCheck_ = CHECK_MESSAGE;
        object_ = &msgObject_;
        object_->setup(data->uid, data->message, data->type, param, search);
    } else if (data->item != 0) {
        prevCheck_ = CHECK_ITEM;
        object_ = &itemObject_;
        object_->setup(data->uid, data->item, data->type, param, search);
        status::g_StageInfo.setFurnFlag(data->flagIndex);
    } else if (data->gold != 0) {
        prevCheck_ = CHECK_GOLD;
        object_ = &goldObject_;
        object_->setup(data->uid, data->gold, data->type, param, search);
        status::g_StageInfo.setFurnFlag(data->flagIndex);
    } else if (data->encount != 0) {
        prevCheck_ = CHECK_MONSTER;
        object_ = &encountObject_;
        object_->setup(data->uid, data->encount, data->type, param, search);
        int party = dq6::level::EncountData::getRecord(data->encount)->particulParty;
        if (data->type == 0x30) {
            object_->setupEncountData(dq6::level::EncountSpecial::getRecord(party)->monsterID1, true);
        } else {
            object_->setupEncountData(dq6::level::EncountSpecial::getRecord(party)->monsterID1, false);
        }
    }
    if (data->type == 0x37) {
        object_->furniture_.remove(TownFurnitureObject::CLOSE_ANIM_ENABLE);
    }
    }
    return true;
}

THUMB bool twn::TownFurnitureManager::checkRevMessage(int uid)
{
    int index = getFurnitureIndex(uid);
    if (index < 0) {
        return false;
    }
    dq6::level::FurnitureParam* param = dq6::level::FurnitureParam::getRecord(dq6::level::FurnitureData::getRecord(index)->type);
    if (param->backMsg != 0) {
        ui_MsgSndSet(0x30);
        TownWindowSystem::getSingleton().openSystemMessage();
        if (param->checkMsg != 0) {
            TownWindowSystem::getSingleton().addCommonMessage(param->checkMsg);
        }
        TownWindowSystem::getSingleton().serialCommonMessage(param->backMsg);
        return true;
    }
    return false;
}

THUMB int twn::TownFurnitureManager::checkCoffer(int uid)
{
    int index = getFurnitureIndex(uid);
    if (index < 0) {
        return 0;
    }
    if (status::g_StageInfo.getFurnFlag(dq6::level::FurnitureData::getRecord(index)->flagIndex)) {
        return 1;
    }
    if (dq6::level::FurnitureData::getRecord(index)->item != 0) {
        return 3;
    }
    if (dq6::level::FurnitureData::getRecord(index)->gold != 0) {
        return 4;
    }
    if (dq6::level::FurnitureData::getRecord(index)->encount != 0) {
        return 5;
    }
    return 2;
}

THUMB int twn::TownFurnitureManager::getCofferType(int uid)
{
    int index = getFurnitureIndex(uid);
    if (index < 0) {
        return 0;
    }
    return dq6::level::FurnitureData::getRecord(index)->type;
}

// DQ VI: the positions of the furniture that still hold something, shown by the twinkle (draw phases 1..3)
THUMB void twn::TownFurnitureManager::searchFloorItem()
{
    floorItem_ = 0;
    for (int i = 0; i < MAX_TWINKLE_POS; i++) {
        twinkle[i].enable = false;
    }
    for (int i = 0; i < size_; i++) {
        if (dq6::level::FurnitureData::getRecord(i + list_)->type == 0x30 || dq6::level::FurnitureData::getRecord(i + list_)->getHidden() == 1) {
            continue;
        }
        if (dq6::level::FurnitureData::getRecord(i + list_)->item == 0 && dq6::level::FurnitureData::getRecord(i + list_)->gold == 0
            && dq6::level::FurnitureData::getRecord(i + list_)->encount == 0 && dq6::level::FurnitureData::getRecord(i + list_)->getHidden() != 2) {
            continue;
        }
        if (status::g_StageInfo.getFurnFlag(dq6::level::FurnitureData::getRecord(i + list_)->flagIndex)) {
            continue;
        }
        if (dq6::level::FurnitureData::getRecord(i + list_)->type == 0x38) {
            dss::Fix32Vector3 position;
            if (!TownExtraMapObjManager::getSingleton().getPosition(dq6::level::FurnitureData::getRecord(i + list_)->uid, position)) {
                continue;
            }
        }
        int type = dq6::level::FurnitureData::getRecord(i + list_)->type;
        twinkle[floorItem_].position = TownStageManager::getSingleton()->getRiseupPos(dq6::level::FurnitureData::getRecord(i + list_)->uid, type);
        floorItem_++;
    }
    phase_ = 1;
}

// DQ VI: count of the furniture that still hold something
THUMB int twn::TownFurnitureManager::searchItem()
{
    int count = 0;
    for (int i = 0; i < size_; i++) {
        if (dq6::level::FurnitureData::getRecord(i + list_)->type != 0x30
            && (dq6::level::FurnitureData::getRecord(i + list_)->item != 0 || dq6::level::FurnitureData::getRecord(i + list_)->gold != 0
                || dq6::level::FurnitureData::getRecord(i + list_)->encount != 0)
            && !status::g_StageInfo.getFurnFlag(dq6::level::FurnitureData::getRecord(i + list_)->flagIndex)) {
            count++;
        }
    }
    return count;
}

THUMB void twn::TownFurnitureManager::setTwinklePoint()
{
    for (int i = 0; i < floorItem_; i++) {
        if (fldBoxTest(&twinkle[i].position, &s_twinkleRot, &s_twinkleScale, &s_twinkleBox, &s_twinkleRate)) {
            twinkle[i].enable = true;
        }
    }
}

THUMB void twn::TownFurnitureManager::drawTwinklePoint()
{
    int count = 0;
    for (int i = 0; i < floorItem_; i++) {
        if (twinkle[i].enable) {
            remiIndex_ = TownRiseupManager::getSingleton().setupSprite(twinkleEffect, twinkle[i].position, 3, count * interval_);
            count++;
        }
    }
}

// DQ VI
THUMB bool twn::TownFurnitureManager::isEndTwinkle()
{
    if (remiIndex_ < 0) {
        return true;
    }
    return false;
}

THUMB bool twn::TownFurnitureManager::isActive()
{
    if (object_ != NULL) {
        return true;
    }
    return false;
}

THUMB void twn::TownFurnitureManager::bootSlot(int uid)
{
    int index = getFurnitureIndex(uid);
    window::gMenuStateControl.setupMaterielMenu(0x1d);
    status::g_MenuStatusWork.setSlotType(dq6::level::FurnitureData::getRecord(index)->getSlot());
}

// DQ VI: furniture type 0x28 starts the menu 0x2A
THUMB void twn::TownFurnitureManager::bootMenu()
{
    window::gMenuStateControl.setupMaterielMenu(0x2a);
}

THUMB bool twn::TownFurnitureManager::mirrorTalk()
{
    int count = 0;
    int list[128];
    for (unsigned int i = 0; i < dq6::level::MirrorMessage::getArraySize(); i++) {
        int leader = dq6::level::MirrorMessage::getRecord(i)->leader;
        if (leader >= 8) {
            leader = 8;
        }
        int index = getLeaderIndex();
        if (index >= 8) {
            index = 8;
        }
        if (leader != 0 && leader != index) {
            continue;
        }
        if (dq6::level::MirrorMessage::getRecord(i)->flag != 0) {
            if (!dq6::level::MirrorMessage::getRecord(i)->getFlagSet()) {
                if (g_AreaFlag.check(dq6::level::MirrorMessage::getRecord(i)->flag)) {
                    continue;
                }
            } else if (g_AreaFlag.check(dq6::level::MirrorMessage::getRecord(i)->flag) != 1) {
                continue;
            }
        }
        list[count] = i;
        count++;
    }
    if (count == 0) {
        return false;
    }
    int index = list[DssRand::rand(count)];
    object_ = &msgObject_;
    int voice[5];
    voice[0] = 0;
    voice[1] = dq6::level::MirrorMessage::getRecord(index)->getVoice1();
    voice[2] = dq6::level::MirrorMessage::getRecord(index)->getVoice2();
    voice[3] = dq6::level::MirrorMessage::getRecord(index)->getVoice3();
    voice[4] = 0;
    int sound[5];
    for (int i = 0; i < 5; i++) {
        switch (voice[i]) {
        case 0:
            sound[i] = 0x30;
            break;
        case 1:
            sound[i] = 0x31;
            break;
        case 2:
            sound[i] = 0x32;
            break;
        case 3:
            sound[i] = 0x33;
            break;
        }
    }
    sound[dq6::level::MirrorMessage::getRecord(index)->getCount() + 1] = 0x39;
    ui_MsgSndSet(sound);
    TownWindowSystem::getSingleton().openTalkMessage();
    dq6::level::FurnitureParam* param = dq6::level::FurnitureParam::getRecord(0x10);
    TownWindowSystem::getSingleton().addCommonMessage(param->checkMsg);
    int message = dq6::level::MirrorMessage::getRecord(index)->message;
    if (message == 0xc4566) {
        message = 0xc4565;
    }
    TownWindowSystem::getSingleton().serialCommonMessage(message);
    return true;
}

THUMB int twn::TownFurnitureManager::getLeaderIndex()
{
    status::g_Party.setNormalMode();
    for (int i = 0; i < status::g_Party.getCarriageOutCount(); i++) {
        if (!status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            return status::g_Party.getPlayerStatus(i).getPlayerKindIndex();
        }
    }
    return 0;
}
