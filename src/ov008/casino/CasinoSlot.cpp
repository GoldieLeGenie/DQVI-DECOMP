#pragma ipa file
#include "ov012/casino/CasinoSlot.hpp"
#include "ov012/casino/CasinoCamera.hpp"
#include "ov012/casino/CasinoSlotCalc.hpp"
#include "ov012/casino/CasinoSlotEffect.hpp"
#include "ov012/casino/CasinoStage.hpp"
#include "main/leveldata/SlotDrum.hpp"
#include "ov019/materielmenu/MaterielMenu_WINDOW_MANAGER.hpp"

inline casino::CasinoMiniGameBase::~CasinoMiniGameBase()
{
}

#pragma thumb on
inline char* casino::CasinoSlot::getStageName()
{
    return (char*)stageSlot100;
}

inline void dss::DualCamera::setAngle(Vector3<short> angle)
{
    m_camera0.setAngle(angle);
}

inline void casino::CasinoStage::setRotObjectUid(int uid, dss::Fix32Vector3& angle)
{
    stage_.m_fld.SetMapUidRotFX32(uid, (VecFx32*)&angle);
}

#pragma explicit_zero_data on
static short cameraAngleX = -910;
static short cameraAngleY = 0;
static short cameraAngleZ = 0;
static float cameraDistance = 37.48f;
static int lampBlinkFrame = 64;
const char* casino::CasinoSlot::stageSlot100 = "e08din1";
#pragma explicit_zero_data reset

casino::CasinoSlot::CasinoSlot()
{
}

casino::CasinoSlot* casino::CasinoSlot::getSingleton()
{
    static CasinoSlot casinoSlot;
    return &casinoSlot;
}

void casino::CasinoSlot::initialize()
{
    dss::Vector3<short> slot_angle(cameraAngleX, cameraAngleY, cameraAngleZ);
    dss::Fix32 distance(cameraDistance);
    CasinoCamera* camera = CasinoCamera::getSingleton();
    camera->camera_.m_camera0.setDistance(distance);
    camera->camera_.m_camera1.setDistance(distance);
    CasinoCamera::getSingleton()->camera_.setAngle(slot_angle);
    CasinoCamera::getSingleton()->camera_.m_cameraNo = 1;
    camera = CasinoCamera::getSingleton();
    camera->camera_.m_camera0.setFOV2(12);
    camera->camera_.m_camera1.setFOV2(12);
    dq6::level::SlotDrum5Reel::setup();
    dq6::level::SlotDrum3Reel::setup();
    bingoType_ = 2;
    MaterielMenu_WINDOW_MANAGER::getSingleton()->openMaterielWindow(0x26);
}

void casino::CasinoSlot::terminate()
{
    dq6::level::SlotDrum5Reel::cleanup();
    dq6::level::SlotDrum3Reel::cleanup();
}

void casino::CasinoSlot::execute()
{
    int max = CasinoSlotCalc::getMaxBetCoin(slotType_);
    for (int i = 0; i < max; i++) {
        if (lineBingo[i]) {
            int count = bingoCounter[i] + 1;
            int interval = lampBlinkFrame / 2 - 1;
            bingoCounter[i] = count;
            if (interval == count) {
                playLightAnim(i);
            }
            if (lampBlinkFrame == bingoCounter[i]) {
                playDarkAnim(i);
                bingoCounter[i] = 0;
            }
        }
    }
}

void casino::CasinoSlot::draw()
{
}

void casino::CasinoSlot::playLightAnim(int pos)
{
    short line = pos % CasinoSlotCalc::getBingoLineMax(slotType_);
    if (slotType_ <= 9) {
        CasinoSlotEffect5Reel::playLightAnim(pos, hitData_[line], bingoType_);
        return;
    }
    turnLineLamp(pos, true);
    CasinoSlotEffect3Reel::playLightAnim(hitData_[line]);
}

