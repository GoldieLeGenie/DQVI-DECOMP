#include "ov001/town/TownFurniture.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include "ov001/leveldata/FurnitureParam.hpp"
#include "main/cmn/PartyTalk.hpp"

inline unsigned long dq6::level::FurnitureParam::getNormalMsg()
{
    return normalMsg;
}

inline unsigned long dq6::level::FurnitureParam::getCheckMsg()
{
    return checkMsg;
}

THUMB twn::TownFurnitureMessage::TownFurnitureMessage()
{
}

THUMB twn::TownFurnitureMessage::~TownFurnitureMessage()
{
}

THUMB void twn::TownFurnitureMessage::setFirstMessage()
{
    if (checkMsg() != 0 || common_->getNormalMsg() != 0) {
        if (common_->getCheckMsg() != 0) {
            addMessage(common_->getCheckMsg(), false);
        }
        if (data_ != 0) {
            TownWindowSystem::getSingleton().waitCommonMessage();
        }
    }
}

THUMB void twn::TownFurnitureMessage::setSecondMessage()
{
    int uid = uid_;
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    talk.setTreasureUid(uid);
    if (data_ != 0) {
        addMessage(data_, true);
        cmn::PartyTalk& talk2 = cmn::PartyTalk::getSingleton();
        talk2.resetPreMessage();
        talk2.setPreMessageNo(data_);
    }
}
