#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

// Its vtable (weak, dead-stripped with ScriptSystemCommand_weakVtable) gives the ROM order of the statics.
struct ScriptSystemCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

#pragma thumb on
#include "main/script/ScriptSystemCommand.hpp"
#include "main/script/CommandParam.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/script/ScriptMessageCommand.hpp"
#include "main/script/ScriptTypesUtility.hpp"
#include "main/ceremony/CeremonyEndingSystem.hpp"
#include "main/ceremony/CeremonySetting.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonCounterInfo.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/dss/DssMath.hpp"
#include "main/dss/ModelFile.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/global/Global.hpp"
#include "main/sound/Sound.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/status/VehicleStatus.hpp"
#include "main/text/TextAPI.hpp"
#include "main/util/PartUtility.hpp"
#include "main/window/MenuStateControl.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageEffectManager.hpp"
#include "ov001/town/TownSystem.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include "ov001/town/character/TownCharacterBase.hpp"
#include "ov001/town/riseup/TownRiseupManager.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldStage.hpp"
#include "ov004/fld/FieldSystem.hpp"
#include "ov004/fld/FieldWindowSystem.hpp"

#pragma always_inline off

// ov013: the slot machine kind of the casino slot menu (MaterielMenu_SLOT::slotType_ in DQ V)
#include "ov013/materielmenu/MaterielMenu_SLOT.hpp"

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline twn::TownSystemScript& twn::TownSystem::getScriptSystem()
{
    return *(TownSystemScript*)((char*)this + 0x7f4);
}

inline fld::FieldSystemScript& fld::FieldSystem::getScriptSystem()
{
    return *(FieldSystemScript*)((char*)this + 0x79c);
}

inline twn::TownCharacterBase& TownCharacterManager::getCharacterData(int index)
{
    return *(twn::TownCharacterBase*)((char*)this + 4 + index * 0x108);
}

