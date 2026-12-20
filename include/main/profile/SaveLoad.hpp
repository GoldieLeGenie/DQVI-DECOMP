#pragma once
#include <globaldefs.h>
#include "main/profile/Profile.hpp"

namespace profile {
    // DQ VI layout (0x3C)
    struct CatalogView {
        int useFlag_;                           // 0x00
        int id_;                                // 0x04
        char name_[28];                         // 0x08
        int savetype_;                          // 0x24
        int chapter_;                           // 0x28
        int level_;                             // 0x2C
        int town_;                              // 0x30
        int time_;                              // 0x34
        int clear_;                             // 0x38
    };

    struct BANKINFO {
        unsigned int MAGIC;                     // 0x00
        unsigned int TAG;                       // 0x04
        unsigned int BANK;                      // 0x08
        unsigned int CHECKSUM;                  // 0x0C
        unsigned char DUMMY[496];               // 0x10
    };

    struct SaveLoad {
        static int asyncResult_;
        static int asyncBank_;
        static int asyncTicks_;                 // DQ VI: duration of the last async save
        static Profile* asyncBuff_;
        static int lastSleep_;
        static int catalogRecent_;
        static CatalogView catalogView_[4];

        static int checkbank(int bank);         // 1: valid, -1: invalid, -4: read error
        static CatalogView* getCatalogView();
        static int getCatalogRecent();
        static bool loadbank(int bank);
        static int savebank(int bank, SAVETYPE type);
        static void savebankAsync(int bank, SAVETYPE type);
        static int savebankAsyncWait();
        static int savebankAsyncResult();
        static bool killbank(int bank);
        static int verifybank(int bank);        // 1: valid or blank, -1: broken, -2: no card
        static bool memorysave(unsigned int seek, void* buff, unsigned int size);
        static void memorysaveAsync(unsigned int seek, void* buff, unsigned int size);
        static int memorysaveAsyncWait();
        static bool memorysaveAsyncResult();
        static bool memoryload(unsigned int seek, void* buff, unsigned int size);
        static void setCatalogMacro(CatalogView* view);
        static int getPlaceNameNo(int chap, char* name);
        static int getPlaceNameByChapter(int chap);
        static bool isThisMap(char* now, char* name);
        static bool isCardOK();
        static int checkBackup();
        static bool setSaveBank(int bank);
        static int getSaveBank();
    };
}
