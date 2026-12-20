#pragma ipa file
#include "ov000/btl/BattleTaskMonsterEscape.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/btl/Encount.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

btl::BattleTaskMonsterEscape btl::g_BattleTaskMonsterEscape;

void btl::BattleTaskMonsterEscape00::initialize()
{
    int type = Encount::getSingleton()->getEncountNumberType();
    TextAPI::setMACRO0(0xd, 0x60000000, Encount::getSingleton()->encountNumberIndex_);
    int message;
    switch (type) {
    case Encount::EncountSingle:
        message = 0xc3937;
        break;
    case Encount::EncountNumbers:
        message = 0xc3939;
        break;
    case Encount::EncountMultiple:
        TextAPI::setMACRO0(0xd, 0x60000000, 0x100);
        message = 0xc393b;
        break;
    default:
        TextAPI::setMACRO0(0xd, 0x60000000, 0x100);
        message = 0xc393b;
        break;
    }
    BattleAutoFeed::setCursor();
    BattleMessage::setMessageBattleEnd(message, 0, 0, 0, true);
    BattleAutoFeed::setMessageSend();
    BattleAutoFeed::setDisableCursor(true);
}

int btl::BattleTaskMonsterEscape00::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleTaskMonsterEscape::initialize_user()
{
    resister(0, &task00_);
}

void btl::BattleTaskMonsterEscape::terminate_user()
{
}

int btl::BattleTaskMonsterEscape::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}