inline void cmn::PlayerManager::setTownCharaColl(bool charaColl)
{
    charaColl_ = charaColl;
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

inline int status::HaveStatus::getPlayerIndex() const
{
    return playerIndex_;
}

inline int status::HaveStatusInfo::getPlayerIndex() const
{
    return haveStatus_.getPlayerIndex();
}

inline bool fld::FieldWindowSystem::isMessageOpen()
{
    return message_open_;
}

inline unsigned int status::BasePartyStatus::getGold()
{
    return gold_;
}

inline cmn::PlayerManager* cmn::GameManager::getPlayerManager()
{
    return playerManager_;
}

bool cmdSetup(void* scriptParam)
{
    PARAM_SETUP param = *(PARAM_SETUP*)scriptParam;
    setScriptObjectEnable(param.index, true);
    return true;
}

bool cmdPlayerLock(void* scriptParam)
{
    static int lockNum = 0;
    PARAM_PLAYER_LOCK* param = (PARAM_PLAYER_LOCK*)scriptParam;
    if (param->flag) {
        lockNum++;
        if (utl::PartUtility::isTownPart()) {
            twn::TownPlayerManager::getSingleton().setLock(true);
            twn::TownPlayerManager::getSingleton().setTownCharaColl(false);
            twn::TownSystem::getSingleton().getScriptSystem().setEventLock(true);
        } else if (utl::PartUtility::isFieldPart()) {
            fld::FieldPlayerManager::getSingleton().setLock(true);
            fld::FieldSystem::getSingleton()->getScriptSystem().setEventLock(true);
        }
        cmn::PartyTalk::getSingleton().resetPreMessage();
    } else {
        lockNum--;
        if (utl::PartUtility::isTownPart()) {
            twn::TownPlayerManager::getSingleton().setLock(false);
            if (!cmn::PlayerManager::isLock()) {
                twn::TownPlayerManager::getSingleton().setTownCharaColl(true);
                cmn::g_BasicMapLink.moveLink_ = true;
            }
            twn::TownSystem::getSingleton().getScriptSystem().setEventLock(false);
        } else if (utl::PartUtility::isFieldPart()) {
            fld::FieldPlayerManager::getSingleton().setLock(false);
            fld::FieldSystem::getSingleton()->getScriptSystem().setEventLock(false);
        }
    }
    return true;
}

bool cmdSetItem(void* scriptParam)
{
    PARAM_SET_ITEM* paramSetItem = (PARAM_SET_ITEM*)scriptParam;
    status::g_Party.setPlayerMode();
    if (paramSetItem->item == 0xed) {
        if (paramSetItem->flag == 0) {
            status::g_Party.addPlayerMedalCoin(paramSetItem->value);
            status::g_Story.setMedalFlag(true);
        } else {
            status::g_Party.setMedalCoin(status::g_Party.medalCoin_ - paramSetItem->value);
        }
        return true;
    }
    if (paramSetItem->flag == 0) {
        cmn::PartyTalk::getSingleton().setPreItem(paramSetItem->item);
    }
    if (paramSetItem->flag == 0 && paramSetItem->index != 0) {
        int active = status::g_Party.getSortIndex(paramSetItem->index);
        if (active != -1 && !status::g_Party.getPlayerStatus(active).getHaveStatusInfo().isDeath()) {
            int addCount = 0;
            status::PlayerStatus& player = status::g_Party.getPlayerStatus(active);
            for (int i = 0; i < paramSetItem->value; i++) {
                player.getHaveStatusInfo().haveItem_.add(paramSetItem->item);
                if (player.getHaveStatusInfo().haveItem_.getCount() == 12) {
                    break;
                }
                addCount++;
            }
            unsigned int rest = paramSetItem->value;
            if (rest > addCount) {
                rest -= addCount;
                status::g_Party.haveItemSack_.add(paramSetItem->item, rest);
            }
            return true;
        }
    }
    int partyCount = status::g_Party.getCount();
    if (paramSetItem->flag == 0) {
        bool fukuro = true;
        if (paramSetItem->index == 0) {
            for (int i = 0; i < partyCount; i++) {
                status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(i).getHaveStatusInfo();
                if (statusInfo.isDeath() == true) {
                    continue;
                }
                int itemCount = statusInfo.haveItem_.getCount();
                if (itemCount + (int)paramSetItem->value <= 12) {
                    for (int count = 0; count < paramSetItem->value; count++) {
                        statusInfo.haveItem_.add(paramSetItem->item);
                    }
                    fukuro = false;
                    break;
                }
            }
        }
        if (fukuro == true) {
            status::g_Party.haveItemSack_.add(paramSetItem->item, paramSetItem->value);
        }
        TextAPI::setMACRO0(10, 0x40000000, paramSetItem->item);
    } else {
        int itemCount = paramSetItem->value;
        for (int i = 0; i < partyCount; i++) {
            status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(i).getHaveStatusInfo();
            if (statusInfo.haveItem_.isItem(paramSetItem->item)) {
                int count = statusInfo.haveItem_.getCount();
                for (int j = 0; j < count; j++) {
                    if (paramSetItem->item == statusInfo.haveItem_.getItem(j)) {
                        statusInfo.execThrow(j);
                        itemCount--;
                        j--;
                        if (itemCount <= 0) {
                            return true;
                        }
                    }
                }
            }
        }
        if (status::g_Party.haveItemSack_.isItem(paramSetItem->item)) {
            int sackCount = status::g_Party.haveItemSack_.getCount();
            for (int i = 0; i < sackCount; i++) {
                if (paramSetItem->item == status::g_Party.haveItemSack_.getItem(i)) {
                    int count = status::g_Party.haveItemSack_.getItemCount(i);
                    for (int j = 0; j < count; j++) {
                        status::g_Party.haveItemSack_.execThrow(i);
                        if (--itemCount <= 0) {
                            return true;
                        }
                    }
                    break;
                }
            }
        }
    }
    return true;
}

bool cmdSetGold(void* scriptParam)
{
    PARAM_SET_GOLD* param = (PARAM_SET_GOLD*)scriptParam;
    if (param->flag == 0) {
        status::g_Party.setGold(param->value + status::g_Party.gold_);
    } else {
        int gold = status::g_Party.gold_ - param->value;
        if (gold < 0) {
            gold = 0;
        }
        status::g_Party.setGold(gold);
    }
    return true;
}

bool cmdSetCoin(void* scriptParam)
{
    PARAM_SET_COIN* param = (PARAM_SET_COIN*)scriptParam;
    if (param->flag == 0) {
        status::g_Party.setCasinoCoin(param->value + status::g_Party.casinoCoin_);
    } else {
        int coin = status::g_Party.casinoCoin_ - param->value;
        if (coin < 0) {
            coin = 0;
        }
        status::g_Party.setCasinoCoin(coin);
    }
    return true;
}

bool cmd_set_random2(void* scriptParam)
{
    PARAM_SET_RANDOM2* param = (PARAM_SET_RANDOM2*)scriptParam;
    int value = DssRand::rand(param->value2) % (int)param->value2;
    if (value < param->value1) {
        g_GlobalFlag.set(param->index);
    } else {
        g_GlobalFlag.remove(param->index);
    }
    return true;
}

bool cmdSetRulaLook(void* scriptParam)
{
    PARAM_SET_RUURA_LOCK* param = (PARAM_SET_RUURA_LOCK*)scriptParam;
    int rula = 1;
    int riremito = 1;
    if (param->rulaDisable == 1) {
        rula = 0;
    }
    if (param->riremitoDisable == 1) {
        riremito = 0;
    }
    status::g_StageAttribute.setRulaDisable(rula);
    status::g_StageAttribute.setRiremitoDisable(riremito);
    return true;
}

bool cmdCheckMoney(void* scriptParam)
{
    PARAM_CHECK_MONEY* param = (PARAM_CHECK_MONEY*)scriptParam;
    bool ret = false;
    if (param->flag != 0) {
        if (status::g_Party.gold_ < param->value) {
            ret = true;
        }
    } else if (status::g_Party.gold_ >= param->value) {
        ret = true;
    }
    return ret;
}

bool cmd_set_wait_counter(void* scriptParam)
{
    PARAM_SET_WAIT_COUNTER* param = (PARAM_SET_WAIT_COUNTER*)scriptParam;
    cmn::g_CommonCounterInfo.setWaitZero(param->frame);
    return true;
}

bool isWaitCounter()
{
    return cmn::g_CommonCounterInfo.isEndWaitCounter();
}

bool waitOperation()
{
    return cmn::g_CommonCounterInfo.checkBottun();
}

bool cmd_set_day_count(void* scriptParam)
{
    PARAM_SET_DAY_COUNT* param = (PARAM_SET_DAY_COUNT*)scriptParam;
    cmn::g_CommonCounterInfo.setDayCounter(param->counter, param->days);
    return true;
}

bool isDayCount(void* scriptParam)
{
    PARAM_IS_DAY_COUNT* param = (PARAM_IS_DAY_COUNT*)scriptParam;
    return cmn::g_CommonCounterInfo.isEndDayCounter(param->counter);
}

bool cmd_set_forward_counter(void* scriptParam)
{
    cmn::g_CommonCounterInfo.setChangeDay();
    return true;
}

bool cmd_set_chapter(void* scriptParam)
{
    PARAM_SET_CHAPTER* param = (PARAM_SET_CHAPTER*)scriptParam;
    status::StatusChange::statusToherosu_.clear();
    status::StatusChange::statusSinobiasi_.clear();
    status::g_Story.chapter_ = param->chapter + 1;
    return true;
}

bool cmd_set_basha_go_into(void* scriptParam)
{
    PARAM_SET_BASHA_GO_INTO* param = (PARAM_SET_BASHA_GO_INTO*)scriptParam;
    int flag = 0;
    if (param->flag == 1) {
        flag = 1;
    }
    if (flag == status::g_StageAttribute.isCarriageEnter()) {
        return true;
    }
    status::g_StageAttribute.setCarriageEnter(flag);
    if (utl::PartUtility::isTownPart()) {
        twn::TownPlayerManager::getSingleton().resetParty();
    }
    return true;
}

bool cmd_is_load_init(void* scriptParam)
{
    PARAM_IS_LOAD_INIT* param = (PARAM_IS_LOAD_INIT*)scriptParam;
    bool ret;
    switch (g_StageTemporary.returnGame_) {
    case 0:
        ret = false;
        break;
    case 1:
    case 2:
    case 3:
        ret = true;
        break;
    default:
        ret = false;
        break;
    }
    if (param->flag == 1) {
        ret = !ret;
    }
    return ret;
}

bool cmd_save_last_party()
{
    return true;
}

bool cmd_map_black()
{
    NNSG3dResTex* tex = getLastModelTexture();
    dss::Fix32Vector3 rate(0, 0, 0);
    applyModelPaletteRgbRate(tex, rate);
    return true;
}

bool cmdIsTimezone(void* scriptParam)
{
    PARAM_IS_TIMEZONE2* param = (PARAM_IS_TIMEZONE2*)scriptParam;
    TIME_ZONE timeZone = status::g_StageInfo.getTimeZone();
    if (timeZone == 1 && param->timeZone == 1) {
        return true;
    }
    if (timeZone == 2 && param->timeZone == 2) {
        return true;
    }
    if (timeZone == 3 && param->timeZone == 3) {
        return true;
    }
    if (timeZone == 4 && param->timeZone == 4) {
        return true;
    }
    return false;
}

bool cmdSetTimezone(void* scriptParam)
{
    PARAM_SET_TIMEZONE* param = (PARAM_SET_TIMEZONE*)scriptParam;
    status::g_StageInfo.setTimeZone((TIME_ZONE)(param->timezone + 1));
    if (utl::PartUtility::isFieldPart() == true) {
        fld::FieldStage::getSingleton()->setFieldPaletteRate();
    } else {
        twn::TownStageEffectManager::getSingleton()->loadStage();
    }
    return true;
}

void Cmd_key_wait_typeB::initialize(char* scriptParam)
{
}

void Cmd_key_wait_typeB::execute()
{
}

int Cmd_key_wait_typeB::isEnd()
{
    return cmn::g_CommonCounterInfo.checkBottun();
}

Cmd_key_wait_typeB gCmd_key_wait_typeB;

bool cmdCharcter3DRotate(void* scriptParam)
{
    PARAM_CHARCTER_3D_ROTATE* param = (PARAM_CHARCTER_3D_ROTATE*)scriptParam;
    dss::Vector3<short> rot;
    dss::Fix32 rotX, rotY, rotZ;
    rotX.value = param->rotX;
    rotY.value = param->rotY;
    rotZ.value = param->rotZ;
    rot.vx = degreeToAngle(rotX);
    rot.vy = degreeToAngle(rotY);
    rot.vz = degreeToAngle(rotZ);
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setRotate(ctrl, rot);
    return true;
}

bool cmd_set_sleep_near(void* scriptParam)
{
    PARAM_SET_SLEEP_CLOSEUP* param = (PARAM_SET_SLEEP_CLOSEUP*)scriptParam;
    int ctrl = getPlacementCtrlId();
    int flag = param->flag;
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setSleepCloseup(flag);
    return true;
}

void CmdMiniGame::initialize(char* scriptParam)
{
    PARAM_MINI_GAME2* param = (PARAM_MINI_GAME2*)scriptParam;
    if (g_StageTemporary.pokerReturnFlag_ == 1) {
        return;
    }
    switch (param->category) {
    case 0: {
        int ctrl = getPlacementCtrlId();
        TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
        cmn::g_cmnPartyInfo.ctrlID_ = ctrl;
        status::g_MenuStatusWork.slotIndex_ = param->slotIndex;
        window::gMenuStateControl.setupMaterielMenu(0x1e);
        break;
    }
    case 1:
        twn::TownPlayerManager::getSingleton().setLock(true);
        cmn::g_cmnPartyInfo.prevLocation_ = 1;
        g_Global.setMinigame(param->category);
        gMaterielMenu_SLOT.slotType_ = param->index;
        g_Global.startCasino();
        break;
    case 2: {
        int ctrl = getPlacementCtrlId();
        TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
        window::gMenuStateControl.setupMaterielMenu(0x28);
        cmn::g_cmnPartyInfo.ctrlID_ = ctrl;
        break;
    }
    }
}

int CmdMiniGame::isEnd()
{
    if (window::gMenuStateControl.menuEnd_ == 1 || g_StageTemporary.pokerReturnFlag_ == 1) {
        g_StageTemporary.pokerReturnFlag_ = 0;
        return true;
    }
    return false;
}

CmdMiniGame gCmdMiniGame;

bool cmd_start_opening(void* scriptParam)
{
    PARAM_START_OPENING* param = (PARAM_START_OPENING*)scriptParam;
    g_Global.startTitle();
    g_CeremonySetting.nextActMap_ = param->floor;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->exitX;
    pos.vy.value = param->exitY;
    pos.vz.value = param->exitZ;
    g_CeremonySetting.nextActPosition_ = pos;
    Sound::strmStop(0xF);
    return true;
}

bool cmd_the_end()
{
    g_Global.startFin();
    return true;
}

int cmd_check_the_end()
{
    return g_CeremonySetting.endingEnd_;
}

bool cmd_check_endroll()
{
    return ceremony::CeremonyEndingSystem::getSingleton()->isEnd();
}

bool cmd_map_change_timezone(void* scriptParam)
{
    PARAM_MAP_CHANGE_TIMEZONE* param = (PARAM_MAP_CHANGE_TIMEZONE*)scriptParam;
    status::g_StageInfo.setTimeZone((TIME_ZONE)(param->timezone + 1));
    return true;
}

bool cmd_set_lura_message(void* scriptParam)
{
    PARAM_SET_LURA_MESSAGE2* param = (PARAM_SET_LURA_MESSAGE2*)scriptParam;
    int message[3] = { param->message1, param->message2, param->message3 };
    char charaVoice[3] = { param->voice1, param->voice2, param->voice3 };
    for (int i = 0; i < 3; i++) {
        if (param->flag == 0) {
            status::g_MenuStatusWork.luraMessage_[i] = 0;
            status::g_MenuStatusWork.luraVoice_[i] = 0x30;
        } else {
            status::g_MenuStatusWork.luraMessage_[i] = message[i];
            status::g_MenuStatusWork.luraVoice_[i] = script::ScriptTypesUtility::getScriptVoice(charaVoice[i]);
        }
    }
    return true;
}

bool cmd_check_event_item2(void* scriptParam)
{
    PARAM_CHECK_EVENT_ITEM2* param = (PARAM_CHECK_EVENT_ITEM2*)scriptParam;
    short item[8] = { param->item1, param->item2, param->item3, param->item4, param->item5, param->item6, param->item7, param->item8 };
    for (int i = 0; i < 8; i++) {
        status::g_MenuStatusWork.addList(item[i]);
    }
    return true;
}

bool cmdCheckUseEventItem(void* scriptParam)
{
    PARAM_CHECK_USE_EVENT_ITEM* param = (PARAM_CHECK_USE_EVENT_ITEM*)scriptParam;
    if (param->item == status::g_MenuStatusWork.selected_) {
        cmn::GameManager::getSingleton().getPlayerManager()->setLock(false);
        status::g_MenuStatusWork.clearList();
        status::g_MenuStatusWork.menuEventFlag_ = 0;
        return true;
    }
    return false;
}

bool cmd_check_event_magic(void* scriptParam)
{
    PARAM_CHECK_EVENT_MAGIC* param = (PARAM_CHECK_EVENT_MAGIC*)scriptParam;
    if (status::g_MenuStatusWork.menuEventFlag_ == 1) {
        cmn::GameManager::getSingleton().getPlayerManager()->setLock(false);
        status::g_MenuStatusWork.menuEventMagic_ = 0;
        status::g_MenuStatusWork.menuEventFlag_ = 0;
        return true;
    }
    status::g_MenuStatusWork.menuEventMagic_ = param->magic;
    return false;
}

// the arguments are evaluated right to left, so the value is read before the object
inline void setPreItem(cmn::PartyTalk& talk, int item)
{
    talk.setPreItem(item);
}

bool cmdSetSackItem(void* scriptParam)
{
    PARAM_SET_SACK_ITEM* param = (PARAM_SET_SACK_ITEM*)scriptParam;
    status::HaveItemSack& sack = status::g_Party.haveItemSack_;
    if (param->flag == 0) {
        if (param->item == 0xed) {
            status::g_Party.addPlayerMedalCoin(param->count);
            status::g_Story.setMedalFlag(true);
            return true;
        }
        sack.add(param->item, param->count);
        setPreItem(cmn::PartyTalk::getSingleton(), param->item);
    } else {
        if (param->item == 0xed) {
            status::g_Party.setMedalCoin(status::g_Party.medalCoin_ - param->count);
            return true;
        }
        if (!sack.isItem(param->item)) {
            return true;
        }
        int itemCount = sack.getCount();
        int delItemPos = 0;
        for (int i = 0; i < itemCount; i++) {
            if (param->item == sack.getItem(i)) {
                delItemPos = i;
                break;
            }
        }
        for (int i = 0; i < param->count; i++) {
            sack.execThrow(delItemPos);
            if (!sack.isItem(param->item)) {
                break;
            }
        }
    }
    return true;
}

void GameWait::initialize(char* scriptParam)
{
    PARAM_SYSTEM_WAIT* param = (PARAM_SYSTEM_WAIT*)scriptParam;
    count_ = 0;
    countFrame_ = param->frame;
}

void GameWait::execute()
{
    count_++;
}

int GameWait::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

GameWait g_GameWait;

bool cmdExecRuraLink()
{
    cmn::g_cmnPartyInfo.menuAction_ = 3;
    cmn::g_BasicMapLink.setRuraLink();
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatusForPlayerIndex(1).getHaveStatusInfo();
    int mp = statusInfo.getMp() - 8;
    statusInfo.setMp(dss::clamp<int>(0, mp, 999));
    return true;
}

bool cmdCoercionSort(void* scriptParam)
{
    PARAM_COERCION_SORT* param = (PARAM_COERCION_SORT*)scriptParam;
    status::g_Party.setBattleModeAndCarriage();
    int count = status::g_Party.getCount();
    int reorder[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        reorder[i] = -1;
    }
    unsigned int kind[4] = { param->kind0, param->kind1, param->kind2, param->kind3 };
    int reorderCount = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < count; j++) {
            if (kind[i] == status::g_Party.getPlayerStatus(j).getHaveStatusInfo().haveStatus_.playerKindIndex_) {
                reorder[reorderCount] = j;
                reorderCount++;
                break;
            }
        }
    }
    status::g_Party.reorder(reorder[0], reorder[1], reorder[2], reorder[3]);
    cmn::GameManager::getSingleton().resetParty();
    return true;
}

