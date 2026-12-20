#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

namespace menu {
    // slime curling: commands, stage choice and new stages (code in ov020, instance in ov013)
    struct MaterielMenuCurling : MenuBase {
        MenuItem menuItem_;                     // 0x1C commands (play, records, rules, quit)
        MenuItem stageItem_;                    // 0x80 stages
        int newStage_;                          // 0xE4 stage opened by checkNewStage
        int answer_;                            // 0xE8 1: yes
        int command_;                           // 0xEC 0: waits for the end of the message
        int messageEnd_;                        // 0xF0
        int waitProg_;                          // 0xF4 last isMessageWAITPROG
        int newStagePlayed_;                    // 0xF8 the new stage jingle was played
        int bgmPlayed_;                         // 0xFC
        int state_;                             // 0x100
        int prevState_;                         // 0x104
        int stageCount_;                        // 0x108

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        bool messageUpdate();
        void commandUpdate();
        void selectUpdate();
        void selectStageUpdate();
        void okUpdate();
        void okUpdateTopMenu();
        void okUpdateSelectStage();
        void execGame();
        bool checkNewStage(bool set);
        void playBGM();
        void topMenuSelect();
        void stageSelect(int count);

        void setState(int state) {
            prevState_ = state_;
            state_ = state;
        }
    };

    extern MaterielMenuCurling gMaterielMenuCurling;
}
