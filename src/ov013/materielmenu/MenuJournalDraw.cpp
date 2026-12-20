#pragma ipa file
#include "main/menu/MenuJournalDraw.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/status/GameStatus.hpp"

// DQ VI: the adventure log / name entry part of DQ V's UnkMenuCasinoDraw (the fight stadium windows are gone)

#define PARTS_END {0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00}

inline Language status::GameStatus::getLanguage()
{
    return language_;
}

// strings of the value tables (4-byte aligned in the ROM, so arrays padded to 4)
static char s_resumeColon[4] = ": ";
static char s_logColon[4] = ": ";
static char s_resumeClearMark[8] = "\xff\xfe\xb9\x24";
static char s_logClearMark[8] = "\xff\xfe\xb9\x24";

static MenuParts s_nameCharParts[] = {
    {0x0d, 0x05, (short)0xf000, 0, 0x00, 0x00, 0x0c, 0x0e},
    PARTS_END,
};

static MenuParts s_resumeHourParts[] = {
    {0x0f, 0x0a, (short)0xf000, 4, 0x98, 0x00, 0x18, 0x0a},
    PARTS_END,
};

static MenuParts s_logHourParts[] = {
    {0x0f, 0x0a, (short)0xf000, 6, 0x98, 0x00, 0x18, 0x0a},
    PARTS_END,
};

static MenuParts s_commandParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x00, 0x00, 0x90, 0x0e},
    PARTS_END,
};

static MenuParts s_messageCharParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x18, 0x00, 0x0c, 0x0c},
    PARTS_END,
};

static MenuParts s_titleParts[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0x00, 0x00, 0x00, 0x0a},
    PARTS_END,
};

static MenuParts s_messageCursorParts[] = {
    {0x15, 0xb0, 0x0000, 0, 0x00, 0x00, 0x00, 0x00},
    PARTS_END,
};

static MenuParts s_resumeHourTensParts[] = {
    {0x0f, 0x08, (short)0xf000, 8, 0xb0, 0x00, 0x0a, 0x0a},
    PARTS_END,
};

static MenuParts s_cursorParts[] = {
    {0x15, 0xb0, 0x0000, 0, 0x00, 0x00, 0x00, 0x00},
    PARTS_END,
};

static MenuParts s_logHourTensParts[] = {
    {0x0f, 0x08, (short)0xf000, 11, 0xb0, 0x00, 0x0a, 0x0a},
    PARTS_END,
};

static MenuParts s_logNameParts[] = {
    {0x0d, 0x0a, (short)0xf000, 3, 0x78, 0x00, 0x10, 0x0a},
    {0x0d, 0x08, (short)0xf000, 4, 0x8a, 0x00, 0x0e, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 5, 0x94, 0x00, 0x10, 0x0a},
    PARTS_END,
};

static MenuParts s_logEmptyParts[] = {
    {0x0f, 0x08, (short)0xf000, 0, 0x08, 0x00, 0x0a, 0x0a},
    {0x0d, 0x0b, (short)0xf000, 7, 0x00, 0x00, 0x0e, 0x0a},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x50, 0x0a},
    PARTS_END,
};

static MenuParts s_resumeNameParts[] = {
    {0x0d, 0x0a, (short)0xf000, 1, 0x78, 0x00, 0x10, 0x0a},
    {0x0d, 0x08, (short)0xf000, 2, 0x8a, 0x00, 0x0e, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 3, 0x94, 0x00, 0x10, 0x0a},
    PARTS_END,
};

static MenuParts s_resumeTimeParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x00, 0x50, 0x10},
    {0x0f, 0x08, (short)0xf000, 9, 0xb8, 0x00, 0x0a, 0x10},
    {0x0d, 0x0b, (short)0xf000, 5, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0b, (short)0xf000, 6, 0x00, 0x00, 0x0a, 0x10},
    {0x0f, 0x0b, (short)0xf000, 7, 0x00, 0x00, 0x0a, 0x10},
    PARTS_END,
};