bool cmdSetShopList(void* scriptParam)
{
    PARAM_SET_SHOP_LIST* param = (PARAM_SET_SHOP_LIST*)scriptParam;
    status::g_StageAttribute.setShopListDisable(param->flag == 0);
    return true;
}

bool cmdChangeShopChapter(void* scriptParam)
{
    return true;
}

bool cmdSetMagicMove(void* scriptParam)
{
    PARAM_SET_MAGIC_MOVE* param = (PARAM_SET_MAGIC_MOVE*)scriptParam;
    int attr = param->attr;
    int map = param->map;
    if (attr == 0 || map == 0) {
        attr = -1;
        map = -1;
    }
    status::g_StageInfo.magicMoveAttr_ = attr;
    status::g_StageInfo.magicMoveMap_ = map;
    return true;
}

void CmdRiseupPlayerEquip::initialize(char* scriptParam)
{
    PARAM_RISEUP_PLAYER_EQUIP* param = (PARAM_RISEUP_PLAYER_EQUIP*)scriptParam;
    status::g_Party.setAllPlayerMode();
    int active;
    if (param->playerFlag != 0) {
        active = status::g_Party.getSortIndex(param->index);
        if (active == -1) {
            return;
        }
    } else {
        active = param->index - 1;
        if (active >= status::g_Party.getCarriageOutCount()) {
            return;
        }
    }
    status::HaveEquipment& haveEquipment = status::g_Party.getPlayerStatus(active).getHaveStatusInfo().haveEquipment_;
    int equipment = 0;
    switch (param->equip) {
    case 0:
        equipment = haveEquipment.getEquipment((ItemType)0, 0);
        break;
    case 1:
        equipment = haveEquipment.getEquipment((ItemType)1, 0);
        break;
    case 2:
        equipment = haveEquipment.getEquipment((ItemType)2, 0);
        break;
    case 3:
        equipment = haveEquipment.getEquipment((ItemType)3, 0);
        break;
    case 4:
        equipment = haveEquipment.getEquipment((ItemType)4, 0);
        break;
    }
    if (equipment == 0) {
        return;
    }
    dss::Fix32Vector3 pos;
    if (param->flag != 0) {
        pos.vx.value = param->startX;
        pos.vy.value = param->startY;
        pos.vz.value = param->startZ;
    } else {
        pos = twn::TownPlayerManager::getSingleton().getPosition();
    }
    ctrlID_ = twn::TownRiseupManager::getSingleton().setup(equipment, pos);
}

