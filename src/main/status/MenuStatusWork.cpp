#include "main/status/MenuStatusWork.hpp"
#pragma always_inline off

THUMB void status::MenuStatusWork::initialize()
{
    ownerVoice_ = 0x30;
    ruidaMode_ = 0;
    returnMenuType_ = 0;
    contestAndOogoeShop_[0] = 0;
    contestAndOogoeShop_[1] = 0;
    dreamMenuResult_ = 3;
    dreamWarp_ = 0;
    kuchibueEncount_ = 0;
    pantherName_ = 9;
    bookingFlag_ = 0;
    dreamMakeMode_ = 0;
    saveMenuType_ = 0;
    extraInnType_ = 0;
    menuEventFlag_ = 0;
    eventInnStart_ = 0;
    playerItemFlag_ = 0;
    curseEffectStart_ = 0;
    dreamBook_ = 0;
    eventMenuFlags_[0] = 0;
    eventMenuFlags_[1] = 0;
    eventMenuFlags_[2] = 0;
    eventMenuFlags_[3] = 0;
    selected_ = 0;
    menuEventMagic_ = 0;
    innCount_ = 0;
    actorIndex_ = 0;
    targetIndex_ = 0;
    itemIndex_ = 0;
    revivalPlayer_ = 0;
    sackActive_ = 0;
    sackActivePage_ = 0;
    slotIndex_ = 0;
    slotType_ = 0;
    dreamIndex_ = 0;
    dreamPlaceActive_ = 0;
    dreamPlacePage_ = 0;
    bookItem_ = 0;
    bookPage_ = 0;
    for (int i = 0; i < 3; i++) {
        luraMessage_[i] = 0;
        luraVoice_[i] = 0x30;
    }
    for (int i = 0; i < 6; i++) {
        entry_[i].value = 0x14;
        entry_[i].count = 0;
    }
    entry_[3].value = 0x1e;
    for (int i = 0; i < 8; i++) {
        list_[i] = 0;
    }
    for (int i = 0; i < 0x89; i++) {
        name_[i] = 0;
    }
    resetChoice();
    reset64();
    clearBytes();
    setAllBits();
}

THUMB void status::MenuStatusWork::addList(short value)
{
    if (value == 0) {
        return;
    }
    for (int i = 0; i < 8; i++) {
        if (list_[i] == 0) {
            list_[i] = value;
            return;
        }
    }
    for (int i = 0; i < 7; i++) {
        list_[i] = list_[i + 1];
    }
    list_[7] = value;
}

THUMB bool status::MenuStatusWork::selectList(short value)
{
    for (int i = 0; i < 8; i++) {
        if (value == list_[i]) {
            selected_ = list_[i];
            return true;
        }
    }
    return false;
}

THUMB void status::MenuStatusWork::clearList()
{
    for (int i = 0; i < 8; i++) {
        list_[i] = 0;
    }
    selected_ = 0;
}

THUMB void status::MenuStatusWork::resetChoice()
{
    choiceType_ = 0;
    choiceMessage_ = 0;
    choiceCount_ = 0;
    for (int i = 0; i < 4; i++) {
        choiceFlag_[i] = 0;
    }
}

THUMB void status::MenuStatusWork::setChoiceType(int value)
{
    choiceType_ = value;
    switch (value) {
    case 1:
        choiceCount_ = 4;
        break;
    case 2:
        choiceCount_ = 3;
        break;
    case 3:
        choiceCount_ = 3;
        break;
    case 4:
        choiceCount_ = 3;
        break;
    case 5:
        choiceCount_ = 3;
        break;
    case 6:
        choiceCount_ = 3;
        break;
    case 7:
        choiceCount_ = 4;
        break;
    case 8:
        choiceCount_ = 4;
        break;
    }
}

THUMB void status::MenuStatusWork::addChoiceFlag(short value)
{
    if (value == 0) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (choiceFlag_[i] == 0) {
            choiceFlag_[i] = value;
            return;
        }
    }
}

THUMB void status::MenuStatusWork::setSlotType(int type)
{
    switch (type) {
    case 1:
        slotType_ = 9;
        break;
    case 2:
        slotType_ = 5;
        break;
    case 3:
        slotType_ = 6;
        break;
    case 4:
        slotType_ = 7;
        break;
    case 5:
        slotType_ = 8;
        break;
    case 6:
        slotType_ = 1;
        break;
    case 7:
        slotType_ = 2;
        break;
    case 8:
        slotType_ = 3;
        break;
    case 9:
        slotType_ = 4;
        break;
    default:
        slotType_ = type;
        break;
    }
}

THUMB void status::MenuStatusWork::reset64()
{
    talkVoice_ = 0x30;
    yesNoDefault_ = 0;
    yesNo_ = 0;
    message_ = 0;
    messageCount_ = 0;
    flagType_ = 0;
    flagIndex_ = 0;
    hideMoney_ = 0;
}

THUMB void status::MenuStatusWork::pushByte(char value)
{
    bytes_[byteCount_] = value;
    byteCount_++;
}

THUMB void status::MenuStatusWork::clearBytes()
{
    for (int i = 0; i < 8; i++) {
        bytes_[i] = 0;
    }
    byteCount_ = 0;
    azukePlayer_ = 0;
}

THUMB void status::MenuStatusWork::setName(const char* name)
{
    for (int i = 0; i < 0x89; i++) {
        name_[i] = 0;
    }
    dss::strcpy_s(name_, 0x89, name);
}

THUMB void status::MenuStatusWork::setBit(int bit, int flag)
{
    if (flag) {
        bits_.flag_ |= 1 << bit;
    } else {
        bits_.flag_ &= ~(1 << bit);
    }
}

THUMB void status::MenuStatusWork::setAllBits()
{
    for (int i = 0; i < 8; i++) {
        bits_.flag_ |= 1 << i;
    }
}

THUMB status::MenuStatusWork::MenuStatusWork()
{
}

THUMB status::MenuStatusWork::~MenuStatusWork()
{
}
