#pragma ipa file
#include "ov013/materielmenu/MaterielMenu_LOAD.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov013/materielmenu/MaterielMenu_LoadName.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/EventList.hpp"
#include "main/leveldata/LoadMessage.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"
#include "main/menu/MenuJournalDraw.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/Status.hpp"
#include "main/status/StageTemporary.hpp"

using menu::MenuTemplate_materiel;

inline dq6::level::EventList* dq6::level::EventList::getRecord(int index) { return (EventList*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

inline int* dq6::level::LoadMessage::getRecord(int index) { return (int*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

#pragma thumb on

const int MaterielMenu_LOAD::ROOT_RESUME_COUNT = 4;
const int MaterielMenu_LOAD::ROOT_COUNT = 3;
int MaterielMenu_LOAD::activeDiaryNo_ = -1;

extern int g_trialMode;
extern int g_FlagShopStarted;

void MaterielMenu_LOAD::menuSetup()
{
    rootItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    dataItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    resumeItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    status_ = LOAD_MODESELECT;
    country_ = 0;
    messageCounter_ = -1;
    menuMode_ = 0;
    country_ = status::g_Game.language_;
    killResult_ = 0;
    makeResult_ = 0;
    wait_ = 0;
    resumeExist_ = 0;
    int resume = profile::SaveLoad::checkbank(3);
    if (g_trialMode != 0) {
        status_ = LOAD_DATACHECK;
        menuMode_ = 4;
        status::g_Game.setTrialPlayTime(0);
    } else if (resume == 1) {
        resumeExist_ = 1;
    }
    deleteWaitFlag_ = 0;
    deleteWaitCounter_ = 0;
}

void MaterielMenu_LOAD::menuExecute()
{
    if (resumeExist_ != 0) {
        MenuTemplate_materiel::MATERIEL_DIARY_MENU(&rootItem_, ROOT_RESUME_COUNT);
    } else {
        MenuTemplate_materiel::MATERIEL_DIARY_MENU(&rootItem_, ROOT_COUNT);
    }
    MenuTemplate_materiel::MATERIEL_DIARY_LOAD(&dataItem_);
    MenuTemplate_materiel::MATERIEL_DIARY_RESUME(&resumeItem_);
}

void MaterielMenu_LOAD::menuDraw()
{
    int rootMessage[3] = { 0xf54cf, 0xf54d0, 0xf54d1 };
    int rootResumeMessage[4] = { 0xf54cf, 0xf54ce, 0xf54d0, 0xf54d1 };
    if (status_ == LOAD_MODESELECT) {
        if (resumeExist_ == 1) {
            drawMessageColumn(rootResumeMessage, ROOT_RESUME_COUNT, 0x18, 0x10);
            drawMenuFrame(8, 8, 0xa0, 0x48, -1, -1);
            rootItem_.drawActive();
        } else {
            drawMessageColumn(rootMessage, ROOT_COUNT, 0x18, 0x10);
            drawMenuFrame(8, 8, 0xa0, 0x38, -1, -1);
            rootItem_.drawActive();
        }
    }
    if (status_ == LOAD_DATASELECT) {
        int message = rootMessage[0];
        int flag = 1;
        if (menuMode_ == 1) {
            message = rootMessage[1];
            flag = 0;
        } else if (menuMode_ == 2) {
            message = rootMessage[2];
        }
        drawCenteredMessage(&message, 8, 0x38, 0xf0, 0x50);
        for (int i = 0; i < 3; i++) {
            switch (diary_[i].savetype_) {
                case profile::SAVETYPE_NEW:
                    drawJournalSlot(i, diary_[i].name_, 0, 1, diary_[i].town_, diary_[i].time_, 0x5a, flag);
                    break;
                case profile::SAVETYPE_INTERVAL:
                    drawJournalSlot(i, diary_[i].name_, diary_[i].clear_, diary_[i].level_, diary_[i].town_, diary_[i].time_, 0x5a, flag);
                    break;
                case profile::SAVETYPE_CHURCH:
                    drawJournalSlot(i, diary_[i].name_, diary_[i].clear_, diary_[i].level_, diary_[i].town_, diary_[i].time_, 0x5a, flag);
                    break;
                case profile::SAVETYPE_NONE:
                case profile::SAVETYPE_RESUME:
                default:
                    drawJournalSlot(i, diary_[i].name_, diary_[i].clear_, diary_[i].level_, -1, diary_[i].time_, 0x5a, flag);
                    break;
            }
        }
        drawMenuFrame(8, 0x38, 0xf0, 0x78, 0x50, -1);
        dataItem_.drawActive();
    }
    if (status_ == LOAD_IS_RESUME) {
        drawCenteredMessage(&rootResumeMessage[1], 8, 0x38, 0xf0, 0x50);
        drawResumeSlot(diary_[3].name_, diary_[3].clear_, diary_[3].level_, diary_[3].time_);
        drawMenuFrame(8, 0x38, 0xf0, 0x40, 0x50, -1);
        resumeItem_.drawActive();
    }
}

void MaterielMenu_LOAD::menuUpdate()
{
    if (wait_ > 0) {
        wait_--;
        return;
    }
    if (messageUpdate()) {
        return;
    }
    switch (status_) {
        case LOAD_MODESELECT:
            rootUpdate();
            break;
        case LOAD_DATACHECK: {
            bool result;
            if (g_trialMode != 0) {
                result = getTrialSaveData();
            } else {
                result = getSaveData();
            }
            if (result) {
                if (menuMode_ == 3) {
                    changeStatus(LOAD_IS_RESUME);
                    redraw_ = 1;
                    break;
                }
                changeStatus(LOAD_DATASELECT);
                activeDiaryNo_ = 0;
                redraw_ = 1;
            } else {
                gTownMenu_MESSAGE.openMessageForMENU();
                if (menuMode_ == 3) {
                    gTownMenu_MESSAGE.addMessageNOWAIT(*dq6::level::LoadMessage::getRecord(10));
                } else {
                    gTownMenu_MESSAGE.addMessageNOWAIT(*dq6::level::LoadMessage::getRecord(6));
                }
                gTownMenu_MESSAGE.addMessageWAITKEY();
                changeStatus(LOAD_ERROR);
            }
            break;
        }
        case LOAD_DATASELECT:
            dataSelectUpdate();
            break;
        case LOAD_WRITECHECK: {
            int result = profile::SaveLoad::isCardOK();
            if (result) {
                result = makeDiary();
            }
            if (result) {
                changeStatus(LOAD_END);
            } else {
                gTownMenu_MESSAGE.close();
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessageNOWAIT(*dq6::level::LoadMessage::getRecord(5));
                gTownMenu_MESSAGE.addMessageWAITKEY();
                changeStatus(LOAD_ERROR);
            }
            break;
        }
        case LOAD_DELETECHECK:
            if (gTownMenu_MESSAGE.isOpen() && gTownMenu_MESSAGE.isMessageWAITPROG()) {
                deleteResult_ = deleteDiary();
                changeStatus(LOAD_DELETEWAIT);
            }
            break;
        case LOAD_DELETEWAIT:
            if (deleteWaitFlag_) {
                deleteWaitCounter_--;
                if (deleteWaitCounter_ <= 0) {
                    deleteWaitFlag_ = 0;
                }
            } else if (deleteResult_) {
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessage(*dq6::level::LoadMessage::getRecord(16));
                messageCounter_++;
            } else {
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessageNOWAIT(*dq6::level::LoadMessage::getRecord(17));
                gTownMenu_MESSAGE.addMessageWAITKEY();
                changeStatus(LOAD_ERROR);
            }
            break;
        case LOAD_LOADCHECK:
            if (profile::SaveLoad::loadbank(activeDiaryNo_)) {
                changeStatus(LOAD_END);
            } else {
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessageNOWAIT(*dq6::level::LoadMessage::getRecord(6));
                gTownMenu_MESSAGE.addMessageWAITKEY();
                changeStatus(LOAD_ERROR);
            }
            break;
        case LOAD_ERROR:
            if (gTownMenu_MESSAGE.isOpen()) {
                gTownMenu_MESSAGE.isMessageWAITPROG();
            }
            break;
        case LOAD_END:
            close();
            break;
        case LOAD_IS_RESUME:
            resumeUpdate();
            break;
        case LOAD_RESUME:
            if (profile::SaveLoad::loadbank(3)) {
                changeStatus(LOAD_END);
            } else {
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessageNOWAIT(*dq6::level::LoadMessage::getRecord(10));
                gTownMenu_MESSAGE.addMessageWAITKEY();
                changeStatus(LOAD_ERROR);
            }
            break;
    }
}

bool MaterielMenu_LOAD::messageUpdate()
{
    if (!gTownMenu_MESSAGE.isOpen()) {
        return false;
    }
    int stat = gTownMenu_MESSAGE.stat_;
    switch (status_) {
        case LOAD_DATASELECT:
            switch (menuMode_) {
                case 0:
                    if (stat == MENUBASE_STAT_OK) {
                        gTownMenu_MESSAGE.close();
                        changeStatus(LOAD_NAMEEDIT);
                        redraw_ = 1;
                        dataItem_.ctype_ = menu::MenuItem::CURSORTYPE_ACTIVE;
                    } else if (stat == MENUBASE_STAT_CANCEL) {
                        gTownMenu_MESSAGE.close();
                        dataItem_.ctype_ = menu::MenuItem::CURSORTYPE_ACTIVE;
                    }
                    break;
                case 1:
                    if (stat == MENUBASE_STAT_OK) {
                        gTownMenu_MESSAGE.close();
                        changeStatus(LOAD_NAMEEDIT);
                        redraw_ = 1;
                        dataItem_.ctype_ = menu::MenuItem::CURSORTYPE_ACTIVE;
                    } else if (stat == MENUBASE_STAT_CANCEL) {
                        gTownMenu_MESSAGE.close();
                        dataItem_.ctype_ = menu::MenuItem::CURSORTYPE_ACTIVE;
                    }
                    break;
                case 2:
                    if (stat == MENUBASE_STAT_OK) {
                        gTownMenu_MESSAGE.close();
                        gTownMenu_MESSAGE.openMessageForMENU();
                        gTownMenu_MESSAGE.addMessageNOWAIT(*dq6::level::LoadMessage::getRecord(15));
                        gTownMenu_MESSAGE.addMessageWAITKEY();
                        changeStatus(LOAD_DELETECHECK);
                        deleteWaitFlag_ = 1;
                        deleteWaitCounter_ = 60;
                        dataItem_.ctype_ = menu::MenuItem::CURSORTYPE_ACTIVE;
                    } else if (stat == MENUBASE_STAT_CANCEL) {
                        gTownMenu_MESSAGE.close();
                        dataItem_.ctype_ = menu::MenuItem::CURSORTYPE_ACTIVE;
                    }
                    break;
            }
            break;
        case LOAD_DELETECHECK:
        case LOAD_DELETEWAIT:
            if (messageCounter_ > 0) {
                if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
                    redraw_ = 1;
                    gTownMenu_MESSAGE.close();
                    changeStatus(LOAD_MODESELECT);
                }
            } else {
                return false;
            }
            break;
        case LOAD_WRITECHECK:
        case LOAD_LOADCHECK:
            if (messageCounter_ > 0) {
                if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
                    redraw_ = 1;
                    gTownMenu_MESSAGE.close();
                    changeStatus(LOAD_MODESELECT);
                }
            } else if (gTownMenu_MESSAGE.isMessageWAITPROG()) {
                gTownMenu_MESSAGE.close();
                return false;
            }
            break;
        case LOAD_ERROR:
            if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
                gTownMenu_MESSAGE.close();
            }
            return false;
        case LOAD_END:
            closeMessage();
            break;
    }
    return true;
}

void MaterielMenu_LOAD::rootUpdate()
{
    rootItem_.execInput();
    switch (rootItem_.result_) {
        case menu::MenuItem::MENUITEM_RESULT_OK:
            rootItem_.result_ = 0;
            rootItem_.lastresult_ = 0;
            dataItem_.active_ = 0;
            if (!profile::SaveLoad::isCardOK()) {
                stat_ = MENUBASE_STAT_OK;
                changeStatus(LOAD_END);
            } else {
                changeStatus(LOAD_DATACHECK);
            }
            break;
        case menu::MenuItem::MENUITEM_RESULT_CANCEL:
            rootItem_.result_ = 0;
            rootItem_.lastresult_ = 0;
            break;
        case menu::MenuItem::MENUITEM_RESULT_UP:
            if (resumeExist_ != 0) {
                rootItem_.active_ = 3;
            } else {
                rootItem_.active_ = 2;
            }
            break;
        case menu::MenuItem::MENUITEM_RESULT_DOWN:
            rootItem_.active_ = 0;
            break;
    }
    if (rootItem_.result_ != 0) {
        if (resumeExist_ != 0) {
            int active = rootItem_.active_;
            if (active == 0) {
                menuMode_ = 0;
            } else if (active == 1) {
                menuMode_ = 3;
            } else if (active == 2) {
                menuMode_ = 1;
            } else if (active == 3) {
                menuMode_ = 2;
            }
        } else {
            int active = rootItem_.active_;
            if (active == 0) {
                menuMode_ = 0;
            } else if (active == 1) {
                menuMode_ = 1;
            } else if (active == 2) {
                menuMode_ = 2;
            }
        }
    }
}

void MaterielMenu_LOAD::resumeUpdate()
{
    resumeItem_.execInput();
    if (resumeItem_.result_ == menu::MenuItem::MENUITEM_RESULT_OK) {
        changeStatus(LOAD_RESUME);
        wait_ = 2;
        redraw_ = 1;
    } else if (resumeItem_.result_ == menu::MenuItem::MENUITEM_RESULT_CANCEL || resumeItem_.result_ == menu::MenuItem::MENUITEM_RESULT_SUPERCANCEL) {
        changeStatus(LOAD_MODESELECT);
        redraw_ = 1;
    }
    resumeItem_.result_ = 0;
    resumeItem_.lastresult_ = 0;
}

void MaterielMenu_LOAD::dataSelectUpdate()
{
    dataItem_.execInput();
    switch (dataItem_.result_) {
        case menu::MenuItem::MENUITEM_RESULT_OK: {
            dataItem_.result_ = 0;
            dataItem_.lastresult_ = 0;
            int active = dataItem_.active_;
            activeDiaryNo_ = active;
            switch (menuMode_) {
                case 0:
                    if (diary_[active].name_ == 0) {
                        gTownMenu_MESSAGE.openMessageForMENU();
                        gTownMenu_MESSAGE.addMessage(*dq6::level::LoadMessage::getRecord(3));
                        gTownMenu_MESSAGE.setYesNo();
                        dataItem_.ctype_ = 6;
                    } else {
                        changeStatus(LOAD_LOADCHECK);
                        wait_ = 2;
                    }
                    break;
                case 1:
                    if (diary_[active].name_ != 0) {
                        gTownMenu_MESSAGE.openMessageForMENU();
                        gTownMenu_MESSAGE.addMessage(*dq6::level::LoadMessage::getRecord(11));
                        gTownMenu_MESSAGE.setYesNo();
                        dataItem_.ctype_ = 6;
                    } else {
                        changeStatus(LOAD_NAMEEDIT);
                    }
                    break;
                case 2:
                    if (diary_[active].name_ != 0) {
                        gTownMenu_MESSAGE.openMessageForMENU();
                        profile::SaveLoad::setCatalogMacro(&catalogview_[activeDiaryNo_]);
                        profile::CatalogView* view = &catalogview_[activeDiaryNo_];
                        if (view->clear_ != 0) {
                            gTownMenu_MESSAGE.addMessage(*dq6::level::LoadMessage::getRecord(14));
                        } else if (view->savetype_ == profile::SAVETYPE_NEW) {
                            gTownMenu_MESSAGE.addMessage(*dq6::level::LoadMessage::getRecord(12));
                        } else {
                            gTownMenu_MESSAGE.addMessage(*dq6::level::LoadMessage::getRecord(13));
                        }
                        gTownMenu_MESSAGE.setYesNo(1);
                        dataItem_.ctype_ = 6;
                    }
                    break;
                case 4: {
                    int trialEvent[3] = { 1, 0x42, 0x5e };
                    dq6::level::EventList::setup();
                    int count = dq6::level::EventList::binary_.record_;
                    int town = 0;
                    int chapter = 0;
                    for (int i = 0; i < count; i++) {
                        if (trialEvent[activeDiaryNo_] == dq6::level::EventList::getRecord(i)->index) {
                            town = dq6::level::EventList::getRecord(i)->mapNameId;
                            chapter = (char)(dq6::level::EventList::getRecord(i)->byte_A2 & 0xf);
                            break;
                        }
                    }
                    dq6::level::EventList::cleanup();
                    g_Global.initialize();
                    status::g_Story.chapter_ = chapter + 1;
                    status::Status::setFlagShopIndex(trialEvent[activeDiaryNo_]);
                    g_FlagShopStarted = 1;
                    status::Status::setFlagShopExec();
                    g_Global.startTown(town);
                    changeStatus(LOAD_END);
                    break;
                }
            }
            redraw_ = 1;
            break;
        }
        case menu::MenuItem::MENUITEM_RESULT_CANCEL:
            if (g_trialMode == 1) {
                break;
            }
            dataItem_.result_ = 0;
            dataItem_.lastresult_ = 0;
            changeStatus(LOAD_MODESELECT);
            redraw_ = 1;
            break;
        case menu::MenuItem::MENUITEM_RESULT_CHANGE:
            activeDiaryNo_ = dataItem_.active_;
            break;
    }
}

bool MaterielMenu_LOAD::getSaveData()
{
    catalogview_ = profile::SaveLoad::getCatalogView();
    firstDiary_ = profile::SaveLoad::getCatalogRecent();
    freeDiary_ = 3;
    profile::CatalogView* view = catalogview_;
    DiaryInfo* diary = diary_;
    int useFlag[3] = { 0, 0, 0 };
    int i;
    for (int k = 0; k < 3; k++) {
        useFlag[k] = 0;
    }
    int* use = useFlag;
    for (i = 0; i < 3; i++, view++, diary++, use++) {
        *use = view->useFlag_;
        if (*use != 0) {
            diary->name_ = view->name_;
            diary->clear_ = view->clear_;
            diary->level_ = view->level_;
            diary->town_ = view->town_;
            diary->time_ = view->time_;
            diary->savetype_ = view->savetype_;
        } else {
            if (freeDiary_ > i) {
                freeDiary_ = i;
            }
            diary->name_ = 0;
            diary->clear_ = 0;
            diary->level_ = 0;
            diary->town_ = 0;
            diary->time_ = 0;
            diary->savetype_ = 0;
        }
    }
    diary_[3].name_ = view->name_;
    diary_[3].clear_ = view->clear_;
    diary_[3].level_ = view->level_;
    diary_[3].time_ = view->time_;
    if (freeDiary_ == 3) {
        freeDiary_ = 0;
    }
    if (useFlag[firstDiary_] == 0) {
        firstDiary_ = 0;
        for (int k = 0; k < 3; k++) {
            if (useFlag[k] != 0) {
                firstDiary_ = k;
                break;
            }
        }
    }
    dataItem_.active_ = firstDiary_;
    if (menuMode_ == 1) {
        dataItem_.active_ = freeDiary_;
    }
    return true;
}

bool MaterielMenu_LOAD::getTrialSaveData()
{
    char name[0x200];
    catalogview_ = 0;
    firstDiary_ = 0;
    freeDiary_ = 3;
    TextAPI::extractText(name, sizeof(name), 0x50000000, 1);
    int useFlag[3] = { 0, 0, 0 };
    int i;
    for (int k = 0; k < 3; k++) {
        useFlag[k] = 0;
    }
    diary_[0].level_ = 1;
    diary_[0].town_ = 0xf55f5;
    diary_[0].time_ = 0;
    diary_[0].savetype_ = 1;
    diary_[1].level_ = 0x15;
    diary_[1].town_ = 0xf55cd;
    diary_[1].time_ = 0;
    diary_[1].savetype_ = 1;
    diary_[2].level_ = 0x1b;
    diary_[2].town_ = 0xf55d0;
    diary_[2].time_ = 0;
    diary_[2].savetype_ = 1;
    for (i = 0; i < 3; i++) {
        useFlag[i] = 1;
        diary_[i].clear_ = 0;
        diary_[i].name_ = name;
    }
    if (freeDiary_ == 3) {
        freeDiary_ = 0;
    }
    firstDiary_ = 0;
    dataItem_.active_ = firstDiary_;
    if (menuMode_ == 1) {
        dataItem_.active_ = freeDiary_;
    }
    return true;
}

bool MaterielMenu_LOAD::deleteDiary()
{
    return profile::SaveLoad::killbank(activeDiaryNo_);
}

int MaterielMenu_LOAD::makeDiary()
{
    status::g_Party.setNormalMode();
    status::Status::setEventParty(1);
    status::g_Game.setPlayTime(0);
    status::g_Game.resetUniqueID();
    g_Global.startFirstTown();
    return profile::SaveLoad::savebank(activeDiaryNo_, profile::SAVETYPE_NEW);
}

void MaterielMenu_LOAD::changeStatus(LOAD_STATUS status)
{
    if (status == LOAD_NAMEEDIT) {
        close();
        gMaterielMenu_LoadName.open();
    }
    status_ = status;
    messageCounter_ = 0;
}

void MaterielMenu_LOAD::closeMessage()
{
    int stat = gTownMenu_MESSAGE.stat_;
    redraw_ = 1;
    if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
        gTownMenu_MESSAGE.close();
    }
}
