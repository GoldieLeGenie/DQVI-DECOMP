#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

inline status::UseActionMessage& status::UseActionParam::getUseActionMessage(int index) { return message_[index]; }

#pragma thumb on

void btl::BattleMessage::setMessage(int mes0, int mes1, int mes2, int mes3, bool seqNum)
{
    if ((mes0 | mes1 | mes2 | mes3) == 0) {
        return;
    }
    MenuAPI::openBattleMessage();
    if (mes0 != 0) {
        MenuAPI::addMessageSerial(mes0);
    }
    if (mes1 != 0) {
        MenuAPI::addMessageSerial(mes1);
    }
    if (mes2 != 0) {
        MenuAPI::addMessageSerial(mes2);
    }
    if (mes3 != 0) {
        MenuAPI::addMessageSerial(mes3);
    }
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setMessage();
}

void btl::BattleMessage::setMessageBattleEnd(int mes0, int mes1, int mes2, int mes3, bool seqNum)
{
    if ((mes0 | mes1 | mes2 | mes3) == 0) {
        return;
    }
    MenuAPI::openVictoryMessage();
    if (mes0 != 0) {
        MenuAPI::addMessageSerial(mes0);
    }
    if (mes1 != 0) {
        MenuAPI::addMessageSerial(mes1);
    }
    if (mes2 != 0) {
        MenuAPI::addMessageSerial(mes2);
    }
    if (mes3 != 0) {
        MenuAPI::addMessageSerial(mes3);
    }
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setMessage();
}

void btl::BattleMessage::setMessageNoSeqNum(int mes0, int mes1, int mes2, int mes3, int mes4, int mes5, int mes6, int mes7)
{
    if ((mes0 | mes1 | mes2 | mes3 | mes4 | mes5 | mes6 | mes7) == 0) {
        return;
    }
    MenuAPI::openBattleMessage();
    if (mes0 != 0) {
        MenuAPI::addMessage(mes0);
    }
    if (mes1 != 0) {
        MenuAPI::addMessage(mes1);
    }
    if (mes2 != 0) {
        MenuAPI::addMessage(mes2);
    }
    if (mes3 != 0) {
        MenuAPI::addMessage(mes3);
    }
    if (mes4 != 0) {
        MenuAPI::addMessage(mes4);
    }
    if (mes5 != 0) {
        MenuAPI::addMessage(mes5);
    }
    if (mes6 != 0) {
        MenuAPI::addMessage(mes6);
    }
    if (mes7 != 0) {
        MenuAPI::addMessage(mes7);
    }
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setMessage();
}

int btl::BattleMessage::setBeforeMessage(status::UseActionParam& useActionParam)
{
    int message[4] = { 0, 0, 0, 0 };
    status::UseActionMessage* msg = &useActionParam.getUseActionMessage(0);
    message[0] = msg->beforeMessage_[0];
    message[1] = msg->beforeMessage_[1];
    if (message[0] + message[1] == 0) {
        return false;
    }
    setMessage(message[0], message[1], 0, 0, true);
    return true;
}

int btl::BattleMessage::setExecMessage(status::UseActionParam& useActionParam)
{
    int message[4] = { 0, 0, 0, 0 };
    status::UseActionMessage* msg = &useActionParam.getUseActionMessage(0);
    message[0] = msg->getExecMessage(0);
    message[1] = msg->getExecMessage(1);
    message[2] = msg->getExecMessage(2);
    message[3] = msg->getExecMessage(3);
    if (message[0] + message[1] + message[2] + message[3] == 0) {
        return false;
    }
    setMessage(message[0], message[1], message[2], message[3], true);
    return true;
}

int btl::BattleMessage::setSpecialMessage(status::UseActionParam& useActionParam, int currentTarget)
{
    int message[4] = { 0, 0, 0, 0 };
    message[0] = useActionParam.getUseActionMessage(currentTarget).spclMessage_[0];
    message[1] = useActionParam.getUseActionMessage(currentTarget).spclMessage_[1];
    if (message[0] + message[1] + message[2] + message[3] == 0) {
        return false;
    }
    setMessage(message[0], message[1], message[2], message[3], true);
    return true;
}

int btl::BattleMessage::setResultMessage(status::UseActionParam& useActionParam, int currentTarget)
{
    int message[4] = { 0, 0, 0, 0 };
    message[0] = useActionParam.getUseActionMessage(currentTarget).getResultMessage(0);
    message[1] = useActionParam.getUseActionMessage(currentTarget).getResultMessage(1);
    if (message[0] + message[1] == 0) {
        return false;
    }
    setMessage(message[0], message[1], 0, 0, true);
    return true;
}

int btl::BattleMessage::setAfterMessage(status::UseActionParam& useActionParam, int currentTarget)
{
    int message[4] = { 0, 0, 0, 0 };
    message[0] = useActionParam.getUseActionMessage(currentTarget).addMessage_[0];
    message[1] = useActionParam.getUseActionMessage(currentTarget).addMessage_[1];
    if (message[0] + message[1] == 0) {
        return false;
    }
    setMessage(message[0], message[1], 0, 0, true);
    return true;
}

int btl::BattleMessage::setStartMessage(status::UseActionParam& useActionParam)
{
    if (useActionParam.getUseActionMessage(0).startMessage_[0] == 0) {
        return false;
    }
    setMessage(useActionParam.getUseActionMessage(0).startMessage_[0], 0, 0, 0, true);
    return true;
}

int btl::BattleMessage::setFinishMessage(status::UseActionParam& useActionParam)
{
    if (useActionParam.getUseActionMessage(0).finishMessage_[0] == 0) {
        return false;
    }
    setMessage(useActionParam.getUseActionMessage(0).finishMessage_[0], 0, 0, 0, true);
    return true;
}

void btl::BattleMessage::setShakeMessage(status::UseActionParam& useActionParam, int currentTarget)
{
    int actionIndex = useActionParam.actionIndex_;
    status::CharacterStatus* target = useActionParam.targetCharacterStatus_[currentTarget];
    if (target == NULL) {
        return;
    }
    if (!useActionParam.targetResult_[currentTarget]) {
        return;
    }
    if (dq6::level::ActionParam::getRecord(actionIndex)->typeID != 1) {
        return;
    }
    if (target->characterType_ != PLAYER) {
        return;
    }
    if (target->haveStatusInfo_.effectValue_ != 0) {
        MenuAPI::shakeMessage();
    }
}

void btl::BattleMessage::openEncountMessage()
{
    MenuAPI::openEncountMessage();
}

void btl::BattleMessage::addEncountMessage(int message)
{
    MenuAPI::catMessage(message);
    BattleAutoFeed::setMessage();
}
