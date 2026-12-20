#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"

namespace cmn
{
    // DQ VI: the player's actions are registered in a table
    struct PlayerAction {
        static const int ACTION_MAX = 32;

        // vtable                               // 0x00 (0x020a0dec)
        ActionBase* actions_[ACTION_MAX];       // 0x04
        int padInput_;                          // 0x84
        int dirInput_;                          // 0x88

        PlayerAction();
        ~PlayerAction();
        virtual void execMove() = 0;
        virtual void execCollision() = 0;
        void initialize();
        void inputPad(int dir);
        void inputClear();
        void actionRegist(int index, ActionBase* action);
        int getPadInput();
        int getDirInput();
    };
} // namespace cmn
