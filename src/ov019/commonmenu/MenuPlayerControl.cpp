#include "ov019/commonmenu/MenuPlayerControl.hpp"

THUMB menu::MenuPlayerControl::MenuPlayerControl()
{
    setup();
}

THUMB menu::MenuPlayerControl::~MenuPlayerControl()
{
}

THUMB void menu::MenuPlayerControl::setup()
{
    activeFukuro_ = 0;
    targetFukuro_ = 0;
    activeChara_ = 0;
    activeCharaPage_ = 0;
    activeItem_ = 0;
    targetChara_ = 0;
    activeMagic_ = 0;
    activeMagicPage_ = 0;
}
