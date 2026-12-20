#pragma once
#include <globaldefs.h>
#include "main/dss/CommandObject.hpp"
#include "main/dss/GameSystemManager.hpp"
#include "main/town/TownCommandEncount.hpp"
#include "main/town/TownCommandPlaySound.hpp"
#include "ov001/town/command/TownCommandBookingMenu.hpp"
#include "ov001/town/command/TownCommandBookingTownMenu.hpp"
#include "ov001/town/command/TownCommandButtonSearch.hpp"
#include "ov001/town/command/TownCommandButtonTalk.hpp"
#include "ov001/town/command/TownCommandCoercionSort.hpp"
#include "ov001/town/command/TownCommandComebackChurch.hpp"
#include "ov001/town/command/TownCommandBookingMaterielMenu.hpp"
#include "ov001/town/command/TownCommandCurseSpotLight.hpp"
#include "ov001/town/command/TownCommandTravelDoor.hpp"
#include "ov001/town/command/TownCommandEvent.hpp"
#include "ov001/town/command/TownCommandFukubikiDraw.hpp"
#include "ov001/town/command/TownCommandInitWait.hpp"
#include "ov001/town/command/TownCommandLink.hpp"
#include "ov001/town/command/TownCommandPartChange.hpp"
#include "ov001/town/command/TownCommandPartyTalk.hpp"
#include "ov001/town/command/TownCommandRestartGame.hpp"
#include "ov001/town/command/TownCommandScope.hpp"
#include "ov001/town/command/TownCommandScreenEffect.hpp"
#include "ov001/town/command/TownCommandWalkCount.hpp"
#include "ov001/town/command/TownMapDrawCommand.hpp"
#include "ov001/town/command/TownShopListDrawCommand.hpp"
#include "ov001/town/command/TownCommandMenuSearch.hpp"
#include "ov001/town/command/TownCommandMenuTalk.hpp"

namespace twn {
    // DQ VI: declared in the reverse order of their vtables (ov001 0x02156a00..)
    struct TownNormalCommand : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct TownPlayerMoveCommand : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct TownSugorokuCommand : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct TownTreasureRoomCommand : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct TownPlayerLockCommand : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct TownMaterielMenuCommand : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct TownMessageCommand : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    struct TownMenuCommand : args::CommandObject {
        int message_;                           // 0x04 DQ VI: the menu button opened a system message instead
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    // DQ VI (iOS name): sets the player action command (0x02156a9c)
    struct TownCommandPlayerAction : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    // DQ VI (iOS name): screen effect of the well link
    struct TownCommandWellLinkEffect : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    // DQ VI (iOS name): encounters during a player action
    struct TownCommandPlayerActionEncount : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    // DQ VI layout (0x1BC)
    struct TownSystemCommand : args::GameSystem {
        args::CommandObjectManager commandObjectManager_;       // 0x004
        TownCommandScreenEffect townCommandScreenEffect_;       // 0x108
        TownMessageCommand townMessageCommand_;                 // 0x10C
        TownMenuCommand townMenuCommand_;                       // 0x110
        TownMapDrawCommand townMapDrawCommand_;                 // 0x118
        TownShopListDrawCommand townShopListDrawCommand;        // 0x124
        TownMaterielMenuCommand townMaterielMenuCommand;        // 0x128
        TownPlayerMoveCommand townPlayerMoveCommand_;           // 0x12C
        TownNormalCommand townNormalCommand_;                   // 0x130
        TownCommandEncount townCommandEncount_;                 // 0x134
        TownCommandButtonTalk townCommandButtonTalk_;           // 0x138
        TownCommandButtonSearch townCommandButtonSearch_;       // 0x13C
        TownCommandPartChange townCommandPartChange_;           // 0x14C
        TownCommandMenuTalk townCommandMenuTalk_;            // 0x150
        TownCommandMenuSearch townCommandMenuSearch_;        // 0x154
        TownCommandEvent townCommandEvent_;                     // 0x164
        TownCommandPartyTalk townCommandPartyTalk_;             // 0x168
        TownCommandWalkCount townCommandWalkCount_;             // 0x16C
        TownCommandLink townCommandLink_;                       // 0x170
        TownCommandBookingMaterielMenu townCommandBookingMaterielMenu_; // 0x174
        TownCommandCurseSpotLight townCommandCurseSpotLight_;   // 0x180
        TownCommandBookingTownMenu townCommandBookingTownMenu_; // 0x184
        TownCommandComebackChurch townCommandComebackChurch_;   // 0x188
        TownCommandRestartGame townCommandRestartGame_;         // 0x190
        TownPlayerLockCommand townPlayerLockCommand_;           // 0x198
        TownCommandPlayerAction townCommandPlayerAction_;       // 0x19C
        TownCommandTravelDoor townCommandTravelDoor_;           // 0x1A0
        TownCommandRiremito townCommandRiremito_;               // 0x1AC
        TownCommandWellLinkEffect townCommandWellLinkEffect_;   // 0x1B4
        TownCommandPlayerActionEncount townCommandPlayerActionEncount_; // 0x1B8

        TownSystemCommand();
        ~TownSystemCommand();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
    };
}
