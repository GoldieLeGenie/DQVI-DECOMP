#include "ov013/materielmenu/MaterielMenu_SAVE.hpp"
#include "ov019/materielmenu/church/MaterielMenuChurchRoot.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/menu/MenuJournalDraw.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"


// DQ VI (ov019, the church overlay): MaterielMenu_CHURCH_ROOT::setTalkSound
// the materiel message number of the save menu (ov013)

inline int cmn::CommonSoundManager::isPlaySound()
{
    return isPlaySound_;
}

inline int Global::getMapNameId()
{
    return nextMapNameId;
}

inline void status::StageInfo::setOverviewPosition(dss::Fix32Vector3& pos)
{
    overviewPosition_ = pos;
    overviewTempPosition_ = pos;
}

#pragma thumb on

void MaterielMenu_SAVE::menuSetup()
{
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.enableSE_ = 1;
    selectList_ = 0;
    isSave_ = 0;
    messageCounter_ = 0;
    status_ = MENU_IS_SAVE;
    saveWaitFlag_ = 0;
    saveWaitCounter_ = 0;
}

void MaterielMenu_SAVE::menuExecute()
{
    menu::MenuTemplate_materiel::MATERIEL_DIARY_SELECT(&menuItem_);
}

void MaterielMenu_SAVE::menuDraw()
{
    if (status_ != MENU_SELECT || messageCounter_ == 0) {
        if (saveType_ == TYPE_CHURCH) {
            drawMoneyAndPartyWindows();
        }
        return;
    }
    for (int i = 0; i < 3; i++) {
        switch (diary_[i].savetype_) {
        case profile::SAVETYPE_NEW:
            drawJournalSlot(i, diary_[i].name_, 0, 1, diary_[i].town_, diary_[i].time_, 0x22, diary_[i].name_ != 0);
            break;
        case profile::SAVETYPE_INTERVAL:
            drawJournalSlot(i, diary_[i].name_, diary_[i].clear_, diary_[i].level_, diary_[i].town_, diary_[i].time_, 0x22, diary_[i].name_ != 0);
            break;
        case profile::SAVETYPE_CHURCH:
            drawJournalSlot(i, diary_[i].name_, diary_[i].clear_, diary_[i].level_, diary_[i].town_, diary_[i].time_, 0x22, diary_[i].name_ != 0);
            break;
        case profile::SAVETYPE_NONE:
        case profile::SAVETYPE_RESUME:
        default:
            drawJournalSlot(i, diary_[i].name_, diary_[i].clear_, diary_[i].level_, -1, diary_[i].time_, 0x22, diary_[i].name_ != 0);
            break;
        }
    }
    drawMenuFrame(0, 0x10, 0x100, 0x68, 0, -1);
    if (saveType_ == TYPE_CHURCH) {
        drawMoneyAndPartyWindows();
    }
    menuItem_.drawActive();
}

void MaterielMenu_SAVE::menuUpdate()
{
    if (cmn::g_cmnSoundManager.isPlaySound() == true) {
        cmn::g_cmnSoundManager.execSound();
    }
    if (!messageUpdate()) {
        commandUpdate();
    }
}

