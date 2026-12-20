#include "ov004/fld/FieldSystem.hpp"
#include "main/window/MessageControl.hpp"

#pragma thumb on

void fld::FieldSystemMessage::initialize()
{
}

void fld::FieldSystemMessage::terminate()
{
}

void fld::FieldSystemMessage::execute()
{
    window::gMessageControl.execute();
}

void fld::FieldSystemMessage::draw()
{
}
