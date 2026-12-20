#include "ov004/fld/FieldSystem.hpp"
#include "main/cmn/ShopPictureDraw.hpp"

#pragma thumb on

void fld::FieldSystemShopDraw::initialize()
{
}

void fld::FieldSystemShopDraw::terminate()
{
    cmn::ShopPictureDraw::getSingleton().cleanup();
}

void fld::FieldSystemShopDraw::execute()
{
    cmn::ShopPictureDraw::getSingleton().execute();
}

void fld::FieldSystemShopDraw::draw()
{
    cmn::ShopPictureDraw::getSingleton().draw();
}
