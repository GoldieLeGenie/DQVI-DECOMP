#pragma thumb on
#include "main/dss/RegionInitializer.hpp"

static char s_noCode[] = "----";
const char* g_gameCode = s_noCode;
static RegionInitializer s_language;
static int s_region;
static int s_code;

RegionInitializer::RegionInitializer()
{
    initRegion();
}

int getGameRegion()
{
    return s_region;
}

void initRegion()
{
    s_region = 3;
    setRegionGameCode();
}

void setRegionGameCode()
{
    switch (s_region) {
    case 1:
        g_gameCode = "YVIJ";
        s_code = 0x1318;
        break;
    case 2:
        g_gameCode = "YVIE";
        s_code = 0x401224;
        break;
    case 3:
        g_gameCode = "YVIP";
        s_code = 0x401224;
        break;
    default:
        g_gameCode = "----";
        s_code = 0;
        break;
    }
}

int getGgid()
{
    return s_code;
}
