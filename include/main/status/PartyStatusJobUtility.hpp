#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"

namespace status
{
    struct CharacterStatus;
    struct PlayerStatus;

    extern int debugEnableFlag[JOB_MAX];                // the debug switch of each job effect

    // DQ VI (iOS status::PartyStatusJobUtility): what the jobs change in battle
    struct PartyStatusJobUtility {
        // DQ VI: the job state of the battle (one .bss block in the ROM, iOS names eventBattle_ only)
        static int stealMonsterIndex_;
        static int firstAttack_;                        // not used by the DS code
        static int stealItemIndex_;
        static PlayerStatus* gloatCharacterStatus_;
        static int stealPlayerIndex_;
        static int eventBattle_;                        // iOS name: no job effect in an event battle (set by BattleRoot)

        static int getJobLevelupPlayer();
        static int getFirstJobChangePlayer();
        static int getMostJobLevel(DQ6_PLAYER_JOB job);
        static PlayerStatus* getMostJobLevelCharacterStatus(DQ6_PLAYER_JOB job);
        static PlayerStatus& getMostJobLevelPlayerStatus(DQ6_PLAYER_JOB job, int level);
        static bool isJobKaishin(PlayerStatus* player);
        static bool isJobEscape();
        static int getJobGold(int index, int gold);
        static int getJobFirstAttack();
        static bool isJobSleep();
        static bool isMonsterLeaveForJobMamonoMaster();
        static bool isJobGloat();
        static CharacterStatus* getJobGloatCharacterStatus();
        static bool isJobImmediateDeath(CharacterStatus* characterStatus);
        static bool isJobDestroy(CharacterStatus* characterStatus);
        static bool isJobJoukUnderLv4(CharacterStatus* characterStatus);
        static bool isJobJoukOverLv5(CharacterStatus* characterStatus);
        static bool isJobAsobi(CharacterStatus* characterStatus);
        static void setJobSteal();
        static bool isJobSteal();
        static int getJobStealItemIndex();
        static int getJobStealPlayerIndex();
        static int getJobStealMonsterIndex();
    };
} // namespace status