bool MaterielMenu_SAVE::messageUpdate()
{
    if (!gTownMenu_MESSAGE.isOpen()) {
        return false;
    }
    int stat = gTownMenu_MESSAGE.stat_;
    switch (status_) {
    case MENU_IS_SAVE:
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            setMode(MENU_READING);
        } else if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            firstCancelMessage();
        }
        break;
    case MENU_SELECT:
        if (messageCounter_ == 0) {
            switch (saveType_) {
            case TYPE_CHURCH:
            case TYPE_CLEAR:
            case TYPE_TYPE4:
                gTownMenu_MESSAGE.setMessageLastCursor(false);
                messageCounter_++;
                redraw_ = 1;
                break;
            case TYPE_CHAPTER:
            case TYPE_LASTDUNGEON:
                messageCounter_++;
                redraw_ = 1;
                break;
            }
        } else {
            return false;
        }
        break;
    case MENU_IS_OVERWRITE:
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            setMode(MENU_WRITING);
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            setMode(MENU_SELECT);
        }
        break;
    case MENU_WRITING:
        if (messageCounter_ == 1) {
            return false;
        }
        break;
    case MENU_WRITINGEXEC:
        return false;
    case MENU_WRITINGWAIT:
        return false;
    case MENU_SOUNDWAIT:
        return false;
    case MENU_IS_END:
        if (messageCounter_ == 0) {
            if (stat == MENUBASE_STAT_OK) {
                gTownMenu_MESSAGE.close();
                switch (saveType_) {
                case TYPE_CHURCH:
                case TYPE_TYPE4:
                    setTalkMessage(menu::MaterielMenuMessage::getMessageNo(0x27));
                    break;
                case TYPE_CLEAR:
                    status::g_MenuStatusWork.bookingFlag_ = 8;
                    break;
                case TYPE_CHAPTER:
                case TYPE_LASTDUNGEON:
                    break;
                }
                setMode(MENU_END);
            }
            if (stat == MENUBASE_STAT_CANCEL) {
                gTownMenu_MESSAGE.close();
                switch (saveType_) {
                case TYPE_CHURCH:
                case TYPE_TYPE4:
                    if (isSave_ != 0) {
                        setTalkMessage(menu::MaterielMenuMessage::getMessageNo(0xe));
                        setMode(MENU_GAME_END);
                    } else {
                        int mes1 = menu::MaterielMenuMessage::getMessageNo(0xc);
                        setTalkYesNoMessage2(mes1, menu::MaterielMenuMessage::getMessageNo(0xd), false);
                        messageCounter_++;
                    }
                    break;
                case TYPE_CHAPTER:
                case TYPE_LASTDUNGEON:
                    setMode(MENU_IS_SAVE);
                    break;
                case TYPE_CLEAR:
                    setMode(MENU_READING);
                    break;
                }
            }
        } else {
            if (stat == MENUBASE_STAT_OK) {
                gTownMenu_MESSAGE.close();
                setTalkMessage(menu::MaterielMenuMessage::getMessageNo(0xe));
                setMode(MENU_GAME_END);
            }
            if (stat == MENUBASE_STAT_CANCEL) {
                gTownMenu_MESSAGE.close();
                setMode(MENU_READING);
            }
        }
        break;
    case MENU_GAME_END:
        if (messageCounter_ == 0 && (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL)) {
            gTownMenu_MESSAGE.close();
        }
        break;
    case MENU_BLANK:
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
        }
        return false;
    case MENU_READING:
    case MENU_NO_CARD:
    case MENU_FAILED:
    case MENU_SUCCESS:
    case MENU_END:
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
        }
        break;
    case MENU_CLEAR_END:
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            setMode(MENU_END);
            status::g_MenuStatusWork.dreamMenuResult_ = 0;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            setTalkMessage(menu::MaterielMenuMessage::getMessageNo(0x25));
            setMode(MENU_END);
            status::g_MenuStatusWork.dreamMenuResult_ = 3;
        }
        break;
    }
    return true;
}

