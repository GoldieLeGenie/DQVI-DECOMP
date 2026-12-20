#include "ov001/town/TownSystem.hpp"
#include "ov001/town/TownImageShoplist.hpp"
#include "main/window/ShoplistControl.hpp"

#pragma thumb on

twn::TownSystemDrawShopList::TownSystemDrawShopList()
{
}

twn::TownSystemDrawShopList::~TownSystemDrawShopList()
{
}

void twn::TownSystemDrawShopList::initialize()
{
    window::gShoplistControl.imageMap_ = TownImageShoplist::getSingleton();
}

void twn::TownSystemDrawShopList::terminate()
{
    TownImageShoplist::getSingleton()->cleanup();
}

void twn::TownSystemDrawShopList::execute()
{
    window::gShoplistControl.execute();
    TownImageShoplist::getSingleton()->execute();
}

void twn::TownSystemDrawShopList::draw()
{
    TownImageShoplist::getSingleton()->draw();
}
