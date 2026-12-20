#include "main/global/Global.hpp"

GlobalChangePart g_GlobalChangePart;

THUMB void GlobalChangePart::update()
{
    if (fadeEffector.isFadeEnd()) {
        gGlobalSystem.setNextPart(nextPart_);
        nextPart_ = 19;
    }
}

THUMB int GlobalChangePart::isEnd()
{
    if (nextPart_ == 19) {
        return true;
    }
    return false;
}

THUMB void GlobalChangePart::setNextPart(int part)
{
    nextPart_ = part;
}

THUMB void GlobalChangePart::draw()
{
}
