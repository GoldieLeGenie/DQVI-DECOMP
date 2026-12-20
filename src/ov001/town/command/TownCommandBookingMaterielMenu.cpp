#include "ov001/town/command/TownCommandBookingMaterielMenu.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "main/town/TownCommandEncount.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/ShopPictureDraw.hpp"
#include "main/dss/GameSystemManager.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/window/MenuStateControl.hpp"

#pragma thumb on

twn::TownCommandBookingMaterielMenu::TownCommandBookingMaterielMenu()
{
    fadeCount_ = 0;
    fade_ = false;
}

int twn::TownCommandBookingMaterielMenu::isExec()
{
    int booking = status::g_MenuStatusWork.bookingFlag_;
    if (booking == 0) {
        return false;
    }
    switch (booking) {
    case 4:
        window::gMenuStateControl.setupMaterielMenu(0x1f);
        break;
    case 2:
        fade_ = true;
        if (fadeCount_ > 30) {
            fade_ = false;
            window::gMenuStateControl.setupMaterielMenu(0);
            fadeCount_ = 0;
            break;
        }
        fadeCount_++;
        return true;
    case 3:
        if (window::gMenuStateControl.menuEnd_ == 1) {
            cmn::g_BasicMapLink.setTownINN();
            status::g_MenuStatusWork.bookingFlag_ = 2;
        }
        return true;
    case 6:
        window::gMenuStateControl.setupMaterielMenu(0x13);
        break;
    case 7:
        window::gMenuStateControl.setupMaterielMenu(0x12);
        break;
    case 8:
        window::gMenuStateControl.setupMaterielMenu(0x1a);
        break;
    case 9:
        window::gMenuStateControl.setupMaterielMenu(0x11);
        break;
    case 10:
        window::gMenuStateControl.setupMaterielMenu(0x1b);
        break;
    case 11:
        if (fadeCount_ == 0) {
            TownPlayerManager::getSingleton().setLock(true);
            TownPlayerManager::getSingleton().charaColl_ = false;
            BillboardCharacter::setAllCharaAnim(false);
            fadeCount_++;
            fade_ = true;
            return true;
        }
        if (g_GlobalSpriteFade.count_ == g_GlobalSpriteFade.frames_) {
            fade_ = false;
            window::gMenuStateControl.setupMaterielMenu(1);
            break;
        }
        return true;
    case 12:
        window::gMenuStateControl.setupMaterielMenu(0x22);
        break;
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        fade_ = true;
        if (!execOogoe(booking)) {
            return true;
        }
        break;
    case 19:
        fade_ = true;
        if (fadeCount_ > 30) {
            fade_ = false;
            window::gMenuStateControl.setupMaterielMenu(0x2b);
            fadeCount_ = 0;
            break;
        }
        fadeCount_++;
        return true;
    }
    status::g_MenuStatusWork.bookingFlag_ = 1;
    window::gMenuStateControl.setup();
    return true;
}

void twn::TownCommandBookingMaterielMenu::exec()
{
    CommandObjectDefineTownSystem::setReturnMaterielMenu();
    if (fade_ == true) {
        args::GameSystemManager::getSingleton().setExclusion(5, false);
    }
}

int twn::TownCommandBookingMaterielMenu::isEnd()
{
    if (fade_ == true) {
        return true;
    }
    if (window::gMenuStateControl.menuEnd_ == 1) {
        if (status::g_MenuStatusWork.eventMenuFlags_[3] == 1) {
            status::g_MenuStatusWork.eventMenuFlags_[3] = 0;
            return true;
        }
        bool unloaded = !cmn::ShopPictureDraw::getSingleton().sprite_.isLoaded();
        if (unloaded == true) {
            cmn::ShopPictureDraw::getSingleton().cleanup();
            return true;
        }
    }
    return false;
}

bool twn::TownCommandBookingMaterielMenu::execOogoe(int booking)
{
    if (cmn::ShopPictureDraw::getSingleton().state_ != 1) {
        return false;
    }
    int index = 0;
    int menu = -1;
    fade_ = false;
    switch (booking) {
    case 13:
        index = dq6::level::g_LevelDataUtility.searchShopDataIndex(status::g_MenuStatusWork.entry_[0].value);
        menu = status::g_MenuStatusWork.entry_[4].count == 1 ? 7 : 0;
        status::g_MenuStatusWork.extraInnType_ = 2;
        break;
    case 14:
        index = dq6::level::g_LevelDataUtility.searchShopDataIndex(status::g_MenuStatusWork.entry_[0].value);
        menu = status::g_MenuStatusWork.entry_[5].count == 1 ? 8 : 1;
        break;
    case 15:
        index = dq6::level::g_LevelDataUtility.searchShopDataIndex(status::g_MenuStatusWork.entry_[0].value);
        menu = status::g_MenuStatusWork.entry_[0].count == 1 ? 9 : 2;
        break;
    case 16:
        index = dq6::level::g_LevelDataUtility.searchShopDataIndex(status::g_MenuStatusWork.entry_[1].value);
        menu = status::g_MenuStatusWork.entry_[1].count == 1 ? 10 : 3;
        break;
    case 17:
        index = dq6::level::g_LevelDataUtility.searchShopDataIndex(status::g_MenuStatusWork.entry_[2].value);
        menu = status::g_MenuStatusWork.entry_[2].count == 1 ? 11 : 4;
        break;
    case 18:
        index = dq6::level::g_LevelDataUtility.searchShopDataIndex(status::g_MenuStatusWork.entry_[3].value);
        menu = status::g_MenuStatusWork.entry_[3].count == 1 ? 12 : 5;
        break;
    }
    status::g_StageAttribute.shopDataIndex_ = index;
    window::gMenuStateControl.setupMaterielMenu(menu);
    return true;
}
