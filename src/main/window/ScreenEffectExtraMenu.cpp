#include "main/window/ScreenEffectManager.hpp"
#include "main/cmn/CommonParticleEmitter.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov005/fld/FieldStage.hpp"

// DQ VI FieldStage: the pause flag of the field data
struct FieldStagePauseView {
    char fieldDataHead_[0x5f8c];
    int pause_;                                 // 0x5F8C
};

inline void cmn::CommonParticleEmitter::pause(bool flag)
{
    stop_ = flag;
}

inline void fld::FieldStage::pause(int flag)
{
    ((FieldStagePauseView*)this)->pause_ = flag;
    cmn::CommonParticleEmitter::getSingleton()->pause(flag);
}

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

#pragma thumb on

window::ScreenEffectExtraMenu::ScreenEffectExtraMenu()
{
    initialize();
}

window::ScreenEffectExtraMenu::~ScreenEffectExtraMenu()
{
}

void window::ScreenEffectExtraMenu::initialize()
{
    counter_ = 0;
    end_ = 0;
    reverse_ = 0;
    frame_ = 0;
}

void window::ScreenEffectExtraMenu::setup()
{
    initialize();
}

void window::ScreenEffectExtraMenu::terminate()
{
    requestOffMode();
    reverse_ = 0;
}

void window::ScreenEffectExtraMenu::execute()
{
    if (frame_ <= 2) {
        if (frame_ == 2) {
            if (utl::PartUtility::isTownPart()) {
                twn::TownStageManager::getSingleton()->pause(1);
            } else {
                fld::FieldStage::getSingleton()->pause(1);
            }
            requestExtraMode();
        }
        frame_++;
        return;
    }
    if (!isRequesting()) {
        int counter = counter_;
        int blend = counter % 6;
        if (reverse_) {
            blend = 6 - blend;
            blend += (60 - counter) / 6;
        } else {
            blend += counter / 6;
        }
        setBlend(blend, 0);
        if (counter_ >= 60) {
            end_ = 1;
        }
        counter_++;
    }
}

void window::ScreenEffectExtraMenu::requestExtraMode()
{
    MenuManager::requestMenuMode(MENUDISPLAY_EXTRA);
}

void window::ScreenEffectExtraMenu::requestOffMode()
{
    MenuManager::requestMenuMode(MENUDISPLAY_OFF);
}

int window::ScreenEffectExtraMenu::isRequesting()
{
    return MenuManager::isRequesting();
}

void window::ScreenEffectExtraMenu::setBlend(int eva, int evb)
{
    eva = dss::clamp<int>(eva, 0, 15);
    evb = dss::clamp<int>(evb, 0, 15);
    dss::g_DISPLAYPLUGIN_CAPTURE.SetBlur(eva, evb);
}
