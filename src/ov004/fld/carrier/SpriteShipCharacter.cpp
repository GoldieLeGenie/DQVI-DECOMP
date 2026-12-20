#pragma ipa file
#include "ov004/fld/FieldCarrierDraw.hpp"
#include "main/leveldata/CharaData.hpp"
#include "main/leveldata/LevelDataUtility.hpp"

#pragma thumb on

inline dq6::level::CharaData* dq6::level::CharaData::getRecord(int index)
{
    return (CharaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

fld::SpriteShipCharacter::SpriteShipCharacter()
{
}

fld::SpriteShipCharacter::~SpriteShipCharacter()
{
}

void fld::SpriteShipCharacter::setup(int chara)
{
    char path[0x80];
    dq6::level::CharaData* data = dq6::level::CharaData::getRecord(dq6::level::g_LevelDataUtility.getCharaParamIndex(chara));
    dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.pack", chara);
    SpriteCharacter::setup(path, data->width, data->height, 0);
    frameTime_ = 6;
    frameNum_ = 7;
}

void fld::SpriteShipCharacter::execute()
{
    if (flag_.check(FLAG_ANIM_NEUTRAL)) {
        if (!allFlag_.check(FLAG_ANIM)) {
            return;
        }
    } else if (!flag_.check(FLAG_ANIM)) {
        return;
    }
    switch (anmIndex_ / frameTime_) {
    case 0:
        setTexCoord(0, 0, frameWidth_, frameHeight_);
        break;
    case 1:
        setTexCoord(frameWidth_, 0, frameWidth_ * 2, frameHeight_);
        break;
    case 2:
        setTexCoord(frameWidth_ * 2, 0, frameWidth_ * 3, frameHeight_);
        break;
    case 3:
        setTexCoord(frameWidth_ * 3, 0, frameWidth_ * 4, frameHeight_);
        break;
    case 4:
        setTexCoord(0, frameHeight_, frameWidth_, frameHeight_ * 2);
        break;
    case 5:
        setTexCoord(frameWidth_, frameHeight_, frameWidth_ * 2, frameHeight_ * 2);
        break;
    case 6:
        setTexCoord(frameWidth_ * 2, frameHeight_, frameWidth_ * 3, frameHeight_ * 2);
        break;
    }
    anmIndex_++;
    anmIndex_ = dss::loop<int>(anmIndex_, 0, frameTime_ * frameNum_);
}
