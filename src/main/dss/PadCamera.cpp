#pragma ipa file
#pragma thumb on
#include "main/dss/Camera.hpp"
#include "main/dss/Matrix43.hpp"
#include "main/dss/Pad.hpp"
#include "nitro/pad.h"

namespace dss {
    template <typename T> T max(T a, T b)
    {
        return (a > b) ? a : b;
    }

    template <typename T> T min(T a, T b)
    {
        return (a < b) ? a : b;
    }

    template <typename T> T clamp(T a, T b, T c)
    {
        return min(max(a, b), c);
    }
}

static PadCamera s_camera;

static const dss::Fix32 s_unk0(0.0625f);
static const dss::Fix32 s_unk1(150L);
static const dss::Fix32 s_unk2(4L);
static const dss::Fix32 s_unk3(4L);
static const dss::Fix32 s_unk4(-4L);

PadCamera::PadCamera()
{
    m_pos.setFix32(0, 0, 10);
    m_up.setFix32(0, 1, 0);
    m_angle.set(0, 0, 0);
    setDistance(dss::Fix32(16L));
}

void PadCamera::update()
{
    if (dss::g_Pad.pad() & PAD_BUTTON_B) {
        if (dss::g_Pad.pad() & PAD_KEY_DOWN) {
            m_distance += s_unk0;
            m_distance = dss::clamp<dss::Fix32>(m_distance, s_unk2, s_unk1);
        }
        if (dss::g_Pad.pad() & PAD_KEY_UP) {
            m_distance -= s_unk0;
            m_distance = dss::clamp<dss::Fix32>(m_distance, s_unk2, s_unk1);
        }
    } else if (dss::g_Pad.pad() & PAD_BUTTON_Y) {
        if (dss::g_Pad.pad() & PAD_KEY_UP) {
            m_angle.vx += 0x100;
            m_angle.vx = dss::clamp<short>(m_angle.vx, -0x3f00, 0x3f00);
        }
        if (dss::g_Pad.pad() & PAD_KEY_DOWN) {
            m_angle.vx -= 0x100;
            m_angle.vx = dss::clamp<short>(m_angle.vx, -0x3f00, 0x3f00);
        }
    } else {
        if (dss::g_Pad.pad() & PAD_KEY_UP) {
            m_target_pos.vy += s_unk0;
        }
        if (dss::g_Pad.pad() & PAD_KEY_DOWN) {
            m_target_pos.vy -= s_unk0;
        }
        if (dss::g_Pad.pad() & PAD_KEY_LEFT) {
            m_angle.vy -= 0x100;
        }
        if (dss::g_Pad.pad() & PAD_KEY_RIGHT) {
            m_angle.vy += 0x100;
        }
    }
}

void PadCamera::calcPosition()
{
    dss::Matrix43 rotX;
    dss::Matrix43 rotY;
    rotX.setRotX(m_angle.vx);
    rotY.setRotY(m_angle.vy);
    m_pos.setFix32(0, 0, 1);
    m_pos *= m_distance;
    m_pos = rotX * m_pos;
    m_pos = rotY * m_pos;
    m_pos = m_target_pos + m_pos;
    m_direction = m_target_pos + m_pos;
}
