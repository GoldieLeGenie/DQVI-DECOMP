#pragma ipa file
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MaterielMenu_SlotEnter.hpp"
#include "ov013/materielmenu/MaterielMenu_PokerEnter.hpp"
#include "ov013/materielmenu/MaterielMenu_RUIDA.hpp"
#include "ov013/materielmenu/MaterielMenu_TALK.hpp"
#include "ov013/materielmenu/MaterielMenu_CHOICE.hpp"
#include "ov013/materielmenu/MaterielMenu_ARENA_ENTRY.hpp"
#include "ov013/materielmenu/MaterielMenu_ARENA.hpp"
#include "ov013/materielmenu/MaterielMenu_SLOT.hpp"
#include "ov006/materielmenu/MaterielMenu_PICTUREBOOK_ROOT.hpp"
#include "ov006/materielmenu/MaterielMenu_DREAM_ROOT.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/ArenaMessage.hpp"
#include "main/leveldata/ArenaParam.hpp"
#include "main/leveldata/BankMessage.hpp"
#include "main/leveldata/BlacksmithMessage.hpp"
#include "main/leveldata/ChurchMessage.hpp"
#include "main/leveldata/DresserMessage.hpp"
#include "main/leveldata/CoinMessage.hpp"
#include "main/leveldata/DreamActorList.hpp"
#include "main/leveldata/DreamResultList.hpp"
#include "main/leveldata/DreamSpeakingList.hpp"
#include "main/leveldata/GiftMessage.hpp"
#include "main/leveldata/InnMessage.hpp"
#include "main/leveldata/JobChangeMessage.hpp"
#include "main/leveldata/JobCommentMessage.hpp"
#include "main/leveldata/JobTraitMessage.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/LuidaMessage.hpp"
#include "main/leveldata/MedalMessage.hpp"
#include "main/leveldata/MedalPrize.hpp"
#include "main/leveldata/NameMessage.hpp"
#include "main/leveldata/PokerMessage.hpp"
#include "main/leveldata/PracticeMessage.hpp"
#include "main/leveldata/ShopMessage.hpp"
#include "main/leveldata/SlotMessage.hpp"
#include "main/leveldata/SpecialSaveMessage.hpp"
#include "main/leveldata/SurechigaiMessage.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/menu/MenuOverlay.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "ov013/materielmenu/MaterielMenu_SAVE.hpp"
#include "ov013/materielmenu/shop/MaterielMenu_SHOP_MANAGER.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_ROOT.hpp"
#include "ov017/materielmenu/dama/MaterielMenuDamaRoot.hpp"
#include "ov017/materielmenu/dama/MaterielMenuJobHelp.hpp"
#include "ov017/materielmenu/dama/MaterielMenuProficiency.hpp"
#include "ov017/materielmenu/inn/MaterielMenuInnRoot.hpp"
#include "ov017/materielmenu/luida/MaterielMenuLuidaRoot.hpp"
#include "ov018/materielmenu/bank/MaterielMenu_BANK_ROOT.hpp"
#include "ov019/materielmenu/changename/MaterielMenuChangeNameRoot.hpp"
#include "ov019/materielmenu/church/MaterielMenuChurchMiracle.hpp"
#include "ov019/materielmenu/church/MaterielMenuChurchRoot.hpp"
#include "ov019/materielmenu/medalking/MaterielMenuMedalKing.hpp"
#include "ov020/materielmenu/contest/MaterielMenuContestRoot.hpp"
#include "ov020/materielmenu/curling/MaterielMenuCurling.hpp"
#include "main/leveldata/CurlingCourceMenu.hpp"
#include "main/leveldata/CurlingMessage.hpp"
#include "main/leveldata/CurlingPackage.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamActor.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamWarp.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeRoot.hpp"
#include "ov018/materielmenu/blacksmith/MaterielMenuBlackSmithRoot.hpp"
#include "ov018/materielmenu/changegift/MaterielMenuChangeGiftRoot.hpp"
#include "ov018/materielmenu/salecoin/MaterielMenuSaleCoinRoot.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"

using namespace dq6::level;
using menu::MaterielMenuPlayerControl;

// ov013 menus
#include "ov013/materielmenu/MaterielMenu_SUSPEND.hpp"
namespace menu { extern MenuBase gMaterielMenuPokerBetcoin; }



#pragma thumb on

