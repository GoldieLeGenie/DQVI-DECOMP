#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/dss/BgBuffer.hpp"

extern int gMenuDrawX;                          // origin of the parts (setMenuDrawOffset)
extern int gMenuDrawY;
extern int gMenuBgDrawEnable;                       // 1: sub screen BGs set up
extern ScreenBuffer* gMenuBackScreen;          // back BG screen
extern ScreenBuffer* gMenuWindowScreen;          // window BG screen
extern CharBuffer* gMenuWindowChars;            // window BG characters
extern unsigned char* gMenuPartsTiles;              // DQ VI: tile images of the parts of type 8

// Menu parts drawn on the sub screen BGs (window frames, tiles, texts, numbers, gauges, icons, faces, arrows)
void setMenuDrawOffset(int x, int y);            // origin of the parts
void setupMenuBgDraw(int redraw);              // begin drawing the sub screen BGs
void drawMenuItemFrame(int x, int y, int w, int h, int priority, int flag);  // frame on gMenuDisplays.frames_
int setNamePlateText(int index, const char* text);  // name plate width
void showNamePlate(int index, int x, int y, int priority, int flag);  // show a name plate
void drawMenuPartsPlain(MenuParts* parts, int* param);
void drawMenuPartsAt(MenuParts* parts, int* param, int x, int y);
void drawMenuPartsColored(MenuParts* parts, int* param, int color);
void drawMenuParts(MenuParts* parts, int* param, int x, int y, int color);
// DQ VI wrappers (0x02082e00..0x02082e3c): the color is an index in the menu color table
void drawMenuPartsColorIndex(MenuParts* parts, int* param, int colorIndex);
void drawMenuPartsIndexAt(MenuParts* parts, int* param, int x, int y, int colorIndex);
void drawMenuPartsDefault(MenuParts* parts, int* param);
void drawMenuPartsAtDefault(MenuParts* parts, int* param, int x, int y);
void resetMenuDrawOffset();
void drawMenuPartAt(MenuParts* part, int* param, int x, int y);
void drawMenuPart(MenuParts* part, int* param, int x, int y, int defaultColor);
void initMenuMsgSystem();                        // ui_MsgSystemInit
void fillMenuBackRect(int x, int y, int w, int h, int palette);
void drawMenuWindowBack(int x, int y, int w, int h, int palette);
void drawMenuWindowBorder(int x, int y, int w, int h, int palette);
void drawMenuObjFrame(int x, int y, int w, int h, int xlu);
void drawMenuIcon(int x, int y, int w, int h, int type, int index);     // icon
void drawMenuSystemTiles(int x, int y, int w, int h, int palette, int flip, int bank, int chr);
int drawMenuText(int x, int y, int w, int h, int palette, int color, int align, int font, int value, int wrap,
                     int autoReturn, int caseMode);   // DQ VI: caseMode
int drawMenuNumber(int x, int y, int w, int h, int palette, int color, int align, int font, int value);
void drawMenuHpGauge(int x, int y, int percent);   // HP gauge
