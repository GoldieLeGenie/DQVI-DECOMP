#pragma ipa file
#include "ov004/fld/FieldImageMap.hpp"
#include "main/cmn/ShopPictureDraw.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/global/Global.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on

fld::FieldImageMap::FieldImageMap()
{
    unused_788 = 0;
    frame_ = 0;
    map2d_ = 0;
}

fld::FieldImageMap::~FieldImageMap()
{
}

void fld::FieldImageMap::setup(Render* render)
{
    render_ = render;
    switch (g_Global.getFieldType()) {
    case 0:
    case 4:
        worldMap_ = &smallMap_;
        int index;
        if (g_AreaFlag.check(0x268)) {
            index = 'e';
        } else if (g_AreaFlag.check(0x200)) {
            index = 'd';
        } else if (g_AreaFlag.check(0x16d)) {
            index = 'c';
        } else if (g_AreaFlag.check(0xf1)) {
            index = 'b';
        } else {
            index = 'a';
        }
        dss::sprintf_s(mapPath_, sizeof(mapPath_), "data/field/2d/dq6ds_uwmap1%c.tex", index);
        dss::sprintf_s(veilPath_, sizeof(veilPath_), "data/field/2d/dq6ds_uwmap1msk.tex");
        break;
    case 1:
    case 2:
        worldMap_ = &smallMap_;
        dss::sprintf_s(mapPath_, sizeof(mapPath_), "data/field/2d/dq6ds_dwmap1a.tex");
        dss::sprintf_s(veilPath_, sizeof(veilPath_), "data/field/2d/dq6ds_dwmap1msk.tex");
        break;
    case 3:
        worldMap_ = &regionMap_;
        dss::sprintf_s(mapPath_, sizeof(mapPath_), "data/field/2d/dq6ds_mwmap1a.tex");
        dss::sprintf_s(veilPath_, sizeof(veilPath_), "data/field/2d/dq6ds_mwmap1msk.tex");
        break;
    }
    worldMap_->setup(mapPath_, veilPath_, g_Global.getFieldType());
    map2d_ = 2;
}

void fld::FieldImageMap::cleanup()
{
    worldMap_->cleanup();
    largeMap_.cleanup();
    render_ = NULL;
}

void fld::FieldImageMap::execute()
{
    switch (map2d_) {
    case 2:
        frame_ = 0x1f;
        worldMap_->playerMapPosition();
        worldMap_->setAlpha(frame_);
        break;
    case 3:
        if (--frame_ < 0) {
            worldMap_->cleanup();
            map2d_ = 4;
            frame_ = 0;
        }
        worldMap_->playerMapPosition();
        worldMap_->setAlpha(frame_);
        break;
    case 4:
        if (getDisplayFrame() & 1) {
            return;
        }
        map2d_ = 5;
        largeMap_.setup(render_);
        largeMap_.setup(g_Global.getFieldType());
        break;
    case 5:
        if (++frame_ >= 0x1f) {
            map2d_ = 7;
            frame_ = 0x1f;
        }
        largeMap_.setAlpha(frame_);
        break;
    case 6:
        break;
    case 7:
        frame_ = 0x1f;
        largeMap_.setAlpha(frame_);
        largeMap_.updatePlayerMarker();
        break;
    case 8:
        if (--frame_ < 0) {
            largeMap_.cleanup();
            map2d_ = 0;
            frame_ = 0;
        }
        largeMap_.setAlpha(frame_);
        break;
    case 0:
        if (getDisplayFrame() & 1) {
            return;
        }
        worldMap_->setup(mapPath_, veilPath_, g_Global.getFieldType());
        map2d_ = 1;
        break;
    case 1:
        if (++frame_ >= 0x1f) {
            map2d_ = 2;
            frame_ = 0x1f;
        }
        worldMap_->playerMapPosition();
        worldMap_->setAlpha(frame_);
        break;
    case 9:
        if (--frame_ < 0) {
            worldMap_->cleanup();
            map2d_ = 10;
            frame_ = 0;
            int picture = 0;
            if (status::g_MenuStatusWork.bookingFlag_ == 0xd) {
                picture = 1;
            } else if (status::g_MenuStatusWork.bookingFlag_ == 0xe) {
                picture = 2;
            }
            cmn::ShopPictureDraw::getSingleton().setup((cmn::ShopPictureDraw::DRAW_PICTURE)picture);
        }
        worldMap_->playerMapPosition();
        worldMap_->setAlpha(frame_);
        break;
    case 10:
        if (cmn::ShopPictureDraw::getSingleton().state_ == cmn::ShopPictureDraw::STATE_SHOW) {
            map2d_ = 11;
        }
        break;
    case 11:
        break;
    case 12:
        break;
    }
}

void fld::FieldImageMap::draw()
{
    setupOrtho2DBackground();
    worldMap_->draw();
}

void fld::FieldImageMap::reload()
{
    worldMap_->clear();
    worldMap_->load();
}

void fld::FieldImageMap::closeLargeMap()
{
    map2d_ = 8;
}

void fld::FieldImageMap::closeSmallMap()
{
    map2d_ = 3;
}

int fld::FieldImageMap::open()
{
    closeSmallMap();
    return 1;
}

void fld::FieldImageMap::close()
{
    closeLargeMap();
}

bool fld::FieldImageMap::isOpen()
{
    return map2d_ == 7;
}

bool fld::FieldImageMap::isClose()
{
    return map2d_ == 2;
}

void fld::FieldImageMap::openShopMap()
{
    map2d_ = 9;
}
