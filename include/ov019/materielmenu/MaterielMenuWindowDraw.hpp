#pragma once
#include <globaldefs.h>

// materiel menu windows drawn by the shop, casino, museum... menus
void drawShopRootScreen();
void drawShopBuyScreen(int type);
void drawShopWhoseScreen(int type);
void drawShopWhoSellScreen();
void drawShopSellItemScreen(int fukuro);
void drawShopSellSackScreen();
void drawBlackSmithItemScreen();                                   // DQ VI: blacksmith item list (HP, gold, items, page)
void drawShopSellQuantityScreen(int value);
void drawShopScreen();
void drawChurchScreen(int index, int flag);
void drawChurchMiracleScreen();
void drawChangeGiftScreen();
void drawDamaRootScreen();                                         // DQ VI: Dharma temple commands and party
void drawCommandListWindow(int type);                             // DQ VI: 3-line command list and its frame
void drawChangeNameSelectScreen(int edit);                         // DQ VI: name change member grid
void drawDreamPlaceScreen(int page);                               // DQ VI: tag mode, choice of the own dream place
void drawDreamMakeScreen(int kind, int page, int open);           // DQ VI: tag mode, dream composition lists
void drawDreamMessageScreen(int confirm);                           // DQ VI: tag mode, text of a new dream
void drawDamaSelectCharaScreen();                                  // DQ VI: Dharma temple member list
void drawJobHelpScreen();                                          // DQ VI: job list with the job comment
void drawJobChangeScreen(int* jobs, int count);                    // DQ VI: jobs the member can take
void drawBankRootScreen();
void drawBankAmountScreen(int mode, int flag, int value);
void drawCoinSaleroomScreen(int value, int flag);
void drawPokerBetCoinScreen(int coin, int bet, int type);
void drawPokerChangeCardScreen(int mode, int coin, int bet, int win);
void drawPokerHighLowScreen(int mode, int coin, int bet, int flag);
void drawSlotCoins(int value, int flag);
void drawCoinsAndGold(int value, int count);
void drawRaceEntranceCommands();
void drawChoiceSlimeScreen(int chara);
void drawRaceOddsScreen(int mode, int flag);
void drawSlimeTouchCommands();
void drawSlimeTouchRanking();
void drawMonsterBookScreen(int onePage);     // DQ VI: argument
void drawMonsterBookDetailScreen(int index);
void drawJisanRootScreen();
void drawMemberStatusScreen(int mode, int page, int maxPage, int type);
void drawMemberChangeScreen(int page, int maxPage, int type, int monster);
void drawMemberStatusFrame(int page, int maxPage);                 // DQ VI: Luida status, header and member icons
void drawMemberStatusPage();                                       // DQ VI: details, abilities, equipment
void drawMemberJobPage();                                          // DQ VI: spell page and job
void drawMemberSpellPage(int spell);                               // DQ VI: spells (1) or skills (0)
void drawChangeNameScreen(int mode, int page, int maxPage, int type, short* list, int total);
void drawTagModeRootScreen();
void drawTagModeAmbassadorScreen(int mode, int icon, int type, int value);
void drawTagModeTenantScreen(int page, int value, int index, int icon, int flag);
void drawTagModeEditScreen(int mode, int icon, int page, int value);
void drawTagModeNameEditScreen(int mode, int flag, int icon);
void drawMoneyAndPartyWindows();
void drawSugorokuRootScreen();
void drawSugorokuStatusScreen(int mode);
void drawArenaParty();                                              // DQ VI: arena member status
void drawArenaExplainScreen();                                      // DQ VI: arena rules
void drawArenaChampionScreen();
void drawArenaRankScreen();
void drawArenaStatusScreen();
void drawRuidaMemberScreen(int page);                                // DQ VI: Ruida's bar member list