int CmdRiseupPlayerEquip::isEnd()
{
    if (!twn::TownRiseupManager::getSingleton().isEnable(ctrlID_)) {
        return true;
    }
    return false;
}

CmdRiseupPlayerEquip g_CmdRiseupPlayerEquip;

bool cmdSetFadeDisable()
{
    fadeEffector.fadeDisable_ = 1;
    return true;
}

bool cmdSetOpenMenuFlag(void* scriptParam)
{
    PARAM_SET_OPEN_MENU_FLAG* param = (PARAM_SET_OPEN_MENU_FLAG*)scriptParam;
    status::g_StageAttribute.setOpenMenuDisable(param->flag == 0);
    return true;
}

void CmdGetItemWithMessage::initialize(char* scriptParam)
{
    PARAM_GET_ITEM_WITH_MESSAGE* param = (PARAM_GET_ITEM_WITH_MESSAGE*)scriptParam;
    status::g_Party.setPlayerMode();
    int given = false;
    ended_ = 0;
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i).getHaveStatusInfo().isDeath()) {
            continue;
        }
        status::PlayerStatus& player = status::g_Party.getPlayerStatus(i);
        status::HaveItem& haveItem = player.getHaveStatusInfo().haveItem_;
        if (haveItem.getCount() == 12) {
            continue;
        }
        haveItem.add(param->item);
        given = true;
        playerIndex_ = status::g_Party.getPlayerStatus(i).getHaveStatusInfo().getPlayerIndex();
        break;
    }
    if (!given) {
        status::g_Party.haveItemSack_.add(param->item);
    }
    int message;
    if (param->type == 0) {
        message = 0xc44d3;
    } else {
        message = 0xc44ce;
    }
    if (given == true) {
        nextMessage_ = 0xc44d6;
    } else {
        nextMessage_ = 0xc44d8;
    }
    PARAM_MESSAGE_WITH_SOUND sound;
    sound.message = message;
    sound.count = 1;
    sound.soundNo = param->soundNo;
    sound.frame = 0;
    sound.flag = 0;
    sound.automes = 1;
    item_ = param->item;
    TextAPI::setMACRO0(0xa, 0x40000000, param->item);
    cmn::g_talkSound.setVoice(0);
    g_MessageWithSound.initialize((char*)&sound);
}

