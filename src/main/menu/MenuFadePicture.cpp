#include "main/menu/MenuFadePicture.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/VramRequest.hpp"
#include "main/menu/MenuPartsDraw.hpp"

#pragma thumb on

void MenuFadePicture::menuSetup()
{
}

void MenuFadePicture::menuExecute()
{
    setSubBlendEnable(1);
    setSubBlend(brightness_ / 0x1000, 0x1f);
    brightness_ += 0x844;
    if (brightness_ > 0x1f000) {
        brightness_ = 0x1f000;
    }
}

void MenuFadePicture::menuDraw()
{
    gMenuPartsTiles = (unsigned char*)tiles_.getAddr();
    MenuParts parts[] = {
        {8, 0, (short)0xf000, 0, 0, 0, 0, 0},
        {0xff},
    };
    parts[0].x_ = x_;
    parts[0].y_ = y_;
    parts[0].w_ = w_;
    parts[0].h_ = h_;
    setMenuDrawOffset(0, 0xc0);
    drawMenuPartsAt(parts, 0, 0, 0);
}

void MenuFadePicture::menuUpdate()
{
}

void MenuFadePicture::load(const char* tilesPath, const char* palettePath)
{
    tiles_.setup(tilesPath, 0, 0);
    palette_.setup(palettePath, 0, 0);
    setSubBlend(0, 0x1f);
    brightness_ = 0;
    unsigned short* palette = (unsigned short*)palette_.getAddr();
    for (int i = 0; i < 16; i++) {
        getBgPaletteBuffer(0)->setColor(0xf, i, palette[i]);
    }
}

void MenuFadePicture::cleanup()
{
    tiles_.cleanup();
    palette_.cleanup();
}
