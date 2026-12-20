#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace cmn
{
    struct ActionBase {
        // vtable                               // 0x00
        int isActionEnd_;                             // 0x04 DQ VI
        int nextActionType_;                             // 0x08 DQ VI

        static int padInput_;
        static int dirInput_;
        static int remote_;
        static dss::Fix32Vector3& position_;
        static short& dirIdx_;

        // DQ VI vtable (0x020a0bb8)
        virtual void execute() = 0;
        virtual int search();                    // 0x04 DQ VI: 0 by default (field actions: search in front of the player)
        virtual void setupAction();               // 0x08
        virtual void endAction();                 // 0x0C
    };
} // namespace cmn
