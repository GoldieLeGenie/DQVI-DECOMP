#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/cmn/ShopPictureDraw.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/window/MenuStateControl.hpp"
#include "ov004/fld/FieldImageMap.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldSystem.hpp"

fld::FieldCommandBookingMaterielMenu::FieldCommandBookingMaterielMenu()
{
    fadeCount_ = 0;
    oogoe_ = 0;
    areaMap_ = 1;
}

int fld::FieldCommandBookingMaterielMenu::isExec()
{
    int flag = status::g_MenuStatusWork.bookingFlag_;
    if (flag == 0) {
        return false;
    }
    oogoe_ = 0;
    areaMap_ = 1;
    switch (flag) {
    case 11:
        if (fadeCount_ == 0) {
            FieldPlayerManager& manager = FieldPlayerManager::getSingleton();
            manager.setLock(true);
            manager.charaColl_ = 0;
            BillboardCharacter::setAllCharaAnim(0);
            fadeCount_++;
        }
        if (g_GlobalSpriteFade.count_ == g_GlobalSpriteFade.frames_) {
            window::gMenuStateControl.setupMaterielMenu(1);
        }
        break;
    case 12:
        window::gMenuStateControl.setupMaterielMenu(0x22);
        break;
    case 4:
        areaMap_ = 0;
        window::gMenuStateControl.setupMaterielMenu(0x1f);
        break;
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        oogoe_ = 1;
        areaMap_ = 0;
        if (execOogoe(flag) == false) {
            return true;
        }
        break;
    }
    status::g_MenuStatusWork.bookingFlag_ = 1;
    window::gMenuStateControl.setup();
    return true;
}

void fld::FieldCommandBookingMaterielMenu::exec()
{
    CommandObjectDefineFieldSystem::setReturnMaterielMenu();
}

int fld::FieldCommandBookingMaterielMenu::isEnd()
{
    if (oogoe_ == 1) {
        return true;
    }
    if (window::gMenuStateControl.menuEnd_ == 1) {
        if (status::g_MenuStatusWork.eventMenuFlags_[3] == 1) {
            status::g_MenuStatusWork.eventMenuFlags_[3] = 0;
            return true;
        }
        if (areaMap_ == 1) {
            return FieldSystem::getSingleton()->getWorldMapSystem().isAreaMapClose();
        }
        bool unloaded = cmn::ShopPictureDraw::getSingleton().sprite_.isLoaded() == false;
        if (unloaded == true) {
            cmn::ShopPictureDraw::getSingleton().cleanup();
            FieldSystem::getSingleton()->getImageMap().map2d_ = 0;
            areaMap_ = 1;
        }
    }
    return false;
}

bool fld::FieldCommandBookingMaterielMenu::execOogoe(int flag)
{
    if (cmn::ShopPictureDraw::getSingleton().state_ != 1) {
        return false;
    }
    int index = 0;
    int type = -1;
    oogoe_ = 0;
    switch (flag) {
    case 13:
        index = dq6::level::g_LevelDataUtility.searchShopDataIndex(status::g_MenuStatusWork.entry_[4].value);
        if (status::g_MenuStatusWork.entry_[4].count == 1) {
            type = 7;
        } else {
            type = 0;
        }
        status::g_MenuStatusWork.extraInnType_ = 2;
        break;
    case 14:
        index = dq6::level::g_LevelDataUtility.searchShopDataIndex(status::g_MenuStatusWork.entry_[5].value);
        if (status::g_MenuStatusWork.entry_[5].count == 1) {
            type = 8;
        } else {
            type = 1;
        }
        break;
    case 15:
        index = dq6::level::g_LevelDataUtility.searchShopDataIndex(status::g_MenuStatusWork.entry_[0].value);
        if (status::g_MenuStatusWork.entry_[0].count == 1) {
            type = 9;
        } else {
            type = 2;
        }
        break;
    case 16:
        index = dq6::level::g_LevelDataUtility.searchShopDataIndex(status::g_MenuStatusWork.entry_[1].value);
        if (status::g_MenuStatusWork.entry_[1].count == 1) {
            type = 10;
        } else {
            type = 3;
        }
        break;
    case 17:
        index = dq6::level::g_LevelDataUtility.searchShopDataIndex(status::g_MenuStatusWork.entry_[2].value);
        if (status::g_MenuStatusWork.entry_[2].count == 1) {
            type = 11;
        } else {
            type = 4;
        }
        break;
    case 18:
        index = dq6::level::g_LevelDataUtility.searchShopDataIndex(status::g_MenuStatusWork.entry_[3].value);
        if (status::g_MenuStatusWork.entry_[3].count == 1) {
            type = 12;
        } else {
            type = 5;
        }
        break;
    }
    status::g_StageAttribute.shopDataIndex_ = index;
    window::gMenuStateControl.setupMaterielMenu(type);
    return true;
}
