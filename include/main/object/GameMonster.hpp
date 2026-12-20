#pragma once
#include <globaldefs.h>
#include "main/dss/Position.hpp"
#include "main/dss/CharacterPalette.hpp"
#include "main/data/DataObject.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/object/DSSACharacter.hpp"
#include "main/object/GameMonsterData.hpp"
#include "main/dss/TextureObject.hpp"

struct GameMonster : DSSACharacter {
    int index_;                                 // 0x1008
    void* dssaCharacterData_;                   // 0x100C

    static GameMonsterData gameMonsterData_;

    GameMonster();
    ~GameMonster();
    void setup(int index);
    void cleanup();
    static void releaseGameMonsterData();       // DQ VI: releases the textures and animations
    static void clearGameMonsterData();
    static void setupTexture(int monsterIndex);
    static void cleanupTexture(int monsterIndex);
    static void setupAnimation(int monsterIndex);    // DQ VI
};
