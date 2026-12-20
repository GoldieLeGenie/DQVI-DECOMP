#pragma thumb on
#include "main/global/GameApplication.hpp"
#include "main/dss/DssCore.hpp"

extern "C" void main()
{
    if (isNitroConsole()) {
        g_GameApplication.initialize(0);
    } else if (isDebuggerConsole()) {
        g_GameApplication.initialize(0);
    } else {
        g_GameApplication.initialize(1);
    }
    g_GameApplication.run();
}
