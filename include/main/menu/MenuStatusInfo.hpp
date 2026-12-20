#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/HaveBattleStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/HaveItemSack.hpp"
#include "main/status/UseActionParam.hpp"

namespace menu {
    struct MenuStatusInfo {
        enum ACCESS_MODE {
            NORMAL_MODE = 0,
            PLAYER_MODE = 1,
            BATTLE_MODE = 2,
            BATTLE_CARRIAGE_MODE = 3,
            BATTLE_AND_CARRIAGE_MODE = 4,
            DISPLAY_MODE = 5,
            SHIFT_MEMBER_MODE = 6,
            ALL_PLAYER_MODE = 7,
        };
        enum PARTY_COUNT {
            COUNT_ALL = 0,
            COUNT_CARRIAGE_IN = 1,
            COUNT_CARRIAGE_OUT = 2,
        };
        enum PLAYER_POSITION {
            POSITION_CARRIAGE_IN = 0,
            POSITION_CARRIAGE_OUT = 1,
        };
        enum PLAYER_TYPE {
            TYPE_PLAYER = 0,
            TYPE_FRIEND_MONSTER = 1,
            TYPE_BATTLE_NPC = 2,
            TYPE_NORMAL_NPC = 3,
        };
        enum PLAYER_CONDITION {
            CONDITION_ALIVE = 0,
            CONDITION_DEATH = 1,
            CONDITION_NEARDEATH = 2,
            CONDITION_POISON = 3,
            CONDITION_VENOM = 4,
            CONDITION_ITEM_SPELL = 5,                                   // a cursed item is equipped
            CONDITION_SLEEP = 6,
            CONDITION_MANUSA = 7,
            CONDITION_MAHOTON = 8,
            CONDITION_KONRAN = 9,
            CONDITION_MAHI = 10,
        };
        enum USE_MAGIC_TYPE {
            USE_ALL = 0,
            USE_TOWN = 1,
            USE_BATTLE = 2,
        };
        enum EQUIP_RESULT {
            EQUIP_SUCCESS = 0,
            EQUIP_FAILED = 1,
            EQUIP_ALREADY = 2,
        };

