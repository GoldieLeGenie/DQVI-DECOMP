#pragma ipa file
#include "main/ceremony/CeremonySystems.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/RegionInitializer.hpp"
#include "main/fld/FLDObject.hpp"
#include "main/global/Global.hpp"
#include "main/menu/MenuFadePicture.hpp"
#include "main/sound/Sound.hpp"
#include "main/status/GameStatus.hpp"
#include "ov004/ceremony/CeremonyStage.hpp"

// DQ VI CeremonyStage fields set by the opening
struct CeremonyStageView {
    char unused_000[0x60];
    char object_[0x308 - 0x60];                 // 0x060 fld::FLDObject
    fx32 distance_;                             // 0x308
    char unused_30c[0x924 - 0x30C];
    int cameraFlag_[2];                         // 0x924
};

inline LZDataObject::LZDataObject()
{
}

#pragma thumb on

inline DSSAObject2D::DSSAObject2D()
{
}

inline DSSAObject2D::~DSSAObject2D()
{
}

ceremony::CeremonyOpeningSystem::CeremonyOpeningSystem()
{
}

ceremony::CeremonyOpeningSystem::~CeremonyOpeningSystem()
{
}

ceremony::CeremonyOpeningSystem* ceremony::CeremonyOpeningSystem::getSingleton()
{
    static CeremonyOpeningSystem m_singleton;
    return &m_singleton;
}

void ceremony::CeremonyOpeningSystem::initialize()
{
    char path[0x80];
    DSSAObject::setDefaultScale(dss::Fix32(0x320));
    DSSAObject::setPriority(1);
    makePath(path, 0x80, 0, 0);
    logoTexData_.setup(path, 1, 1);
    logoTex_ = (TextureObject*)logoTexData_.getAddr();
    logoTex_->loadToVram(1);
    for (int i = 0; i < 2; i++) {
        makePath(path, 0x80, 1, i + 1);
        logoData_[i].setup(path, 0, 1);
        logo_[i].setup(logoData_[i].getAddr());
        logo_[i].setTexture(logoTex_);
        logo_[i].pause(1);
    }
    Sound::bgmStop(15);
    makePath(path, 0x80, 2, 0);
    staffTexData_.setup(path, 1, 1);
    staffTex_ = (TextureObject*)staffTexData_.getAddr();
    staffTex_->loadToVram(1);
    makePath(path, 0x80, 3, 0);
    staffData_.setup(path, 1, 1);
    staff_.setup(staffData_.getAddr());
    staff_.setTexture(staffTex_);
    staff_.pause(1);
    makePath(path, 0x80, 4, 0);
    flareTexData_.setup(path, 1, 1);
    flareTex_ = (TextureObject*)flareTexData_.getAddr();
    flareTex_->loadToVram(1);
    makePath(path, 0x80, 5, 0);
    flareData_.setup(path, 1, 1);
    flare_.setup(flareData_.getAddr());
    flare_.setTexture(flareTex_);
    flare_.pause(1);
    state_ = OPENING_WAIT;
    frame_ = 0;
    CeremonyStageView* stage = (CeremonyStageView*)CeremonyStage::getSingleton();
    stage->cameraFlag_[0] = 0;
    ((fld::FLDObject*)stage->object_)->SetCameraNo(1, 0);
    stage = (CeremonyStageView*)CeremonyStage::getSingleton();
    stage->cameraFlag_[1] = 0;
    ((fld::FLDObject*)stage->object_)->SetCameraNo(2, 1);
    ((CeremonyStageView*)CeremonyStage::getSingleton())->distance_ = dss::Fix32(0xe6L).value;
    CeremonyCamera::getSingleton()->camera_.m_camera0.setNear(0x200);
    CeremonyCamera::getSingleton()->camera_.m_camera1.setNear(0x200);
    gMenuFadePicture.load("data/G2D/SYSTEM/dq6credit.bgc", "data/G2D/SYSTEM/dq6credit.bgp");
    gMenuFadePicture.x_ = 0;
    gMenuFadePicture.y_ = 0xa0;
    gMenuFadePicture.w_ = 0x100;
    gMenuFadePicture.h_ = 0x20;
}

void ceremony::CeremonyOpeningSystem::terminate()
{
    Sound::strmStop(15);
    logoTex_->freeVram();
    logoTexData_.cleanup();
    for (int i = 0; i < 2; i++) {
        logo_[i].cleanup();
        logoData_[i].cleanup();
    }
    staffTex_->freeVram();
    staffTexData_.cleanup();
    staff_.cleanup();
    staffData_.cleanup();
    flareTex_->freeVram();
    flareTexData_.cleanup();
    flare_.cleanup();
    flareData_.cleanup();
    Sound::strmStop(0);
    gMenuFadePicture.close();
    gMenuFadePicture.cleanup();
}

