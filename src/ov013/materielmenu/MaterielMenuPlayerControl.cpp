#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"

#pragma thumb on

menu::MaterielMenuPlayerControl::MaterielMenuPlayerControl()
{
    initialize();
}

menu::MaterielMenuPlayerControl::~MaterielMenuPlayerControl()
{
}

menu::MaterielMenuPlayerControl* menu::MaterielMenuPlayerControl::getSingleton()
{
    static MaterielMenuPlayerControl playerControl;
    return &playerControl;
}

void menu::MaterielMenuPlayerControl::initialize()
{
    setup();
    activeItemPage_ = 0;
    churchCommandNum_ = 0;
}
