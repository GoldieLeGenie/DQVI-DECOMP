#include "ov018/menu/BattleMenu.hpp"
#include "ov018/menu/BattleMonsterNamePlate.hpp"
#include "ov018/menu/BattleMenuDraw.hpp"
#include "ov018/menu/MenuTemplate_battle.hpp"
#include "ov000/btl/BattleMonsterMask.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/text/TextAPI.hpp"

using menu::MenuStatusInfo;

inline void BattleMenuJudge::setMinadeinFlag(bool flag) { minadeinFlag_ = flag; }
THUMB void BattleMenu_MAGIC::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    pageItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
    btl::BattleMonsterMask::getSingleton()->select(-1);
    count_ = 0;
    for (int i = 0; i < 8; i++) {
        haveAction_[i] = -1;
        haveActionIndex_[i] = -1;
    }
    navigator_.setupBase();
    navigator_.setup(2, 4, count_);
    setActiveMagicPos(getActionPos(BattleMenuPlayerControl::getSingleton()->getMagicPosition()));
    setupActionList();
    int magic = haveActionIndex_[menuItem_.active_];
    BattleMenuPlayerControl::getSingleton()->activeMagic_ = magic;
}

THUMB void BattleMenu_MAGIC::setActiveMagicPos(int pos)
{
    int active = pos;
    active %= 8;
    menuItem_.active_ = active;
    navigator_.setPageNo(pos / 8);
}

THUMB void BattleMenu_MAGIC::menuExecute()
{
    navigator_.setup(2, 4, count_);
    setupBattleMagic2x4(&menuItem_, navigator_.getCountInPage());
    setupBattleCancel(&cancelItem_);
    int max = navigator_.getPageMaxCount() - 1;
    setupBattlePageArrow(&pageItem_, navigator_.getIndex(pageItem_.active_), max, 0xd8, 0x80);
}

THUMB void BattleMenu_MAGIC::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    if (!gTownMenu_MESSAGE.isOpen()) {
        drawMagicMenu(haveAction_, count_, navigator_.getPageNo());
        menuItem_.drawActive();
        cancelItem_.drawActive();
    }
}

THUMB void BattleMenu_MAGIC::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo((short)BattleMenuPlayerControl::getSingleton()->activeChara_);
    if (gTownMenu_MESSAGE.isOpen()) {
        if ((unsigned int)(gTownMenu_MESSAGE.stat_ - 1) <= 1) {
            gTownMenu_MESSAGE.close();
        }
        return;
    }
    if (MenuUpdate_Assist::isCancel(cancelItem_)) {
        BattleMenuJudge::getSingleton()->backActionMenu(1);
        close();
        return;
    }
    int page = navigator_.getPageNo();
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    int active = menuItem_.active_;
    if (MenuUpdate_Assist::isPageFlip(pageItem_, navigator_, active)) {
        menuItem_.active_ = active;
        redraw_ = 1;
    }
    if (page != navigator_.getPageNo()) {
        setupActionList();
    }
    short pos = menuItem_.active_;
    int action = haveAction_[pos];
    int magic = haveActionIndex_[pos];
    if (result != 0) {
        redraw_ = 1;
        BattleMenuPlayerControl::getSingleton()->activeMagic_ = magic;
        if (result == 2) {
            menuItem_.result_ = 0;
            menuItem_.lastresult_ = 0;
            if (!status::UseAction::isUse(action, info)) {
                gTownMenu_MESSAGE.openMessageForBATTLE();
                gTownMenu_MESSAGE.addMessage(0xc3919);
                gTownMenu_MESSAGE.setMessageLastCursor(false);
                return;
            }
            if (action == 0x12 && !status::PartyStatusUtility::isExecMinadein()) {
                gTownMenu_MESSAGE.openMessageForBATTLE();
                gTownMenu_MESSAGE.addMessage(0xc39b6);
                gTownMenu_MESSAGE.setMessageLastCursor(false);
                return;
            }
            // DQ VI: the magic itself is remembered, not its position
            BattleMenuPlayerControl::getSingleton()->setMagicPosition(action);
            switch (status::UseAction::getUseType(action)) {
            case status::UseAction::Enemy:
                setMagicTargetEnemy(action, magic);
                break;
            case status::UseAction::Friend:
                if (status::UseAction::getUseArea(action) == status::UseAction::One) {
                    BattleMenuJudge::getSingleton()->setMagicParty(magic, -1);
                    BattleMenuPlayerControl::getSingleton()->targetChara_ = 0;
                    close();
                    if (MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT) > 1) {
                        gBattleMenu_MAGIC2PARTY.open();
                        gBattleMenu_MAGIC2PARTY.activeMagicPos_ = navigator_.getIndex(menuItem_.active_);
                    } else {
                        BattleMenuJudge::getSingleton()->setMagicParty(magic, 0);
                        BattleMenuJudge::getSingleton()->setNextPlayer();
                    }
                } else {
                    setMagicTargetFree(magic);
                }
                break;
            default:
                setMagicTargetFree(magic);
                break;
            }
        }
    }
    BattleMenuPlayerControl::getSingleton()->activeMagic_ = magic;
}

