#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "ov000/btl/BattleSelectTargetParam.hpp"

namespace status {
    struct CharacterStatus;
}

namespace btl {
    // DQ VI: the second check of the target selection (iOS names where the function could be paired)
    struct BattleSecondCheck {
        static bool secondCheckFirst(BattleSelectTargetParam* targetParam);
        static int secondCheckLast(unsigned char checkParam, status::CharacterStatus* targetStatus, status::CharacterStatus* actorStatus);
        static bool secondCheckPercent(BattleSelectTargetParam* targetParam, int member, int enable, int mahokanta);
        static int secondCheckTarget(BattleSelectTargetParam* targetParam, int max, int actor);
        static bool personalCheckFirst(BattleSelectTargetParam* targetParam);
        static int personalCheckLast(BattleSelectTargetParam* targetParam, int group, int index);
        static int myselfCheck(BattleSelectTargetParam* targetParam);
        static unsigned char getSecondCheckParam(BattleSelectTargetParam* targetParam);
        static bool checkFree();
        static int personalCheckMahokanta(status::CharacterStatus* characterStatus);
        static bool checkRarihoma(status::CharacterStatus* characterStatus);
        static bool checkSleepBreath(status::CharacterStatus* characterStatus);
        static bool checkSukara(status::CharacterStatus* characterStatus);
        static bool checkManusa(status::CharacterStatus* characterStatus);
        static bool checkMahoton(status::CharacterStatus* characterStatus);
        static bool checkMahokite(status::CharacterStatus* characterStatus);
        static bool checkKonran(status::CharacterStatus* characterStatus);
        static bool checkDeepPoison(status::CharacterStatus* characterStatus);
        static bool checkPoison(status::CharacterStatus* characterStatus);
        static bool checkMahi(status::CharacterStatus* characterStatus);
        static bool checkParalyse(status::CharacterStatus* characterStatus);
        static bool checkMedapani(status::CharacterStatus* characterStatus);
        static bool checkMahotora(status::CharacterStatus* characterStatus);
        static bool checkRukananForGod(status::CharacterStatus* characterStatus);
        static bool checkBaikirutoEnable(status::CharacterStatus* characterStatus);
        static bool checkBaikiruto(status::CharacterStatus* characterStatus);
        static bool checkMyHoimi(BattleSelectTargetParam* targetParam);
        static bool checkHoimi(status::CharacterStatus* characterStatus);
        static bool checkZaoriku(status::CharacterStatus* characterStatus, CharacterType type);
        static bool checkOthers(status::CharacterStatus* targetStatus, status::CharacterStatus* actorStatus);
        static bool checkPath1(status::CharacterStatus* characterStatus);
        static bool checkFubaha(status::CharacterStatus* characterStatus);
        static bool checkHadou(status::CharacterStatus* characterStatus);
        static bool checkMahotonForGod(status::CharacterStatus* characterStatus);
        static bool checkMahotonAll(BattleSelectTargetParam* targetParam);
        static bool checkRukani(status::CharacterStatus* characterStatus);
        static bool checkRukaniForGod(status::CharacterStatus* characterStatus);
        static bool checkBukimi(status::CharacterStatus* characterStatus);
        static bool checkMyTamekei(BattleSelectTargetParam* targetParam);
        static bool checkMyBehomara(BattleSelectTargetParam* targetParam);
        static int checkBehomara(status::CharacterStatus* characterStatus);
        static bool checkMyHalfHp(BattleSelectTargetParam* targetParam);
        static bool checkMyMpZero(BattleSelectTargetParam* targetParam);
        static bool checkMyFizzleZone(BattleSelectTargetParam* targetParam);
        static bool checkEscape();
        static bool checkBashaShime(BattleSelectTargetParam* targetParam);
        static bool personalCheckNakamayobi(BattleSelectTargetParam* targetParam);
        static bool checkGroupSleep(BattleSelectTargetParam* targetParam);
        static bool checkMahotonAny(BattleSelectTargetParam* targetParam);
        static bool checkNotCallBack(status::CharacterStatus* characterStatus);
        static bool checkMosyasu(status::CharacterStatus* characterStatus);
        static bool checkOtakebi(status::CharacterStatus* characterStatus);
        static bool checkMikawashi(status::CharacterStatus* characterStatus);
        static bool checkOikazeFirst(status::CharacterStatus* characterStatus);
        static int checkDefenceUp(status::CharacterStatus* characterStatus);
        static bool checkMagicAttack(status::CharacterStatus* characterStatus);
        static bool checkDanceAttack(status::CharacterStatus* characterStatus);
        static bool checkBehomaraAll(status::CharacterStatus* characterStatus);
        static bool checkFubahaFlag(status::CharacterStatus* characterStatus);
        static bool checkStrawOneSelectTarget(status::CharacterStatus* characterStatus);
        static bool checkStrawOneSelect(status::CharacterStatus* characterStatus);
        static bool checkActiveAny(status::CharacterStatus* characterStatus);
        static bool checkHearAny(status::CharacterStatus* characterStatus);
        static bool checkFollowWind(status::CharacterStatus* characterStatus);
        static bool checkMahiCallBack(status::CharacterStatus* characterStatus);
        static int checkOikaze(status::CharacterStatus* characterStatus);
        static bool checkActive(status::CharacterStatus* characterStatus);
        static bool checkHear(status::CharacterStatus* characterStatus);
        static bool checkShokan();
        static bool checkOdoriFuji(status::CharacterStatus* characterStatus);
        static bool checkManusaFirst(status::CharacterStatus* characterStatus);
        static bool checkMegazaru(status::CharacterStatus* characterStatus);
        static bool checkOneOver(BattleSelectTargetParam* targetParam);
        static int checkOtherFirst(int max, int actor);
        static int checkOtherOnly(int max, int actor);
        static int everyCheckLast(BattleSelectTargetParam* targetParam, int index);
        static bool everyCheckPercent(BattleSelectTargetParam* targetParam, int enable, int mahokanta);
        static bool checkBehomaraPercent(int member, int enable);
        static bool checkBreathPercent(int member, int enable);
        static bool multipleCheckFirst(BattleSelectTargetParam* targetParam);
        static bool multipleCheckPercent(BattleSelectTargetParam* targetParam, int member, int enable, int mahokanta);
        static bool checkMahokantakeiPercent(int member, int mahokanta);
    };
}
