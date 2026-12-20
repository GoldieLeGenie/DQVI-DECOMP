#include "main/status/UseActionMessage.hpp"

int status::UseActionMessage::execMessageEnable_ = 1;
int status::UseActionMessage::resultMessageEnable_ = 1;

THUMB void status::UseActionMessage::clear()
{
    for (int i = 0; i < 2; i++) {
        this->startMessage_[i] = 0;
    }

    for (int i = 0; i < 2; i++) {
        this->beforeMessage_[i] = 0;
    }

    for (int i = 0; i < 4; i++) {
        this->execMessage_[i] = 0;
    }

    for (int i = 0; i < 2; i++) {
        this->spclMessage_[i] = 0;
    }

    for (int i = 0; i < 2; i++) {
        this->resultMessage_[i] = 0;
    }

    for (int i = 0; i < 2; i++) {
        this->addMessage_[i] = 0;
    }

    for (int i = 0; i < 2; i++) {
        this->finishMessage_[i] = 0;
    }

    this->execMessageCount_ = 0;
    this->spclMessageCount_ = 0;
    execMessageEnable_ = 1;
    resultMessageEnable_ = 1;
}

THUMB int status::UseActionMessage::getExecMessage(int index)
{
    if (execMessageEnable_ != 0) {
        return this->execMessage_[index];
    }
    return 0;
}

THUMB int status::UseActionMessage::getResultMessage(int index)
{
    if (resultMessageEnable_ != 0) {
        return this->resultMessage_[index];
    }
    return 0;
}
