#include "ov001/town/TownFurniture.hpp"
#include "ov001/leveldata/FurnitureParam.hpp"
#include "main/btl/Encount.hpp"
#include "main/text/TextAPI.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/StageTemporary.hpp"

inline unsigned long dq6::level::FurnitureParam::getMonsterMsg()
{
    return monsterMsg;
}

THUMB twn::TownFurnitureEncount::TownFurnitureEncount()
{
}

THUMB twn::TownFurnitureEncount::~TownFurnitureEncount()
{
}

THUMB void twn::TownFurnitureEncount::setupEncountData(int monster, bool eventBrew)
{
    monster_ = monster;
    eventBrew_ = eventBrew;
}

THUMB void twn::TownFurnitureEncount::setSecondMessage()
{
    TextAPI::setMACRO0(0x13, 0x60000000, monster_);
    addMessage(common_->getMonsterMsg(), true);
}

THUMB void twn::TownFurnitureEncount::cleanup()
{
    TownFurnitureObject::cleanup();
    if (eventBrew_) {
        btl::Encount::getSingleton()->forceEventBrew(data_);
    } else {
        btl::Encount::getSingleton()->forceBrew(data_);
    }
    g_StageTemporary.encountMapUid_ = uid_;
    g_GlobalFlag.set(800);
    status::g_BattleResult.demolitionPartyTalk_ = 1;
}