MaterielMenu_WINDOW_MANAGER::MaterielMenu_WINDOW_MANAGER()
{
    menuType_ = -1;
    closeMaterielMenu_ = 0;
}

MaterielMenu_WINDOW_MANAGER::~MaterielMenu_WINDOW_MANAGER()
{
}

MaterielMenu_WINDOW_MANAGER* MaterielMenu_WINDOW_MANAGER::getSingleton()
{
    static MaterielMenu_WINDOW_MANAGER m_singleton;
    return &m_singleton;
}

void MaterielMenu_WINDOW_MANAGER::openMaterielWindow(int menuType)
{
    menuType_ = menuType;
    int ctrlID = cmn::g_cmnPartyInfo.ctrlID_;
    switch (menuType) {
    case 0:
    case 7:
    case 32: {
        loadMaterielMenuOverlay(1);
        MaterielMenuPlayerControl::getSingleton()->initialize();
        int voice = 0x32;
        if (status::g_MenuStatusWork.ownerVoice_ == 0x30) {
            if (status::g_MenuStatusWork.contestAndOogoeShop_[1] == 0) {
                voice = cmn::g_talkSound.getCharacterVoice(ctrlID);
            }
            status::g_MenuStatusWork.ownerVoice_ = voice;
        }
        ui_MsgSndSet(voice);
        InnMessage::setup();
        menu::gMaterielMenuInnRoot.open();
        break;
    }
    case 1:
    case 8: {
        loadMaterielMenuOverlay(3);
        status::g_MenuStatusWork.eventMenuFlags_[3] = 0;
        int voice = 0x32;
        if (status::g_MenuStatusWork.contestAndOogoeShop_[1] == 0) {
            voice = cmn::g_talkSound.getCharacterVoice(ctrlID);
        }
        ui_MsgSndSet(voice);
        ChurchMessage::setup();
        menu::gMaterielMenuChurchRoot.open();
        break;
    }
    case 31:
        loadMaterielMenuOverlay(3);
        status::g_MenuStatusWork.eventMenuFlags_[3] = 0;
        ChurchMessage::setup();
        menu::gMaterielMenuChurchMiracle.open();
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 9:
    case 10:
    case 11:
    case 12: {
        loadMaterielMenuOverlay(0);
        MaterielMenu_SHOP_MANAGER* manager = MaterielMenu_SHOP_MANAGER::getSingleton();
        manager->initialize();
        int voice = 0x32;
        if (status::g_MenuStatusWork.contestAndOogoeShop_[1] == 0) {
            voice = cmn::g_talkSound.getCharacterVoice(ctrlID);
        }
        manager->setShopType(menuType);
        ShopMessage::setup();
        ui_MsgSndSet(voice);
        gMaterielMenu_SHOP_ROOT.open();
        break;
    }
    case 6:
    case 13:
        loadMaterielMenuOverlay(2);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
        GiftMessage::setup();
        MaterielMenu_SHOP_MANAGER::getSingleton()->initialize();
        MaterielMenu_SHOP_MANAGER::getSingleton()->setShopType(menuType);
        menu::gMaterielMenuChangeGiftRoot.open();
        break;
    case 16:
        loadMaterielMenuOverlay(2);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
        CoinMessage::setup();
        menu::gMaterielMenuSaleCoinRoot.open();
        break;
    case 29:
        SlotMessage::setup();
        menu::gMaterielMenu_SlotEnter.setSlotType(status::g_MenuStatusWork.slotType_);
        menu::gMaterielMenu_SlotEnter.open();
        break;
    case 38:
        SlotMessage::setup();
        gMaterielMenu_SLOT.open();
        break;
    case 30:
        g_StageTemporary.pokerReturnFlag_ = 0;
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
        PokerMessage::setup();
        gMaterielMenu_PokerEnter.open();
        break;
    case 39:
        PokerMessage::setup();
        menu::gMaterielMenuPokerBetcoin.open();
        break;
    case 15:
        loadMaterielMenuOverlay(2);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
        BankMessage::setup();
        gMaterielMenu_BANK_ROOT.open();
        break;
    case 14:
        loadMaterielMenuOverlay(3);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
        MedalMessage::setup();
        MedalPrize::setup();
        menu::gMaterielMenuMedalKing.open();
        break;
    case 17:
        gMaterielMenu_SAVE.open();
        ChurchMessage::setup();
        SpecialSaveMessage::setup();
        SurechigaiMessage::setup();
        if (status::g_MenuStatusWork.bookingFlag_ == 1) {
            gMaterielMenu_SAVE.saveType_ = 3;
            status::g_MenuStatusWork.bookingFlag_ = 0;
            status::g_MenuStatusWork.saveMenuType_ = 3;
        } else {
            gMaterielMenu_SAVE.saveType_ = status::g_MenuStatusWork.saveMenuType_;
        }
        break;
    case 24:
        gMaterielMenu_PICTUREBOOK_ROOT.open();
        break;
    case 25:
        loadMaterielMenuOverlay(4);
        status::g_DreamStatus.setDreamCharacterFlag();
        status::g_DreamStatus.setDreamPlaceFlag();
        DreamActorList::setup();
        DreamResultList::setup();
        SurechigaiMessage::setup();
        DreamSpeakingList::setup();
        ui_MsgSndSet(0x31);
        menu::gMaterielMenuTagModeDreamActor.open();
        break;
    case 26:
        loadMaterielMenuOverlay(4);
        status::g_DreamStatus.setDreamCharacterFlag();
        status::g_DreamStatus.setDreamPlaceFlag();
        DreamActorList::setup();
        DreamResultList::setup();
        SurechigaiMessage::setup();
        DreamSpeakingList::setup();
        ui_MsgSndSet(0x31);
        menu::gMaterielMenuTagModeRoot.open();
        break;
    case 27:
        loadMaterielMenuOverlay(4);
        status::g_DreamStatus.setDreamCharacterFlag();
        status::g_DreamStatus.setDreamPlaceFlag();
        DreamActorList::setup();
        DreamResultList::setup();
        SurechigaiMessage::setup();
        DreamSpeakingList::setup();
        ui_MsgSndSet(0x31);
        menu::gMaterielMenuTagModeDreamWarp.open();
        break;
    case 28:
        loadMaterielMenuOverlay(4);
        status::g_DreamStatus.setDreamCharacterFlag();
        status::g_DreamStatus.setDreamPlaceFlag();
        DreamActorList::setup();
        DreamResultList::setup();
        SurechigaiMessage::setup();
        DreamSpeakingList::setup();
        gMaterielMenu_DREAM_ROOT.open();
        break;
    case 18:
        loadMaterielMenuOverlay(1);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
        LuidaMessage::setup();
        menu::gMaterielMenuLuidaRoot.active_ = 0;
        menu::gMaterielMenuLuidaRoot.open();
        break;
    case 37:
        LuidaMessage::setup();
        gMaterielMenu_RUIDA.open();
        break;
    case 19:
        loadMaterielMenuOverlay(3);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
        MaterielMenuPlayerControl::getSingleton()->initialize();
        NameMessage::setup();
        menu::gMaterielMenuChangeNameRoot.returned_ = 0;
        menu::gMaterielMenuChangeNameRoot.open();
        break;
    case 20:
        loadMaterielMenuOverlay(1);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
        JobCommentMessage::setup();
        JobTraitMessage::setup();
        menu::gMaterielMenuJobHelp.open();
        break;
    case 21:
        loadMaterielMenuOverlay(2);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
        BlacksmithMessage::setup();
        menu::gMaterielMenuBlackSmithRoot.open();
        break;
    case 22:
        loadMaterielMenuOverlay(1);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
        JobChangeMessage::setup();
        menu::gMaterielMenuDamaRoot.returned_ = 0;
        menu::gMaterielMenuDamaRoot.open();
        break;
    case 33:
        loadMaterielMenuOverlay(4);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
        DresserMessage::setup();
        menu::gMaterielMenuContestRoot.returned_ = 0;
        menu::gMaterielMenuContestRoot.open();
        break;
    case 40:
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
        ArenaMessage::setup();
        ArenaParam::setup();
        gMaterielMenu_ARENA_ENTRY.open();
        break;
    case 42:
        loadMaterielMenuOverlay(4);
        CurlingCourceMenu::setup();
        CurlingMessage::setup();
        CurlingPackage::setup();
        menu::gMaterielMenuCurling.open();
        break;
    case 43:
        loadMaterielMenuOverlay(4);
        CurlingCourceMenu::setup();
        CurlingMessage::setup();
        CurlingPackage::setup();
        menu::gMaterielMenuCurling.open();
        menu::gMaterielMenuCurling.setState(10);
        break;
    case 34:
        gMaterielMenu_SUSPEND.open();
        break;
    case 23:
        loadMaterielMenuOverlay(1);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
        PracticeMessage::setup();
        menu::gMaterielMenuProficiency.open();
        break;
    case 35:
        gMaterielMenu_CHOICE.open();
        break;
    case 36:
        gMaterielMenu_TALK.open();
        break;
    case 41:
        break;
    }
    closeMaterielMenu_ = 0;
}

