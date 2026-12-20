#include "ov001/town/TownSystem.hpp"
#include "main/window/MenuStateControl.hpp"

#pragma thumb on

twn::TownSystemMenu::TownSystemMenu()
{
}

twn::TownSystemMenu::~TownSystemMenu()
{
}

void twn::TownSystemMenu::initialize()
{
}

void twn::TownSystemMenu::terminate()
{
}

void twn::TownSystemMenu::execute()
{
    window::gMenuStateControl.execute();
}

void twn::TownSystemMenu::draw()
{
}
