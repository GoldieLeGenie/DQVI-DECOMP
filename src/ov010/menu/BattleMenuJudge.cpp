#include "ov018/menu/BattleMenu.hpp"
#include "ov018/menu/BattleMonsterNamePlate.hpp"
#include "ov000/btl/BattleMonsterMask.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/status/HaveBattleStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseItem.hpp"

using menu::MenuStatusInfo;

inline int status::HaveStatus::getCommand() const { return command_; }
#pragma thumb on
inline bool status::HaveStatus::isPlayer() const
{
    bool flag = false;
    unsigned char type = (unsigned char)playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}
inline int BattleMenuJudge::getPlayerIndex() { return BattleMenuPlayerControl::getSingleton()->activeChara_; }

BattleMenuJudge BattleMenuJudge::m_singleton;

THUMB void BattleMenuJudge::baseSetup()
{
    turnCount_ = 0;
    prevturnCount_ = 0;
    playerMaxNum_ = 0;
    minadeinFlag_ = 0;
    for (int i = 0; i < 12; i++) {
        touchRect_[i].x = 0;
        touchRect_[i].y = 0;
        touchRect_[i].width = 0;
        touchRect_[i].height = 0;
        touchRect_[i].group = -1;
    }
}

THUMB void BattleMenuJudge::turnSetup()
{
    BattleMenuPlayerControl::getSingleton()->activeChara_ = -1;
    playerMaxNum_ = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    for (int i = 0; i < playerMaxNum_; i++) {
        MenuStatusInfo::getPlayerStatus(i).clearSelectCommand();
    }
}

THUMB BattleMenuJudge* BattleMenuJudge::getSingleton()
{
    return &m_singleton;
}

THUMB bool BattleMenuJudge::judgeBackChara()
{
    bool result = false;
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    BattleMenuPlayerControl::getSingleton()->activeChara_ = -1;
    MenuStatusInfo::getPlayerStatus(chara).setActionCommand(NoSelect, 0, 0, 0);
    for (int i = chara - 1; i >= 0; i--) {
        if (isCommandingPlayer(i)) {
            MenuStatusInfo::getPlayerStatus(i).setActionCommand(NoSelect, 0, 0, 0);
            BattleMenuPlayerControl::getSingleton()->activeChara_ = i;
            result = true;
            break;
        }
    }
    return result;
}

THUMB bool BattleMenuJudge::judgeNextChara()
{
    bool result = false;
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    BattleMenuPlayerControl::getSingleton()->activeChara_ = -1;
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    for (int i = chara + 1; i < count; i++) {
        if (isCommandingPlayer(i)) {
            BattleMenuPlayerControl::getSingleton()->activeChara_ = i;
            result = true;
            break;
        }
    }
    return result;
}

THUMB void BattleMenuJudge::backActionMenu(int page)
{
    BattleMonsterNamePlate::getSingleton().init();
    BattleMonsterNamePlate::getSingleton().setMonster();
    gBattleMenu_ACTIONMENU.open();
    gBattleMenu_ACTIONMENU.pageItem_.active_ = page;
}

THUMB void BattleMenuJudge::setAttack(int group)
{
    status::PlayerStatus& player = MenuStatusInfo::getPlayerStatus(BattleMenuPlayerControl::getSingleton()->activeChara_);
    player.setActionCommand(SelectAttack, 0, 0x46, 0);
    player.setActionCommandTarget(group, (status::CharacterStatus*)0);
}

THUMB void BattleMenuJudge::setMagicEnemy(int magic, int group)
{
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(chara);
    status::PlayerStatus& player = MenuStatusInfo::getPlayerStatus(chara);
    player.setActionCommand(SelectUseAction, magic, info.haveAction_.getAction(magic), 0);
    player.setActionCommandTarget(group, (status::CharacterStatus*)0);
}

THUMB void BattleMenuJudge::setMagicParty(int magic, int target)
{
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(chara);
    status::PlayerStatus& player = MenuStatusInfo::getPlayerStatus(chara);
    status::CharacterStatus* targetStatus = 0;
    if (target >= 0) {
        targetStatus = &MenuStatusInfo::getPlayerStatus(target);
    }
    player.setActionCommand(SelectUseAction, magic, info.haveAction_.getAction(magic), 0);
    player.setActionCommandTarget(0, targetStatus);
}

