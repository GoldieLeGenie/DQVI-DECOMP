#pragma ipa file
#include "main/debug/DebugInfo.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/ArrayWarning.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/global/StageLink.hpp"
#include "main/global/GlobalSystem.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/status/BasePartyStatus.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov002/curling/CurlingEntityData.hpp"
#include "ov002/curling/CurlingMain.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"

// DQ VI: the walk counters are not at the DQ V offsets of the town and field player managers
static inline int getTownWalkCounter()
{
    return *(int*)((char*)&twn::TownPlayerManager::getSingleton() + 0x1d24);
}

static inline int getFieldWalkCounter()
{
    return *(int*)((char*)&fld::FieldPlayerManager::getSingleton() + 0x990);
}

static int s_arrayWarningDrawCount;

DebugInfo gDebugInfo;


THUMB DebugInfo::DebugInfo()
{
    clearLog();
    drawMode_ = 2;
}

THUMB void DebugInfo::initialize()
{
    posX_ = 0xfe02;
    posY_ = 0xfe02;
    posZ_ = 0xfe02;
    dir_ = 0xfe02;
    clearMessageIDs();
    if (gGlobalSystem.getCurrentPart() != 0xb) {
        showCurlingStone_ = 0;
        showCurlingMagic_ = 0;
    }
}

THUMB void DebugInfo::draw()
{
    if (showArrayWarning_ != 0) {
        drawArrayWarnings(1, 2);
        return;
    }
    if (showLog_ != 0) {
        drawLog(1, 2);
        return;
    }
    if (showPosition_ != 0) {
        drawPosition(1, 20);
    }
    if (showMessageID_ != 0) {
        drawMessageIDs(25, 1);
    }
    if (showFlag_ != 0) {
        if (showFlag_ != 0) {
            drawFlags(0, 0);
        }
    } else {
        if (showWorldTime_ != 0) {
            drawWorldTime(1, 1);
        }
        if (showPlayTime_ != 0) {
            drawPlayTime(1, 6);
        }
    }
    if (showCurlingStone_ != 0) {
        drawCurlingStone(1, 17);
    }
    if (showCurlingMagic_ != 0) {
        drawCurlingMagic(1, 12);
    }
}

THUMB void DebugInfo::drawArrayWarnings(int x, int y)
{
    int count = getArrayErrorCount();
    debugPrint(x + 8, y, "ARRAY WARNING!");
    for (int i = 0; i < 16; i++) {
        if (i < count) {
            ArrayWarning* warning = getArrayError(i);
            debugConsolePrintf(x, y + i + 1, "ARRAY OVER %3d/%3d %08x", warning->index_, warning->size_, warning->caller_);
        } else {
            debugPrint(x, y + i + 1, "----");
        }
    }
    drawDebugWindow(x, y, 30, 17);
    s_arrayWarningDrawCount++;
}

THUMB void DebugInfo::drawCurlingMagic(int x, int y)
{
    static char s_equipText[0x20];
    static char s_magicTypeText[0x20];
    static char s_magicPowerText[0x20];
    int equip = 0;
    int type = 0;
    int power = 0;
    if (gGlobalSystem.getCurrentPart() == 0xb) {
        equip = data_ov002_02139458.magicType_;
        type = data_ov002_02139458.magicType2_;
        power = data_ov002_02139458.magicLevel2_;
    }
    dss::sprintf_s(s_equipText, 0x20, "eqip:       %d", equip);
    dss::sprintf_s(s_magicTypeText, 0x20, "magic type: %d", type);
    dss::sprintf_s(s_magicPowerText, 0x20, "magic power:%d", power);
    debugPrint(x, y, s_equipText);
    debugPrint(x, y + 1, s_magicTypeText);
    debugPrint(x, y + 2, s_magicPowerText);
    drawDebugWindow(x, y, 15, 3);
}

