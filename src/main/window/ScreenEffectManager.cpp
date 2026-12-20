#include "main/window/ScreenEffectManager.hpp"
#include "main/cmn/CommonParticleEmitter.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/menu/MenuOverlay.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov005/fld/FieldStage.hpp"


// DQ VI FieldStage: the pause flag of the field data
struct FieldStagePauseView {
    char fieldStageHead_[0x5f8c];
    int pause_;                                 // 0x5F8C
};

inline bool window::ScreenEffectBase::isActive()
{
    return (flag_ & FLAG_ACTIVE) ? true : false;
}

inline bool window::ScreenEffectBase::isSetup()
{
    return (flag_ & FLAG_SETUP) ? true : false;
}

inline void cmn::CommonParticleEmitter::pause(bool flag)
{
    stop_ = flag;
}

inline void fld::FieldStage::pause(int flag)
{
    ((FieldStagePauseView*)this)->pause_ = flag;
    cmn::CommonParticleEmitter::getSingleton()->pause(flag);
}

int window::ScreenEffectManager::travelFlag_;
window::ScreenEffectManager window::gScreenEffect;

#pragma thumb on

void window::ScreenEffectManager::initialize()
{
    effectMode_ = PLAY_BACK_NONE;
    effect_ = NULL;
    soundCounter_ = 0;
    if (travelFlag_) {
        dss::g_DISPLAYPLUGIN_DOUBLE3D.ReqBlurMode(1);
        dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(0, 16);
    }
    setupFlag_ = 0;
}

void window::ScreenEffectManager::execute()
{
    switch (effectMode_) {
    case PLAY_BACK_TABI:
        if (soundCounter_ == 15) {
            SoundManager::playSe(0x451, 0);
        }
        if (tabiEffect_.travelBack_) {
            if (!effect_->isActive()) {
                g_Global.fadeOutBlack(1, true);
            } else if (!oldFlag_) {
                g_Global.fadeInBlack(60);
            }
            oldFlag_ = effect_->isActive();
        }
        break;
    case PLAY_BACK_RANARUTA:
        if (soundCounter_ == 15) {
            SoundManager::playSe(0x23d, 0);
        }
        break;
    case PLAY_BACK_EXTRA_MENU:
        if (soundCounter_ == 20) {
            g_Global.fadeOutBlack(30, true);
        }
        extraMenuEffect_.execute();
        soundCounter_++;
        break;
    case PLAY_BACK_EXTRA_MENU_BACK:
        extraMenuEffect_.execute();
        soundCounter_++;
        break;
    }
    if (effect_ != NULL) {
        effect_->execute();
        soundCounter_++;
    }
}

void window::ScreenEffectManager::draw()
{
    if (effectMode_ == PLAY_BACK_CURE_FLOOR) {
        cureFloorUpdate();
        return;
    }
    if (effect_ != NULL) {
        effect_->draw();
    }
}

void window::ScreenEffectManager::terminate()
{
    if (effectMode_ == PLAY_BACK_EXTRA_MENU || effectMode_ == PLAY_BACK_EXTRA_MENU_BACK) {
        extraMenuEffect_.terminate();
        effectMode_ = PLAY_BACK_NONE;
    }
    if (effect_ != NULL) {
        if (utl::PartUtility::isTownPart()) {
            twn::TownStageManager::getSingleton()->pause(0);
        } else if (utl::PartUtility::isFieldPart()) {
            fld::FieldStage::getSingleton()->pause(0);
        }
        setupFlag_ = 0;
        effect_->terminate();
        effect_ = NULL;
        effectMode_ = PLAY_BACK_NONE;
        soundCounter_ = 0;
    }
}

void window::ScreenEffectManager::cleanUp()
{
    if (effectMode_ == PLAY_BACK_EXTRA_MENU || effectMode_ == PLAY_BACK_EXTRA_MENU_BACK) {
        extraMenuEffect_.terminate();
        setupFlag_ = 0;
        effectMode_ = PLAY_BACK_NONE;
    }
    if (effect_ != NULL) {
        setupFlag_ = 0;
        effect_->terminate();
        effect_ = NULL;
        if (effectMode_ == PLAY_BACK_TABI) {
            unloadWindowOverlay();
            loadWindowOverlay(1, 0);
        }
        effectMode_ = PLAY_BACK_NONE;
        dss::g_DISPLAYPLUGIN_DOUBLE3D.ReqBlurMode(0);
    }
}

