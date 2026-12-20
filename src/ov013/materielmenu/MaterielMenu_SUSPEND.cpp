#pragma ipa file
#include "ov013/materielmenu/MaterielMenu_SUSPEND.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/profile/SaveLoad.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on

inline void MaterielMenu_SUSPEND::menuExecute()
{
}

inline void MaterielMenu_SUSPEND::menuDraw()
{
}

void MaterielMenu_SUSPEND::menuSetup()
{
    gTownMenu_MESSAGE.openMessageForMENU();
    gTownMenu_MESSAGE.addMessageNOWAIT(0xcb9e0);
    gTownMenu_MESSAGE.addMessageWAITKEY();
    done_ = 0;
    status::g_MenuStatusWork.bookingFlag_ = 0;
}

void MaterielMenu_SUSPEND::menuUpdate()
{
    if (done_ != 1 && gTownMenu_MESSAGE.isOpen() == true && gTownMenu_MESSAGE.isMessageWAITPROG() == true) {
        result_ = profile::SaveLoad::savebank(3, profile::SAVETYPE_RESUME);
        SoundManager::stopBgm(60);
        SoundManager::stopSe2(15);
        done_ = 1;
        gTownMenu_MESSAGE.close();
        gTownMenu_MESSAGE.openMessageForMENU();
        if (result_ == 0) {
            gTownMenu_MESSAGE.addMessage(0xcb9e8);
        } else {
            gTownMenu_MESSAGE.addMessage(0xcb9e4, 0xcb9e6);
        }
    }
}
