#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/status/BasePartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"

namespace status {
    struct PartyStatusData {
        static const int PLAYER_MAX = 11;
        static const int CARRIAGE_OUTSIDE_MAX = 4;
        static const int CARRIAGE_INSIDE_MAX = 7;
        static const int CARRIAGE_BACKSIDE_MAX = 2;
        static const int CARRIAGE_CALLBACK_MAX = 1;

        PlayerStatus playerStatus_[PLAYER_MAX];             // 0x0000
        dss::Flag playerStatusFlag_[PLAYER_MAX];            // 0x3E64
        int orderOutside_[CARRIAGE_OUTSIDE_MAX];            // 0x3E90
        int orderInside_[CARRIAGE_INSIDE_MAX];              // 0x3EA0
        int orderBackside_[CARRIAGE_BACKSIDE_MAX];          // 0x3EBC
        int orderCallback_[CARRIAGE_CALLBACK_MAX];          // 0x3EC4

        PartyStatusData();
        ~PartyStatusData();
        void clear();
        int add(int playerIndex);
        void del(int index);
        void store(int index);
        void setPlayerStatus(int index, int playerIndex);
        void addOrder(int ctrlIndex);
        void delOrder(int index);
        int getOrder(int index);
        int getOutsideOrder(int index);
        int getInsideOrder(int index);
        int getBacksideOrder(int index);
        int getCallbackOrder(int index);
        void reorder(int ctrl0, int ctrl1, int ctrl2, int ctrl3);
        int getCountForReorder();
        int getCount();
        int getOutsideCount();
        int getInsideCount();
        int getBackCount();
        int getCallbackCount();
        bool isCarriageOut(int ctrl);
        bool isCarriageIn(int ctrl);
        bool isCarriageBack(int ctrl);
        bool isPlayer(int ctrl);
        bool isBattleNpc(int ctrl);
        bool isNormalNpc(int ctrl);
        bool isCallbackMonster(int ctrl);
        PlayerStatus& getPlayerStatusForCtrl(int ctrl);
        void setOutsideOrder(int index, int val);
        void setInsideOrder(int index, int val);
        void setBacksideOrder(int index, int val);
    };

    struct PartyStatus : BasePartyStatus {
        static const unsigned int FLAG_DISPLAY = 0x1;
        static const unsigned int FLAG_MEMBER_SHIFT = 0x2;
        static const unsigned int FLAG_BATTLE_NPC_CARRIAGE = 0x4;
        static const unsigned int FLAG_BATTLE_NPC_IN_CARRIAGE = 0x8;
        static const unsigned int FLAG_CARRIAGE_OUTSIDE = 0x10;
        static const unsigned int FLAG_CARRIAGE_IN_OUT = 0x20;
        static const unsigned int FLAG_CARRIAGE_IN_OUT_WITH_NPC = 0x40;
        static const unsigned int FLAG_ALL_PLAYER = 0x80;
        static const unsigned int FLAG_PLAYER = 0x200;
        static const unsigned int FLAG_BATTLE_NPC = 0x400;
        static const unsigned int FLAG_NORMAL_NPC = 0x800;

        dss::Flag accessFlag_;                              // 0x464
        int party_[10];                                     // 0x468
        int partyCount_;                                    // 0x490
        PartyStatusData partyStatusData_;                   // 0x494

