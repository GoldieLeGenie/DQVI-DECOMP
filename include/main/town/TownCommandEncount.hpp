#pragma once
#include <globaldefs.h>
#include "main/dss/CommandObject.hpp"

namespace twn {
    struct CommandObjectDefineTownSystem {
        static void setPartChangeNormal();
        static void setPartChangeFall();
        static void setScreenEffect();
        static void setMessage();
        static void setLoadReturn();
        static void setLoseReturn();
        static void setShopList();
        static void setMateriel();
        static void setXmenu();
        static void setTownMap();
        static void setPlayer();
        static void setNormal();
        static void setEncount();
        static void setButtonTalk();
        static void setMenuTalk();
        static void setMenuSearchNone();
        static void setMenuSearchProgram();
        static void setMenuSearchScript();
        static void setScriptEvent();
        static void setPartyTalk();
        static void setWalkCount();
        static void setMapLink();
        static void setReturnMaterielMenu();
        static void setReturnNormalMenu();
        static void setSpotLight();
        static void setPlayerLock();
        static void setPlayerAction();
        static void setTravelDoor();
        static void setRiremito();
        static void setWellLinkEffect();
        static void setPlayerActionEncount();
        static void allFalse();
    };

    struct TownCommandEncount : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };
}
