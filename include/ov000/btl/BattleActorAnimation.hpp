#pragma once

namespace status {
    struct CharacterStatus;
    struct UseActionParam;
}

namespace btl {
    // DQ VI layout of the functions (BattleActorAnimation.cpp, ov000 0x0213b6c4)
    struct BattleActorAnimation {
        static int setExecAnimation(status::UseActionParam& useActionParam);
        static bool checkExecAnimation(status::UseActionParam& useActionParam);
        static bool checkNormalAnimation(status::UseActionParam& useActionParam);
        static void setResultAnimation(status::UseActionParam& useActionParam, int currentTarget);
        static void setDamangeDraw(status::CharacterStatus* target);
        static bool checkResultAnimation(status::UseActionParam& useActionParam, int currentTarget);
        static void setResultAnimationMonster(status::UseActionParam& useActionParam, int currentTarget);
        static void setStrengthDefence(status::UseActionParam* useActionParam);
        static void setMosyasSetup(status::UseActionParam* useActionParam);
        static void setMosyasChange(status::CharacterStatus* actor);
        static void setMosyasReverse(status::CharacterStatus* actor);
        static void setMonsterChange(status::CharacterStatus* actor);
        static void setCallFriend(status::CharacterStatus* target);
        static void gattaiSlimeStart(status::CharacterStatus* actor, int actionIndex);
        static void gattaiSlime(status::CharacterStatus* actor, int actionIndex);
    };
}