void MaterielMenu_SAVE::commandUpdate()
{
    saveSoundCounter_++;
    switch (status_) {
    case MENU_IS_SAVE:
        if (messageCounter_ == 0) {
            if (!profile::SaveLoad::isCardOK()) {
                setMode(MENU_BLANK);
                switch (saveType_) {
                case TYPE_CHURCH:
                case TYPE_TYPE4:
                    setWaitMessage(menu::MaterielMenuMessage::getMessageNo(0x28));
                    break;
                case TYPE_CHAPTER:
                case TYPE_LASTDUNGEON:
                    setWaitMessage(menu::MaterielMenuMessage::getMessageNo(2));
                    break;
                case TYPE_CLEAR:
                    setTalkWaitMessage(menu::MaterielMenuMessage::getMessageNo(0x3b));
                    break;
                }
                return;
            }
            switch (saveType_) {
            case TYPE_CHURCH: {
                int mes1 = menu::MaterielMenuMessage::getMessageNo(3);
                setTalkYesNoMessage2(mes1, menu::MaterielMenuMessage::getMessageNo(4), true);
                break;
            }
            case TYPE_LASTDUNGEON:
                setYesNoMessage(menu::MaterielMenuMessage::getMessageNo(0x12), true);
                break;
            case TYPE_CLEAR:
                setTalkYesNoMessage(menu::MaterielMenuMessage::getMessageNo(0x32), true);
                break;
            case TYPE_CHAPTER:
            case TYPE_TYPE4:
                setMode(MENU_READING);
                break;
            }
        }
        break;
    case MENU_READING:
        if (getSaveData()) {
            setMode(MENU_SELECT);
            redraw_ = 1;
            int active = status::g_StageInfo.profileBank_;
            if (active == 3) {
                active = 0;
            }
            menuItem_.active_ = active;
        } else {
            setMode(MENU_NO_CARD);
        }
        break;
    case MENU_NO_CARD:
        setMode(MENU_BLANK);
        switch (saveType_) {
        case TYPE_CHURCH:
        case TYPE_TYPE4:
            setWaitMessage(menu::MaterielMenuMessage::getMessageNo(0x28));
            break;
        case TYPE_CHAPTER:
        case TYPE_LASTDUNGEON:
            setWaitMessage(menu::MaterielMenuMessage::getMessageNo(2));
            break;
        case TYPE_CLEAR:
            menu::MaterielMenuMessage::getMessageNo(0x3b);
            setWaitMessage(0xc9b2e);
            break;
        }
        break;
    case MENU_SELECT:
        if (messageCounter_ == 0) {
            switch (saveType_) {
            case TYPE_CHURCH:
            case TYPE_TYPE4:
                setTalkWaitMessage(menu::MaterielMenuMessage::getMessageNo(5));
                break;
            case TYPE_CHAPTER:
            case TYPE_LASTDUNGEON:
                setWaitMessage(menu::MaterielMenuMessage::getMessageNo(1));
                break;
            case TYPE_CLEAR:
                setTalkWaitMessage(menu::MaterielMenuMessage::getMessageNo(0x33));
                break;
            }
        } else {
            if (saveType_ == TYPE_CHAPTER || saveType_ == TYPE_LASTDUNGEON) {
                selectDiary();
            } else if (gTownMenu_MESSAGE.isOpen() && gTownMenu_MESSAGE.isMessageWAITPROG()) {
                selectDiary();
            }
        }
        break;
    case MENU_IS_OVERWRITE:
        profile::SaveLoad::setCatalogMacro(&catalogview_[menuItem_.active_]);
        switch (saveType_) {
        case TYPE_CHURCH:
        case TYPE_TYPE4:
            setTalkYesNoMessage(catalogview_[menuItem_.active_].clear_ != 0 ? menu::MaterielMenuMessage::getMessageNo(0x2c) : menu::MaterielMenuMessage::getMessageNo(6), true);
            break;
        case TYPE_CHAPTER:
        case TYPE_LASTDUNGEON:
            setYesNoMessage(catalogview_[menuItem_.active_].clear_ != 0 ? menu::MaterielMenuMessage::getMessageNo(4) : menu::MaterielMenuMessage::getMessageNo(3), true);
            break;
        case TYPE_CLEAR:
            setTalkYesNoMessage(catalogview_[menuItem_.active_].clear_ != 0 ? menu::MaterielMenuMessage::getMessageNo(0x3c) : menu::MaterielMenuMessage::getMessageNo(0x34), true);
            break;
        }
        break;
    case MENU_WRITING:
        if (messageCounter_ == 0) {
            saveSoundCounter_ = 999;
            switch (saveType_) {
            case TYPE_CHURCH:
            case TYPE_TYPE4:
                cmn::g_cmnSoundManager.setFadeOut(5);
                cmn::g_cmnSoundManager.setPlaySound(2);
                setWaitMessage(menu::MaterielMenuMessage::getMessageNo(7));
                saveSoundCounter_ = 0;
                break;
            case TYPE_CHAPTER:
                cmn::g_cmnSoundManager.setFadeOut(5);
                cmn::g_cmnSoundManager.setPlaySound(2);
                setWaitMessage(menu::MaterielMenuMessage::getMessageNo(5));
                saveSoundCounter_ = 0;
                break;
            case TYPE_LASTDUNGEON:
                setWaitMessage(menu::MaterielMenuMessage::getMessageNo(5));
                break;
            case TYPE_CLEAR:
                setWaitMessage(menu::MaterielMenuMessage::getMessageNo(0x35));
                if (status::g_Game.language_ == 3) {
                    saveWaitFlag_ = 1;
                    saveWaitCounter_ = 60;
                }
                break;
            }
            messageCounter_++;
        }
        gTownMenu_MESSAGE.setBusyIcon(true);
        setMode(MENU_WRITINGEXEC);
        break;
    case MENU_WRITINGEXEC:
        if (gTownMenu_MESSAGE.isOpen() && gTownMenu_MESSAGE.isMessageWAITPROG()) {
            saveResult_ = 0;
            dss::Fix32Vector3 pos;
            pos.vx.value = -0x5000;
            pos.vz.value = 0x7c67;
            switch (saveType_) {
            case TYPE_CHURCH:
            case TYPE_CHAPTER:
            case TYPE_TYPE4:
                status::g_StageInfo.setChurchMapNameId(g_Global.getMapNameId());
                profile::SaveLoad::savebankAsync(menuItem_.active_, profile::SAVETYPE_CHURCH);
                break;
            case TYPE_LASTDUNGEON:
                status::g_StageInfo.setChurchMapNameId(0x116);
                status::g_StageInfo.setOverviewPosition(pos);
                status::g_StageAttribute.setMapName(MaterielMenu_SAVE::lastDungeonMap_);
                status::g_Story.chapter_ = 5;
                profile::SaveLoad::savebankAsync(menuItem_.active_, profile::SAVETYPE_INTERVAL);
                break;
            case TYPE_CLEAR:
                status::g_StageInfo.setChurchMapNameId(0x4b4);
                profile::SaveLoad::savebankAsync(menuItem_.active_, profile::SAVETYPE_CHURCH);
                break;
            }
            setMode(MENU_WRITINGWAIT);
        } else {
            return;
        }
        break;
    case MENU_WRITINGWAIT:
        if (profile::SaveLoad::savebankAsyncWait()) {
            saveResult_ = profile::SaveLoad::savebankAsyncResult();
            setMode(MENU_SOUNDWAIT);
        }
        break;
    case MENU_SOUNDWAIT:
        if (saveWaitFlag_) {
            saveWaitCounter_--;
            if (saveWaitCounter_ <= 0) {
                saveWaitFlag_ = 0;
                return;
            }
            break;
        }
        if (cmn::g_cmnSoundManager.isPlaySound() != true) {
            gTownMenu_MESSAGE.setBusyIcon(false);
            if (saveResult_ == 1) {
                setMode(MENU_SUCCESS);
                gTownMenu_MESSAGE.clearMessageWAITPROG();
                gTownMenu_MESSAGE.close();
            } else if (saveResult_ == 0) {
                setMode(MENU_FAILED);
                gTownMenu_MESSAGE.clearMessageWAITPROG();
                gTownMenu_MESSAGE.close();
            }
        }
        break;
    case MENU_FAILED:
        gTownMenu_MESSAGE.openMessageForMENU();
        switch (saveType_) {
        case TYPE_CHURCH:
        case TYPE_TYPE4:
            setWaitMessage(menu::MaterielMenuMessage::getMessageNo(0x29));
            setMode(MENU_BLANK);
            break;
        case TYPE_CHAPTER:
        case TYPE_LASTDUNGEON:
            setWaitMessage(menu::MaterielMenuMessage::getMessageNo(6));
            setMode(MENU_BLANK);
            break;
        case TYPE_CLEAR:
            setWaitMessage(menu::MaterielMenuMessage::getMessageNo(0x36));
            setMode(MENU_BLANK);
            break;
        }
        break;
    case MENU_SUCCESS:
        switch (saveType_) {
        case TYPE_CHURCH:
            setTalkYesNoMessage(menu::MaterielMenuMessage::getMessageNo(9), true);
            setMode(MENU_IS_END);
            isSave_ = 1;
            break;
        case TYPE_CHAPTER:
        case TYPE_LASTDUNGEON:
            setMode(MENU_END);
            break;
        case TYPE_CLEAR:
            ui_MsgSndSet(0x31);
            setTalkYesNoMessage(menu::MaterielMenuMessage::getMessageNo(0x37), true);
            setMode(MENU_CLEAR_END);
            break;
        case TYPE_TYPE4: {
            int mes1 = menu::MaterielMenuMessage::getMessageNo(0x30);
            setTalkMessage2(mes1, menu::MaterielMenuMessage::getMessageNo(0x31));
            setMode(MENU_END);
            break;
        }
        }
        break;
    case MENU_GAME_END:
        if (messageCounter_ == 0) {
            g_GlobalSpriteFade.state_ = FadeEffector::FADE_NONE;
            g_GlobalSpriteFade.count_ = 0;
            g_GlobalSpriteFade.frames_ = 120;
            g_GlobalSpriteFade.sprite_[0].setColor(0, 0, 0);
            g_GlobalSpriteFade.sprite_[1].setColor(0, 0, 0);
            g_GlobalSpriteFade.sprite_[0].enable_ = 1;
            g_GlobalSpriteFade.sprite_[1].enable_ = 1;
            if (g_GlobalSpriteFade.mainEnable_ == 0) {
                g_GlobalSpriteFade.sprite_[0].enable_ = 0;
            }
            if (g_GlobalSpriteFade.subEnable_ == 0) {
                g_GlobalSpriteFade.sprite_[1].enable_ = 0;
            }
            g_GlobalSpriteFade.mainEnable_ = 1;
            g_GlobalSpriteFade.subEnable_ = 1;
            g_GlobalGamePartManager.addPart(&g_GlobalSpriteFade);
            messageCounter_++;
            status::g_MenuStatusWork.bookingFlag_ = 0xb;
            SoundManager::stopBgm(120);
            cmn::GameManager::getSingleton().playerManager_->setLock(true);
            cmn::GameManager::getSingleton().playerManager_->charaColl_ = 0;
            BillboardCharacter::setAllCharaAnim(false);
            close();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_SAVE);
        } else if (messageCounter_ == 1) {
            if (g_GlobalSpriteFade.count_ == g_GlobalSpriteFade.frames_) {
                ui_MsgSndSet(0x30);
                setMessage(menu::MaterielMenuMessage::getMessageNo(0xf));
                messageCounter_++;
            }
        }
        break;
    case MENU_END:
        close();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_SAVE);
        break;
    case MENU_IS_END:
    case MENU_BLANK:
        break;
    }
}

