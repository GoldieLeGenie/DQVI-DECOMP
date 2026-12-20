#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/dss/Camera.hpp"
#include "main/cmn/MoveBase.hpp"
#include "ov001/town/camera/CameraControlBase.hpp"
#include "ov001/town/camera/ControlAngleRotation.hpp"
#include "ov001/town/camera/ControlBattleCameraPlaying.hpp"
#include "ov001/town/camera/ControlCameraVibration.hpp"
#include "ov001/town/camera/ControlChangeDistance.hpp"
#include "ov001/town/camera/ControlEventCameraAllScreen.hpp"
#include "ov001/town/camera/ControlEventCameraDownScreen.hpp"
#include "ov001/town/camera/ControlEyeSettingPos.hpp"
#include "ov001/town/camera/ControlLookAtCharacter.hpp"
#include "ov001/town/camera/ControlLookAtPlayer.hpp"
#include "ov001/town/camera/ControlLookAtSettingPos.hpp"
#include "ov001/town/camera/ControlNormalEye.hpp"

// DQ VI (iOS twn::TownCamera): the town camera is driven by up to 5 camera controls
// (slot 0 target, 1 angle, 2 distance, 3 vibration, 4 eye). The control numbers (setup(no) / isEndNo):
// 0 LookAtPlayer, 1 LookAtCharacter, 2 LookAtSettingPos, 3 EventCameraAllScreen, 4 EventCameraDownScreen,
// 5 BattleCameraPlaying, 6 AngleRotation, 7 ChangeDistance, 8 CameraVibration, 9 NormalEye, 10 EyeSettingPos.
struct TownCamera {
    enum {
        CONTROL_MAX = 5,
    };

    dss::DualCamera camera_;                         // 0x000
    dss::Fix32 limitL;                                  // 0x110
    dss::Fix32 limitR;                                  // 0x114
    int cameraLock_;                                    // 0x118
    int flagRotateL;                                    // 0x11C
    int flagRotateR;                                    // 0x120
    int isPovMove_;                                     // 0x124 eye setting pos running
    int effect_;                                        // 0x128 script event camera (CmdSetEventCamera)
    int unused_12c;                                        // 0x12C
    int changeAngle_;                                   // 0x130 angle rotation running
    int isMove_;                                        // 0x134 target move running
    int changeDistance_;                                // 0x138 distance change running
    int eventCamera_;                                   // 0x13C stage camera animation (all screens)
    int playEventCamera_;                               // 0x140
    int changeDefaultAngleFlag_;                        // 0x144
    int endCameraReset_;                                // 0x148
    dss::Vector3<short> changeDefaultAngle_;            // 0x14C
    twn::ControlLookAtPlayer lookAtPlayer_;             // 0x154
    twn::ControlNormalEye normalEye_;                   // 0x160
    twn::ControlChangeDistance changeDistanceControl_;  // 0x168
    twn::ControlAngleRotation angleRotation_;           // 0x180
    twn::ControlLookAtSettingPos lookAtSettingPos_;     // 0x1D8
    twn::ControlLookAtCharacter lookAtCharacter_;       // 0x230
    twn::ControlEventCameraAllScreen eventAllScreen_;   // 0x23C
    twn::ControlEventCameraDownScreen eventDownScreen_; // 0x248
    twn::ControlEyeSettingPos eyeSettingPos_;           // 0x254
    twn::ControlBattleCameraPlaying battleCamera_;      // 0x2AC
    twn::ControlCameraVibration vibration_;             // 0x5A4
    twn::CameraControlBase* control_[CONTROL_MAX];      // 0x604

    TownCamera();
    ~TownCamera();
    static TownCamera* getSingleton();
    void initialize();
    void execute();
    void draw();
    void stopPlayEventCamera();
    void setDreamCameraSetting();
    void resetTownCameraSetting();
    void terminate();
    bool setAngleNorth(short& retAngle);
    bool rotateL();
    bool rotateR();
    void setLimitL(dss::Fix32 left);
    void setLimitR(dss::Fix32 right);
    void resetAngle();
    void store();
    void restore();
    void setDefaultAngle(dss::Vector3<short>& angle);
    void calcPositionFromAngle(dss::Vector3<short>& angle, dss::Fix32Vector3& pos, dss::Fix32Vector3& target);
    void setCameraLock(int flag);
    void setLockPov(int flag);
    void battleCameraSetting();
    void startBattleCameraAnim(int no);
    bool isEndEventCamera();
    bool isEndResetCameraMove();
    void resetCameraMove(int frame);
    void setMoveTo(dss::Fix32Vector3& target, int frame, bool absFlag);
    void setRotTo(dss::Vector3<short>& angle, int frame, bool absFlag);
    void setChangeDistance(int frame, dss::Fix32 end);
    void resetDistance(int frame);
    bool isEndChangeDistance();
    void startPlayEventCamera(int no);
    void setTargetPlayer(int flag);
    void setMoveTargetPlayer(int frame);
    void setMoveTragetChara(int index);
    void setShake(int type, int count);
    void setPovMove(dss::Fix32Vector3 target, int frame, int flag);
    void setControl(int index, twn::CameraControlBase* control);
    void clearControl();
    void checkChangeControl();
    void changeState(int no);
    void setNormalEye();                                // inline

    // inline accessors defined by their users
    bool isLimitRotate();
    bool isEndPovMove();
    bool isEndMotion();
    int isRotateL();
    int isRotateR();
};
