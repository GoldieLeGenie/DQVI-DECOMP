#pragma once
#include <globaldefs.h>

namespace status {
    // DQ VI: dream exchanged by tag mode (iOS names; DQ V's museum taishi)
    struct DREAM_DATA {
        int isDream_;                           // 0x00
        unsigned int uniqueId_;                 // 0x04
        unsigned char dreamParam_[6];                // 0x08 [0]: the dream actor (1-based)
        char message_[136];                     // 0x0E
        char author_[26];                       // 0x96
    };

    struct DreamBase {
        static const int MESSAGE_SIZE = 136;
        static const int AUTHOR_SIZE = 26;

        int isDream_;                           // 0x00
        unsigned int uniqueId_;                 // 0x04
        unsigned char actor_;                   // 0x08
        unsigned char hobby_;                   // 0x09
        unsigned char disposition_;                   // 0x0A
        unsigned char occupation_;                   // 0x0B
        unsigned char speechStyle_;                   // 0x0C
        unsigned char place_;                   // 0x0D place of the dream (1-based, dq6ds_dream_result_list.dat)
        char message_[MESSAGE_SIZE];            // 0x0E
        char author_[AUTHOR_SIZE];              // 0x96

        DreamBase();
        ~DreamBase();
        void initialize();
        void setDreamAuthor(char* author);
        void setDreamMessage(char* message);
    };

    struct DreamStatus {
        static const int DREAM_MAX = 24;
        static const int ACTOR_MAX = 60;
        static const int PLACE_MAX = 64;

        DreamBase playerDream_;                 // 0x0000
        DreamBase dream_[DREAM_MAX];            // 0x00B0 the dreams received
        DreamBase saveDream_;                   // 0x1130 (saveDream / recoveryDream)
        int characterFlag_[ACTOR_MAX];          // 0x11E0 dq6ds_dream_actor_list.dat
        int placeFlag_[PLACE_MAX];              // 0x12D0 dq6ds_dream_result_list.dat
        unsigned short surechigaiAllCount_;     // 0x13D0 (999 at most)
        unsigned short surechigaiSendCount_;    // 0x13D2
        unsigned short oldDenominator_;         // 0x13D4
        unsigned char surechigaiCount_;         // 0x13D6 (3 at most)
        unsigned char admissionMessage_;        // 0x13D7
        unsigned char oldNumerator_;        // 0x13D8 cleared when surechigaiCount_ reaches 3
        int success_;                           // 0x13DC the flag of the last setSuccessDream
        DREAM_DATA receiveDream_;               // 0x13E0

        DreamStatus();
        ~DreamStatus();
        void initialize();
        void setDreamCharacterFlag();
        void setDreamPlaceFlag();
        void deleteOthersDream(int index);
        int getExistDream(unsigned int id);     // -1 if not found
        int getDreamCount();
        int getBlankDreamNo();
        void saveDream();
        void recoveryDream();
        void resetSaveDream();
        void setSuccessDream(DREAM_DATA* data, bool flag);
        int checkDreamFlagOpen(int index);
        void setSurechigaiCount(unsigned char count);
        void setSurechigaiAllCount(unsigned short count);
        void setSurechigaiSendCount(unsigned short count);
        void setOldDenominator(unsigned short count);
    };

    extern DreamStatus g_DreamStatus;
}
