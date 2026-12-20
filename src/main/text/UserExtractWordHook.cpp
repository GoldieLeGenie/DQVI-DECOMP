#pragma ipa file
#include "main/text/TextHook.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/PlayerData.hpp"

UserExtractWordHook gUserExtractWordHook;

#pragma thumb on

int UserExtractWordHook::extract(char* dst, int size, int type, int no)
{
    if (type == 0x50000000) {
        int found = 0;
        int sex = 0;
        int useText = 0;
        switch (no) {
        case 1:
            found = 1;
            break;
        case 2:
            found = 1;
            break;
        case 3:
            found = 1;
            break;
        case 4:
            found = 1;
            break;
        case 5:
            found = 1;
            break;
        case 6:
            found = 1;
            break;
        case 7:
            found = 1;
            break;
        case 8:
            found = 1;
            break;
        case 9:
            found = 1;
            break;
        case 10:
            found = 1;
            useText = 1;
            break;
        case 11:
            found = 1;
            no = 3;
            break;
        case 12:
            found = 1;
            no = 5;
            break;
        case 13:
            found = 1;
            useText = 1;
            break;
        case 14:
            found = 1;
            useText = 1;
            break;
        case 15:
            found = 1;
            useText = 1;
            break;
        case 16:
            found = 1;
            useText = 1;
            break;
        case 17:
            found = 1;
            useText = 1;
            break;
        case 18:
            found = 1;
            useText = 1;
            break;
        case 19:
            found = 1;
            useText = 1;
            break;
        case 20:
            found = 1;
            useText = 1;
            break;
        case 21:
            found = 1;
            useText = 1;
            break;
        case 22:
            found = 1;
            useText = 1;
            break;
        case 23:
            found = 1;
            break;
        case 24:
            found = 1;
            break;
        case 25:
            found = 1;
            break;
        case 26:
            found = 1;
            break;
        case 27:
            found = 1;
            break;
        case 28:
            found = 1;
            break;
        case 29:
            found = 1;
            break;
        }
        switch (getPlayerSex(no)) {
        case 0:
            sex = MST_MALE;
            break;
        case 1:
            sex = MST_FEMALE;
            break;
        case 2:
            break;
        }
        sex |= MST_PROPER;
        TextAPI::setMacroStat((MACRO_STAT)sex);
        if (found) {
            if (useText) {
                TextAPI::extractText(dst, size, 0x50000000, no + 500);
                TextAPI::setMacroStat((MACRO_STAT)sex);
            } else {
                dss::memcpy(dst, status::PlayerDataAll::playerData_[no].name_, size);
            }
            return true;
        }
    }
    if (type == 0x50000000 && no == 0x1f) {
        TextAPI::extractText(dst, size, 0x50000000, 0x213);
        return true;
    }
    return false;
}

int UserExtractWordHook::getOriginalWordSEX(int playerIndex)
{
    return 0;
}
