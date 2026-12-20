#include "main/action/NormalActionFlowManager.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/UseActionParam.hpp"

inline status::UseActionMessage& status::UseActionParam::getUseActionMessage(int index) { return message_[index]; }

int action::NormalMessage::openMenuOnce_;
int action::NormalMessage::openMenu_;
int action::NormalMessage::disableCursor_;
int action::NormalMessage::messageExec_;
int action::NormalMessage::enable_ = 1;

#pragma thumb on

void action::NormalMessage::setOpenMenuOnce(bool flag)
{
    openMenuOnce_ = flag;
    openMenu_ = 0;
}

void action::NormalMessage::setMessage(int message0, int message1, int message2, int message3)
{
    if (!enable_) {
        return;
    }
    if ((message0 | message1 | message2 | message3) == 0) {
        return;
    }
    messageExec_ = 1;
    if (openMenuOnce_) {
        if (!openMenu_) {
            openMenu_ = 1;
            MenuAPI::openMessageWindowMenu();
        } else {
            gTownMenu_MESSAGE.restartMessage(0);
        }
    } else if (message0 == 0xc4231) {
        cmn::g_talkSound.setOrderMessage(0x30);
        cmn::g_talkSound.setOrderMessage(0x31);
        cmn::g_talkSound.setMessageSound(2, -1);
        MenuAPI::openMessageWindowTalk();
    } else {
        MenuAPI::openMessageWindowMenu();
    }
    if (message0 != 0) {
        MenuAPI::addMessageSerial(message0);
    }
    if (message1 != 0) {
        MenuAPI::addMessageSerial(message1);
    }
    if (message2 != 0) {
        MenuAPI::addMessageSerial(message2);
    }
    if (message3 != 0) {
        MenuAPI::addMessageSerial(message3);
    }
    if (openMenuOnce_) {
        BattleAutoFeed::setMessageSend();
        BattleAutoFeed::setDisableCursor(true);
    }
    if (disableCursor_) {
        disableCursor_ = 0;
        BattleAutoFeed::setDisableCursor(true);
    }
}

int action::NormalMessage::setBeforeMessage(status::UseActionParam& useActionParam)
{
    if (!enable_) {
        return false;
    }
    int message[4] = { 0, 0, 0, 0 };
    status::UseActionMessage* msg = &useActionParam.getUseActionMessage(0);
    message[0] = msg->beforeMessage_[0];
    message[1] = msg->beforeMessage_[1];
    if (message[0] + message[1] == 0) {
        return false;
    }
    setMessage(message[0], message[1], 0, 0);
    return true;
}

int action::NormalMessage::setExecMessage(status::UseActionParam& useActionParam)
{
    if (!enable_) {
        return false;
    }
    int message[4] = { 0, 0, 0, 0 };
    status::UseActionMessage* msg = &useActionParam.getUseActionMessage(0);
    message[0] = msg->getExecMessage(0);
    message[1] = msg->getExecMessage(1);
    message[2] = msg->getExecMessage(2);
    message[3] = msg->getExecMessage(3);
    if (message[0] + message[1] + message[2] + message[3] == 0) {
        return false;
    }
    setMessage(message[0], message[1], message[2], message[3]);
    return true;
}

int action::NormalMessage::setSpecialMessage(status::UseActionParam& useActionParam, int currentTarget)
{
    if (!enable_) {
        return false;
    }
    int message[4] = { 0, 0, 0, 0 };
    message[0] = useActionParam.getUseActionMessage(currentTarget).spclMessage_[0];
    message[1] = useActionParam.getUseActionMessage(currentTarget).spclMessage_[1];
    if (message[0] + message[1] + message[2] + message[3] == 0) {
        return false;
    }
    setMessage(message[0], message[1], message[2], message[3]);
    return true;
}

int action::NormalMessage::setResultMessage(status::UseActionParam& useActionParam, int currentTarget)
{
    if (!enable_) {
        return false;
    }
    int message[4] = { 0, 0, 0, 0 };
    message[0] = useActionParam.getUseActionMessage(currentTarget).getResultMessage(0);
    message[1] = useActionParam.getUseActionMessage(currentTarget).getResultMessage(1);
    if (message[0] + message[1] == 0) {
        return false;
    }
    setMessage(message[0], message[1], 0, 0);
    return true;
}

int action::NormalMessage::setAfterMessage(status::UseActionParam& useActionParam, int currentTarget)
{
    if (!enable_) {
        return false;
    }
    int message[4] = { 0, 0, 0, 0 };
    message[0] = useActionParam.getUseActionMessage(currentTarget).addMessage_[0];
    message[1] = useActionParam.getUseActionMessage(currentTarget).addMessage_[1];
    if (message[0] + message[1] == 0) {
        return false;
    }
    setMessage(message[0], message[1], 0, 0);
    return true;
}

int action::NormalMessage::setStartMessage(status::UseActionParam& useActionParam)
{
    if (enable_) {
        return true;
    }
    return false;
}

int action::NormalMessage::setFinishMessage(status::UseActionParam& useActionParam)
{
    if (enable_) {
        return true;
    }
    return false;
}
