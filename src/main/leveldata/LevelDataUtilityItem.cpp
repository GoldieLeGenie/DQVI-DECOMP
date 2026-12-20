#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/ItemData.hpp"
#include "main/leveldata/PictureCharacter.hpp"
#include "main/leveldata/CharacterInitData.hpp"
#include "main/util/PartUtility.hpp"
#include "main/global/Global.hpp"

// DQ VI item record: the ItemData struct still has the DQ V layout
struct ItemActionRecord {
    char unk00[0x10];
    unsigned short action;                          // 0x10
    unsigned short battleAction;                    // 0x12
    char unk14[8];
    unsigned short addAction;                       // 0x1C
};

#define ITEM_COUNT 0x103

THUMB int dq6::level::LevelDataUtility::getItemIndexFromAction(int action)
{
    for (int i = 0; i < ITEM_COUNT; i++) {
        ItemActionRecord* record = (ItemActionRecord*)ItemData::binary_.getRecord(
            i, ItemData::addr_, ItemData::filename_, ItemData::loadSwitch_);
        if (action == record->action) return i;
        if (action == record->battleAction) return i;
    }
    return 0;
}

THUMB int dq6::level::LevelDataUtility::getItemIndexFromAddAction(int action)
{
    for (int i = 0; i < ITEM_COUNT; i++) {
        ItemActionRecord* record = (ItemActionRecord*)ItemData::binary_.getRecord(
            i, ItemData::addr_, ItemData::filename_, ItemData::loadSwitch_);
        if (action == record->addAction) return i;
    }
    return 0;
}

THUMB bool dq6::level::LevelDataUtility::isEnablePictureCharaArea(int chara, int area)
{
    int count = PictureCharacter::binary_.record_;
    for (int i = 0; i < count; i++) {
        PictureCharacter* record = (PictureCharacter*)PictureCharacter::binary_.getRecord(
            i, PictureCharacter::addr_, PictureCharacter::filename_, PictureCharacter::loadSwitch_);
        if (chara == record->chara) {
            if (area == record->area[0]) return true;
            if (area == record->area[1]) return true;
            if (area == record->area[2]) return true;
            if (area == record->area[3]) return true;
            break;
        }
    }
    return false;
}

THUMB char dq6::level::LevelDataUtility::isEnablePictureCharaField(int chara, int fieldType)
{
    int count = PictureCharacter::binary_.record_;
    for (int i = 0; i < count; i++) {
        PictureCharacter* record = (PictureCharacter*)PictureCharacter::binary_.getRecord(
            i, PictureCharacter::addr_, PictureCharacter::filename_, PictureCharacter::loadSwitch_);
        if (chara == record->chara) {
            switch (fieldType) {
            case 0: return (record->fieldTypes & 1);
            case 1: return (record->fieldTypes & 2) >> 1;
            case 2: return (record->fieldTypes & 4) >> 2;
            case 3: return (record->fieldTypes & 8) >> 3;
            }
            break;
        }
    }
    return 0;
}

THUMB int dq6::level::LevelDataUtility::isNpcDrawMap(int chara)
{
    if (((CharacterInitData*)CharacterInitData::binary_.getRecord(chara, CharacterInitData::addr_,
             CharacterInitData::filename_, CharacterInitData::loadSwitch_))->getType() != 4
        && ((CharacterInitData*)CharacterInitData::binary_.getRecord(chara, CharacterInitData::addr_,
             CharacterInitData::filename_, CharacterInitData::loadSwitch_))->getType() != 3) {
        return true;
    }
    if (utl::PartUtility::isTownPart() == true) {
        return isEnablePictureCharaArea(chara, g_Global.areaNo_);
    }
    if (utl::PartUtility::isFieldPart()) {
        return isEnablePictureCharaField(chara, g_Global.getFieldType());
    }
    return false;
}