static MenuParts s_logParts[] = {
    {0x0f, 0x08, (short)0xf000, 0, 0x08, 0x00, 0x0e, 0x10},
    {0x0d, 0x0b, (short)0xf000, 7, 0x00, 0x00, 0x0e, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x50, 0x10},
    {0x0f, 0x08, (short)0xf000, 12, 0xb8, 0x00, 0x0a, 0x10},
    {0x0d, 0x0b, (short)0xf000, 7, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0b, (short)0xf000, 8, 0x00, 0x00, 0x0a, 0x10},
    {0x0f, 0x0b, (short)0xf000, 9, 0x00, 0x00, 0x0a, 0x10},
    {0x0d, 0x08, (short)0xf000, 10, 0x74, 0x0c, 0x70, 0x10},
    PARTS_END,
};

// >= 0x40 bytes: 4-byte aligned in the ROM
static union {
    MenuParts parts[12];
    int align;
} s_keyLineParts = {{
        {0x0d, 0x08, (short)0xf000, 0, 0x00, 0x00, 0x10, 0x0a},
        {0x0d, 0x08, (short)0xf000, 1, 0x10, 0x00, 0x10, 0x0a},
        {0x0d, 0x08, (short)0xf000, 2, 0x20, 0x00, 0x10, 0x0a},
        {0x0d, 0x08, (short)0xf000, 3, 0x30, 0x00, 0x10, 0x0a},
        {0x0d, 0x08, (short)0xf000, 4, 0x40, 0x00, 0x10, 0x0a},
        {0x0d, 0x08, (short)0xf000, 5, 0x58, 0x00, 0x10, 0x0a},
        {0x0d, 0x08, (short)0xf000, 6, 0x68, 0x00, 0x10, 0x0a},
        {0x0d, 0x08, (short)0xf000, 7, 0x78, 0x00, 0x10, 0x0a},
        {0x0d, 0x08, (short)0xf000, 8, 0x88, 0x00, 0x10, 0x0a},
        {0x0d, 0x08, (short)0xf000, 9, 0x98, 0x00, 0x10, 0x0a},
        {0x0d, 0x08, (short)0xf000, 10, 0xb0, 0x00, 0x28, 0x0a},
    PARTS_END,
}};

// not in the ROM (dead-stripped), only its rodata is left in the unit
THUMB void unusedDrawCommandParts()
{
    int pos[] = {0x2d, 0x0e};
    drawMenuPartsIndexAt(s_commandParts, 0, pos[0], pos[1], 0);
}

THUMB void drawMessageColumn(int* message, int count, int x, int y)
{
    int param;
    s_commandParts[0].x_ = x;
    s_commandParts[0].y_ = y;
    for (int i = 0; i < count; i++) {
        param = message[i];
        drawMenuPartsIndexAt(s_commandParts, &param, 0, i * 0xe, 0);
    }
}

THUMB void drawCenteredMessage(int* message, int x, int y, int w, int h)
{
    s_titleParts[0].x_ = x;
    s_titleParts[0].y_ = y + (h - y) / 2;
    s_titleParts[0].w_ = w;
    s_titleParts[0].h_ = 10;
    drawMenuPartsColorIndex(s_titleParts, message, 0);
}

THUMB void drawJournalSlot(int index, const char* name, int clear, int level, int town, int time, int x, int flag)
{
    MenuParts* parts = s_logParts;
    int color;
    if (flag) {
        color = 0;
    }
    else {
        color = 3;
    }
    unsigned int hour = time / 216000;
    unsigned int minute = time % 216000 / 3600;
    int param[] = {index + 1, (int)name, 0, (int)s_logClearMark, 0xf51f6, level, hour / 100, (int)s_logColon, 0, 0, 0, 0, 0};
    param[8] = minute / 10;
    param[9] = minute % 10;
    param[10] = town;
    param[11] = hour % 100 / 10;
    param[12] = hour % 10;
    if (status::g_Game.getLanguage() != French) {
        param[7] = (int)": ";
    }
    else {
        param[7] = (int)" : ";
    }
    if (clear == 0) {
        param[3] = (int)"";
    }
    if (town == -1) {
        param[10] = (int)"";
    }
    if (name == 0) {
        param[1] = 0xf5442;
        parts = s_logEmptyParts;
        if (flag) {
            color = 3;
        }
        else {
            color = 0;
        }
    }
    else {
        drawMenuPartsIndexAt(s_logNameParts, param, 0x10, x + index * 0x1a, color);
    }
    drawMenuPartsIndexAt(parts, param, 0x10, x + index * 0x1a, color);
    int offset = 0;
    if (status::g_Game.getLanguage() != Japanese) {
        offset = 3;
    }
    if (param[6] != 0) {
        drawMenuPartsIndexAt(s_logHourParts, param, offset + 0x10, x + index * 0x1a, color);
    }
    if (param[11] != 0 || param[6] != 0) {
        drawMenuPartsIndexAt(s_logHourTensParts, param, offset + 0x10, x + index * 0x1a, color);
    }
}

