#pragma ipa file
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "main/leveldata/ArenaMessage.hpp"
#include "main/leveldata/BankMessage.hpp"
#include "main/leveldata/BlacksmithMessage.hpp"
#include "main/leveldata/ChurchMessage.hpp"
#include "main/leveldata/CoinMessage.hpp"
#include "main/leveldata/CurlingMessage.hpp"
#include "main/leveldata/DresserMessage.hpp"
#include "main/leveldata/GiftMessage.hpp"
#include "main/leveldata/InnMessage.hpp"
#include "main/leveldata/JobChangeMessage.hpp"
#include "main/leveldata/JobCommentMessage.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/LuidaMessage.hpp"
#include "main/leveldata/MapChurch.hpp"
#include "main/leveldata/MedalMessage.hpp"
#include "main/leveldata/NameMessage.hpp"
#include "main/leveldata/PokerMessage.hpp"
#include "main/leveldata/PracticeMessage.hpp"
#include "main/leveldata/ShopMessage.hpp"
#include "main/leveldata/SlotMessage.hpp"
#include "main/leveldata/SpecialSaveMessage.hpp"
#include "main/leveldata/SurechigaiMessage.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on

template <class T> static inline int* getMessageRecord(int index)
{
    return (int*)T::binary_.getRecord(index, T::addr_, T::filename_, T::loadSwitch_);
}

int menu::MaterielMenuMessage::getMessageNo(int index)
{
    switch (MaterielMenu_WINDOW_MANAGER::getSingleton()->menuType_) {
    case 0:
    case 7:
    case 32:
        return getMessageRecord<dq6::level::InnMessage>(index)[0];
    case 1:
    case 8:
    case 31:
        return getChurchMessageNo(index);
    case 2:
    case 9:
        return getMessageRecord<dq6::level::ShopMessage>(index)[1];
    case 3:
    case 10:
        return getMessageRecord<dq6::level::ShopMessage>(index)[2];
    case 4:
    case 11:
        return getMessageRecord<dq6::level::ShopMessage>(index)[0];
    case 5:
    case 12:
        return getMessageRecord<dq6::level::ShopMessage>(index)[3];
    case 6:
    case 13:
        return getMessageRecord<dq6::level::GiftMessage>(index)[0];
    case 14:
        return getMessageRecord<dq6::level::MedalMessage>(index)[0];
    case 15:
        return getMessageRecord<dq6::level::BankMessage>(index)[0];
    case 16:
        return getMessageRecord<dq6::level::CoinMessage>(index)[0];
    case 17:
        switch (status::g_MenuStatusWork.saveMenuType_) {
        case 0:
        case 4:
            return getChurchMessageNo(index);
        case 1:
        case 2:
            return getMessageRecord<dq6::level::SpecialSaveMessage>(index)[0];
        case 3:
            return getMessageRecord<dq6::level::SurechigaiMessage>(index)[0];
        }
        break;
    case 18:
    case 37:
        return getMessageRecord<dq6::level::LuidaMessage>(index)[0];
    case 19:
        return getMessageRecord<dq6::level::NameMessage>(index)[0];
    case 20:
        return getMessageRecord<dq6::level::JobCommentMessage>(index)[0];
    case 21:
        return getMessageRecord<dq6::level::BlacksmithMessage>(index)[0];
    case 22:
        return getMessageRecord<dq6::level::JobChangeMessage>(index)[0];
    case 23:
        return getMessageRecord<dq6::level::PracticeMessage>(index)[0];
    case 33:
        return getMessageRecord<dq6::level::DresserMessage>(index)[0];
    case 29:
    case 38:
        return getMessageRecord<dq6::level::SlotMessage>(index)[0];
    case 30:
    case 39:
        return getMessageRecord<dq6::level::PokerMessage>(index)[0];
    case 25:
    case 26:
    case 27:
    case 28:
        return getMessageRecord<dq6::level::SurechigaiMessage>(index)[0];
    case 40:
    case 41:
        return getMessageRecord<dq6::level::ArenaMessage>(index)[0];
    case 42:
    case 43:
        return getMessageRecord<dq6::level::CurlingMessage>(index)[0];
    }
    return 0;
}

int menu::MaterielMenuMessage::getChurchMessageNo(int index)
{
    int church = 1;
    if (status::g_MenuStatusWork.contestAndOogoeShop_[1] != 6) {
        church = dq6::level::g_LevelDataUtility.getChurchRecordNo();
    }
    dq6::level::MapChurch::setup();
    char flag = ((dq6::level::MapChurch*)getMessageRecord<dq6::level::MapChurch>(church))->byte_1 & 1;
    dq6::level::MapChurch::cleanup();
    int* record = getMessageRecord<dq6::level::ChurchMessage>(index);
    if (flag == 0) {
        return record[0];
    }
    return record[1];
}