THUMB void DebugInfo::drawCurlingStone(int x, int y)
{
    static char s_positionText[0x40];
    static char s_momentumText[0x40];
    static char s_speedText[0x40];
    dss::Fix32Vector3 momentum(0, 0, 0);
    dss::Fix32Vector3 position(0, 0, 0);
    if (gGlobalSystem.getCurrentPart() == 0xb) {
        momentum = data_ov002_02139458.momentum_;
        position = curling::CurlingMain::getSingleton()->getStonePosition();
    }
    dss::sprintf_s(s_positionText, 0x40, " %2.4f,%2.4f,%2.4f   ", position.vx.getfloat(), position.vy.getfloat(), position.vz.getfloat());
    dss::sprintf_s(s_momentumText, 0x40, " %2.4f,%2.4f,%2.4f   ", momentum.vx.getfloat(), momentum.vy.getfloat(), momentum.vz.getfloat());
    dss::Fix32 speed(data_ov002_02139458.speed_);
    dss::sprintf_s(s_speedText, 0x40, " %2.4f     ", speed.getfloat());
    debugPrint(x, y, "position");
    debugPrint(x, y + 1, s_positionText);
    debugPrint(x, y + 2, "momentum");
    debugPrint(x, y + 3, s_momentumText);
    debugPrint(x, y + 4, "speed");
    debugPrint(x, y + 5, s_speedText);
    drawDebugWindow(x, y, 30, 6);
}

THUMB void DebugInfo::drawPosition(int x, int y)
{
    dss::Fix32Vector3 position(cmn::g_cmnPartyInfo.position_);
    short dirIdx = cmn::g_cmnPartyInfo.dirIdx_;
    if (utl::PartUtility::isTownPart()) {
        if (posX_ != position.vx.value) {
            posX_ = position.vx.value;
            dss::sprintf_s(posXText_, 0x20, "X:%10f", position.vx.getfloat());
        }
        if (posY_ != position.vy.value) {
            posY_ = position.vy.value;
            dss::sprintf_s(posYText_, 0x20, "Y:%10f", position.vy.getfloat());
        }
        if (posZ_ != position.vz.value) {
            posZ_ = position.vz.value;
            dss::sprintf_s(posZText_, 0x20, "Z:%10f", position.vz.getfloat());
        }
        if (dir_ != dirIdx) {
            dir_ = dirIdx;
            dss::sprintf_s(dirText_, 0x20, "D:%6d %04x", dirIdx, (unsigned short)dirIdx);
        }
    } else {
        if (posX_ != position.vx.value) {
            posX_ = position.vx.value;
            dss::sprintf_s(posXText_, 0x20, "X:%-7.2f", position.vx.getfloat());
        }
        if (posY_ != position.vy.value) {
            posY_ = position.vy.value;
            dss::sprintf_s(posYText_, 0x20, "Y:%-7.2f", position.vy.getfloat());
        }
        if (posZ_ != position.vz.value) {
            posZ_ = position.vz.value;
            dss::sprintf_s(posZText_, 0x20, "Z:%-7.2f", position.vz.getfloat());
        }
        if (dir_ != dirIdx) {
            dir_ = dirIdx;
            dss::sprintf_s(dirText_, 0x20, "D:%6d %04x", dirIdx, (unsigned short)dirIdx);
        }
    }
    debugPrint(x, y, posXText_);
    debugPrint(x + 14, y, posYText_);
    debugPrint(x, y + 1, posZText_);
    debugPrint(x + 14, y + 1, dirText_);
    char* mapName = status::g_StageAttribute.getMapName();
    if (mapName != NULL) {
        if (utl::PartUtility::isTownPart()) {
            debugConsolePrintf(x, y + 2, "%4d", dq6::level::g_LevelDataUtility.getMapNameIdByName(mapName));
            debugPrint(x + 5, y + 2, mapName);
        }
        if (gGlobalSystem.getCurrentPart() == 7) {
            debugConsolePrintf(x, y + 2, "---");
            debugPrint(x + 5, y + 2, mapName);
        }
    }
    debugConsolePrintf(x + 20, y + 2, "LK=%-6d", util::StageLink::getLinkTarget());
    int walkCount = -1;
    if (utl::PartUtility::isTownPart()) {
        walkCount = getTownWalkCounter() / 16;
    }
    if (gGlobalSystem.getCurrentPart() == 7) {
        walkCount = getFieldWalkCounter() / 16;
    }
    debugConsolePrintf(x + 14, y + 2, "W=%d", walkCount);
    drawDebugWindow(x, y, 29, 3);
}

THUMB void DebugInfo::clearMessageIDs()
{
    for (int i = 0; i < 16; i++) {
        messageID_[i] = -1;
    }
}

