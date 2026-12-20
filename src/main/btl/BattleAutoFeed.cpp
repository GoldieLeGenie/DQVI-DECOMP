#include "main/btl/BattleAutoFeed.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/status/OptionStatus.hpp"

#pragma thumb on

int BattleAutoFeed::DEBUG_WAIT;
int BattleAutoFeed::counter_;
int BattleAutoFeed::encountCounter_;
int BattleAutoFeed::executeCounter_;
int BattleAutoFeed::resultCounter_;
int BattleAutoFeed::afterCounter_;
int BattleAutoFeed::speed_;
int BattleAutoFeed::waitCounter_;

void BattleAutoFeed::setMessage()
{
    counter_ = 0;
}

int BattleAutoFeed::isEndMessage()
{
    if (waitCounter_ == WAIT_FRAME_4) {
        if (++counter_ > WAIT_FRAME_0 && isEnd()) {
            return true;
        }
    }
    else if (isFinish() || isNext()) {
        if (++counter_ > waitCounter_) {
            if (isNext()) {
                sendNext();
                counter_ = 0;
            }
            else if (isFinish()) {
                return true;
            }
        }
    }
    return false;
}

void BattleAutoFeed::setMessageSend()
{
    counter_ = 0;
    MenuAPI::setMessageCursor(true);
    MenuAPI::suspendMessageKeyInput(false);
}

int BattleAutoFeed::isEndMessageSend()
{
    if (waitCounter_ == WAIT_FRAME_4) {
        if (++executeCounter_ > 30 && isEndBattleEnd()) {
            executeCounter_ = 0;
            return true;
        }
    }
    else if (isEndBattleEnd()) {
        return true;
    }
    return false;
}

void BattleAutoFeed::setEncountMessage()
{
    MenuAPI::setMessageCursor(false);
    encountCounter_ = 0;
    setCursor();
}

int BattleAutoFeed::isEndEncountMessage()
{
    if (waitCounter_ == WAIT_FRAME_4) {
        if (++encountCounter_ > WAIT_FRAME_0 && isEnd()) {
            setCursor();
            return true;
        }
    }
    else if (isFinish() || isNext()) {
        if (++encountCounter_ > waitCounter_) {
            return true;
        }
    }
    return false;
}

void BattleAutoFeed::setExecuteMessage()
{
    executeCounter_ = 0;
    setCursor();
}

int BattleAutoFeed::isEndExecuteMessage()
{
    if (waitCounter_ == WAIT_FRAME_4) {
        if (++executeCounter_ > WAIT_FRAME_0 && isEnd()) {
            return true;
        }
    }
    else if (isFinish() || isNext()) {
        if (++executeCounter_ > waitCounter_) {
            if (isNext()) {
                sendNext();
                executeCounter_ = 0;
            }
            else if (isFinish()) {
                return true;
            }
        }
    }
    return false;
}

void BattleAutoFeed::setResultMessage()
{
    resultCounter_ = 0;
    setCursor();
}

bool BattleAutoFeed::isEndResultMessage()
{
    if (waitCounter_ == WAIT_FRAME_4) {
        if (++resultCounter_ > WAIT_FRAME_0 && isEnd()) {
            return true;
        }
    }
    else if (isFinish() || isNext()) {
        if (++resultCounter_ > waitCounter_) {
            if (isNext()) {
                sendNext();
                resultCounter_ = 0;
            }
            else if (isFinish()) {
                return true;
            }
        }
    }
    return false;
}

void BattleAutoFeed::setAfterMessage()
{
    afterCounter_ = 0;
    setCursor();
}

int BattleAutoFeed::isEndAfterMessage()
{
    if (waitCounter_ == WAIT_FRAME_4) {
        if (++afterCounter_ > WAIT_FRAME_0 && isEnd()) {
            return true;
        }
    }
    else if (isFinish() || isNext()) {
        if (++afterCounter_ > waitCounter_) {
            if (isNext()) {
                sendNext();
                afterCounter_ = 0;
            }
            else if (isFinish()) {
                return true;
            }
        }
    }
    return false;
}