void CmdGetItemWithMessage::execute()
{
    if (g_MessageWithSound.isEnd() == true) {
        if (ended_ != 0) {
            return;
        }
        ended_ = 1;
        cmn::g_talkSound.setVoice(0);
        cmn::g_talkSound.setMessageSound(1, -1);
        TextAPI::setMACRO0(0x12, 0x50000000, playerIndex_);
        TextAPI::setMACRO0(0xa, 0x40000000, item_);
        if (utl::PartUtility::isFieldPart() == true) {
            fld::FieldWindowSystem::getSingleton()->openCommonMessage();
            fld::FieldWindowSystem::getSingleton()->addCommonMessage(nextMessage_);
        } else {
            twn::TownWindowSystem::getSingleton().openSystemMessage(nextMessage_, 1);
        }
        cmn::PartyTalk& partyTalk = cmn::PartyTalk::getSingleton();
        int ctrl = getPlacementCtrlId();
        if (getObjectCount() > ctrl) {
            if (!partyTalk.getOpenYesNoFlag()) {
                partyTalk.resetPreMessage();
            }
        } else {
            partyTalk.resetPreMessage();
        }
        partyTalk.setPreMessageNo(nextMessage_);
        return;
    }
    g_MessageWithSound.execute();
}

int CmdGetItemWithMessage::isEnd()
{
    if (ended_ == 0) {
        return false;
    }
    if (utl::PartUtility::isFieldPart() == true) {
        if (!fld::FieldWindowSystem::getSingleton()->isMessageOpen()) {
            setPreItem(cmn::PartyTalk::getSingleton(), item_);
            return true;
        }
    } else if (!twn::TownWindowSystem::getSingleton().isMessageStart() && !twn::TownWindowSystem::getSingleton().isMessageOpen()) {
        setPreItem(cmn::PartyTalk::getSingleton(), item_);
        return true;
    }
    return false;
}