THUMB void DebugInfo::drawMessageIDs(int x, int y)
{
    debugPrint(x, y, "MessID");
    for (int i = 0; i < 16; i++) {
        if (messageID_[i] != -1) {
            debugConsolePrintf(x, y + i + 1, "%6d", messageID_[i]);
        } else {
            debugPrint(x, y + i + 1, "------");
        }
    }
    drawDebugWindow(x, y, 6, 17);
}

THUMB void DebugInfo::drawFlags(int x, int y)
{
    drawFlagTable(x, y, 'G', &g_AreaFlag, areaFlagTop_, 5, &areaFlag_);
    drawFlagTable(x, y + 7, 'A', &g_LocalFlag, localFlagTop_, 5, &localFlag_);
    drawFlagTable(x, y + 14, 'L', &g_GlobalFlag, globalFlagTop_, 5, &globalFlag_);
    drawDebugBox(0, 0, 24, 6);
    drawDebugBox(0, 7, 24, 6);
    drawDebugBox(0, 14, 24, 6);
}

THUMB void DebugInfo::drawFlagTable(int x, int y, char kind, status::GameFlag* flag, int top, int lines, status::GameFlag* prevFlag)
{
    static char* s_flagHeader = "-flg 0 1 2 3 4 5 6 7 8 9";
    static char* s_flagLine = "+--- - - - - - - - - - -";
    int blink;
    if (getDisplayFrame() & 2) {
        blink = 1;
    } else {
        blink = 0;
    }
    s_flagHeader[0] = kind;
    debugPrint(x, y, s_flagHeader);
    for (int i = 0; i < lines; i++) {
        int index = top + i * 10;
        s_flagLine[1] = index / 100 + '0';
        int rest = index % 100;
        s_flagLine[2] = rest / 10 + '0';
        rest = rest % 10;
        s_flagLine[3] = rest + '0';
        int pos = 5;
        int flagIndex = index;
        for (int j = 0; j < 10; j++) {
            if (flagIndex < 0x400) {
                int check = flag->check(flagIndex);
                int prevCheck = prevFlag->check(flagIndex);
                s_flagLine[pos] = check + '0';
                if (check != prevCheck && blink) {
                    s_flagLine[pos] = ' ';
                }
            } else {
                s_flagLine[pos] = ' ';
            }
            pos += 2;
            flagIndex++;
        }
        debugPrint(x, y + 1 + i, s_flagLine);
    }
}

THUMB void DebugInfo::drawWorldTime(int x, int y)
{
}

THUMB void DebugInfo::drawPlayTime(int x, int y)
{
    unsigned int playTime = status::g_Game.getPlayTime();
    unsigned int frameCount = gGlobalSystem.frameCount_;
    debugConsolePrintf(x, y, "PLAY TIME");
    unsigned int hourRest = playTime % 216000;
    unsigned int minuteRest = hourRest % 3600;
    debugConsolePrintf(x, y + 1, "%03d:%02d:%02d.%02d", playTime / 216000, hourRest / 3600, minuteRest / 60, minuteRest % 60 * 100 / 60);
    hourRest = frameCount % 216000;
    minuteRest = hourRest % 3600;
    debugConsolePrintf(x, y + 2, "%03d:%02d:%02d.%02d", frameCount / 216000, hourRest / 3600, minuteRest / 60, minuteRest % 60 * 100 / 60);
    drawDebugWindow(x, y, 12, 3);
}

THUMB int status::BasePartyStatus::isCarriage()
{
    return carriage_;
}

THUMB status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

THUMB void DebugInfo::clearLog()
{
    showLog_ = 0;
    logEnabled_ = 1;
    logIndex_ = 0;
    for (int i = 0; i < 24; i++) {
        log_[i][0] = 0;
    }
}

THUMB void DebugInfo::drawLog(int x, int y)
{
    drawDebugWindow(x, y, 30, 16);
    int index = logIndex_ - 16;
    if (index < 0) {
        index += 24;
    }
    for (int i = 0; i < 16; i++) {
        debugConsolePrintf(x, y + i, log_[index]);
        index++;
        if (index == 24) {
            index = 0;
        }
    }
}

THUMB void status::CharacterStatus::printAction()
{
}

THUMB void status::CharacterStatus::print()
{
}

THUMB bool status::CharacterStatus::isDeathDisable()
{
    return false;
}
