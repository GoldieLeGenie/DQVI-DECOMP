#pragma thumb on
#include "ov001/town/camera/ControlLookAtCharacter.hpp"
#include "ov001/town/TownCharacterManager.hpp"

void twn::ControlLookAtCharacter::setup(int no)
{
    no_ = no;
    index_ = 0;
}

void twn::ControlLookAtCharacter::execute(dss::DualCamera* camera)
{
    camera->m_camera0.setTarget(TownCharacterManager::getSingleton()->getPosition(index_));
}

void twn::ControlLookAtCharacter::cleanup()
{
    no_ = -1;
}
