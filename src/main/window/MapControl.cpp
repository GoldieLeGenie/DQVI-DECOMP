#include "main/window/MapControl.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/util/PartUtility.hpp"
#include "ov019/commonmenu/CommonMenu_Dummy.hpp"

window::MapControl window::gMapControl;

#pragma thumb on

window::MapControl::MapControl()
{
    state_ = TOWNMAP_WAIT_MOVE;
    mapEnd_ = 1;
    imageMap_ = NULL;
    count_ = 0;
}

void window::MapControl::setup()
{
    state_ = TOWNMAP_WAIT_MOVE;
    mapEnd_ = 0;
    count_ = 0;
    playerLock(true);
}

void window::MapControl::execute()
{
    switch (state_) {
    case TOWNMAP_WAIT_MOVE:
        if (++count_ > 2) {
            if (imageMap_->open() == 0) {
                playerLock(false);
                state_ = TOWNMAP_END;
                mapEnd_ = 1;
            } else {
                gTownMenu_MapInfo.setMapInfo(1);
                state_ = TOWNMAP_WAIT_OPEN;
            }
        }
        break;
    case TOWNMAP_WAIT_OPEN:
        if (imageMap_->isOpen() == true) {
            state_ = TOWNMAP_VIEWING;
        }
        break;
    case TOWNMAP_VIEWING:
        break;
    case TOWNMAP_WAIT_CLOSE:
        if (imageMap_->isClose() == true) {
            playerLock(false);
            state_ = TOWNMAP_END;
            mapEnd_ = 1;
        }
        break;
    case TOWNMAP_END:
        break;
    }
}

void window::MapControl::closeMap()
{
    imageMap_->close();
    gTownMenu_MapInfo.setMapInfo(0);
    state_ = TOWNMAP_WAIT_CLOSE;
}

void window::MapControl::playerLock(bool flag)
{
    if (utl::PartUtility::isTownPart() == true) {
        BillboardCharacter::setAllCharaAnim(flag == false ? true : false);
    } else if (utl::PartUtility::isFieldPart() == true) {
        SpriteCharacter::setAllCharaAnim(flag == false ? true : false);
    }
    cmn::GameManager::getSingleton().playerManager_->setLock(flag);
}

window::MapControl::~MapControl()
{
}