void MaterielMenu_WINDOW_MANAGER::closeMaterielWindow(menu::MenuBase* menu)
{
    menu->close();
    menu->stat_ = menu::MenuBase::MENUBASE_STAT_OK;
    switch (menuType_) {
    case 0:
    case 7:
    case 32:
        if (status::g_MenuStatusWork.contestAndOogoeShop_[1] != 0) {
            status::g_StageAttribute.shopDataIndex_ = g_LevelDataUtility.searchShopDataIndex(g_Global.areaNo_);
            status::g_MenuStatusWork.contestAndOogoeShop_[1] = 0;
        }
        InnMessage::cleanup();
        break;
    case 1:
    case 8:
    case 31:
        if (status::g_MenuStatusWork.contestAndOogoeShop_[1] != 0 && status::g_MenuStatusWork.eventMenuFlags_[3] == 0) {
            status::g_StageAttribute.shopDataIndex_ = g_LevelDataUtility.searchShopDataIndex(g_Global.areaNo_);
            status::g_MenuStatusWork.contestAndOogoeShop_[1] = 0;
        }
        ChurchMessage::cleanup();
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 9:
    case 10:
    case 11:
    case 12:
        if (status::g_MenuStatusWork.contestAndOogoeShop_[1] != 0) {
            status::g_StageAttribute.shopDataIndex_ = g_LevelDataUtility.searchShopDataIndex(g_Global.areaNo_);
            status::g_MenuStatusWork.contestAndOogoeShop_[1] = 0;
        }
        ShopMessage::cleanup();
        break;
    case 6:
    case 13:
        GiftMessage::cleanup();
        break;
    case 16:
        CoinMessage::cleanup();
        break;
    case 29:
        g_StageTemporary.returnBookFlag_ = 1;
        SlotMessage::cleanup();
        break;
    case 38:
        g_Global.startTown(g_Global.prevMapNameId);
        g_StageTemporary.returnBookFlag_ = 1;
        SlotMessage::cleanup();
        break;
    case 30:
        PokerMessage::cleanup();
        break;
    case 39:
        g_Global.startTown(g_Global.prevMapNameId);
        g_StageTemporary.returnBookFlag_ = 1;
        g_StageTemporary.pokerReturnFlag_ = 1;
        PokerMessage::cleanup();
        break;
    case 15:
        BankMessage::cleanup();
        break;
    case 14:
        MedalMessage::cleanup();
        MedalPrize::cleanup();
        break;
    case 17:
        ChurchMessage::cleanup();
        SpecialSaveMessage::cleanup();
        SurechigaiMessage::cleanup();
        break;
    case 25:
    case 26:
    case 27:
    case 28:
        DreamActorList::cleanup();
        DreamResultList::cleanup();
        SurechigaiMessage::cleanup();
        DreamSpeakingList::cleanup();
        break;
    case 18:
    case 37:
        LuidaMessage::cleanup();
        break;
    case 19:
        NameMessage::cleanup();
        break;
    case 20:
        JobCommentMessage::cleanup();
        JobTraitMessage::cleanup();
        break;
    case 21:
        BlacksmithMessage::cleanup();
        break;
    case 22:
        JobChangeMessage::cleanup();
        break;
    case 33:
        DresserMessage::cleanup();
        break;
    case 40:
        ArenaMessage::cleanup();
        ArenaParam::cleanup();
        break;
    case 42:
    case 43:
        CurlingCourceMenu::cleanup();
        CurlingMessage::cleanup();
        CurlingPackage::cleanup();
        break;
    case 23:
        PracticeMessage::cleanup();
        break;
    }
    MaterielMenuPlayerControl::getSingleton()->initialize();
    status::g_MenuStatusWork.ruidaMode_ = 0;
    closeMaterielMenu_ = 1;
    menuType_ = -1;
}