void BattleAutoFeed::setMessageSpeed()
{
    switch (speed_) {
    case MESSAGE_SPEED_1:
        waitCounter_ = WAIT_FRAME_0;
        break;
    case MESSAGE_SPEED_2:
        waitCounter_ = WAIT_FRAME_1;
        break;
    case MESSAGE_SPEED_3:
        waitCounter_ = WAIT_FRAME_2;
        break;
    case MESSAGE_SPEED_4:
        waitCounter_ = WAIT_FRAME_3;
        break;
    case MESSAGE_SPEED_5:
        waitCounter_ = WAIT_FRAME_4;
        break;
    case MESSAGE_SPEED_DEBUG:
        waitCounter_ = DEBUG_WAIT;
        break;
    }
}

int BattleAutoFeed::getMessageSpeed()
{
    switch (speed_) {
    case MESSAGE_SPEED_1:
        return WAIT_FRAME_0;
    case MESSAGE_SPEED_2:
        return WAIT_FRAME_1;
    case MESSAGE_SPEED_3:
        return WAIT_FRAME_2;
    case MESSAGE_SPEED_4:
        return WAIT_FRAME_3;
    case MESSAGE_SPEED_5:
        return WAIT_FRAME_4;
    case MESSAGE_SPEED_DEBUG:
        return DEBUG_WAIT;
    }
    return 0;
}

void BattleAutoFeed::setCursor()
{
    speed_ = g_Option.getBattleSpeed();
    MenuAPI::setMessageCursor(false);
    MenuAPI::suspendMessageKeyInput(true);
    setMessageSpeed();
}

void BattleAutoFeed::setCursorWaiting()
{
    speed_ = g_Option.getBattleSpeed();
    if (speed_ != MESSAGE_SPEED_5) {
        MenuAPI::setMessageCursor(false);
        MenuAPI::suspendMessageKeyInput(true);
    }
    else {
        MenuAPI::setMessageCursor(true);
        MenuAPI::suspendMessageKeyInput(false);
    }
    setMessageSpeed();
}

void BattleAutoFeed::setCursorBattleEnd()
{
    MenuAPI::suspendMessageKeyInput(false);
}

bool BattleAutoFeed::isFinish()
{
    if (MenuAPI::isFinishMessage()) {
        return true;
    }
    if (MenuAPI::isEndMessage()) {
        return true;
    }
    return false;
}

bool BattleAutoFeed::isNext()
{
    if (MenuAPI::isMessageWaitTrigger()) {
        return true;
    }
    return false;
}

bool BattleAutoFeed::isEnd()
{
    if (MenuAPI::isFinishMessage() || MenuAPI::isMessageWaitTrigger()) {
        setCursorWaiting();
    }
    if (MenuAPI::isEndMessage()) {
        return true;
    }
    return false;
}

bool BattleAutoFeed::isEndBattleEnd()
{
    if (MenuAPI::isFinishMessage() || MenuAPI::isMessageWaitTrigger()) {
        setCursorBattleEnd();
    }
    if (MenuAPI::isEndMessage()) {
        return true;
    }
    if (MenuAPI::isFinishMessageWindow()) {
        return true;
    }
    return false;
}

void BattleAutoFeed::sendNext()
{
    speed_ = g_Option.getBattleSpeed();
    if (speed_ == MESSAGE_SPEED_5) {
        MenuAPI::clearMessageWaitTriggerSE();
    }
    else {
        MenuAPI::clearMessageWaitTriggerNOSE();
    }
}

void BattleAutoFeed::disableAutoFeed()
{
    waitCounter_ = WAIT_FRAME_4;
}

void BattleAutoFeed::setDisableCursor(bool flag)
{
    if (flag) {
        MenuAPI::setMessageCursor(false);
    }
    else {
        MenuAPI::setMessageCursor(true);
    }
}

void BattleAutoFeed::setDisableLastCursor(bool flag)
{
    if (flag) {
        MenuAPI::setMessageLastCursor(false);
    } else {
        MenuAPI::setMessageLastCursor(true);
    }
}