void window::ScreenEffectManager::effectStart(PLAY_BACK_EFFECT mode)
{
    effectMode_ = mode;
    soundCounter_ = 0;
    switch (effectMode_) {
    case PLAY_BACK_CURE_FLOOR:
        cureFloorSetup();
        break;
    case PLAY_BACK_TABI:
        effect_ = &tabiEffect_;
        effect_->setup();
        if (travelFlag_) {
            g_Global.fadeOutBlack(1, true);
            tabiEffect_.setTravelBack(true);
            travelFlag_ = false;
        }
        break;
    case PLAY_BACK_RANARUTA:
        effect_ = &ranarutaEffect_;
        effect_->setup();
        break;
    case PLAY_BACK_BATTLE:
        effect_ = &battleEffect_;
        effect_->setup();
        break;
    case PLAY_BACK_RIREMITO:
        effect_ = &riremitoEffect_;
        effect_->setup();
        break;
    case PLAY_BACK_EXTRA_MENU:
        extraMenuEffect_.setup();
        break;
    case PLAY_BACK_EXTRA_MENU_BACK:
        extraMenuEffect_.setup();
        extraMenuEffect_.reverse_ = 1;
        break;
    }
    if (utl::PartUtility::isTownPart()) {
        BillboardCharacter::setAllCharaAnim(false);
    } else if (utl::PartUtility::isFieldPart()) {
        SpriteCharacter::setAllCharaAnim(0);
    }
    setupFlag_ = 1;
}

bool window::ScreenEffectManager::isActivate()
{
    if (effect_ != NULL) {
        return effect_->isActive();
    }
    return false;
}

bool window::ScreenEffectManager::isActiveSetup()
{
    if (effect_ != NULL) {
        return effect_->isSetup();
    }
    return false;
}

int window::ScreenEffectManager::isEnd()
{
    int result = true;
    switch (effectMode_) {
    case PLAY_BACK_EXTRA_MENU:
    case PLAY_BACK_EXTRA_MENU_BACK:
        result = extraMenuEffect_.end_;
        break;
    default:
        if (effect_ != NULL) {
            result = effect_->isEnd();
        }
        break;
    }
    if (result) {
        if (utl::PartUtility::isTownPart()) {
            twn::TownStageManager::getSingleton()->pause(0);
            BillboardCharacter::setAllCharaAnim(true);
        } else if (utl::PartUtility::isFieldPart()) {
            fld::FieldStage::getSingleton()->pause(0);
            SpriteCharacter::setAllCharaAnim(1);
        }
    }
    return result;
}

void window::ScreenEffectManager::cureFloorSetup()
{
    fade_ = 0;
    g_GlobalSpriteFade.state_ = FadeEffector::FADE_IN_BLACK;
    g_GlobalSpriteFade.count_ = 0;
    g_GlobalSpriteFade.frames_ = 30;
    g_GlobalSpriteFade.sprite_[0].setColor(31, 31, 31);
    g_GlobalSpriteFade.sprite_[1].setColor(31, 31, 31);
    g_GlobalSpriteFade.sprite_[0].enable_ = 1;
    g_GlobalSpriteFade.sprite_[1].enable_ = 1;
    if (g_GlobalSpriteFade.mainEnable_ == 0) {
        g_GlobalSpriteFade.sprite_[0].enable_ = 0;
    }
    if (g_GlobalSpriteFade.subEnable_ == 0) {
        g_GlobalSpriteFade.sprite_[1].enable_ = 0;
    }
    g_GlobalSpriteFade.mainEnable_ = 1;
    g_GlobalSpriteFade.subEnable_ = 1;
    g_GlobalGamePartManager.addPart(&g_GlobalSpriteFade);
    twn::TownPlayerManager::getSingleton().setLock(true);
    SoundManager::playSe(0x469, 0);
}

void window::ScreenEffectManager::cureFloorUpdate()
{
    if (g_GlobalSpriteFade.count_ == g_GlobalSpriteFade.frames_) {
        if (!fade_) {
            switch (g_GlobalSpriteFade.state_) {
            case FadeEffector::FADE_NONE:
                g_GlobalSpriteFade.state_ = FadeEffector::FADE_OUT_BLACK;
                break;
            case FadeEffector::FADE_IN_BLACK:
                g_GlobalSpriteFade.state_ = FadeEffector::FADE_OUT_WHITE;
                break;
            default:
                g_GlobalSpriteFade.state_ = FadeEffector::FADE_OUT_BLACK;
                break;
            }
            g_GlobalSpriteFade.count_ = 0;
            g_GlobalSpriteFade.frames_ = 30;
            g_GlobalSpriteFade.sprite_[0].enable_ = 1;
            g_GlobalSpriteFade.sprite_[1].enable_ = 1;
            if (g_GlobalSpriteFade.mainEnable_ == 0) {
                g_GlobalSpriteFade.sprite_[0].enable_ = 0;
            }
            if (g_GlobalSpriteFade.subEnable_ == 0) {
                g_GlobalSpriteFade.sprite_[1].enable_ = 0;
            }
            g_GlobalSpriteFade.mainEnable_ = 1;
            g_GlobalSpriteFade.subEnable_ = 1;
            g_GlobalGamePartManager.addPart(&g_GlobalSpriteFade);
            fade_ = 1;
            return;
        }
        SoundManager::playSe(0x1f5, 0);
        twn::TownPlayerManager::getSingleton().setLock(false);
        effectMode_ = PLAY_BACK_NONE;
    }
}
