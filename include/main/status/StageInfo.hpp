#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/cmn/WorldLocation.hpp"
#include "main/profile/Profile.hpp"

namespace dq6 {
    enum RETURN_GAME_TYPE {
        RETURN_GAME_NONE = 0,
        RETURN_GAME_CHURCH = 1,
        RETURN_GAME_ABORT = 2,
        RETURN_GAME_LOSE = 3,
    };
}

namespace status {
    struct StageInfo {
        // DQ VI layout. Fields with offset-based names have unconfirmed semantics.
        dss::BitFlag<unsigned short> mapVeil_[16];          // 0x000
        dss::BitFlag<unsigned short> mapVeilOther_[16];     // 0x020
        dss::BitFlag<unsigned short> mapVeilSmall_;         // 0x040
        dss::BitFlag<unsigned char> symbolFlag_[48];        // 0x042
        dss::BitFlag<unsigned char> furnFlag_[256];         // 0x072
        dss::BitFlag<unsigned char> doorFlag_[36];          // 0x172
        dss::BitFlag<unsigned char> breakFlag_[32];         // 0x196

        dss::Fix32Vector3 overviewPosition_;                      // 0x1B8
        dss::Fix32Vector3 overviewTempPosition_;                      // 0x1C4
        TIME_ZONE timeZone_;                               // 0x1D0
        int returnChurchData_;                             // 0x1D4
        int loadChurchData_;                               // 0x1D8
        int fieldChangeIndex_;                             // 0x1DC
        int unknown1E0_[3];                                // 0x1E0
        int magicMoveMap_;                                 // 0x1EC cmdSetMagicMove (-1: none)
        int magicMoveAttr_;                                // 0x1F0
        int profileBank_;                                  // 0x1F4 the adventure log in use (3: none)
        int unknown1F8_;                                   // 0x1F8

        StageInfo();
        ~StageInfo();
        void initialize();
        void collectMapFlag(profile::SAVETYPE savetype, profile::PROFILE_PARTY* pparty);
        void deliverMapFlag(profile::SAVETYPE savetype, profile::PROFILE_PARTY* pparty);
        void resetVeil(bool flag);
        void setMapVeil(int x, int y, int flag);
        bool getMapVeil(int x, int y, int flag);
        void setSymbolFlag(int index);
        bool getSymbolFlag(int index);
        void initSymbolFlag();
        void setFurnFlag(int index);
        bool getFurnFlag(int index);
        void removeFurnFlag(int index);
        void initFurnFlag();
        void setDoorOpenFlag(int index);
        void removeDoorOpenFlag(int index);
        bool getDoorOpenFlag(int index);
        void initDoorOpenFlag();
        int getReliveCheckFlag();
        void setReliveCheckFlag(bool flag);
        int getReliveMessageFlag();
        void setReliveMessageFlag(bool flag);
        void setFurnBreakFlag(int index);
        bool getFurnBreakFlag(int index);
        void initFurnBreakFlag();
        void setTimeZone(TIME_ZONE time);
        void setShipPosition(int index, dss::Fix32Vector3& pos);
        void setFirmamentPosition(dss::Fix32Vector3& pos);
        void setFieldChange(int ch);
        int getFieldChange();
        int getStageType(int mapId, const char* mapName);    // DQ VI
        int getProfileBank();
        void setProfileBank(int val);
        void setProfileType(int val);
        int getReturnChurch();
        void setReturnChurch(int church);
        int getLoadChurch();
        void setLoadChurch(int church);
        int getSymbolID();
        void setSymbolID(int sy);
        void setRiremitMapId(int id);
        void setRanaMapSurfaceId(int id);
        void setKimeraSymbol(int id);
        void setReturnGame(dq6::RETURN_GAME_TYPE returnGame);
        dq6::RETURN_GAME_TYPE getReturnGame();
        void setLastParty(int num, int index);
        short getLastParty(int num);
        void setLoadFlag(bool flag);
        void setChapterLoadFlag(bool flag);
        dss::Fix32Vector3& getShipPosition(int index);
        dss::Fix32Vector3& getFirmamentPosition();
        dss::Fix32Vector3& getOverviewPosition();
        void setOverviewPosition(dss::Fix32Vector3& pos);
        void setOverviewTempPosition(dss::Fix32Vector3& pos);
        dss::Fix32Vector3& getOverviewTempPosition();
        int getRiremitMapId();
        int getRanaMapSurfaceId();
        int getRanaMapNameId();
        int getkimeraSymbol();
        dq6::DAY_NIGHT getDayNight();
        TIME_ZONE getTimeZone() const;
        void setWorldTime(unsigned short wt);
        int getWorldTime() const;
        void setCurrentTimeZone(TIME_ZONE time);
        void setChurchMapNameId(unsigned short nameId);
        void returnChurch();
        void loadChurch();
        void initPuzzle();
        int getPuzzleSection(int x, int y);
        void setPuzzleSection(int num, int x, int y);
        void setRanaMap(int id);
        void setRanaMapNameId(int nameId);
        void setRuraFlag(int rura);
        int getRuraFlag();
        void setEncountFlag(bool flag);
        int getEncountFlag();
        void setShipEncount(bool flag);
        void setRuraTownID(int id);
        int getRuraTownID();
        void setIdoLinkInFlag(bool flag);
        int getIdoLinkInFlag();
        void setIdoLinkOutFlag(bool flag);
        void setRopeLink(int flag);
        int getReturnBookFlag();
        void setReturnBookFlag(bool flag);
        void setFallFlag(bool flag);
        void setRockFlag(int index, bool flag);
        int getRockFlag(int index);
        dss::Fix32Vector3& getRockLocation(int index);
        bool isLoadFlag();
        void setStageSepia(bool sep);
        int getFallFlag();
        void pushCameraAngle(dss::Vector3<short> pos);
        dss::Vector3<short>& popCameraAngle();
        void playerFlagClear();
        void saveBeforTruckDataSetup();
        void loadAfterTruckDataSetup();
        int getFieldChangeIndex() { return fieldChangeIndex_; }
    };

    extern StageInfo g_StageInfo;
}
