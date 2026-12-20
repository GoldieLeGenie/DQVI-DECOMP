#include "main/script/ScriptFlagCommand.hpp"
#include "main/script/CommandParam.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/status/GameFlag.hpp"
#include "ov001/script/ScriptSurechigaiCommand.hpp"

THUMB bool cmdGetFlag(void* scriptParam)
{
    PARAM_GET_FLAG* param = (PARAM_GET_FLAG*)scriptParam;
    switch (param->type) {
    case 0:
        if (param->flag != 0) {
            if (g_AreaFlag.check(param->index)) {
                return true;
            }
        } else if (!g_AreaFlag.check(param->index)) {
            return true;
        }
        return false;
    case 1:
        if (param->flag != 0) {
            if (g_LocalFlag.check(param->index)) {
                return true;
            }
        } else if (!g_LocalFlag.check(param->index)) {
            return true;
        }
        return false;
    case 2:
        if (param->flag != 0) {
            if (g_GlobalFlag.check(param->index)) {
                return true;
            }
        } else if (!g_GlobalFlag.check(param->index)) {
            return true;
        }
        return false;
    }
    return false;
}

THUMB bool cmdSetFlag(void* scriptParam)
{
    PARAM_SET_FLAG* param = (PARAM_SET_FLAG*)scriptParam;
    setFlagByType(param->type, param->index, param->flag);
    return true;
}
