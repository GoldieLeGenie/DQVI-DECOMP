#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace casino {
    enum CARD_ACTION {
        CARD_ACTION_TABULATE,
        CARD_ACTION_REVERSE,
        CARD_ACTION_MOVE,
        CARD_ACTION_FADE,
        CARD_ACTION_MAX,
    };

    // DQ VI layout (iOS names)
    struct PokerActionBase {
        // vtable                               // 0x00
        dss::Fix32 distance_;                   // 0x04
        int isEnd_;                             // 0x08
        int doubleUp_;                          // 0x0C
        unsigned short ang_[5];                 // 0x10
        signed char gyre_[5];                   // 0x1A
        signed char index_;                     // 0x1F
        signed char moveDirection_;             // 0x20

        virtual void setup() = 0;
        virtual void execute() = 0;
        bool isEnd();
        void hopCard(int cardIndex);
    };

    struct PokerActionFade : PokerActionBase {
        int fadeIn_;                            // 0x24
        unsigned char alpha_[5];                // 0x28

        virtual void setup();
        virtual void execute();
    };

    struct PokerActionMove : PokerActionBase {
        signed char direction_;                 // 0x21
        dss::Fix32Vector3 endPos_;              // 0x24

        virtual void setup();
        virtual void execute();
        void setMoveDirection(char direction);
        void setEndPos(dss::Fix32Vector3 pos);
    };

    struct PokerActionReverse : PokerActionBase {
        virtual void setup();
        virtual void execute();
    };

    struct PokerActionTabulate : PokerActionBase {
        virtual void setup();
        virtual void execute();
    };

    struct PokerAction {
        enum POKER_GAME_ACTION {
            GAME_ACTION_NONE,
        };

        PokerActionBase* cardAction_[4];            // 0x00
        CARD_ACTION action_;                        // 0x10
        POKER_GAME_ACTION gameAction_;              // 0x14
        int isEnd_;                                 // 0x18
        int tabulatePass_;                                 // 0x1C
        signed char cardIndex_;                     // 0x20
        PokerActionTabulate pokerActionTabulate_;   // 0x24
        PokerActionReverse pokerActionReverse_;     // 0x48
        PokerActionMove pokerActionMove_;           // 0x6C
        PokerActionFade pokerActionFade_;           // 0x9C

        static PokerAction* getSingleton();
        void initialize();
        void setCardAction(CARD_ACTION action);
        void execute();
        void setCardAction(POKER_GAME_ACTION action, char flag);
        void setDoubleupFlag(bool flag);
        void setCardIndex(int index);
        void execChangeCard();
        void execTabulate();
        void execTabulateAll();
        void execReverse();
        void execReverseAll();
        void execReverseTogether();
        void execFade();
        void execFadeAll();
        void execMove();
        void execSelectCard();
    };
}
