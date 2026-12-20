#include "main/window/MessageControl.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/util/PartUtility.hpp"

window::MessageControl window::gMessageControl;

#pragma thumb on

window::MessageControl::MessageControl()
{
    initialize();
}

void window::MessageControl::initialize()
{
    state_ = END_MESSAGE;
    back_ = 0;
    messageEnd_ = 1;
}

void window::MessageControl::setup()
{
    state_ = MESSAGE;
    back_ = 0;
    messageEnd_ = 0;
    if (utl::PartUtility::isTownPart() == true) {
        back_ = BillboardCharacter::allAnimLock;
        BillboardCharacter::allAnimLock = 1;
    } else if (utl::PartUtility::isFieldPart() == true) {
        back_ = SpriteCharacter::getAllCharaAnim();
        SpriteCharacter::setAllCharaAnim(false);
    }
}

void window::MessageControl::execute()
{
    switch (state_) {
    case MESSAGE:
        if (MenuAPI::isFinishMenu() == true) {
            MenuAPI::changeMenuModeNormal();
            state_ = CLOSE_WAIT;
        }
        break;
    case CLOSE_WAIT:
        if (MenuAPI::isMenuModeNormal() == true) {
            if (utl::PartUtility::isTownPart() == true) {
                BillboardCharacter::allAnimLock = back_;
            } else {
                SpriteCharacter::setAllCharaAnim(back_);
            }
            state_ = END_MESSAGE;
            messageEnd_ = 1;
        }
        break;
    case END_MESSAGE:
        break;
    }
}

window::MessageControl::~MessageControl()
{
}
