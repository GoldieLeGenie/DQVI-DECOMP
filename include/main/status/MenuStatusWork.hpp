#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace status {
    // DQ VI: state object at 0x020e1f44 (between GameStatus and OptionStatus), the iOS status::MenuStatus;
    // most roles are not known yet.
    // TownFurnitureManager::bootSlot sets its slot type (setSlotType).
    struct MenuStatusWork {
        struct Entry {
            short value;                        // 0x0
            int count;                          // 0x4
        };

        int luraVoice_[3];                      // 0x000 cmdSetLuraMessage (voice of each message)
        int ownerVoice_;                        // 0x00C voice of the materiel menu owner (0x30: not set)
        Entry entry_[6];                        // 0x010
        int choiceType_;                        // 0x040 layout of the script choice menu (1..8)
        int choiceMessage_;                     // 0x044 question of the script choice menu
        short choiceFlag_[4];                   // 0x048 global flag set for each choice
        char choiceCount_;                      // 0x050
        int ruidaMode_;                             // 0x054
        int returnMenuType_;                    // 0x058 menu to reopen after a map change (DQ V MenuStatus returnMenuType_)
        int contestAndOogoeShop_[2];                          // 0x05C
        int talkVoice_;                         // 0x064 voice of the script talk menu (0x30: not set)
        int yesNoDefault_;                      // 0x068 cursor of the yes/no question
        int yesNo_;                             // 0x06C ask yes/no after the messages
        int message_;                           // 0x070 first message of the script talk menu
        short flagIndex_;                       // 0x074 flag set by "yes", removed by "no"
        char messageCount_;                     // 0x076
        char flagType_;                         // 0x077 0: area, 1: local, 2: global flag
        char hideMoney_;                        // 0x078 no money window
        int dreamMenuResult_;                             // 0x07C
        int dreamWarp_;                         // 0x080 warp to a dream place (1: tag mode list, 2: dream list)
        int kuchibueEncount_;                             // 0x084
        int pantherName_;                             // 0x088
        int bookingFlag_;                       // 0x08C inn booking / map change request (DQ V MenuStatus bookingFlag_)
        int dreamMakeMode_;                     // 0x090 2: the dream is made for the tag mode
        int saveMenuType_;                      // 0x094 1, 2 or 4 (Menu_save)
        int extraInnType_;                      // 0x098 inn variant (DQ V MaterielMenu_WINDOW_MANAGER extraInnType_)
        int luraMessage_[3];                    // 0x09C cmdSetLuraMessage
        int menuEventFlag_;                     // 0x0A8 set when the event item or spell was used
        int eventInnStart_;                     // 0x0AC set when the inn closes after a stay
        int playerItemFlag_;                    // 0x0B0 the member who left Luida's bar only had equipped items
        int curseEffectStart_;                  // 0x0B4 starts twn::TownCurseSpotLight (set by the name change)
        int dreamBook_;                         // 0x0B8 the book part shows the dream fortune-telling screen
        int eventMenuFlags_[4];                          // 0x0BC
        short list_[8];                         // 0x0CC
        short selected_;                        // 0x0DC
        short menuEventMagic_;                  // 0x0DE cmdCheckEventMagic
        short actorIndex_;                      // 0x0E0 script macros (DQ V MenuStatus 0x50)
        short targetIndex_;                     // 0x0E2
        short itemIndex_;                       // 0x0E4
        char name_[0x89];                       // 0x0E6
        char bytes_[8];                         // 0x16F
        signed char byteCount_;                 // 0x177
        char azukePlayer_;                           // 0x178
        char revivalPlayer_;                    // 0x179 player index revived at the church
        char innCount_;                         // 0x17A cmd_check_inn_count (DQ V MenuStatus 0x56)
        char sackActive_;                       // 0x17B bag item of the town item menu (DQ V MenuStatus 0x58)
        char sackActivePage_;                   // 0x17C
        char slotIndex_;                        // 0x17D CmdMiniGame (casino slot machine)
        char slotType_;                         // 0x17E
        char unused_17f;                           // 0x17F
        char dreamIndex_;                       // 0x180 dream entered from the dream fortune-telling
        char dreamPlaceActive_;                 // 0x181 cursor of the dream place list
        char dreamPlacePage_;                   // 0x182
        char bookItem_;                         // 0x183 monster book: line of the page (MaterielMenuPlayerControl in DQ V)
        char bookPage_;                         // 0x184 monster book: page (16 lines each)
        dss::BitFlag<unsigned char> bits_;      // 0x185

        MenuStatusWork();
        ~MenuStatusWork();
        void initialize();
        void addList(short value);
        bool selectList(short value);
        void setActorIndex(short actor);
        void setMenuEventFlag(bool flag);
        void clearList();
        void resetChoice();
        void setChoiceType(int type);
        void addChoiceFlag(short flag);
        void setSlotType(int type);
        void reset64();
        void pushByte(char value);
        void clearBytes();
        void setName(const char* name);
        void setBit(int bit, int flag);
        void setAllBits();
    };

    extern MenuStatusWork g_MenuStatusWork;
}
