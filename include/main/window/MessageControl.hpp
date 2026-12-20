#pragma once
#include <globaldefs.h>
#include "main/window/InputControl.hpp"

namespace window {
    /* vtable 0x0209429c */
    class MessageControl : public InputControl {
    public:
        enum {
            MESSAGE = 0,
            CLOSE_WAIT = 1,
            END_MESSAGE = 2,
        };

        int messageEnd_;                            // 0x08 DQ VI: set when the message window is closed
        int back_;                                  // 0x0C character animation flag to restore

        MessageControl();
        ~MessageControl();
        void initialize();
        virtual void setup();                       // DQ VI: starts the message
        virtual void execute();
        void MESSAGEWINDOW(int message, int count);
        void MESSAGECOMMONWINDOW();
        void ADDCOMMONWINDOW(int message);
        void WAITCOMMONWINDOW();
        void CLEARCOMMONWINDOW();
        void SERIALCOMMONWINDOW(int message);
    };

    extern MessageControl gMessageControl;
}
