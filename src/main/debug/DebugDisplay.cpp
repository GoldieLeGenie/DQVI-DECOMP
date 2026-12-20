#include "main/debug/DebugDisplay.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/BgBuffer.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/menu/MenuBg.hpp"
#include <stdarg.h>

THUMB void debugConsolePrintf(int x, int y, const char* fmt, ...)
{
    char buf[0x80];
    va_list args;
    va_start(args, fmt);
    dss::vsnprintf(buf, 0x80, fmt, args);
    g_DebugConsole.print(x, y, buf);
}

THUMB void debugPrint(int x, int y, const char* str)
{
    if (!MenuManager::isRequesting()) {
        g_DebugConsole.print(x, y, str);
    }
}

THUMB void drawDebugBox(int x, int y, int w, int h)
{
    if (!MenuManager::isRequesting()) {
        fillWindowBackRect(gMenuBg.back_.getScreenBuffer(), x, y, w, h, 0xf);
    }
}

THUMB void drawDebugWindow(int x, int y, int w, int h)
{
    if (!MenuManager::isRequesting()) {
        ScreenBuffer* window = gMenuBg.window_.getScreenBuffer();
        fillScreenBufferRect(window, x - 1, y - 1, w + 2, h + 2, 0);
        drawWindowBorder(window, x - 1, y - 1, w + 2, h + 2, 0xf);
        drawWindowBack(gMenuBg.back_.getScreenBuffer(), x - 1, y - 1, w + 2, h + 2, 0xf);
    }
}