        static void setMode(ACCESS_MODE mode);
        static void setMode(unsigned int mode);
        static ACCESS_MODE getMode();
        static unsigned int getGold();
        static void setGold(unsigned int gold);
        static unsigned int getCoin();
        static void setCoin(unsigned int coin);
        static unsigned int getBank();
        static void setBank(unsigned int bank);
        static unsigned int getMedal();
        static void setMedal(unsigned int medal);
        static unsigned int getPlayerMedal();
        static void setPlayerMedal(unsigned int medal);
        static int getPartyCount(PARTY_COUNT mode);
        static bool isCarriageEnable();
        static bool isCarriagePosition(int playerIndex, PLAYER_POSITION position);
        static bool ableToShow();
        static void reorder(int index0, int index1, int index2, int index3);
        static void addPlayer(int activeChara);
        static void delPlayer(int activeChara);
        static int getLeadPc();                                       // first member not dead
        static int getPlayerIndex(int activeChara);
        static int getPlayerKindIndex(int activeChara);
        static int getPlayerIconIndex(int activeChara);
        static int getPlayerCharaIndex(int activeChara);
        static int getPlayerJob(int activeChara);
        static void setPlayerJob(int activeChara, DQ6_PLAYER_JOB job);
        static int getPlayerJobLevelNextCount(int activeChara);
        static bool isEnableSelectJob(int activeChara, DQ6_PLAYER_JOB job);
        static bool isExperienceDoragon();                           // a party member has the dragon job
        static bool isExperienceHagure();                            // a party member has the liquid metal job
        static status::HaveItem& getHaveItem(int activeChara);
        static int getPlayerCareer(int activeChara);
        static int getPlayerJobLevel(int activeChara);
        static int getPlayerJobLevel(int activeChara, int job);
        static int getPlayerSex(int activeChara);
        static int getPlayerSortIndex(int activeChara);
        static int getPlayerItemID(int activeChara, int activeItem);
        static bool isPlayerType(int activeChara, PLAYER_TYPE type);
        static int getPlayerItemCount(int activeChara);
        static bool isPlayerHaveItem(int activeChara, int itemID);
        static int isPlayerEquipItem(int activeChara, int itemID);
        static bool isPlayerEquipItemIndex(int activeChara, int activeItem);
        static bool isPlayerEquipEnable(int activeChara, int itemID);
        static int getPlayerEquipItemID(int activeChara, ItemType type);
        static bool isAbleToEqip(int activeChara, int activeItem);
        static void throwPlayerItem(int activeChara, int activeItem);
        static void throwPlayerItemForID(int activeChara, int itemID);
        static void addPlayerItem(int activeChara, int itemID);
        static int getPlayerItemCommandFlag(int activeChara, int activeItem);
        static EQUIP_RESULT setEquipItem(int activeChara, int activeItem, ItemType type);
        static void resetEquipItem(int activeChara, ItemType type);
        static void resetEquipItemForIndex(int activeChara, int activeItem);
        static int getChangeEquipStatus(int activeChara, int itemID, bool cool);       // the stat with the item equipped
        static int getResetChangeEquipStatus(int activeChara, int itemID, bool cool);  // the stat without the item
        static int isPlayerCondition(int activeChara, PLAYER_CONDITION condition);
        static void setPlayerCondition(int activeChara, PLAYER_CONDITION condition);
        static void resetPlayerCondition(int activeChara, PLAYER_CONDITION condition);
        static bool isPlayerItemSort(int activeChara);
        static bool isPlayerClever(int activeChara);
        static bool isPlayerActionEnable(int activeChara);
        static int getPlayerActionCount(int activeChara, USE_MAGIC_TYPE type);
        static int getPlayerActionMaxPage(int activeChara, USE_MAGIC_TYPE type);
        static int getPlayerActionIndex(int activeChara, int actionID, USE_MAGIC_TYPE type);
        static int getPlayerActionID(int activeChara, int activeAction);
        static int getPlayerActionID(int activeChara, int activeAction, USE_MAGIC_TYPE type);
        static bool isPlayerActionUseType(int magicID, USE_MAGIC_TYPE type);
        static int getPlayerTactics(int activeChara);
        static void setPlayerTactics(int activeChara, CommandType command);
        static status::HaveStatusInfo& getHaveStatusInfo(int activeChara);
        static status::HaveBattleStatus& getHaveBattleStatus(int activeChara);
        static status::PlayerData& getPlayerData(int activeChara);
        static int getFukuroItemCount();
        static int getFukuroItemCount(int activeItem);
        static int getFukuroMaxPage();
        static int getFukuroItemID(int activeItem, int page);
        static int getFukuroItemIndexToAll(int activeItem, int page);
        static int getFukuroItemCountInPage(int page);
        static int getFukuroItemCommandFlag();
        static void throwFukuroItem(int activeItem, int page);
        static void throwFukuroItemForID(int itemID);
        static void addFukuroItem(int itemID, int count);
        static int isFukuroHaveItem(int itemID);
        static void setFukuroName(char* name);
        static char* getFukuroName();
        static status::HaveItemSack& getHaveItemSack();
        static void changeItemPlayertoPlayer(int activeChara0, int activeItem0, int activeChara1, int activeItem1);
        static void changeItemPlayertoSack(int activeChara, int activeItem);
        static void changeItemSacktoPlayer(int activeItem, int activeChara, int activeItem1);
        static void useItem(status::UseActionParam& param, int activeChara, int target, int activeItem, int itemID, int sack);
        static void useMagic(status::UseActionParam& param, int activeChara, int target, int activeAction, int actionID);
        static void sortPlayerItem(int activeChara);
        static void sortFukuroItem();
        static int getWordDBIndex(int magicID);
        static status::PlayerStatus& getPlayerStatus(int activeChara);
        static status::HaveAction& getHaveAction(int activeChara);

        static int execMessageEnable_;                              // copied to UseActionMessage's flags by useItem/useMagic,
        static int resultMessageEnable_;                            // then set back to 1
    };
}
