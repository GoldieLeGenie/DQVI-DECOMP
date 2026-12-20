#include "ov001/town/TownFurniture.hpp"
#include "main/cmn/PartyTalk.hpp"

THUMB twn::TownFurnitureNothing::TownFurnitureNothing()
{
}

THUMB twn::TownFurnitureNothing::~TownFurnitureNothing()
{
}

THUMB void twn::TownFurnitureNothing::setSecondMessage()
{
    int uid = uid_;
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    talk.setTreasureUid(uid);
    if (data_ != 0 && (furniture_.flag_ & CHECK_MESSAGE_FLAG)) {
        addMessage(data_, true);
    }
}
