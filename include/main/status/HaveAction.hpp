#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace status {
    struct HaveAction {
        enum ActionMode {
            TownMode = 0,
            BattleMode = 1,
        };
        static const int ACTION_NONE = 0;
        static const unsigned int ACTION_MAX = 200;

        struct PairAction {
            int battleAction;
            int normalAction;
        };

        unsigned short index_;                  // 0x00
        unsigned short kind_;                   // 0x02
        unsigned short level_;                  // 0x04 last level whose actions were learnt
        dss::FlagArray<ACTION_MAX> battleAction_;   // 0x08
        dss::FlagArray<ACTION_MAX> normalAction_;   // 0x24 field actions
        dss::FlagArray<ACTION_MAX> action_;         // 0x40 battle or field
        dss::FlagArray<ACTION_MAX> remembering_;    // 0x5C learnt and not announced yet

        static ActionMode mode_;                // _ZN6status10HaveAction5mode_E
        static PairAction pairAction_[];        // ends with -1

        HaveAction();
        ~HaveAction();
        static void setBattleMode();
        static bool isBattleMode();
        static void setTownMode();
        static bool isTownMode();
        static ActionMode getActionMode();
        static void setActionMode(ActionMode md);
        static int getPairBattleAction(int normalAction);
        static int getPairNormalAction(int battleAction);
        void setup(int index, int level);
        void cleanup(int index);
        void clear();
        void add(int battleAction, int normalAction, int flag);   // flag: BOOL (int) in DS
        void levelup(int index, int level, bool flag);
        void execLevelup(int level, int flag);                     // flag: BOOL (int) in DS
        void debugLevelup(int level);
        void loadLevelup(int level, int unk1, int unk2);  // DQ VI (iOS): two more arguments, not used
        int getAction(int index);
        int getActionDown(int index);
        int getTownAction(int index);
        int getTownActionDown(int index);
        int getBattleAction(int index);
        int getBattleActionDown(int index);
        int getCount();
        int getBattleCount();
        int getNormalCount();
        int getCountAll();
        int getActionAll(int index);
        bool isAction(int actionIndex);
        int getRememberingAction();
        void clearRememberingAction();
        bool isRemembering();
    };
}