void ceremony::CeremonyOpeningSystem::execute()
{
    switch (state_) {
    case OPENING_WAIT:
        if (frame_ == 30) {
            setState(OPENING_STAFF);
            Sound::strmPlay(0);
            staff_.start(0);
        }
        break;
    case OPENING_STAFF:
        if (staff_.isEnd()) {
            staff_.pause(1);
        }
        if (frame_ == 0x4a6) {
            flare_.start(0);
        }
        if (frame_ == 0x4ee) {
            setState(OPENING_LOGO);
            logo_[0].start(0);
        }
    case OPENING_LOGO:
        if (state_ == OPENING_LOGO && frame_ == 0xb4) {
            gMenuFadePicture.open();
        }
        if (dss::g_Pad.edge() != 0 && ((dss::g_Pad.edge() & 0xcf3) || (dss::g_Pad.edge() & 8))) {
            setState(OPENING_SKIP);
            Sound::strmStop(15);
        } else if (!Sound::isStrmPlaying() && frame_ > 30) {
            setState(OPENING_END);
            Sound::strmStop(15);
        }
        break;
    case OPENING_END:
        g_Global.startLogo();
        setState(OPENING_STOP);
        break;
    case OPENING_SKIP:
        g_Global.loadGame();
        setState(OPENING_STOP);
        break;
    }
    frame_++;
}

void ceremony::CeremonyOpeningSystem::draw()
{
    if (state_ <= OPENING_STAFF) {
        if (!staff_.isPause()) {
            drawStaff();
        }
    } else {
        drawLogo();
    }
    drawFlare();
}

void ceremony::CeremonyOpeningSystem::setState(int state)
{
    state_ = state;
    frame_ = 0;
}

void ceremony::CeremonyOpeningSystem::drawStaff()
{
    if (getDisplayFrame() & 1) {
        dss::Fix32Vector3 position(0, 0, 0x400);
        staff_.setPosition(position);
        staff_.draw();
        staff_.execute();
    } else {
        dss::Fix32Vector3 position(0, 0x100, 0x400);
        staff_.setPosition(position);
        staff_.draw();
    }
}

void ceremony::CeremonyOpeningSystem::drawLogo()
{
    if (getDisplayFrame() & 1) {
        dss::Fix32Vector3 position(0, 0, 0x400);
        for (int i = 0; i < 2; i++) {
            logo_[i].setPosition(position);
            if (!logo_[i].isPause()) {
                logo_[i].draw();
                logo_[i].execute();
            }
        }
        if (logo_[0].isEnd() && !logo_[0].isPause()) {
            logo_[0].pause(1);
            logo_[1].start(0);
        }
        if (logo_[1].isEnd() && !logo_[1].isPause()) {
            logo_[1].start(0);
        }
    }
}

void ceremony::CeremonyOpeningSystem::drawFlare()
{
    if (!flare_.isPause()) {
        dss::Fix32Vector3 position;
        if (!(getDisplayFrame() & 1)) {
            position.vx.value = 0;
            position.vy.value = 0;
            position.vz.value = 0x400000;
        } else {
            position.vx.value = 0;
            position.vy.value = -0x100000;
            position.vz.value = 0x400000;
        }
        flare_.setPosition(position);
        flare_.execute();
        flare_.draw();
        if (flare_.isEnd()) {
            flare_.pause(1);
        }
    }
}

void ceremony::CeremonyOpeningSystem::makePath(char* path, int size, int kind, int index)
{
    const char* region;
    const char* language;
    const char* languageJP;
    const char* languageEU;
    const char* languageNA;
    switch (getGameRegion()) {
    case 1:
        region = "JP";
        break;
    case 2:
        region = "NA";
        break;
    case 3:
        region = "EU";
        break;
    }
    switch (status::g_Game.language_) {
    case 0:
        languageJP = "ja";
        languageNA = "en";
        languageEU = "en";
        break;
    case 1:
        languageJP = "ja";
        languageNA = "en";
        languageEU = "en";
        break;
    case 2:
        languageJP = "ja";
        languageNA = "fr";
        languageEU = "fr";
        break;
    case 3:
        languageJP = "ja";
        languageNA = "en";
        languageEU = "de";
        break;
    case 4:
        languageJP = "ja";
        languageNA = "en";
        languageEU = "it";
        break;
    case 5:
        languageJP = "ja";
        languageNA = "es";
        languageEU = "es";
        break;
    }
    if (getGameRegion() == 1) {
        language = languageJP;
    }
    if (getGameRegion() == 2) {
        language = languageNA;
    }
    if (getGameRegion() == 3) {
        language = languageEU;
    }
    switch (kind) {
    case 0:
        dss::sprintf_s(path, size, "data/opening/NEW/dq6ds_logo_%s_%s.tex.lz", region, language);
        break;
    case 1:
        dss::sprintf_s(path, size, "data/opening/NEW/dq6ds_logo%d.dssa.lz", index);
        break;
    case 2:
        dss::sprintf_s(path, size, "data/opening/staff.tex.lz");
        break;
    case 3:
        dss::sprintf_s(path, size, "data/opening/staff.dssa.lz");
        break;
    case 4:
        dss::sprintf_s(path, size, "data/opening/%s/%s/lensflare.tex.lz", region, language);
        break;
    case 5:
        dss::sprintf_s(path, size, "data/opening/%s/%s/lensflare.dssa.lz", region, language);
        break;
    }
}
