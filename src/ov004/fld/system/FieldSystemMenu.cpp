#include "ov004/fld/FieldSystem.hpp"
#include "main/cmn/ShopPictureDraw.hpp"
#include "main/window/MenuStateControl.hpp"

#pragma thumb on

fld::FieldSystemMenu::FieldSystemMenu()
{
}

fld::FieldSystemMenu::~FieldSystemMenu()
{
}

void fld::FieldSystemMenu::initialize()
{
}

void fld::FieldSystemMenu::terminate()
{
    cmn::ShopPictureDraw::getSingleton().cleanup();
}

void fld::FieldSystemMenu::execute()
{
    window::gMenuStateControl.execute();
}

void fld::FieldSystemMenu::draw()
{
    cmn::ShopPictureDraw::getSingleton().draw();
}