THUMB void BattleMenu_MAGIC::setMagicTargetEnemy(int action, int magic)
{
    if (status::UseAction::getUseArea(action) == status::UseAction::Group || status::UseAction::getUseArea(action) == status::UseAction::One) {
        if (!BattleMenu_ATTACK::isOneGroup()) {
            BattleMenuJudge::getSingleton()->setMagicEnemy(magic, -1);
            int target = BattleMenuJudge::getSingleton()->getLiveMonsterID();
            BattleMenuPlayerControl::getSingleton()->targetChara_ = target;
            close();
            BattleMonsterNamePlate::getSingleton().init();
            BattleMonsterNamePlate::getSingleton().setMonster();
            BattleMenuPlayerControl::getSingleton()->activeMagic_ = magic;
            gBattleMenu_ATTACK.open();
            gBattleMenu_MAGIC2ENEMY.open();
            gBattleMenu_MAGIC2ENEMY.activeMagicPos_ = navigator_.getIndex(menuItem_.active_);
            gBattleMenu_MAGIC2ENEMY.activeMagicIndex_ = magic;
            return;
        }
        if (action == 0x12) {
            BattleMenuJudge::getSingleton()->setMinadeinFlag(true);
        }
        close();
        int group = 0;
        int count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            if (status::g_Monster.getMonsterStatus(i).isEnable()) {
                group = status::g_Monster.getMonsterGroup(i);
                break;
            }
        }
        BattleMenuJudge::getSingleton()->setMagicEnemy(magic, group);
        BattleMenuJudge::getSingleton()->setNextPlayer();
        return;
    }
    setMagicTargetFree(magic);
}

// DQ VI: only the magic of the current page is kept
THUMB void BattleMenu_MAGIC::setupActionList()
{
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(BattleMenuPlayerControl::getSingleton()->activeChara_);
    int start = navigator_.getPageNo() * 8;
    int count = info.haveAction_.getCount();
    int num = 0;
    count_ = num;
    for (int i = 0; i < 8; i++) {
        haveAction_[i] = -1;
        haveActionIndex_[i] = -1;
    }
    int total = 0;
    for (int i = 0; i < count; i++) {
        short action = info.haveAction_.getAction(i);
        if (status::UseAction::isBattleUse(action)) {
            if (total >= start && num < 8) {
                haveAction_[num] = action;
                haveActionIndex_[num] = i;
                num++;
            }
            total++;
        }
    }
    count_ = total;
}

THUMB int BattleMenu_MAGIC::getActionPos(int action)
{
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(BattleMenuPlayerControl::getSingleton()->activeChara_);
    int count = info.haveAction_.getCount();
    int pos = 0;
    for (int i = 0; i < count; i++) {
        short a = info.haveAction_.getAction(i);
        if (status::UseAction::isBattleUse(a)) {
            if (a == action) {
                return pos;
            }
            pos++;
        }
    }
    return 0;
}

THUMB void BattleMenu_MAGIC::setMagicTargetFree(int magic)
{
    close();
    BattleMenuJudge::getSingleton()->setMagicParty(magic, -1);
    BattleMenuJudge::getSingleton()->setNextPlayer();
}
