#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "ov002/curling/CurlingEntityData.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): state of the course being played (global at 0x021392c8)
    struct CurlingCourseState {
        enum { CIRCLE_MAX = 5, PARAM_MAX = 12 };

        // one group of entities of the course (CurlingCource record)
        struct CourseParam {
            int type;                           // 0x00
            int index;                          // 0x04 record of the entity level data
            int count;                          // 0x08 number of map uids
            int useCount;                       // 0x0C map uids actually used (the rest are erased)
            int uid;                            // 0x10 first map uid
        };

        dss::Fix32Vector3 startPos_;              // 0x000
        dss::Fix32Vector3 targetPos_;           // 0x00C center of the target circles
        dss::Fix32 slideEnd_;                   // 0x018 distance after which the slide is hidden
        dss::Fix32 gravity_;                    // 0x01C
        dss::Fix32 goalZ_;                      // 0x020 jump courses: z of the goal line
        dss::Fix32 courseHeight_;               // 0x024 course height (jump course: height of map uid 0x75e3)
        dss::Fix32 stampPower_;                 // 0x028 minimum power to jump on a stamp
        dss::Fix32 noPinCheckZ_;                // 0x02C course type 3: no stone/pin check before this z
        int pinMoveFrame_;                             // 0x030
        dss::Fix32 circleRadius_[CIRCLE_MAX];   // 0x034
        int circleScore_[CIRCLE_MAX];           // 0x048
        dss::Fix32 stampRate_[3];               // 0x05C per stamp
        CourseParam param_[PARAM_MAX];          // 0x068
        int courseIndex_;                       // 0x158 CurlingCource record
        unsigned short score_;                  // 0x15C
        unsigned short needScore_;              // 0x15E score needed to clear the course
        unsigned short stampDir_;               // 0x160 jump angle
        dss::Fix32 slope_;                      // 0x164
        int slopeDir_;                          // 0x168 0x4000: towards +x
        int phaseWait_;                            // 0x16C the stone is not moving yet
        int bustCount_;                            // 0x170 count of special hits
        int unused_174;                            // 0x174
        int unused_178;                            // 0x178
        int stoneErased_;                            // 0x17C the stone fell or was erased
        int centerCircle_;                            // 0x180 the stone stopped in the center circle

        CurlingCourseState();
        ~CurlingCourseState();
        void setup(int course);
        void initCourseSetting();
        int getCourseType();
        int getNeedBustCount();
        void addScore(int score);
        void setScore(int score);
        bool calcCircleScore(dss::Fix32Vector3& pos);
        void calcJumpScore(dss::Fix32Vector3& pos);
        dss::Fix32Vector3 getHighScorePosition(int score);
        bool isJumpSuccess(dss::Fix32Vector3& pos);
        void shuffleParam(CourseParam& param, int* uid);
        CourseParam* getCourseParaFromId(int uid);
        int isCameraEndMove();
        dss::Fix32 getStopCameraPosZ();
        dss::Fix32 getStopCameraDistance();
        int getStopCameraFrame();
    };
}

extern curling::CurlingCourseState data_ov002_021392c8;
