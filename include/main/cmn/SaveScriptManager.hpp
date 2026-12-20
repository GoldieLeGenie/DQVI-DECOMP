#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace cmn {
    // DQ VI (iOS cmn::SaveScript): where a map character stopped in its script, to resume it when the map is
    // entered again
    struct SaveScript {
        dss::Fix32Vector3 position_;            // 0x00
        short direction_;                       // 0x0C
        short animation_;                       // 0x0E
        char unused_10;                            // 0x10
        unsigned char chara_;                   // 0x11 the character (0: free)
        char command_;                          // 0x12 commands run so far
        char saveCommand_;                      // 0x13 command saved (-1: none)

        SaveScript();
        void addCommand();
        bool isSkipCommand();
        bool isReturnCommand();
        void save(dss::Fix32Vector3& pos, short dir, short anim);
        void set(dss::Fix32Vector3& pos, short& dir, short& anim);
        void clear();
    };

    // DQ VI (iOS cmn::SaveScriptManager)
    struct SaveScriptManager {
        static const int SAVE_SCRIPT_MAX = 24;

        SaveScript script_[SAVE_SCRIPT_MAX];    // 0x000

        static SaveScriptManager* getSingleton();
        void initialize();
        void setupChara(int chara);
        void resetChara(int chara);
        void addCommand(int chara);
        bool isSkipCommand(int chara);
        bool isReturnCommand(int chara);
        void save(int chara, dss::Fix32Vector3& pos, short dir, short anim);
        void load(int chara, dss::Fix32Vector3& pos, short& dir, short& anim);
    };
}
