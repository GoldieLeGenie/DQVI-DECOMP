#include "main/window/ShoplistControl.hpp"
#include "main/menu/TownShopMenu.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/GlobalSystem.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/util/PartUtility.hpp"
#include "ov019/commonmenu/CommonMenu_Dummy.hpp"

window::ShoplistControl window::gShoplistControl;

#pragma thumb on

window::ShoplistControl::ShoplistControl()
{
    state_ = LIST_END;
    listEnd_ = 1;
    page_ = 0;
    imageMap_ = NULL;
}

void window::ShoplistControl::setup()
{
    state_ = LIST_WAIT_OPEN;
    listEnd_ = 0;
    if (gGlobalSystem.isCurrentPart(5) == true) {
        BillboardCharacter::setAllCharaAnim(0);
    } else if (gGlobalSystem.isCurrentPart(7) == true) {
        SpriteCharacter::setAllCharaAnim(0);
    }
    cmn::GameManager::getSingleton().playerManager_->setLock(true);
    openList();
}

void window::ShoplistControl::execute()
{
    switch (state_) {
    case LIST_WAIT_OPEN:
        if (imageMap_->isOpen() == true) {
            state_ = LIST_VIEWING;
        }
        break;
    case LIST_VIEWING:
        if (dss::g_Pad.edge() & 0x800) {
            if (!gTownShopMenu.nextPage()) {
                closeList();
                state_ = LIST_WAIT_CLOSE;
                page_ = 0;
            }
        } else if ((dss::g_Pad.edge() & 1) || (dss::g_Pad.edge() & 2)) {
            closeList();
            state_ = LIST_WAIT_CLOSE;
        }
        break;
    case LIST_WAIT_CLOSE:
        if (imageMap_->isClose() == true) {
            gTownMenu_MapInfo.setMapInfo(0);
            state_ = LIST_CLOSED;
        }
        break;
    case LIST_CLOSED:
        if (utl::PartUtility::isTownPart() == true) {
            BillboardCharacter::setAllCharaAnim(1);
        } else if (utl::PartUtility::isFieldPart() == true) {
            SpriteCharacter::setAllCharaAnim(1);
        }
        cmn::GameManager::getSingleton().playerManager_->setLock(false);
        state_ = LIST_END;
        listEnd_ = 1;
        break;
    case LIST_END:
        break;
    }
}

void window::ShoplistControl::openList()
{
    gTownMenu_MapInfo.setMapInfo(2);
    for (int i = 0; i < 8; i++) {
        if (gTownShopMenu.setPage(i) == true) {
            imageMap_->open();
            gTownShopMenu.open();
            return;
        }
    }
}

void window::ShoplistControl::closeList()
{
    imageMap_->close();
    gTownMenu_MapInfo.setMapInfo(0);
    gTownShopMenu.close();
    state_ = LIST_WAIT_CLOSE;
    page_ = 0;
}

window::ShoplistControl::~ShoplistControl()
{
}
