#pragma thumb on
#include "main/part/LogoSystem.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/Render.hpp"
#include "main/dss/Sprite2D.hpp"
#include "main/dss/RegionInitializer.hpp"
#include "main/global/Global.hpp"
#include "main/sound/Sound.hpp"

static unsigned char s_script[] = {
    2, 0, 3, 0, 4, 1, 5, 8, 9, 6, 8, 2, 1, 3, 1, 4, 0, 5, 8, 9, 6, 8, 1, 0,
};

static LogoSystem s_logoSystem;
static unsigned char* s_scriptPos;
static int s_wait;
static int s_unk14;
static int s_skip;                        // a key was pressed during the wait
static int s_skipEnable;                  // a key press may cut the current wait
static int s_unk08;
static Render s_render;
static MenuSprite s_logo[3];

THUMB LogoSystem* LogoSystem::getSingleton()
{
    return &s_logoSystem;
}

THUMB void LogoSystem::initialize()
{
    s_render.setup();
    if (getGameRegion() == 1) {
        s_logo[0].loadFile("data/LOGO/sqex_logo.tex", 0);
    }
    if (getGameRegion() == 2) {
        s_logo[0].loadFile("data/LOGO/sqex_logo_na.tex", 0);
    }
    if (getGameRegion() == 3) {
        s_logo[0].loadFile("data/LOGO/sqex_logo_eu.tex", 0);
    }
    s_logo[0].attachRender(&s_render);
    s_logo[0].setSubScreen();
    s_logo[0].setPolygonID(1);
    s_logo[0].setAlpha(0x1f);
    s_logo[0].setEnabled(0);
    if (getGameRegion() == 1) {
        s_logo[1].loadFile("data/LOGO/arte_logo.tex", 0);
    }
    if (getGameRegion() == 2) {
        s_logo[1].loadFile("data/LOGO/arte_logo_na.tex", 0);
    }
    if (getGameRegion() == 3) {
        s_logo[1].loadFile("data/LOGO/arte_logo_eu.tex", 0);
    }
    s_logo[1].attachRender(&s_render);
    s_logo[1].setMainScreen();
    s_logo[1].setPolygonID(1);
    s_logo[1].setAlpha(0x1f);
    s_logo[1].setEnabled(0);
    if (getGameRegion() == 1) {
        s_logo[2].loadFile("data/LOGO/nintendo_na.tex", 0);
    }
    if (getGameRegion() == 2) {
        s_logo[2].loadFile("data/LOGO/nintendo_na.tex", 0);
    }
    if (getGameRegion() == 3) {
        s_logo[2].loadFile("data/LOGO/nintendo_eu.tex", 0);
    }
    s_logo[2].attachRender(&s_render);
    s_logo[2].setSubScreen();
    s_logo[2].setPolygonID(1);
    s_logo[2].setAlpha(0x1f);
    s_logo[2].setEnabled(0);
    s_unk08 = 0;
    s_unk14 = 0;
    Sound::bgmStop(15);
    s_scriptPos = s_script;
    s_wait = 0;
    s_skip = 0;
}

THUMB void LogoSystem::terminate()
{
    s_logo[0].unload();
    s_logo[1].unload();
    s_logo[2].unload();
    s_render.cleanup();
}

THUMB void LogoSystem::execute()
{
    if (s_wait != 0) {
        if (dss::g_Pad.edge()) {
            s_skip = 1;
        }
        if (s_skipEnable && s_skip) {
            s_skip = 0;
            s_wait = 1;
        }
        s_wait--;
        return;
    }
    unsigned char* script = s_scriptPos;
    int arg = script[1];
    s_skipEnable = 0;
    switch (script[0]) {
    case 0:
        break;
    case 1:
        g_Global.startTitle();
        s_scriptPos++;
        break;
    case 2:
        s_logo[0].setEnabled(arg);
        s_scriptPos += 2;
        break;
    case 3:
        s_logo[1].setEnabled(arg);
        s_scriptPos += 2;
        break;
    case 4:
        s_logo[2].setEnabled(arg);
        s_scriptPos += 2;
        break;
    case 5:
        g_Global.fadeInBlack(60);
        s_scriptPos++;
        break;
    case 6:
        g_Global.fadeOutBlack(30, true);
        s_scriptPos++;
        break;
    case 7:
        s_wait = 30;
        s_scriptPos = script + 1;
        break;
    case 8:
        s_wait = 60;
        s_scriptPos = script + 1;
        break;
    case 9:
        s_wait = 120;
        s_scriptPos = script + 1;
        s_skipEnable = 1;
        break;
    }
}

THUMB void LogoSystem::draw()
{
    s_render.drawAll();
}