CmdGetItemWithMessage gCmdGetItemWithMessage;

bool cmdSubGoldInn(void* scriptParam)
{
    PARAM_SUB_GOLD_INN* param = (PARAM_SUB_GOLD_INN*)scriptParam;
    status::g_Party.setPlayerMode();
    int count = status::g_Party.getCount();
    int alive = 0;
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.getPlayerStatus(i).getHaveStatusInfo().isDeath()) {
            alive++;
        }
    }
    int price = param->price;
    price *= alive;
    status::g_Party.setGold(status::g_Party.getGold() - price);
    return true;
}

bool cmdCheckInnGold(void* scriptParam)
{
    PARAM_CHECK_INN_GOLD* param = (PARAM_CHECK_INN_GOLD*)scriptParam;
    status::g_Party.setPlayerMode();
    int count = status::g_Party.getCount();
    int alive = 0;
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.getPlayerStatus(i).getHaveStatusInfo().isDeath()) {
            alive++;
        }
    }
    if ((int)status::g_Party.gold_ >= (int)(param->price * alive)) {
        switch (param->okType) {
        case 0:
            g_AreaFlag.set(param->okFlag);
            break;
        case 1:
            g_LocalFlag.set(param->okFlag);
            break;
        case 2:
            g_GlobalFlag.set(param->okFlag);
            break;
        }
    } else {
        switch (param->ngType) {
        case 0:
            g_AreaFlag.set(param->ngFlag);
            break;
        case 1:
            g_LocalFlag.set(param->ngFlag);
            break;
        case 2:
            g_GlobalFlag.set(param->ngFlag);
            break;
        }
    }
    return true;
}

