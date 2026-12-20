#include "ov001/town/command/TownCommandCurseSpotLight.hpp"
#include "ov001/town/shop/TownCurseSpotLight.hpp"
#include "ov001/town/TownFurniture.hpp"
#include "main/town/TownCommandEncount.hpp"
#include "main/object/BillboardCharacter.hpp"

#pragma thumb on

int twn::TownCommandCurseSpotLight::isExec()
{
    if (TownCurseSpotLight::getSingleton().isEnd_ == false) {
        BillboardCharacter::setAllCharaAnim(false);
        return true;
    }
    if (!TownFurnitureManager::getSingleton()->isEndTwinkle()) {
        return true;
    }
    return false;
}

void twn::TownCommandCurseSpotLight::exec()
{
    CommandObjectDefineTownSystem::setSpotLight();
}

int twn::TownCommandCurseSpotLight::isEnd()
{
    return true;
}
