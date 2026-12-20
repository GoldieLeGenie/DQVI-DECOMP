#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionMessage.hpp"

namespace dq6 {
namespace level {
    struct SplitMessage;
}
}

namespace status
{
    struct CharacterStatus;
    struct UseActionParam;

    // DQ VI (iOS status::ActionMessageSplit): the split messages pick a text after the targets and the place
    struct ActionMessageSplit {
        static int srcResultMess_;
        static int desExecMess_;
        static int srcExecMess_;
        static int chgActionIndex_;
        static UseActionParam* useActionParam_;
        static int splitFlag_;
        static int actionIndex_;
        static dq6::level::SplitMessage* splitMessage_;   // DQ VI: the record of the last test (not in iOS)
        static int desResultMess_;

        static void getSplitRecord(int index);
        static bool isSplitMessage(int mess);
        static int setSplitMessage(CharacterStatus* actor, CharacterStatus* target, UseActionMessage& useActionMessage, int actionIndex);
        static int setSplitMessageForFinish(CharacterStatus* actor, CharacterStatus* target, int actionIndex);
        static int getSplitMessage(CharacterStatus* actor, CharacterStatus* target, int actionIndex, int mess);
        static int setSplitMessage(CharacterStatus* actor, CharacterStatus* target, int mess);
        static void setEventMessage(int actionIndex, int srcExecMess, int desExecMess, int srcResultMess, int desResultMess);
        static int getEventMessage(int mess);
        static int getMessageTargetDieImmediately(CharacterStatus* target, int splitIndex);
        static int getMessageTargetPcNearDeathDamage(CharacterStatus* target, int splitIndex);
        static int getMessageTargetMonsterNearDeathDamage(CharacterStatus* target, int splitIndex);
        static int getMessageTargetMpNoZero(CharacterStatus* target, int splitIndex);
        static int getMessageTargetMpZero(CharacterStatus* target, int splitIndex);
        static int getMessagePlayerOne(CharacterStatus* target, int splitIndex, int mess);
        static int getMessagePlayerMany(CharacterStatus* target, int splitIndex, int mess);
        static int getMessageMonster1GSingular(CharacterStatus* target, int splitIndex);
        static int getMessageMonster1GPlural(CharacterStatus* target, int splitIndex);
        static int getMessageMonsterD(CharacterStatus* target, int splitIndex);
        static int getMessageTargetOne(UseActionParam* useActionParam, int splitIndex);
        static int getMessageTargetMany(UseActionParam* useActionParam, int splitIndex);
        static int getMessageTargetNoPosonOrVenom(CharacterStatus* target, int splitIndex);
        static int getMessageTargetPosonOrVenom(CharacterStatus* target, int splitIndex);
        static int getMessageTargetNoManusa(CharacterStatus* target, int splitIndex);
        static int getMessageTargetManusa(CharacterStatus* target, int splitIndex);
        static int getMessageTargetAlive(CharacterStatus* target, int splitIndex);
        static int getMessageTargetDead(CharacterStatus* target, int splitIndex);
        static int getMessageTargetSleep(CharacterStatus* target, int splitIndex);
        static int getMessageTargetSpazz(CharacterStatus* target, int splitIndex);
        static int getMessageTargetOnceBreak(CharacterStatus* target, int splitIndex);
        static int getMessageTargetNoSleepSlazzOnceBreak(CharacterStatus* target, int splitIndex);
        static int getMessageTargetNoMosyasu(CharacterStatus* target, int splitIndex);
        static int getMessageTargetMosyasu(CharacterStatus* target, int splitIndex);
        static int getMessageActorBarballa(CharacterStatus* actor, int splitIndex);
        static int getMessageActorNotBarballa(CharacterStatus* actor, int splitIndex);
        static int getMessageWinRightHand(UseActionParam* useActionParam, int splitIndex);
        static int getMessageWinLeftHand(UseActionParam* useActionParam, int splitIndex);
        static int getMessageDrawHand(UseActionParam* useActionParam, int splitIndex);
        static int getMessageHeads(UseActionParam* useActionParam, int splitIndex);
        static int getMessageReverse(UseActionParam* useActionParam, int splitIndex);
        static int getMessageSuccessUkenagashi(CharacterStatus* actor, int splitIndex);
        static int getMessageFailedUkenagashi(CharacterStatus* actor, int splitIndex);
        static int getMessageSuccessManemane(UseActionParam* useActionParam, int splitIndex);
        static int getMessageFailedManemane(UseActionParam* useActionParam, int splitIndex);
        static int getMessageUseBag(UseActionParam* useActionParam, int splitIndex);
        static int getMessageUseNoBag(UseActionParam* useActionParam, int splitIndex);
        static int getMessageNoSpace(int splitIndex);
        static int getMessageNoUse(int splitIndex);
        static int getMessageUseHazamaField(int splitIndex);
        static int getMessageNotCarriageEnable(int splitIndex);
        static int getMessageUseInBuilding(int splitIndex);
        static int getMessageAbleToFry(int splitIndex);
        static int getMessageRuraOff(int splitIndex);
        static int getMessageRiremitoOff(int splitIndex);
        static int getMessageItemInBox(int splitIndex);
        static int getMessageMonsterInBox(int splitIndex);
        static int getMessageGoldInBox(int splitIndex);
        static int getMessageZeroInBox(int splitIndex);
        static int getMessageItemInPot(int splitIndex);
        static int getMessageMonsterInPot(int splitIndex);
        static int getMessageGoldInPot(int splitIndex);
        static int getMessageZeroInPot(int splitIndex);
        static int getMessageNoTarget(int splitIndex);
        static int getMessageNorthEast(int splitIndex);
        static int getMessageSouthEast(int splitIndex);
        static int getMessageNorthWest(int splitIndex);
        static int getMessageSouthWest(int splitIndex);
        static int getMessageFindItem(int splitIndex);
        static int getMessageFindGold(int splitIndex);
        static int getMessageNotFind(int splitIndex);
        static int getMessageActorMale(CharacterStatus* actor, int splitIndex);
        static int getMessageActorNotMale(CharacterStatus* actor, int splitIndex);
        static int getMessageSpecial(int splitIndex);
        static int getMessageTargetSleepSlazzPath(CharacterStatus* target, int splitIndex);
        static int getMessageDisableGround(int splitIndex);
        static int getMessageEnableGroundFailed(int splitIndex);
        static int getMessageNoUseS07d(int splitIndex);
        static int getMessageUseS07d(int splitIndex);
        static int getMessageRideOn(int splitIndex);
        static int getMessageUseNoInField(int splitIndex);
        static int getMessageUseInFieldWithoutEncount(int splitIndex);
        static int getMessageNoEnergyOn(int splitIndex);
        static int getMessageNoEnergyOff(int splitIndex);
        static int getMessageSpiritSong(int splitIndex);
        static int getMessageNoSpiritSong(int splitIndex);
        static int getMessageUseInField(int splitIndex);
        static bool isTownMapTypeField();
    };
} // namespace status
