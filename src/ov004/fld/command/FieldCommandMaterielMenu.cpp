#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/window/MenuStateControl.hpp"

int fld::FieldCommandMaterielMenu::isExec()
{
    if (window::gMenuStateControl.state_ == 0) {
        window::gMenuStateControl.setup();
        return true;
    }
    return false;
}

void fld::FieldCommandMaterielMenu::exec()
{
    CommandObjectDefineFieldSystem::setMateriel();
}

int fld::FieldCommandMaterielMenu::isEnd()
{
    return window::gMenuStateControl.menuEnd_;
}