bool MaterielMenu_SAVE::getSaveData()
{
    if (!profile::SaveLoad::isCardOK()) {
        return false;
    }
    catalogview_ = profile::SaveLoad::getCatalogView();
    profile::CatalogView* view = catalogview_;
    DiaryInfo* diary = diary_;
    for (int i = 0; i < 3; i++, view++, diary++) {
        if (view->useFlag_ != 0) {
            diary->name_ = view->name_;
            diary->clear_ = view->clear_;
            diary->level_ = view->level_;
            diary->town_ = view->town_;
            diary->time_ = view->time_;
            diary->savetype_ = view->savetype_;
        } else {
            diary->name_ = 0;
            diary->clear_ = 0;
            diary->level_ = 0;
            diary->town_ = 0;
            diary->time_ = 0;
            diary->savetype_ = 0;
        }
    }
    return true;
}

void MaterielMenu_SAVE::setMode(SAVEMENU_MODE mode)
{
    status_ = mode;
    messageCounter_ = 0;
}

void MaterielMenu_SAVE::selectDiary()
{
    menuItem_.execInput();
    selectList_ = menuItem_.active_;
    switch (menuItem_.result_) {
    case menu::MenuItem::MENUITEM_RESULT_OK:
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        if (gTownMenu_MESSAGE.isOpen()) {
            gTownMenu_MESSAGE.close();
        }
        redraw_ = 1;
        if (!profile::SaveLoad::isCardOK()) {
            setMode(MENU_NO_CARD);
            return;
        }
        if (diary_[selectList_].name_ == 0) {
            setMode(MENU_WRITING);
        } else {
            setMode(MENU_IS_OVERWRITE);
        }
        break;
    case menu::MenuItem::MENUITEM_RESULT_CANCEL:
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        if (gTownMenu_MESSAGE.isOpen()) {
            gTownMenu_MESSAGE.close();
        }
        firstCancelMessage();
        redraw_ = 1;
        break;
    case menu::MenuItem::MENUITEM_RESULT_NONE:
    case menu::MenuItem::MENUITEM_RESULT_CHANGE:
    case menu::MenuItem::MENUITEM_RESULT_SUPERCANCEL:
    case menu::MenuItem::MENUITEM_RESULT_UP:
    case menu::MenuItem::MENUITEM_RESULT_DOWN:
        break;
    }
}

