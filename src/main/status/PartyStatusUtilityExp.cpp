#include "main/status/PartyStatus.hpp"
#include "main/btl/Encount.hpp"

// PartyStatusUtility::reflectBattleExp (0x02063430), between PartyStatusUtility.cpp and PartyStatusUtilityCount.cpp.
// The job experience flag is an int (BOOL) in DS, as addJobExp's parameter: with bool its spill store moves.

THUMB void status::PartyStatusUtility::reflectBattleExp(bool jobExp)
{
    g_Party.setBattleModeAndCarriage();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() && !g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.isBattleNpc()) {
            int exp = g_Party.getBattleExp();
            g_Party.getPlayerStatus(i).haveStatusInfo_.addExp(exp);
            int flag;
            int level = btl::Encount::getSingleton()->encountData_.tileLevel_;
            flag = false;
            if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.level_ <= level + 4 || level >= 30) {
                flag = true;
            }
            if (!jobExp) {
                flag = false;
            }
            g_Party.getPlayerStatus(i).haveStatusInfo_.addJobExp(exp, flag);
        }
    }
}
