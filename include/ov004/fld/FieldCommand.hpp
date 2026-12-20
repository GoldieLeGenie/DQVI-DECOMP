#pragma once
#include <globaldefs.h>
#include "main/dss/CommandObject.hpp"
#include "main/dss/GameSystemManager.hpp"

namespace fld
{
    struct FieldCommandAreaMap : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    // DQ VI (iOS FieldCommandBookingMaterielMenu; FieldCommandBookingMenu in DQ V)
    struct FieldCommandBookingMaterielMenu : args::CommandObject {
        int oogoe_;                             // 0x04 1: an oogoe (dream shop) picture menu was opened
        int areaMap_;                           // 0x08 1: the menu ends when the area map is closed
        int fadeCount_;                         // 0x0C

        FieldCommandBookingMaterielMenu();
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
        bool execOogoe(int flag);
    };

    struct FieldCommandBookingTownMenu : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldCommandButtonSearch : args::CommandObject {
        int script_;                            // 0x04

        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldCommandEncount : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldCommandEvent : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldCommandMaterielMenu : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldCommandMenu : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldCommandMenuSearch : args::CommandObject {
        int script_;                            // 0x04

        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldCommandMessage : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldCommandNormal : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldCommandPartChange : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldCommandPartyTalk : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldCommandPlayer : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldCommandScreenEffect : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldCommandVehicle : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
        int keyActionA();                       // DQ VI
        int keyActionB();
        int keyActionX();
        int getOffVehicle();
    };

    struct FieldCommandWalkCount : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    // DQ VI (iOS): the travel door (menuAction_ 0xc)
    struct FieldCommandTravelDoor : args::CommandObject {
        int unused_04;                             // 0x04
        int effectEnd_;                             // 0x08

        FieldCommandTravelDoor();
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    // DQ VI (iOS)
    struct FieldCommandEffectPegasus : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct FieldSystemCommand : args::GameSystem {
        // DQ VI priorities
        enum {
            CPartChangePriority = 0,
            CTravelDoorPriority = 1,
            CEffectPegasusPriority = 2,
            CScreenEffectPriority = 3,
            CMessagePriority = 4,
            CBookingTownMenuPriority = 5,
            CBookingMaterielMenuPriority = 6,
            CMenuSearchPriority = 7,
            CMaterielMenuPriority = 8,
            CPlayerPriority = 9,
            CMapLinkPriority = 10,
            CEventPriority = 11,
            CButtonAreaMap = 13,
            CFieldVehicle = 14,
            CWalkCountPriority = 15,
            CEncountPriority = 16,
            CMenuPriority = 17,
            CButtonSearch = 18,
            CPartyTalkPriority = 19,
            CNormalPriority = 20,
        };

        args::CommandObjectManager commandObjectManager_;       // 0x004
        FieldCommandScreenEffect fieldCommandScreenEffect_;     // 0x108
        FieldCommandMessage fieldCommandMessage_;               // 0x10C
        FieldCommandEncount fieldCommandEncount_;               // 0x110
        FieldCommandPartChange fieldCommandPartChange_;         // 0x114
        FieldCommandMenu fieldCommandMenu_;                     // 0x118
        FieldCommandPartyTalk rieldCommandPartyTalk_;           // 0x11C
        FieldCommandMaterielMenu fieldCommandMaterielMenu_;     // 0x120
        FieldCommandEvent fieldCommandEvent_;                   // 0x124
        FieldCommandPlayer fieldCommandPlayer_;                 // 0x128
        FieldCommandNormal fieldCommandNormal_;                 // 0x12C
        FieldCommandMenuSearch fieldCommandMenuSearch_;         // 0x130
        FieldCommandButtonSearch fieldCommandButtonSearch_;     // 0x138
        FieldCommandWalkCount fieldCommandWalkCount_;           // 0x140
        FieldCommandAreaMap fieldCommandAreaMap_;               // 0x144
        FieldCommandBookingMaterielMenu fieldCommandBookingMaterielMenu_; // 0x148
        FieldCommandVehicle fieldCommandVehicle_;               // 0x158
        FieldCommandBookingTownMenu fieldCommandBookingTownMenu_; // 0x15C
        FieldCommandPartChange fieldCommandMapLink_;            // 0x160
        FieldCommandTravelDoor fieldCommandTravelDoor_;         // 0x164
        FieldCommandEffectPegasus fieldCommandEffectPegasus_;   // 0x170

        FieldSystemCommand();
        ~FieldSystemCommand();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
    };
} // namespace fld