void MaterielMenu_SAVE::setMessage(int mes)
{
    if (saveType_ == TYPE_CHURCH) {
        mes += sexType_;
    }
    gTownMenu_MESSAGE.openMessageForMENU();
    gTownMenu_MESSAGE.addMessage(mes);
}

void MaterielMenu_SAVE::setWaitMessage(int mes)
{
    gTownMenu_MESSAGE.openMessageForMENU();
    gTownMenu_MESSAGE.addMessageNOWAIT(mes);
    gTownMenu_MESSAGE.addMessageWAITKEY();
}

void MaterielMenu_SAVE::setYesNoMessage(int mes, bool yes)
{
    gTownMenu_MESSAGE.openMessageForMENU();
    gTownMenu_MESSAGE.addMessage(mes);
    gTownMenu_MESSAGE.setYesNo(yes ? 0 : 1);
}

void MaterielMenu_SAVE::setTalkMessage(int mes)
{
    if (saveType_ == TYPE_CHURCH) {
        menu::MaterielMenuChurchRoot::setTalkSound();
    }
    if (saveType_ == TYPE_TYPE4) {
        ui_MsgSndSet(0x32);
    }
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(mes);
}

void MaterielMenu_SAVE::setTalkMessage2(int mes1, int mes2)
{
    if (saveType_ == TYPE_CHURCH) {
        menu::MaterielMenuChurchRoot::setTalkSound();
    }
    if (saveType_ == TYPE_TYPE4) {
        ui_MsgSndSet(0x32);
    }
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(mes1, mes2);
}

