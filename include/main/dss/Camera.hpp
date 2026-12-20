#pragma once
#include "main/dss/DssUtils.hpp"
#include "nitro/g3.hpp"
#include "nnsys/g3d.hpp"

namespace dss {
    struct CameraPerspective {
        unsigned int m_fovySin;                 // 0x00
        unsigned int m_fovyCos;                 // 0x04
        int m_aspect;                           // 0x08
        int m_near;                             // 0x0C
        int m_far;                              // 0x10
    };

    struct Camera {
        // vtable                               // 0x00
        Vector3<short> m_angle;                 // 0x04
        Fix32Vector3 m_target_pos;              // 0x0C
        Fix32Vector3 m_pos;                     // 0x18
        Fix32Vector3 m_direction;               // 0x24
        Fix32Vector3 m_up;                      // 0x30
        Fix32Vector3 m_lookDir;                    // 0x3C normalized target - position
        Fix32 m_distance;                       // 0x48
        Fix32 m_distanceSq;                     // 0x4C
        int m_fov2;                             // 0x50
        Fix32 m_scaleW;                         // 0x54
        CameraPerspective m_perspective;     // 0x58
        int m_noUpdate;                             // 0x6C

        Camera();
        virtual void update();
        virtual void calcPosition();
        void setup();
        void calcLookDirection();
        void calcRotXYZ();                      // DQ VI: position from the target and the three angles
        void applyCamera();
        void setPosition(const Fix32Vector3& pos);
        Fix32Vector3& getPosition();
        void setTarget(const Fix32Vector3& target);
        Fix32Vector3& getTarget();
        void setAngle(const Vector3<short>& angle);
        Vector3<short>& getAngle();
        void setDistance(const Fix32& distance);
        Fix32& getDistance();
        Fix32& getDistanceSq();
        Fix32Vector3& getDirection();
        void setFOV(unsigned int sin, unsigned int cos);
        void setFOV2(int fovy);
        int getFOV2();
        void setScaleW(Fix32 scaleW);
        void setNear(int value);
        void setFar(int value);
    };
}

namespace dss {
    // Cameras of the two screens (main 0x02051bd4)
    struct DualCameraBase {
        // vtable                               // 0x000
        Camera m_camera0;                         // 0x004
        Camera m_camera1;                         // 0x074
        int m_cameraNo;                            // 0x0E4 current screen camera

        DualCameraBase();
        virtual void setup();                   // DQ VI: setup of both cameras
        virtual void update();
        virtual void calcPosition();
        void updateCameraNo();
        void applyCamera();                // update, calc and apply the cameras
        void applyG3d();                // apply the camera of the current screen
        Fix32Vector3& getPosition(int screen);
        void setTarget(const Fix32Vector3& target, int screen);
        Fix32Vector3& getTarget(int screen);
        Camera* getCamera(int screen) { return screen == 0 ? &m_camera0 : &m_camera1; }
    };

    struct DualCamera : DualCameraBase {
        Fix32 m_offset;                         // 0x0E8 offset
        short m_dirOffset;                      // 0x0EC direction offset
        Vector3<short> unused_0ee;                 // 0x0EE
        Vector3<short> unused_0f4;                 // 0x0F4
        int unused_0fc;                            // 0x0FC
        int m_pursue;                           // 0x100
        int m_rotXYZ;                           // 0x104 DQ VI: camera 0 placed by calcRotXYZ
        int m_calcCamera0;                      // 0x108 DQ VI
        int m_calcCamera1;                      // 0x10C DQ VI

        DualCamera();
        virtual void setup();
        virtual void update();
        virtual void calcPosition();
        void setDistance(Fix32 distance);
        void setAngle(Vector3<short> angle);
        void setRotXYZ(Vector3<short> angle);
        void setOffset(Fix32 offset);
        void setFOV2(int fovy);
        void setScaleW(Fix32 scaleW);
    };
}

// dss::Camera subclass whose target follows position + angle (main 0x02051ffc); idk the real name yet
struct FreeCamera : dss::Camera {
    FreeCamera();
    virtual void update();
    virtual void calcPosition();
};

// DQ VI: dss::Camera turning around its target with the pad (B + up/down: distance, Y + up/down: pitch,
// up/down: target height, left/right: yaw); idk the real name yet
struct PadCamera : dss::Camera {
    PadCamera();
    virtual void update();
    virtual void calcPosition();
};

extern short g_defaultCameraAngle[4];
extern int g_fovSinCosTable[40][2];
