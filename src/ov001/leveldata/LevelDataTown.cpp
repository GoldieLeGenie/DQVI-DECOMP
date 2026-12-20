#include "main/leveldata/LevelData.hpp"
#include "main/leveldata/MapCamera.hpp"
#include "main/leveldata/ColorCorrect.hpp"
#include "ov001/leveldata/FloorBackColor.hpp"
#include "ov001/leveldata/FloorFog.hpp"
#include "ov001/leveldata/FurnitureData.hpp"
#include "ov001/leveldata/MirrorMessage.hpp"
#include "ov001/leveldata/CharacterScale.hpp"

THUMB void dq6::level::LevelData::setupTown()
{
    FloorFog::setup();
    FloorBackColor::setup();
    ColorCorrect::setup();
    FurnitureData::setup();
    CharacterScale::setup();
    MirrorMessage::setup();
    MapCamera::setup();
}

THUMB void dq6::level::LevelData::cleanupTown()
{
    FloorFog::cleanup();
    FloorBackColor::cleanup();
    ColorCorrect::cleanup();
    FurnitureData::cleanup();
    CharacterScale::cleanup();
    MirrorMessage::cleanup();
    MapCamera::cleanup();
}
