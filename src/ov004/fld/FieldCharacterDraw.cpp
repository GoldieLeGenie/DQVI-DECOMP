#pragma ipa file
#include "ov004/fld/FieldCharacterManager.hpp"
#include "main/cmn/ControlChangeColor.hpp"
#include "main/cmn/FadeColor.hpp"
#include "main/leveldata/CharaData.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

inline dq6::level::CharaData* dq6::level::CharaData::getRecord(int index)
{
    return (CharaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

fld::FieldCharacterDraw::FieldCharacterDraw()
{
}

fld::FieldCharacterDraw::~FieldCharacterDraw()
{
}

void fld::FieldCharacterDraw::setup(FIELD_CHARACTER& chara)
{
    char path[0x80];
    FieldCharacterBase::setup(chara);
    if (dq6::level::CharaData::getRecord(dataIndex_)->width < 0x20) {
        dq6::level::CharaData::getRecord(dataIndex_)->width = 0x20;
    }
    dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.pack", chara_.charaIndex);
    int loadSwitch = dq6::level::CharaData::loadSwitch_;
    int height = dq6::level::CharaData::getRecord(dataIndex_)->height;
    sprite_.setup(path, dq6::level::CharaData::getRecord(dataIndex_)->width, height, loadSwitch);
    sprite_.depth_ = 5;
    sprite_.setPosition(FieldStage::getSingleton()->calcDrawPosition(chara_.position));
    sprite_.setDirection(chara_.dir / 0x2000);
    fadeIndex_ = -1;
    alpha_ = 0x1f;
}

void fld::FieldCharacterDraw::execute()
{
    FieldCharacterBase::execute();
    if (fadeIndex_ != -1) {
        alpha_ = cmn::g_ControlChangeColor.fadeColor_[fadeIndex_].getNextAlpha(alpha_);
        sprite_.setAlpha(alpha_);
        if (cmn::g_ControlChangeColor.fadeColor_[fadeIndex_].isEndChangeAlpha() == true) {
            fadeIndex_ = -1;
        }
    }
}

void fld::FieldCharacterDraw::draw()
{
    sprite_.draw();
}

void fld::FieldCharacterDraw::cleanup()
{
    chara_.enable = 0;
    sprite_.cleanup();
}

void fld::FieldCharacterDraw::setPosition(dss::Fix32Vector3& pos)
{
    chara_.position = pos;
    sprite_.setPosition(FieldStage::getSingleton()->calcDrawPosition(chara_.position));
}

void fld::FieldCharacterDraw::setDir(int dir)
{
    chara_.dir = dir;
    sprite_.setDirection(dir);
}

void fld::FieldCharacterDraw::setFadeIn(int frame)
{
    fadeIndex_ = cmn::g_ControlChangeColor.setFade(1, frame, 0x1f);
}

void fld::FieldCharacterDraw::setFadeOut(int frame)
{
    fadeIndex_ = cmn::g_ControlChangeColor.setFade(3, frame, 0x1f);
}

bool fld::FieldCharacterDraw::isFadeEnd()
{
    return fadeIndex_ == -1;
}

void fld::FieldCharacterDraw::setDepth(int depth)
{
    sprite_.depth_ = depth;
}

void fld::FieldCharacterDraw::setShadow(bool flag)
{
    sprite_.setShadowFlag(flag);
}

void fld::FieldCharacterDraw::setAlpha(unsigned char alpha)
{
    sprite_.setAlpha(alpha);
}

int fld::FieldCharacterDraw::isVisible()
{
    return sprite_.isDisplayEnable();
}

void fld::FieldCharacterDraw::setVisible(int flag)
{
    sprite_.setDisplayEnable(flag);
}
