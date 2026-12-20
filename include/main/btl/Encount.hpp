#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/btl/EncountCountDown.hpp"
#include "main/btl/EncountData.hpp"
#include "main/btl/EncountTile.hpp"
#include "main/btl/EncountScreenOver.hpp"

namespace btl
{
    struct Encount {
        enum EncountNumber {
            EncountSingle = 0,
            EncountNumbers = 1,
            EncountMultiple = 2,
        };

        int chapter_;                           // 0x000
        int landType_;                          // 0x004
        int tileId_;                            // 0x008
        int nowTileId_;                         // 0x00C DQ VI: tile of the last setup (getNowTileLevel)
        int timeZone_;                          // 0x010
        int enable_;                            // 0x014
        int brewCount_;                         // 0x018
        unsigned short walkCount_;              // 0x01C
        unsigned short totalWalkCount_;         // 0x01E
        int monsterIndex_[4];                   // 0x020
        int monsterCount_[4];                   // 0x030
        int monsterGroupWidth_[4];              // 0x040
        int encountNumberIndex_;                // 0x050
        int encountCountType_[4];               // 0x054
        EncountCountDown encountCountDown_;     // 0x064
        EncountData encountData_;               // 0x07C
        EncountTile encountTile_;               // 0x170
        EncountScreenOver encountScreenOver_;   // 0x178

        Encount();
        ~Encount();
        static Encount* getSingleton();
        void initialize();
        void setupDungeon(int chapter, int timeZone, int floorIndex);
        void setupField(int chapter, int timeZone);
        void execDungeon();
        void execField();
        void execWalk();
        void exec();
        int getNowTileLevel();                  // level of the tile of the last setup
        FirstAttack getFirstAttack();
        void setFirstAttack(FirstAttack firstAttack);
        int isEncounted();
        bool isEncountedNext();
        void setBlock(int type, int land, int x, int y);
        bool brew();
        void setupEncount();
        void setEnable(int flag);
        void forceBrew(int tile);
        void forceEventBrew(int tile);
        void forceEncount();
        int getAnahoriMonster();
        EncountNumber getEncountNumberType();
        void setMonsterCountName();
        bool isEnable();
        void setTileId(int id);
        void setMonsterIndex(int group, int index);
        void setMonsterCount(int group, int count);
        int getMonsterIndex(int group);
        int getMonsterCount(int group);
    };
} // namespace btl