void MaterielMenu_SAVE::setTalkWaitMessage(int mes)
{
    if (saveType_ == TYPE_CHURCH) {
        menu::MaterielMenuChurchRoot::setTalkSound();
    }
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessageNOWAIT(mes);
    gTownMenu_MESSAGE.addMessageWAITKEY();
}

void MaterielMenu_SAVE::setTalkYesNoMessage(int mes, bool yes)
{
    if (saveType_ == TYPE_CHURCH) {
        menu::MaterielMenuChurchRoot::setTalkSound();
    }
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(mes);
    gTownMenu_MESSAGE.setYesNo(yes ? 0 : 1);
}

void MaterielMenu_SAVE::setTalkYesNoMessage2(int mes1, int mes2, bool yes)
{
    if (saveType_ == TYPE_CHURCH) {
        menu::MaterielMenuChurchRoot::setTalkSound();
    }
    int cursor = yes ? 0 : 1;
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(mes1, mes2);
    gTownMenu_MESSAGE.setYesNo(cursor);
}

void MaterielMenu_SAVE::firstCancelMessage()
{
    switch (saveType_) {
    case TYPE_CHURCH: {
        int mes1 = menu::MaterielMenuMessage::getMessageNo(0xa);
        setTalkYesNoMessage2(mes1, menu::MaterielMenuMessage::getMessageNo(0xb), true);
        setMode(MENU_IS_END);
        break;
    }
    case TYPE_LASTDUNGEON:
        setYesNoMessage(menu::MaterielMenuMessage::getMessageNo(0x13), false);
        setMode(MENU_IS_END);
        break;
    case TYPE_CLEAR: {
        int mes1 = menu::MaterielMenuMessage::getMessageNo(0x38);
        setTalkYesNoMessage2(mes1, menu::MaterielMenuMessage::getMessageNo(0x39), true);
        setMode(MENU_IS_END);
        break;
    }
    case TYPE_CHAPTER:
        setMessage(menu::MaterielMenuMessage::getMessageNo(0x18));
        setMode(MENU_END);
        break;
    case TYPE_TYPE4:
        setTalkMessage(menu::MaterielMenuMessage::getMessageNo(0x31));
        setMode(MENU_END);
        break;
    }
}
