#include "main/window/ScreenEffectManager.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/global/Global.hpp"
#include "main/object/DSSAObject.hpp"
#include "nitro/g3.hpp"
#include "nitro/fx/fx_trig.h"
#include "nnsys/g3d.hpp"
#include "nitro/fx.hpp"
#include "main/menu/MenuManager.hpp"

#pragma thumb on

inline void dss::DisplayPluginCapture::SetBlur(int eva, int evb)
{
    if (eva != 0 || evb != 0) {
        blur_ = 1;
    } else {
        blur_ = 0;
    }
    eva_ = eva;
    evb_ = evb;
}

inline bool window::ScreenEffectBase::isActive()
{
    return (flag_ & FLAG_ACTIVE) ? true : false;
}

void window::ScreenEffectTravelDoor::setup()
{
    tilesX_ = 0x20;
    tilesY_ = 0x18;
    alpha_ = 0x1f;
    scale_ = dss::Fix32(0x8000);
    counter_ = 0;
    angle_ = 0xffff;
    speed_ = 100;
    travelBack_ = 0;
    ScreenEffectBase::setup();
    MenuManager::requestMenuMode(MENUDISPLAY_EXTRA);
}

void window::ScreenEffectTravelDoor::draw()
{
    if (isActive() == false) {
        return;
    }
    dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(4, 12);
    int blend = dss::clamp<int>(counter_ / 2, 0, 16);
    if (travelBack_) {
        blend = 16 - blend;
    }
    dss::g_DISPLAYPLUGIN_CAPTURE.SetBlur(blend, blend);
    ScreenEffectCamera::getSingleton()->draw();
    {
        VecFx32 scale = {FX32_ONE, FX32_ONE, FX32_ONE};
        VecFx32 trans = {0, 0, 0};
        MtxFx33 baseRot;
        MTX_Identity33_(&baseRot);
        func_0201410c(&scale);
        func_0200f888(&baseRot, &data_020a67a0.prmBaseRot);
        data_020a67a0.flag &= ~0xa4;
        func_020140e8((dss::Fix32Vector3*)&trans);
        func_020140bc();
    }
    func_020163e4();
    int fade = counter_;
    if (travelBack_) {
        fade = 0x26 - fade;
        if (fade < 0) {
            int blur = 4 - fade;
            int blur2 = fade + 0xc;
            dss::clamp<int>(blur, 0, 16);
            dss::clamp<int>(blur2, 0, 16);
            dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(blur, blur2);
            fade = 0;
        }
    } else if (fade == 0) {
        g_Global.fadeOutBlack(0x3c, true);
    }
    for (int i = 0; i < 0x20; i++) {
        for (int j = 0; j < 0x18; j++) {
            G3_PushMtx();
            G3_Scale(0x8000, 0x8000, 0x8000);
            G3_RotZ(FX_SinIdx(angle_), FX_CosIdx(angle_));
            int index = j + i * 0x18;
            G3_Translate(gScreenEffectPanels[index].x, gScreenEffectPanels[index].y, gScreenEffectPanels[index].z);
            setPolygonParams(0x18);
            G3_Begin(1);
            for (int n = 0; n < 4; n++) {
                VecFx16 dir;
                VecFx16 pos;
                pos.x = gScreenEffectPanels[index].x + gScreenEffectPanels[index].vertex[n][0];
                pos.y = gScreenEffectPanels[index].y + gScreenEffectPanels[index].vertex[n][1];
                pos.z = gScreenEffectPanels[index].z + gScreenEffectPanels[index].vertex[n][2];
                VEC_Fx16Normalize(&pos, &dir);
                int dx = (dir.x >> 8) * fade;
                short vx = gScreenEffectPanels[index].vertex[n][0] - dx;
                short vy = gScreenEffectPanels[index].vertex[n][1] - (dir.y >> 8) * fade;
                short ox = dss::abs<short>(pos.x) - dss::abs<int>(dx);
                short oy = dss::abs<short>(pos.y) - dss::abs<int>((dir.y >> 8) * fade);
                if (ox < 0) {
                    vx = -pos.x;
                }
                if (oy < 0) {
                    vy = -pos.y;
                }
                G3_Color(0x7fff);
                G3_TexCoord(gScreenEffectPanels[index].texCoord[n][0], gScreenEffectPanels[index].texCoord[n][1]);
                G3_Vtx(vx, vy, gScreenEffectPanels[index].vertex[n][2]);
            }
            G3_PopMtx(1);
        }
    }
    counter_++;
    if (travelBack_ == 0 || angle_ != 0) {
        angle_ += speed_;
        if (angle_ >= 0xffff) {
            angle_ -= 0xffff;
        }
        if (angle_ < 0) {
            angle_ += 0xffff;
        }
    }
}

bool window::ScreenEffectTravelDoor::isEnd()
{
    if (counter_ > 0x32 && !travelBack_) {
        dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(16, 0);
        return true;
    }
    if (counter_ > 0x32 && travelBack_) {
        travelBack_ = 0;
        dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(16, 0);
        MenuManager::requestMenuMode(MENUDISPLAY_OFF);
        return true;
    }
    return false;
}

void window::ScreenEffectTravelDoor::setTravelBack(int travelBack)
{
    travelBack_ = travelBack;
    if (travelBack) {
        speed_ = 100;
        angle_ = 0xffff - speed_ * 0x26;
    } else {
        speed_ = -100;
        angle_ = 0xffff;
    }
}
