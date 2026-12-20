#pragma once
#include <globaldefs.h>

namespace status
{
    struct CharacterStatus;
    struct UseActionParam;

    // DQ VI (iOS status::ActionCheckTarget): what happens to the target of an action
    struct ActionCheckTarget {
        static CharacterStatus* checkTargetSpecialSelect(UseActionParam* useActionParam);
        static void saveTargetAll(UseActionParam* useActionParam);              // DQ VI: not in iOS
        static void randomTargetCharacter(UseActionParam* useActionParam);
        static CharacterStatus* randomTargetForPlayer();
        static CharacterStatus* randomTargetForMonster();
        static bool changeTargetCharacter(UseActionParam* useActionParam);
        static bool changeMahokantaTarget(UseActionParam* useActionParam);
        static void saveTarget(UseActionParam* useActionParam, int index);      // DQ VI: not in iOS, -1 is the current target
        static bool changeTargetForStrawOne(UseActionParam* useActionParam);
        static bool changeTargetForStrawAll(UseActionParam* useActionParam);
        static bool isActionEnable(UseActionParam* useActionParam);
        static bool checkZaoraruZaoriku(UseActionParam* useActionParam);
        static bool checkDeadOrAlive(UseActionParam* useActionParam);
        static void checkBaikiruto(UseActionParam* useActionParam);
        static bool checkAstoron(UseActionParam* useActionParam);
        static void checkFubaha(UseActionParam* useActionParam);
        static void checkDefence(UseActionParam* useActionParam);
        static bool checkJouk(UseActionParam* useActionParam);
        static bool checkDestroy(UseActionParam* useActionParam);
        static bool changeTargetForParry(UseActionParam* useActionParam);
        static bool checkPoison(UseActionParam* useActionParam);
        static bool checkMegazaru(UseActionParam* useActionParam);
        static void checkTarget(UseActionParam* useActionParam);
        static void checkActionEnd(UseActionParam* useActionParam);
        static void checkReleaseConfusionSleep(UseActionParam* useActionParam);
        static void checkMahokite(UseActionParam* useActionParam);
        static void checkManeMane(UseActionParam* useActionParam);
        static bool checkTargetMahokanta(UseActionParam* useActionParam);
        static bool checkTargetKyushoduki(UseActionParam* useActionParam);
        static void checkActorImmediateAttack(UseActionParam* useActionParam);
        static bool isCarriageInside(UseActionParam* useActionParam);
    };
} // namespace status
