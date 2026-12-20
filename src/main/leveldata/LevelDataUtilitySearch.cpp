#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/ColorCorrect.hpp"
#include "main/leveldata/CharaData.hpp"

THUMB dq6::level::LevelDataUtility dq6::level::g_LevelDataUtility;

THUMB dq6::level::LevelDataUtility::LevelDataUtility()
{
}

THUMB dq6::level::LevelDataUtility::~LevelDataUtility()
{
}

THUMB int dq6::level::LevelDataUtility::searchMapCorrectIndex(int floorIndex)
{
    int count = ColorCorrect::binary_.record_;
    for (int i = 0; i < count; i++) {
        ColorCorrect* record = (ColorCorrect*)ColorCorrect::binary_.getRecord(
            i, ColorCorrect::addr_, ColorCorrect::filename_, ColorCorrect::loadSwitch_);
        if (floorIndex == record->floor) return i;
    }
    return -1;
}

THUMB int dq6::level::LevelDataUtility::getCharaParamIndex(int index)
{
    int count = CharaData::binary_.record_;
    for (int i = 0; i < count; i++) {
        CharaData* record = (CharaData*)CharaData::binary_.getRecord(
            i, CharaData::addr_, CharaData::filename_, CharaData::loadSwitch_);
        if (index == record->index) return i;
    }
    return 0;
}