bool cmdCheckItemUser(void* scriptParam)
{
    PARAM_CHECK_ITEM_USER* param = (PARAM_CHECK_ITEM_USER*)scriptParam;
    int actor = status::g_MenuStatusWork.actorIndex_;
    if (param->flag == 1) {
        if (actor == param->index) {
            return true;
        }
    } else if (actor != param->index) {
        return true;
    }
    return false;
}

bool cmdIsUseEventItem(void* scriptParam)
{
    PARAM_CHECK_EVENT_ITEM2* param = (PARAM_CHECK_EVENT_ITEM2*)scriptParam;
    if (status::g_MenuStatusWork.menuEventFlag_ == 1) {
        cmn::GameManager::getSingleton().getPlayerManager()->setLock(false);
        status::g_MenuStatusWork.clearList();
        status::g_MenuStatusWork.menuEventFlag_ = 0;
        return true;
    }
    short item[8] = { param->item1, param->item2, param->item3, param->item4, param->item5, param->item6, param->item7, param->item8 };
    for (int i = 0; i < 8; i++) {
        status::g_MenuStatusWork.addList(item[i]);
    }
    return false;
}

bool cmdSetVehicle(void* scriptParam)
{
    PARAM_SET_VEHICLE2* param = (PARAM_SET_VEHICLE2*)scriptParam;
    int dir = 0;
    int index = param->type + 2;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->posX;
    pos.vy.value = param->posY;
    switch (param->dir) {
    case 0:
        dir = 4;
        break;
    case 1:
        dir = 6;
        break;
    case 2:
        dir = 0;
        break;
    case 3:
        dir = 2;
        break;
    case 4:
        dir = 5;
        break;
    case 5:
        dir = 7;
        break;
    case 6:
        dir = 1;
        break;
    case 7:
        dir = 3;
        break;
    }
    status::VehicleStatus::Vehicle& vehicle = g_Vehicle.vehicle_[index];
    vehicle.position_ = pos;
    vehicle.area_ = dir;
    return true;
}

inline void ScriptSystemCommandWeakVtable::initialize(char* scriptParam)
{
}

inline int ScriptSystemCommandWeakVtable::isEnd()
{
    return 0;
}

void ScriptSystemCommand_weakVtable()
{
    ScriptSystemCommandWeakVtable unused;
}