THUMB void BattleMenuJudge::setItemEnemy(int item, int group)
{
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(chara);
    status::PlayerStatus& player = MenuStatusInfo::getPlayerStatus(chara);
    int itemIndex = info.haveItem_.getItem(item);
    player.setActionCommand(SelectUseItem, item, status::UseItem::getBattleUseAction(itemIndex), itemIndex);
    player.setActionCommandTarget(group, (status::CharacterStatus*)0);
}

THUMB void BattleMenuJudge::setItemEnemyAll(int item)
{
    setItemEnemy(item, 0);
}

THUMB void BattleMenuJudge::setItemParty(int item, int target)
{
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(chara);
    status::PlayerStatus& player = MenuStatusInfo::getPlayerStatus(chara);
    status::CharacterStatus* targetStatus = 0;
    if (target >= 0) {
        targetStatus = &MenuStatusInfo::getPlayerStatus(target);
    }
    int itemIndex = info.haveItem_.getItem(item);
    player.setActionCommand(SelectUseItem, item, status::UseItem::getBattleUseAction(itemIndex), itemIndex);
    player.setActionCommandTarget(0, targetStatus);
}

THUMB void BattleMenuJudge::setItemPartyAll(int item)
{
    status::PlayerStatus& player = MenuStatusInfo::getPlayerStatus(BattleMenuPlayerControl::getSingleton()->activeChara_);
    setItemEnemy(item, 0);
    player.selectedTarget_ = -1;
}

THUMB int BattleMenuJudge::getMonsterTouchRect(menu::TOUCHRECT* rect)
{
    int count = status::g_Monster.getCount();
    int num = 0;
    for (int i = 0; i < count; i++) {
        if (status::g_Monster.getMonsterStatus(i).isBattleEnable()) {
            int* monsterRect = btl::BattleMonsterMask::getSingleton()->getMonsterTouchRect(i);
            touchRect_[num].group = monsterRect[0];
            touchRect_[num].x = monsterRect[1];
            touchRect_[num].y = monsterRect[2];
            touchRect_[num].width = monsterRect[3] - monsterRect[1];
            touchRect_[num].height = monsterRect[4] - monsterRect[2];
            rect[num].x = touchRect_[num].x;
            rect[num].y = touchRect_[num].y;
            rect[num].width = touchRect_[num].width;
            rect[num].height = touchRect_[num].height;
            rect[num].group = touchRect_[num].group;
            num++;
        }
    }
    return num;
}

THUMB int BattleMenuJudge::getLiveMonsterID()
{
    int count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        if (status::g_Monster.getMonsterStatus(i).isEnable()) {
            return i;
        }
    }
    return -1;
}

THUMB bool BattleMenuJudge::judgeBattleArrayChange()
{
    return MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_IN) != 0;
}

THUMB void BattleMenuJudge::setNextPlayer()
{
    BattleMenuPlayerControl::getSingleton()->makePlayerHistory();
    BattleMenuPlayerControl::getSingleton()->activeItem_ = -1;
    if (getSingleton()->judgeNextChara()) {
        getSingleton()->backActionMenu(0);
        gBattleMenu_ACTIONMENU.activeCharacter_ = getSingleton()->getPlayerIndex();
        return;
    }
    BattleMenuPlayerControl::getSingleton()->activeChara_ = -1;
    btl::BattleMonsterMask::getSingleton()->select(-1);
    gBattleMenuSub_HISTORY.commandChara_ = -1;
    gBattleMenu_ROOT.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
}

THUMB void BattleMenuJudge::setPrevPlayer()
{
    BattleMenuPlayerControl::getSingleton()->activeItem_ = -1;
    if (getSingleton()->judgeBackChara()) {
        getSingleton()->backActionMenu(0);
        gBattleMenu_ACTIONMENU.activeCharacter_ = getSingleton()->getPlayerIndex();
        gBattleMenuSub_HISTORY.select_ = getSingleton()->getPlayerIndex();
        return;
    }
    gBattleMenu_ROOT.open();
    gBattleMenuSub_HISTORY.commandChara_ = -1;
}

THUMB bool BattleMenuJudge::isCommandingPlayer(int index)
{
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(index);
    if (info.haveStatus_.getCommand() == COMMAND_MEIREISASERO && info.haveStatus_.isPlayer() && info.isActionEnable()) {
        if (minadeinFlag_ == 0) {
            return true;
        }
        return false;
    }
    return false;
}
