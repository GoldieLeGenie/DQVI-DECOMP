#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/status/GameFlag.hpp"

namespace status {
    // DQ VI (iOS StageTemporary): state of the current stage that is not saved; DQ V had some of these fields in
    // StageInfo
    struct StageTemporary {
        int unused_00[4];                              // 0x00
        int battleReturnFlag_;                                 // 0x10 0: the SaveScriptManager scripts are reset when the map changes
        int unused_14;                                 // 0x14
        int dreamCameraFlag_;                                 // 0x18 1: TownCharacterManager::setupAfterScriptStartup turns the box test off
        int idoLinkEnterFlag_;                                 // 0x1C
        int idoLinkInFlag_;                         // 0x20 cleared by playerFlagClear (StageInfo::idoLinkInFlag_ in DQ V)
        int idoLinkOutFlag_;                        // 0x24 cleared by playerFlagClear (StageInfo::idoLinkOutFlag_ in DQ V)
        int playExitSE_;                            // 0x28 1: the town plays the exit SE (TownPlayerManager::playExitSE_ in DQ V)
        int exitSEEnable_;                                 // 0x2C
        int fallFlag_;                              // 0x30
        int flagMapChange_;                         // 0x34 StageInfo::flagMapChange_ in DQ V
        int oneFloorGimmick_;                       // 0x38 1: clearOneFloorGimmick clears the ice gimmick
        int returnGame_;                            // 0x3C StageInfo::returnGame_ in DQ V
        int unused_40;                                 // 0x40
        int ruraTownID_;                            // 0x44
        int encountMapUid_;                         // 0x48 the furniture that started the last forced battle
        int iceKanbGimmikValue_;                    // 0x4C
        GameFlag iceKanbGimmikFlag_;                // 0x50
        short idoLinkDir_;                               // 0xD0
        dss::Fix32Vector3 idoLinkPos_;                   // 0xD4
        dss::Vector3<short> cameraAngle_;           // 0xE0 pushCameraAngle / popCameraAngle
        int sepiaFlag_;                             // 0xE8 cmd_map_effect_sepia (StageInfo::sepiaFlag_ in DQ V)
        int returnBookFlag_;                        // 0xEC 1: the next setExitNo is skipped (StageInfo::returnBookFlag_ in DQ V)
        short anahoriItem_;                               // 0xF0 an item shown by a special message (UseActionMacro)
        int anahoriGold_;                                 // 0xF4 a value shown by the same message
        int pokerReturnFlag_;                                 // 0xF8
        int unused_fc;                                 // 0xFC

        StageTemporary();
        ~StageTemporary();
        void initialize();
        void setRuraTownID(int id);
        int getRuraTownID();
        void setFallFlag(bool flag);
        int getFallFlag();
        void playerFlagClear();
        void pushCameraAngle(dss::Vector3<short> angle);
        dss::Vector3<short>& popCameraAngle();
        void saveIceKanbGimmikInfo(GameFlag& flag, int value);
        void roadIceKanbGimmikInfo(GameFlag& flag, int& value);
        void clearOneFloorGimmick();
    };
}

extern status::StageTemporary g_StageTemporary;
