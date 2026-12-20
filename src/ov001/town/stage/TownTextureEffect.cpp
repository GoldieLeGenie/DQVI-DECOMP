#include "ov001/town/TownStageManager.hpp"
#include "main/data/FileLoader.hpp"
#include "main/dss/RenderObject.hpp"

// DQ VI: the mask drawn over the town stage (TownStageManager::setTextureEffect)

#pragma thumb on

void twn::TownTextureEffect::setup(int type)
{
    type_ = type;
    checkTexture();
    enable_ = false;
    if (loaded_ != false) {
        sprite0_.unload();
    }
    loaded_ = true;
    if (exist_ != false && type_ == 0) {
        char path[0x80];
        dss::sprintf_s(path, sizeof(path), "data/mask/ccmsk01.tex");
        sprite0_.loadFile(path, 0);
        sprite0_.setMainScreen();
        sprite0_.setAlpha(0x1e);
        sprite0_.setPolygonID(0x3c);
        sprite2_.setMainScreen();
        sprite1_.setPolygonID(0x3e);
        sprite1_.setSubScreen();
        sprite1_.setPolygonID(0x3d);
    }
    r_ = 0x1f;
    g_ = 0x1f;
    b_ = 0x1f;
}

void twn::TownTextureEffect::execute()
{
    if (enable_ != false) {
        if (exist_ != false) {
            sprite0_.setEnabled(true);
        } else {
            loaded_ = false;
            sprite0_.setEnabled(false);
        }
    }
}

void twn::TownTextureEffect::draw()
{
    if (enable_ != false) {
        if (exist_ == false) {
            return;
        }
        setupOrtho2D();
        if (type_ != 0) {
            return;
        }
        sprite0_.setTexCoords(0, 0, 0x7f, 0x5f);
        sprite0_.setSize(0x80, 0x60);
        sprite0_.setPosition(0, 0);
        sprite0_.setRotation(0);
        sprite0_.setColor(r_, g_, b_);
        sprite0_.draw();
        sprite0_.setTexCoords(0x7f, 0x5f, 0, 0);
        sprite0_.setSize(0x80, 0x5e);
        sprite0_.setPosition(0x80, 0x60);
        sprite0_.setColor(r_, g_, b_);
        sprite0_.draw();
        sprite0_.setTexCoords(0x7f, 0, 0, 0x5f);
        sprite0_.setSize(0x80, 0x60);
        sprite0_.setPosition(0x80, 0);
        sprite0_.setColor(r_, g_, b_);
        sprite0_.draw();
        sprite0_.setTexCoords(0, 0x5f, 0x7f, 0);
        sprite0_.setSize(0x80, 0x5e);
        sprite0_.setPosition(0, 0x60);
        sprite0_.setColor(r_, g_, b_);
        sprite0_.draw();
        sprite2_.setPosition(0, 0xbe);
        sprite2_.setSize(0x100, 2);
        sprite2_.setColor(0, 0, 0);
        sprite2_.draw();
        sprite1_.setPosition(0, 0);
        sprite1_.setSize(0x100, 0xc0);
        sprite1_.setColor(0, 0, 0);
        sprite1_.draw();
    }
}

void twn::TownTextureEffect::cleanup()
{
    if (loaded_ != false) {
        sprite0_.unload();
        exist_ = false;
        enable_ = false;
    }
    loaded_ = false;
}

void twn::TownTextureEffect::checkTexture()
{
    exist_ = false;
    if (type_ == 0) {
        char path[0x80];
        dss::sprintf_s(path, sizeof(path), "data/mask/ccmsk01.tex");
        exist_ = dss::g_File.isExist(path, dss::File::LoadSwitch(0));
    }
}
