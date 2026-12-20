#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/HaveBattleStatus.hpp"
#include "main/status/HaveMonsterAction.hpp"

namespace status {
    // DQ VI layout (0x59C)
    struct CharacterStatus {
        // vtable                                       // 0x000
        SelectCommand selectCommand_;                   // 0x004
        int selectIndex_;                               // 0x008
        int selectedGroup_;                             // 0x00C
        int selectedTarget_;                            // 0x010
        int sortIndex_;                                 // 0x014
        int selectItemIndex_;                           // 0x018
        int actionIndex_;                               // 0x01C
        CharacterStatus* selectedTargetStatus_;         // 0x020
        CharacterType characterType_;                   // 0x024
        int characterIndex_;                            // 0x028
        int characterGroup_;                            // 0x02C
        int arrayIndex_;                                // 0x030
        CharacterStatus* strawTarget3_;                 // 0x034 the macro targets 3 and 4 when a Straw executes once (UseActionMacro)
        CharacterStatus* strawTarget4_;                 // 0x038
        int strawTargetIndex_;                            // 0x03C
        int unused_40;                            // 0x040
        int maneManePartner_;                            // 0x044 cleared at the end of each round
        int dragoram_;                                  // 0x048 changed into a dragon by Dragoram
        HaveStatusInfo haveStatusInfo_;                 // 0x04C
        HaveBattleStatus haveBattleStatus_;             // 0x50C
        HaveMonsterAction haveMonsterAction_;           // 0x55C
        int unused_598;                           // 0x598

        CharacterStatus();
        ~CharacterStatus();
        bool isActionEnable();
        bool isActionEnableWithoutDragoram();
        void setup(CharacterType type, int group, int index);
        void changeMonster(int index);
        void newBaseChangeMonsterWithHpMp(int index);
        void changeMonsterFromPlayer(int index);
        void changeMonsterReverse();
        void execEndOfRound();
        void setActionCommand(SelectCommand command, int index, int actionIndex, int itemIndex);
        void setActionCommandTarget(int group, CharacterStatus* target);
        void execEndOfTurn();
        void execEndOfBattle();
        void execDeath();
        void execDeathAfterAction();
        void setActionCommandTarget(int group, int target);
        void setSelectCommand(SelectCommand command, int index);
        SelectCommand getSelectCommand();
        void clearSelectCommand();
        HaveStatusInfo& getHaveStatusInfo();
        HaveBattleStatus& getHaveBattleStatus();
        HaveMonsterAction& getHaveMonsterAction();     // inline
        CharacterType getCharacterType();

        // defined with the vtable in the file of 0x020200b8 (still delinked)
        virtual bool isDeathDisable();
        virtual void print();
        virtual void printAction();
    };
}
