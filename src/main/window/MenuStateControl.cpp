#include "main/window/MenuStateControl.hpp"
#include "main/cmn/CommonParticleEmitter.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/cmn/ShopPictureDraw.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/MenuOverlay.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov005/fld/FieldStage.hpp"
#include "ov019/townmenu/TownMenu_ROOT.hpp"

// town menu pages opened directly by openMenu (overlay 11)
extern menu::MenuBase gTownMenu_MAGIC_ROOT;
extern menu::MenuBase gTownMenuItemSelectChara;
extern menu::MenuBase gTownMenuItemCharaSelect;
extern menu::MenuBase gTownMenu_PARTY_TALK;

// DQ VI FieldStage: the pause flag of the field data
struct FieldStagePauseView {
    char unused_0000[0x5f8c];
    int pause_;                                 // 0x5F8C
};

inline void cmn::CommonParticleEmitter::pause(bool flag)
{
    stop_ = flag;
}

inline void fld::FieldStage::pause(int flag)
{
    ((FieldStagePauseView*)this)->pause_ = flag;
    cmn::CommonParticleEmitter::getSingleton()->pause(flag);
}

window::MenuStateControl window::gMenuStateControl;

#pragma thumb on

window::MenuStateControl::MenuStateControl()
{
    state_ = 8;
    menuEnd_ = 1;
    townMenu_ = 0;
    isMateriel_ = 0;
    menuType_ = -1;
    keepState_ = 0;
}

void window::MenuStateControl::setupTownMenu()
{
    isMateriel_ = 0;
    setup();
}

void window::MenuStateControl::setupMaterielMenu(int type)
{
    isMateriel_ = 1;
    state_ = 0;
    menuType_ = type;
    menuEnd_ = 0;
}

void window::MenuStateControl::setup()
{
    state_ = 1;
    menuEnd_ = 0;
    if (utl::PartUtility::isTownPart() == true) {
        twn::TownStageManager::getSingleton()->pause(1);
        if (keepState_ == 0) {
            animBack_ = BillboardCharacter::isAllAnimation();
            BillboardCharacter::setAllCharaAnim(false);
        }
    } else if (utl::PartUtility::isFieldPart() == true) {
        fld::FieldStage::getSingleton()->pause(1);
        if (keepState_ == 0) {
            animBack_ = SpriteCharacter::getAllCharaAnim();
            SpriteCharacter::setAllCharaAnim(0);
        }
    }
    if (keepState_ == 0) {
        cmn::GameManager::getSingleton().playerManager_->setLock(true);
    }
}

void window::MenuStateControl::execute()
{
    switch (state_) {
    case 0:
        break;
    case 1:
        MenuAPI::clearMenuAll();
        state_ = 2;
        if (isMateriel_ == 1) {
            loadWindowOverlay(4, 0);
            ov010_entry();
        }
        break;
    case 2:
        state_ = 3;
        break;
    case 3:
        state_ = 4;
        MenuAPI::changeMenuModeExtra();
        break;
    case 4:
        if (MenuAPI::isMenuModeExtra() == true) {
            if (isMateriel_ == 0) {
                openMenu();
            } else {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->openMaterielWindow(menuType_);
            }
            state_ = 5;
        }
        break;
    case 5:
        if (isMateriel_ == 0) {
            if (MenuAPI::isFinishMenu() == true) {
                MenuAPI::changeMenuModeNormal();
                state_ = 6;
            }
        } else if (MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielMenu_ == 1) {
            MenuAPI::changeMenuModeNormal();
            state_ = 6;
        }
        break;
    case 6:
        if (MenuAPI::isMenuModeNormal() == true) {
            state_ = 7;
        }
        break;
    case 7:
        if (utl::PartUtility::isTownPart() == true) {
            twn::TownStageManager::getSingleton()->pause(0);
            if (keepState_ == 0) {
                BillboardCharacter::setAllCharaAnim(animBack_);
            }
        } else {
            fld::FieldStage::getSingleton()->pause(0);
            if (keepState_ == 0) {
                SpriteCharacter::setAllCharaAnim(animBack_);
            }
        }
        if (keepState_ == 0) {
            cmn::GameManager::getSingleton().playerManager_->setLock(false);
        }
        if (isMateriel_ == 1) {
            if (cmn::ShopPictureDraw::getSingleton().state_ == 1 && status::g_MenuStatusWork.eventMenuFlags_[3] == 0) {
                cmn::ShopPictureDraw::getSingleton().state_ = 2;
            }
            loadWindowOverlay(1, 0);
            ov010_entry();
        }
        keepState_ = 0;
        state_ = 8;
        menuEnd_ = 1;
        break;
    case 8:
        break;
    }
}

void window::MenuStateControl::openMenu()
{
    MenuAPI::openTownMenu();
    switch (townMenu_) {
    case 0:
        if (utl::PartUtility::isTownPart() == true || utl::PartUtility::isFieldPart() == true) {
            SoundManager::playSe(0x12c, 0);
        }
        break;
    case 1:
        gTownMenu_ROOT.close();
        gTownMenu_MAGIC_ROOT.open();
        break;
    case 2:
        gTownMenu_ROOT.close();
        gTownMenuItemSelectChara.open();
        break;
    case 3:
        gTownMenu_ROOT.close();
        gTownMenuItemCharaSelect.open();
        break;
    case 4:
        gTownMenu_ROOT.close();
        gTownMenu_PARTY_TALK.open();
        break;
    }
    townMenu_ = 0;
}

window::MenuStateControl::~MenuStateControl()
{
}
