#include "ov001/town/TownSystem.hpp"
#include "main/cmn/ShopPictureDraw.hpp"

#pragma thumb on

void twn::TownSystemShopDraw::initialize()
{
}

void twn::TownSystemShopDraw::terminate()
{
    cmn::ShopPictureDraw::getSingleton().cleanup();
}

void twn::TownSystemShopDraw::execute()
{
    cmn::ShopPictureDraw::getSingleton().execute();
}

void twn::TownSystemShopDraw::draw()
{
    cmn::ShopPictureDraw::getSingleton().draw();
}
