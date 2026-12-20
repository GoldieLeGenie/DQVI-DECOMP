#include "main/status/ActionMessage.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/leveldata/ActionParam.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline CharacterType status::CharacterStatus::getCharacterType()
{
    return characterType_;
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

inline void status::UseActionMessage::setExecMessage(int index, int message)
{
    execMessage_[index] = message;
}

inline void status::UseActionMessage::setResultMessage(int index, int message)
{
    resultMessage_[index] = message;
}

inline void status::UseActionMessage::setAddMessage(int index, int message)
{
    addMessage_[index] = message;
}

inline void status::UseActionMessage::setSpclMessage(int index, int message)
{
    spclMessage_[index] = message;
}

namespace status {
static dq6::level::ActionParam* actionParam2_;

static inline void getRecord(int index)
{
    actionParam2_ = dq6::level::ActionParam::getRecord(index);
}
}

int status::ActionMessageSetup::instantDeath_;

static void addExecMessage(status::UseActionMessage& useActionMessage, int message);

THUMB void status::ActionMessageSetup::setBeforeMessage(int actionIndex, UseActionMessage& useActionMessage)
{
    addExecMessage(useActionMessage, getBeforeMessage(actionIndex, 0));
}

// DQ VI: adds a message after the exec messages
static THUMB __declspec(noinline) void addExecMessage(status::UseActionMessage& useActionMessage, int message)
{
    useActionMessage.execMessage_[useActionMessage.execMessageCount_] = message;
    useActionMessage.execMessageCount_++;
}

THUMB void status::ActionMessageSetup::setExecMessage(int actionIndex, UseActionMessage& useActionMessage, bool add)
{
    if (!add) {
        useActionMessage.setExecMessage(0, getExecMessage(actionIndex, 0));
        useActionMessage.setExecMessage(1, getExecMessage(actionIndex, 1));
        useActionMessage.setExecMessage(2, getExecMessage(actionIndex, 2));
        useActionMessage.setExecMessage(3, getExecMessage(actionIndex, 3));
        return;
    }
    if (getExecMessage(actionIndex, 0)) {
        addExecMessage(useActionMessage, getExecMessage(actionIndex, 0));
    }
    if (getExecMessage(actionIndex, 1)) {
        addExecMessage(useActionMessage, getExecMessage(actionIndex, 1));
    }
    if (getExecMessage(actionIndex, 2)) {
        addExecMessage(useActionMessage, getExecMessage(actionIndex, 2));
    }
    if (getExecMessage(actionIndex, 3)) {
        addExecMessage(useActionMessage, getExecMessage(actionIndex, 3));
    }
}

THUMB void status::ActionMessageSetup::setResultMessage(int actionIndex, CharacterStatus& characterStatus, UseActionMessage& useActionMessage, int result)
{
    useActionMessage.setResultMessage(0, getResultMessage(actionIndex, characterStatus.getCharacterType(), result));
    if (useActionMessage.getResultMessage(0) == 0xc41db) {
        useActionMessage.setExecMessage(0, 0xc41db);
        useActionMessage.setResultMessage(0, 0);
        return;
    }
    if (instantDeath_) {
        int message = 0;
        if (characterStatus.getHaveStatusInfo().isDeath()) {
            if (characterStatus.getCharacterType() == PLAYER) {
                message = 0xc3984;
                if (characterStatus.getHaveStatusInfo().haveStatus_.playerType_ == 6) {
                    message += 6;
                }
            }
            if (characterStatus.getCharacterType() == MONSTER) {
                message = 0xc397c;
                if (characterStatus.isDeathDisable()) {
                    message = 0;
                }
                if (actionIndex == 0x208) {
                    message = 0;
                    useActionMessage.setResultMessage(1, 0xc3cb5);
                }
            }
        }
        if (message) {
            useActionMessage.setResultMessage(0, message);
        }
    }
}

// not inlined (the status code is optimized for size, which inlines them otherwise)
THUMB __declspec(noinline) int status::ActionMessageSetup::getBeforeMessage(int actionIndex, int index)
{
    getRecord(actionIndex);
    if (index == 0) {
        return actionParam2_->beforeMes;
    } else if (index == 1) {
        return 0;
    } else if (index == 2) {
        return 0;
    } else if (index == 3) {
        return 0;
    } else {
        return 0;
    }
}

THUMB __declspec(noinline) int status::ActionMessageSetup::getExecMessage(int actionIndex, int index)
{
    getRecord(actionIndex);
    if (index == 0) {
        return actionParam2_->actionMes;
    } else if (index == 1) {
        return 0;
    } else if (index == 2) {
        return 0;
    } else if (index == 3) {
        return 0;
    } else {
        return 0;
    }
}

THUMB __declspec(noinline) int status::ActionMessageSetup::getExecSuccessMessage(int actionIndex)
{
    getRecord(actionIndex);
    return actionParam2_->execSuccessMes;
}

THUMB __declspec(noinline) int status::ActionMessageSetup::getExecFailedMessage(int actionIndex)
{
    getRecord(actionIndex);
    return actionParam2_->execFailedMes;
}

THUMB __declspec(noinline) int status::ActionMessageSetup::getResultMessage(int actionIndex, CharacterType type, int result)
{
    if (result) {
        return getResultSuccessMessage(actionIndex, type);
    }
    return getResultFailedMessage(actionIndex, type);
}

THUMB __declspec(noinline) int status::ActionMessageSetup::getResultSuccessMessage(int actionIndex, CharacterType type)
{
    int message;
    getRecord(actionIndex);
    if (type == PLAYER) {
        message = actionParam2_->playerSuccess;
    } else {
        message = actionParam2_->monsterSuccess;
    }
    return message;
}

THUMB __declspec(noinline) int status::ActionMessageSetup::getResultFailedMessage(int actionIndex, CharacterType type)
{
    int message;
    getRecord(actionIndex);
    if (type == PLAYER) {
        message = actionParam2_->playerFailed;
    } else {
        message = actionParam2_->monsterFailed;
    }
    return message;
}

THUMB __declspec(noinline) int status::ActionMessageSetup::getFinishMessage(int actionIndex)
{
    int message;
    getRecord(actionIndex);
    message = actionParam2_->endMes;
    return message;
}

THUMB void status::ActionMessageSetup::setSpecialMessage(UseActionMessage& useActionMessage, int mes0, int mes1, int mes2, int mes3)
{
    if (mes0) {
        useActionMessage.setSpclMessage(0, mes0);
    }
    if (mes1) {
        useActionMessage.setSpclMessage(1, mes1);
    }
    if (mes2) {
        useActionMessage.setSpclMessage(2, mes2);
    }
    if (mes3) {
        useActionMessage.setSpclMessage(3, mes3);
    }
}

THUMB void status::ActionMessageSetup::setExecMessage(UseActionMessage& useActionMessage, int mes0, int mes1, int mes2, int mes3)
{
    if (mes0) {
        useActionMessage.setExecMessage(0, mes0);
    }
    if (mes1) {
        useActionMessage.setExecMessage(1, mes1);
    }
    if (mes2) {
        useActionMessage.setExecMessage(2, mes2);
    }
    if (mes3) {
        useActionMessage.setExecMessage(3, mes3);
    }
}

THUMB void status::ActionMessageSetup::setResultMessage(UseActionMessage& useActionMessage, int mes0, int mes1)
{
    useActionMessage.setResultMessage(0, mes0);
    useActionMessage.setResultMessage(1, mes1);
}

THUMB void status::ActionMessageSetup::setAddMessage(UseActionMessage& useActionMessage, int mes0, int mes1)
{
    useActionMessage.setAddMessage(0, mes0);
    if (mes1) {
        useActionMessage.setAddMessage(1, mes1);
    }
}

THUMB void status::ActionMessageSetup::setMessageNotEnoughMp(int actionIndex, UseActionMessage& useActionMessage)
{
    useActionMessage.setExecMessage(0, getExecMessage(actionIndex, 0));
    useActionMessage.setExecMessage(1, getExecMessage(actionIndex, 1));
    useActionMessage.setExecMessage(2, getExecMessage(actionIndex, 2));
    useActionMessage.setExecMessage(3, getExecMessage(actionIndex, 3));
    useActionMessage.setResultMessage(0, 0xc39ab);
    useActionMessage.setResultMessage(1, 0);
}

THUMB void status::ActionMessageSetup::setExecSuccessMessage(int actionIndex, UseActionMessage& useActionMessage)
{
    useActionMessage.setExecMessage(0, getExecSuccessMessage(actionIndex));
}