THUMB void drawResumeSlot(const char* name, int clear, int level, int time)
{
    unsigned int hour = time / 216000;
    unsigned int minute = time % 216000 / 3600;
    int param[] = {(int)name, (int)s_resumeClearMark, 0xf51f6, level, hour / 100, (int)s_resumeColon, 0, 0, 0, 0};
    param[6] = minute / 10;
    param[7] = minute % 10;
    param[8] = hour % 100 / 10;
    param[9] = hour % 10;
    if (status::g_Game.getLanguage() != French) {
        param[5] = (int)": ";
    }
    else {
        param[5] = (int)" : ";
    }
    if (clear == 0) {
        param[1] = (int)"";
    }
    drawMenuPartsIndexAt(s_resumeNameParts, param, 0x10, 0x5a, 0);
    drawMenuPartsIndexAt(s_resumeTimeParts, param, 0x10, 0x5a, 0);
    int offset = 0;
    if (status::g_Game.getLanguage() != Japanese) {
        offset = 3;
    }
    if (param[4] != 0) {
        drawMenuPartsIndexAt(s_resumeHourParts, param, offset + 0x10, 0x5a, 0);
    }
    if (param[8] != 0 || param[4] != 0) {
        drawMenuPartsIndexAt(s_resumeHourTensParts, param, offset + 0x10, 0x5a, 0);
    }
}

// keyboard lines
THUMB void drawNameEditCharTable(int* text, int flag)
{
    int param[11] = {};
    for (int k = 0; k < 11; k++) {
        param[k] = 0;
    }
    int y = 0x10;
    if (flag == 1) {
        y += 0x18;
    }
    for (int i = 0, lineY = 0x44; i < 6; lineY += 0xc, i++) {
        for (int j = 0; j < 11; j++) {
            int value = *text;
            switch (value) {
            case 0xf6c21: value = 0xf54b1; break;
            case 0xf6c22: value = 0xf54b2; break;
            case 0xf6c23: value = 0xf54b3; break;
            case 0xf6c24: value = 0xf54b4; break;
            case 0xf6c25: value = 0xf54b5; break;
            case 0xf6c26: value = 0xf54b6; break;
            }
            text++;
            param[j] = value;
        }
        drawMenuPartsIndexAt(s_keyLineParts.parts, param, 0x18, y + lineY, 0);
    }
}

// name chars
THUMB void drawNameEditField(int language, unsigned int* text, int count, int max, int blink, int type)
{
    int i;
    int x = 0x8c - (max / 2) * 0xe - (max % 2) * 7;
    int y = 0x18;
    if (type == 1) {
        x -= 8;
        y += 4;
    }
    for (i = 0; i < max; i++) {
        int param = 0;
        if (count < i) {
            param = (int)"@\x81Q";
            if (blink == 2) {
                param = (int)"@ ";
            }
        }
        else {
            param = *text;
        }
        if (count != i) {
            drawMenuPartsIndexAt(s_nameCharParts, &param, x, y, 0);
        }
        else if (blink == 0) {
            drawMenuPartsIndexAt(s_cursorParts, 0, x + 6, 0x28, 0);
        }
        text++;
        x += 0xc;
    }
}

// message chars
THUMB void drawNameEditCommentField(unsigned int* text, int count)
{
    for (int i = 0; i < 0x2d; i++) {
        int param = text[i];
        int x = 0;
        if (count < i) {
            param = (int)"@*";
            x = 2;
        }
        if (count != i) {
            drawMenuPartsIndexAt(s_messageCharParts, &param, x + (i % 15) * 0xe, (i / 15) * 0x10 + 0xe, 0);
        }
        else {
            drawMenuPartsIndexAt(s_messageCursorParts, 0, (i % 15) * 0xe + 0x1e, (i / 15) * 0x10 + 0x1c, 0);
        }
    }
}
