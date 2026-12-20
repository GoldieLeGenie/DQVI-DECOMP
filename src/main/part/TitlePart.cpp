#include "main/part/TitlePart.hpp"

TitlePart g_TitlePart;

THUMB void TitlePart::initialize()
{
    setupVram(0x80000, 0x4000);
}

THUMB void TitlePart::terminate()
{
}

THUMB void TitlePart::onExecutePart()
{
}

THUMB void TitlePart::onDrawPart()
{
}

THUMB void TitlePart::onWindowPart()
{
}

THUMB void TitlePart::onDebugPart()
{
}
