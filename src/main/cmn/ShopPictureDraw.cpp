#include "main/cmn/ShopPictureDraw.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/RenderObject.hpp"

#pragma thumb on

cmn::ShopPictureDraw& cmn::ShopPictureDraw::getSingleton()
{
    static ShopPictureDraw instance;
    return instance;
}

cmn::ShopPictureDraw::ShopPictureDraw()
{
    state_ = STATE_NONE;
    alpha_ = 0;
    count_ = 0;
    isShow_ = 0;
}

cmn::ShopPictureDraw::~ShopPictureDraw()
{
}

void cmn::ShopPictureDraw::setup(DRAW_PICTURE picture)
{
    char filename[0x80];
    alpha_ = 0;
    isShow_ = 0;
    state_ = STATE_FADE_IN;
    switch (picture) {
    case DRAW_PICTURE_SHOP:
        dss::sprintf_s(filename, sizeof(filename), "data/map2d/yorozu_pic.tex");
        break;
    case DRAW_PICTURE_INN:
        dss::sprintf_s(filename, sizeof(filename), "data/map2d/yado_pic.tex");
        break;
    case DRAW_PICTURE_CHURCH:
        dss::sprintf_s(filename, sizeof(filename), "data/map2d/kyokai_pic.tex");
        break;
    }
    sprite_.loadFile(filename, 0);
    sprite_.setMainScreen();
    sprite_.setAlpha(alpha_);
    sprite_.setPolygonID(0x3f);
    sprite_.setDepth(0x80);
    sprite_.sprite_.color0Opaque_ = 1;
    sprite_.setPosition(0, 0);
}

void cmn::ShopPictureDraw::execute()
{
    switch (state_) {
    case STATE_FADE_IN:
        if (count_ > 30) {
            count_ = 0;
            state_ = STATE_SHOW;
            isShow_ = 1;
        } else {
            count_++;
            alpha_++;
            sprite_.setAlpha(alpha_);
        }
        break;
    case STATE_SHOW:
        break;
    case STATE_FADE_OUT:
        if (count_ > 30) {
            count_ = 0;
            state_ = STATE_NONE;
            isShow_ = 0;
            cleanup();
        } else {
            count_++;
            alpha_--;
            sprite_.setAlpha(alpha_);
        }
        break;
    case STATE_NONE:
        break;
    }
}

void cmn::ShopPictureDraw::draw()
{
    if (sprite_.isLoaded() == 1) {
        setupOrtho2D();
        sprite_.draw();
    }
}

void cmn::ShopPictureDraw::cleanup()
{
    if (sprite_.isLoaded() == 1) {
        sprite_.unload();
    }
}