void casino::CasinoSlot::playDarkAnim(int pos)
{
    short line = pos % CasinoSlotCalc::getBingoLineMax(slotType_);
    if (slotType_ <= 9) {
        CasinoSlotEffect5Reel::playDarkAnim(pos, hitData_[line], bingoType_);
        return;
    }
    turnLineLamp(pos, false);
    CasinoSlotEffect3Reel::playDarkAnim(hitData_[line]);
}

void casino::CasinoSlot::setSlotType(int type, int reel)
{
    slotType_ = type;
    setLampReelOff();
    if (type <= 9) {
        reelBase_ = 0x209;
        reelImage_ = 5;
        if (type != 9) {
            reel--;
        }
    } else {
        reelBase_ = 0x203;
        reelImage_ = 3;
    }
    for (int i = 0; i < reelMax; i++) {
        setUseReel(i, false);
        turnLampOff();
    }
    for (int i = 0; i < reelMax; i++) {
        lineBingo[i] = 0;
        bingoCounter[i] = 0;
    }
    setUseReel(reel, true);
}

void casino::CasinoSlot::rotReel(int index, unsigned short angle)
{
    dss::Fix32Vector3 ang;
    ang.vx.value = angle;
    CasinoStage::getSingleton()->setRotObjectUid(reelID[index], ang);
}

char* casino::CasinoSlot::getSlotStageName(int type)
{
    if (type <= 9) {
        return CasinoSlotEffect5Reel::getSlotStageName(type);
    }
    return (char*)CasinoSlotEffect3Reel::stageSlot;
}

void casino::CasinoSlot::stopEventAnim()
{
    CasinoStage::getSingleton()->stage_.eventAnim(0, 0);
    int max = CasinoSlotCalc::getMaxBetCoin(slotType_);
    for (int i = 0; i < max; i++) {
        lineBingo[i] = 0;
        bingoCounter[i] = 0;
    }
}

void casino::CasinoSlot::setUseReel(int type, int flag)
{
    for (int i = 0; i < reelImage_; i++) {
        CasinoStage::getSingleton()->setObjectDraw(i + (reelBase_ + type * reelImage_), flag, 1);
        if (flag) {
            reelID[i] = i + (reelBase_ + type * reelImage_);
        }
    }
}

void casino::CasinoSlot::turnLampOff()
{
    if (slotType_ <= 9) {
        CasinoSlotEffect5Reel::setLampOff();
        return;
    }
    CasinoSlotEffect3Reel::setLampOff();
}

void casino::CasinoSlot::turnBigBingoAnim()
{
    if (slotType_ <= 9) {
        CasinoSlotEffect5Reel::setBigBingoAnim();
    }
}

void casino::CasinoSlot::turnLineLamp(int line, bool flag)
{
    if (slotType_ <= 9) {
        CasinoSlotEffect5Reel::setLineLamp(line, flag);
        return;
    }
    CasinoSlotEffect3Reel::setLineLamp(line, flag);
}

void casino::CasinoSlot::setLampReelOff()
{
    for (int i = 0; i < reelMax; i++) {
        hitData_[i] = 0;
    }
    if (slotType_ <= 9) {
        CasinoSlotEffect5Reel::setLampReelOff();
        return;
    }
    CasinoSlotEffect3Reel::setLampOff();
}

void casino::CasinoSlot::setLineBingo(int line)
{
    lineBingo[line] = 1;
}

int casino::CasinoSlot::setBingoAnim(int image, int count, int line)
{
    if (slotType_ <= 9) {
        hitData_[line] = CasinoSlotEffect5Reel::setBingoAnim(image, count);
    } else {
        hitData_[line] = CasinoSlotEffect3Reel::setBingoAnim(image);
    }
    return hitData_[line];
}

void casino::CasinoSlot::judgeBingoType(int type)
{
    if (bingoType_ < type) {
        bingoType_ = type;
    }
}

void casino::CasinoSlot::resetLineBingo()
{
    for (int i = 0; i < reelMax; i++) {
        hitData_[i] = 0;
    }
}

bool casino::CasinoSlot::isSpecialBingo()
{
    for (int i = 0; i < reelMax; i++) {
        if (hitData_[i] == 0x222) {
            return true;
        }
    }
    return false;
}
