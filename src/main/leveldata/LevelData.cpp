#include "main/leveldata/LevelData.hpp"
#include "main/leveldata/FloorList.hpp"
#include "main/leveldata/FloorParam.hpp"
#include "main/leveldata/BattleMap.hpp"
#include "main/leveldata/EffectMessage.hpp"
#include "main/leveldata/SplitMessage.hpp"
#include "main/leveldata/CLUTCode.hpp"
#include "main/leveldata/MonsterData.hpp"
#include "main/leveldata/EffectColorParam.hpp"
#include "main/leveldata/ParticleData.hpp"
#include "main/leveldata/ItemData.hpp"
#include "main/leveldata/AppriseItem.hpp"
#include "main/leveldata/CharaData.hpp"
#include "main/leveldata/CharacterInitData.hpp"
#include "main/leveldata/PlayerData1.hpp"
#include "main/leveldata/PlayerData2.hpp"
#include "main/leveldata/PlayerData3.hpp"
#include "main/leveldata/PlayerData4.hpp"
#include "main/leveldata/PlayerData5.hpp"
#include "main/leveldata/PlayerData6.hpp"
#include "main/leveldata/PlayerData7.hpp"
#include "main/leveldata/PlayerData8.hpp"
#include "main/leveldata/PlayerData9.hpp"
#include "main/leveldata/PlayerData10.hpp"
#include "main/leveldata/PlayerData11.hpp"
#include "main/leveldata/PlayerData12.hpp"
#include "main/leveldata/PlayerData13.hpp"
#include "main/leveldata/PlayerData14.hpp"
#include "main/leveldata/PlayerData15.hpp"
#include "main/leveldata/PlayerData16.hpp"
#include "main/leveldata/BookData.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/leveldata/ActionTypeList.hpp"
#include "main/leveldata/PlayAction.hpp"
#include "main/leveldata/VehicleData.hpp"
#include "main/leveldata/EncountData.hpp"
#include "main/leveldata/EncountSpecial.hpp"
#include "main/leveldata/EncountLayout.hpp"
#include "main/leveldata/ShopIndex.hpp"
#include "main/leveldata/ShopData.hpp"
#include "main/leveldata/FieldSymbol.hpp"
#include "main/leveldata/PlayerJob.hpp"
#include "main/leveldata/FurnitureParam.hpp"
#include "main/leveldata/PictureCharacter.hpp"
#include "main/leveldata/LoadMessage.hpp"
#include "main/leveldata/CameraFile.hpp"

#pragma always_inline off

THUMB dq6::level::LevelData::LevelData() {}
THUMB dq6::level::LevelData::~LevelData() {}

THUMB void dq6::level::LevelData::setup()
{
    info_.setup("data/leveldata/infocontainer.dat", 1, 0);
    FloorList::setup();
    FloorParam::setup();
    BattleMap::setup();
    EffectMessage::setup();
    SplitMessage::setup();
    CLUTCode::setup();
    MonsterData::setup();
    EffectColorParam::setup();
    ParticleData::setup();
    ItemData::setup();
    AppriseItem::setup();
    CharaData::setup();
    CharacterInitData::setup();
    PlayerData1::setup();
    PlayerData2::setup();
    PlayerData3::setup();
    PlayerData4::setup();
    PlayerData5::setup();
    PlayerData6::setup();
    PlayerData7::setup();
    PlayerData8::setup();
    PlayerData9::setup();
    PlayerData10::setup();
    PlayerData11::setup();
    PlayerData12::setup();
    PlayerData13::setup();
    PlayerData14::setup();
    PlayerData15::setup();
    PlayerData16::setup();
    BookData::setup();
    ActionParam::setup();
    ActionTypeList::setup();
    PlayAction::setup();
    VehicleData::setup();
    EncountData::setup();
    EncountSpecial::setup();
    EncountLayout::setup();
    ShopIndex::setup();
    ShopData::setup();
    FieldSymbol::setup();
    PlayerJob::setup();
    FurnitureParam::setup();
    PictureCharacter::setup();
    LoadMessage::setup();
    CameraFile::setup();
}

THUMB int dq6::level::LevelData::getLoadType(int index)
{
    ExcelBinaryInfo* binaryInfo = (ExcelBinaryInfo*)info_.getAddr();
    switch (binaryInfo[index].uic_) {
    case 0: return 0;
    default: return 1;
    }
}