        PartyStatus();
        ~PartyStatus();
        void initialize();
        void add(int index);
        void del(int ctrlIndex);
        void clear();
        void store();
        void reorder(int a, int b, int c, int d);
        int getPlayerIndex(int index);
        PlayerStatus& getPlayerStatus(int index);
        PlayerStatus& getPlayerStatusForPlayerIndex(int playerIndex);
        bool isInsideCarriage(int index);
        bool isOutsideCarriage(int index);
        static bool isInsideCarriageForPlayerIndex(int playerIndex);
        int getSortIndex(int playerIndex);
        void setNormalMode();
        bool isNormalMode();
        void setPlayerMode();
        bool isPlayerMode();
        void setBattleMode();
        bool isBattleMode();
        void setBattleModeCarriageInOut();
        bool isBattleModeCarriageInOut();
        void setBattleModeCarriageInOutWithNpc();
        bool isBattleModeCarriageInOutWithNpc();
        void setBattleModeCarriageOutside();
        bool isBattleModeCarriageOutside();
        void setBattleModeWithCarriage();
        bool isBattleModeWithCarriage();
        void setBattleModeAndCarriage();
        bool isBattleModeAndCarriage();
        void setDisplayMode();
        bool isDisplayMode();
        void setMemberShiftMode();
        bool isMemberShiftMode();
        void setAllPlayerMode();
        bool isAllPlayerMode();
        void setAccessMode(unsigned int mode);
        unsigned int getAccessMode();
        void setParty();
        bool setPartyPlayerMode();
        bool setPartyBattleMode();
        bool setPartyBattleModeCarriageInOut();
        bool setPartyBattleModeCarriageInOutWithNpc();
        bool setPartyBattleModeCarriageOutside();
        bool setPartyBattleModeWithCarriage();
        bool setPartyBattleModeAndCarriage();
        bool setPartyMemberShiftMode();
        bool setPartyNormalMode();
        bool setPartyDisplayMode();
        bool setPartyAllPlayerMode();
        int getCount();
        int getPlayerCount();
        int getBattleNpcCount();
        int getNormalNpcCount();
        int getCarriageCount();
        int getCarriageOutCount();
        int getCarriageOutAliveCount();
    };

    struct UseActionParam;

    // DQ VI functions (a different set from DQ V)
    struct PartyStatusUtility {
        static int noDamage_;
        static int noDamageForMonster_;
        static int actionStartAliveCount_;
        static int separateFlag_;
        static int savePartyNpc_;
        static int savePartyCarriageOutArary_[5];
        static int separateCarriageOutPlayer_[5];
        static int savePartyCarriageInArary_[9];
        static int separatePlayer_[10];

        static int isSeparate();                    // inline (PartyMoveAction.cpp)

        static bool isExecMinadein();
        static bool isMinadeinEnable(PlayerStatus* player);
        static int getMaxLevel();
        static int getPlayerMaxLevel();
        static bool isPartyActionEnable();
        static bool isPartyExist(int playerIndex);
        static bool isEncountToherosEnable();
        static bool isDemolition();
        static void recoveryBattleEnd();
        static void recoveryDemolition();
        static int getLevelupPlayer();
        static void kaifukuyuka();
        static void setActionStartAlive();
        static int getActionStartAliveCount();
        static void startBattle();
        static void execOfRoundInCarriage();
        static int giveItem(int itemIndex);
        static int giveItemToPlayer(int itemIndex, int playerIndex);
        static int getLeaderIndex();
        static int isHaveItem(int itemIndex);
        static void giveNotEquipItemToSack(int playerIndex);
        static void reflectBattleExp(bool jobExp);
        static int getAliveCountOutsideCarriage();
        static int getDeadCountOutsideCarriage();
        static int getAliveCountOutsideCarriagePlayerOnly();
        static int getAliveWithoutSpazzCountOutsideCarriagePlayerOnly();
        static PlayerStatus* getPlayerStatusRandomForAlive();
        static PlayerStatus* getPlayerStatusRandomForAliveWithout(CharacterStatus* without);
        static void forceReorderBattle();
        static void recoveryDisableDemolition();
        static void execFloorChange();
        static bool isExistCallBackMonster();
        static void delCallBackMonster();
        static void delDeadCallBackMonster();
        static PlayerStatus* getStrawAll();
        static bool isEquipGospelRing();
        static bool isExistJobLevel(DQ6_PLAYER_JOB job, int level);
        static bool isExistPlayer(int playerIndex);
        static void setApathy(int flag);
        static int isApathy();
        static void savePartyArray();
        static void loadPartyArray();
        static bool isMoveMeganteRing(CharacterStatus* self);
        static bool isMoveMegazaruRing(CharacterStatus* self);
    };

    extern PartyStatus g_Party;
    extern int g_PartyChanged;                              // set by PartyStatus::setParty
}
