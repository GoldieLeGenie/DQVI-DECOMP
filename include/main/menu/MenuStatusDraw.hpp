#pragma once
#include <globaldefs.h>

// DQ VI: the status windows of the menus drawn with menu parts (DQ V's UnkMenuStatusDraw, reworked)
void drawMenuFrame(int x, int y, int w, int h, int lineY, int lineY2);    // window frame (+ separator lines)
void drawMenuFrameLine(int x, int y, int w);                               // separator line
void drawPartyStatusWindows();                                             // windows of the party members
int getActorConditionColor(int actor);                                     // 0 normal, 1 near death, 2 dead
void drawMoneyWindow(int x, int y, int type);                              // gold (0), coins (1) or medals (2)
void drawCharaStatusWindow(int activeChara, int y, int mode);              // status of one member
void drawPartyListWindow(char* list, int activeChara, int page);           // members of a list (-1 ends it)
void drawActionPageWindow(int activeChara, int x, int y, int page);        // page of the spells
void drawCharaIconWithCondition(int activeChara, int x, int y);            // icon with its condition marks
void drawCharaDetailWindow(int activeChara, int flag);                     // detailed status
void drawCharaAbilityWindow(int activeChara);                              // abilities
void drawCharaEquipWindow(int activeChara, int mode);                      // equipment, experience and job level
void drawCharaSpellWindow(int activeChara, int page, int type);            // spells
void drawCharaJobWindow(int activeChara);                                  // jobs and their levels
void drawCharaSpellPageWindow(int activeChara, int page, int type);        // spell list title and page
void drawCharaHpMp(int activeChara, int x, int y);                         // name and HP rate of a member
void drawCharaItemWindow(int activeChara, int type);                       // items of a member (1: the bag)
void drawPartyMemberWindow(int activeChara, int pos);                      // member window
