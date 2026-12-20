#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/dss/Sprite2D.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): frame drawn around the stone, where the player slides
    struct CurlingSlideTarget {
        int x_;                                 // 0x00 screen position of the stone
        int y_;                                 // 0x04
        MenuSprite sprite_;                  // 0x08 frame.tex
        int fade_;                              // 0x58
        int fadeIn_;                            // 0x5C
        int fadeCount_;                         // 0x60
        int fadeFrame_;                         // 0x64

        CurlingSlideTarget();
        ~CurlingSlideTarget();
        void setup();
        void cleanup();
        void updatePosition();
        void draw();
    };

    // DQ VI (ov002, iOS name): slide widths of the last frames
    struct CurlingSlideData {
        enum { DATA_MAX = 100 };

        int count_;                             // 0x000
        int left_[DATA_MAX];                    // 0x004
        int right_[DATA_MAX];                   // 0x194
        int maxCount_;                          // 0x324
        int total_;                             // 0x328

        CurlingSlideData();
        ~CurlingSlideData();
        void setup();
        void add(int left, int right);
        void clear();
        bool isOverCountFrame();
        int getLeftTotal();
        int getRightTotal();
    };

    // DQ VI (ov002, iOS name): touch slide that steers and pushes the stone
    struct CurlingSlide {
        CurlingSlideTarget target_;             // 0x000
        CurlingSlideData data_;                 // 0x068
        int lastX_;                             // 0x394
        int firstTouch_;                        // 0x398
        int touchEnable_;                       // 0x39C
        int turnSpeed_;                         // 0x3A0 slide on one side only
        int turnSpeed2_;                        // 0x3A4 slide on both sides
        int turnWidth_;                         // 0x3A8
        int turnDiff_;                          // 0x3AC
        int slowWidth_;                         // 0x3B0 below this the stone slows down
        int seWidth_;                           // 0x3B4
        dss::Fix32 velocityRate_;               // 0x3B8
        int slideTotal_;                        // 0x3BC

        static const dss::Fix32 MAX_VELOCITY_RATE;

        CurlingSlide();
        ~CurlingSlide();
        static CurlingSlide* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
        void updateStoneDirection();
        void updateStoneMomentum();
        void updateSlideVelocityRate();
        void setDisplay(bool display);
        dss::Vector2<int> getTouchPosition();
        int getLeftSlideWidth(int x);
        int getRightSlideWidth(int x);
    };
}
