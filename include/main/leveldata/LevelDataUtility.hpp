#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"

namespace dq6 {
namespace level {
    struct LevelDataUtility {
        LevelDataUtility();
        ~LevelDataUtility();
        int searchShopDataIndex(int area);
        int searchMapCorrectIndex(int floorIndex);
        int searchFurnDataIndex(int floorIndex);
        int getCharaParamIndex(int index);
        int getSoratobuIndex();
        int getKimeraIndex(int map);
        int getRuraIndex(int flag);
        int getOverviewFloor(int mapId);
        int getOverviewArea(int areaId);
        int getMapNameIdByName(const char* name);
        const char* getMapNameById(int no);
        int getAreaNoByMapId(int id);
        int getFloorDataIndex(int mapId);
        int getChurchRecordNo();                // DQ VI: MapChurch record of the current map
        // the two spells or skills a job teaches at a level (battle ones or field ones)
        int getPlayerJobMagic(DQ6_PLAYER_JOB job, int level, bool battle, int& action1, int& action2);
        int getItemIndexFromAction(int action);
        int getItemIndexFromAddAction(int action);
        bool isEnablePictureCharaArea(int chara, int area);
        char isEnablePictureCharaField(int chara, int fieldType);
        int isNpcDrawMap(int chara);
        int getAIParamIndex(int id);            // DQ VI (ov000)
    };

    extern LevelDataUtility g_LevelDataUtility;
}
}
