#include "main/menu/MenuAPI.hpp"
#include "ov005/fld/FieldWindowSystem.hpp"
#include "main/window/MessageControl.hpp"

THUMB fld::FieldWindowSystem::FieldWindowSystem()
{
}

THUMB fld::FieldWindowSystem* fld::FieldWindowSystem::getSingleton()
{
    static FieldWindowSystem townWindowSystem;
    return &townWindowSystem;
}

THUMB void fld::FieldWindowSystem::initialize()
{
    message_open_ = 0;
}

THUMB void fld::FieldWindowSystem::terminate()
{
}

THUMB void fld::FieldWindowSystem::execute()
{
}

THUMB void fld::FieldWindowSystem::draw()
{
}

THUMB void fld::FieldWindowSystem::openMessage(int index, int count)
{
    message_open_ = 1;
    MenuAPI::openMessage(index, count);
}

THUMB void fld::FieldWindowSystem::addCommonMessage(int index)
{
    MenuAPI::addCommonMessage(index);
}

THUMB void fld::FieldWindowSystem::openCommonMessage()
{
    message_open_ = 1;
    MenuAPI::openCommonMessage();
}
