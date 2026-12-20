#include "main/util/PartUtility.hpp"
#include "main/global/GlobalSystem.hpp"

THUMB int utl::PartUtility::isTownPart()
{
    if (gGlobalSystem.isCurrentPart(5)) {
        return true;
    }
    if (gGlobalSystem.isCurrentPart(12)) {
        return true;
    }
    return false;
}

THUMB bool utl::PartUtility::isFieldPart()
{
    if (gGlobalSystem.isCurrentPart(7)) {
        return true;
    }
    return false;
}

THUMB bool utl::PartUtility::isBattlePart()
{
    if (gGlobalSystem.isCurrentPart(6)) {
        return true;
    }
    if (gGlobalSystem.isCurrentPart(13)) {
        return true;
    }
    return false;
}
