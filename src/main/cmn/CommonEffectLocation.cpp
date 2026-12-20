#include "main/cmn/CommonEffectLocation.hpp"
#include "main/global/GlobalSystem.hpp"
#include "main/util/PartUtility.hpp"
#include "main/leveldata/EffectColorParam.hpp"
#include "ov000/btl/BattleStage.hpp"
#include "ov001/town/TownStageEffectManager.hpp"
#include "ov004/ceremony/CeremonyStage.hpp"

inline dq6::level::EffectColorParam* dq6::level::EffectColorParam::getRecord(int index)
{
    return (EffectColorParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int dq6::level::EffectColorParam::getArraySize()
{
    return binary_.record_;
}

inline fx32 dq6::level::EffectColorParam::getRPoint()
{
    return rPoint;
}

inline fx32 dq6::level::EffectColorParam::getGPoint()
{
    return gPoint;
}

inline fx32 dq6::level::EffectColorParam::getBPoint()
{
    return bPoint;
}

inline unsigned short dq6::level::EffectColorParam::getFrame()
{
    return frame;
}

inline unsigned char dq6::level::EffectColorParam::getIndex()
{
    return index;
}

THUMB cmn::CommonEffectLocation::CommonEffectLocation()
{
}

THUMB cmn::CommonEffectLocation::~CommonEffectLocation()
{
}

THUMB cmn::CommonEffectLocation& cmn::CommonEffectLocation::getSingleton()
{
    static CommonEffectLocation m_singleton;
    return m_singleton;
}

THUMB void cmn::CommonEffectLocation::initialize()
{
    enable_ = 0;
}

THUMB void cmn::CommonEffectLocation::terminate()
{
}

THUMB void cmn::CommonEffectLocation::execute()
{
    if (enable_ != 0 && !calcPaletteRate()) {
        index_++;
        if (!setPaletteRate(index_)) {
            enable_ = 0;
        }
    }
}

THUMB void cmn::CommonEffectLocation::start(int index, int extend)
{
    for (unsigned int i = 0; i < dq6::level::EffectColorParam::getArraySize(); i++) {
        if (index == dq6::level::EffectColorParam::getRecord(i)->getIndex()) {
            index_ = i;
        }
    }
    enable_ = 1;
    extend_ = extend;
    setPaletteRate(index_);
}

THUMB bool cmn::CommonEffectLocation::setPaletteRate(int index)
{
    using dq6::level::EffectColorParam;
    if (index + 1 >= EffectColorParam::getArraySize()) {
        return false;
    }
    if (EffectColorParam::getRecord(index + 1)->getFrame() == 0) {
        return false;
    }
    // this game reads the points blue first
    prev_.vx.value = EffectColorParam::getRecord(index)->getBPoint();
    prev_.vy.value = EffectColorParam::getRecord(index)->getGPoint();
    prev_.vz.value = EffectColorParam::getRecord(index)->getRPoint();
    next_.vx.value = EffectColorParam::getRecord(index + 1)->getBPoint();
    next_.vy.value = EffectColorParam::getRecord(index + 1)->getGPoint();
    next_.vz.value = EffectColorParam::getRecord(index + 1)->getRPoint();
    frame_ = EffectColorParam::getRecord(index + 1)->getFrame();
    counter_ = 0;
    unsigned int last = index + 3;
    if (last >= EffectColorParam::getArraySize()) {
        if (last == EffectColorParam::getArraySize()) {
            frame_ = frame_ + extend_;
        }
    } else if (EffectColorParam::getRecord(last)->getFrame() == 0) {
        frame_ = frame_ + extend_;
    }
    return true;
}

THUMB bool cmn::CommonEffectLocation::calcPaletteRate()
{
    dss::Fix32Vector3 rgb;
    dss::Fix32 one;
    dss::Fix32 rate;

    if (counter_ >= frame_) {
        return false;
    }
    if (prev_ == next_) {
        counter_++;
        return true;
    }
    one.value = 0x1000;
    rate.value = (counter_ << 12) / frame_;
    rgb = prev_ * (one - rate) + next_ * rate;
    if (utl::PartUtility::isTownPart()) {
        twn::TownStageEffectManager::getSingleton()->setRGBRate(rgb, 1);
    }
    if (utl::PartUtility::isBattlePart()) {
        btl::BattleStage::getSingleton()->stage_.m_fld.SetRGBRate((VecFx32*)&rgb, 1);
    }
    if (gGlobalSystem.isCurrentPart(10)) {
        // nothing left here in this game
    }
    counter_++;
    return true;
}
