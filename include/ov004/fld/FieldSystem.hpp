#pragma once
#include <globaldefs.h>
#include "main/dss/GameSystemManager.hpp"
#include "main/dss/Render.hpp"
#include "ov004/fld/FieldCommand.hpp"
#include "ov004/fld/FieldImageMap.hpp"

namespace fld
{
    struct FieldSystemEncount : args::GameSystem {
        FieldSystemEncount();
        ~FieldSystemEncount();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
    };

    struct FieldSystemMessage : args::GameSystem {
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
    };

    struct FieldSystemMenu : args::GameSystem {
        FieldSystemMenu();
        ~FieldSystemMenu();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
    };

    struct FieldSystemMaterielMenu : args::GameSystem {
        FieldSystemMaterielMenu();
        ~FieldSystemMaterielMenu();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
    };

    struct FieldSystemStage : args::GameSystem {
        FieldSystemStage();
        ~FieldSystemStage();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
    };

    struct FieldSystemPlayer : args::GameSystem {
        FieldSystemPlayer();
        ~FieldSystemPlayer();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
    };

    struct FieldSystemScript : args::GameSystem {
        int eventLock_;                         // 0x04
        int search_;                            // 0x08

        FieldSystemScript();
        ~FieldSystemScript();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
        bool isEventLock();
        void setEventLock(bool flag);
    };

    struct FieldSystemWorldMap : args::GameSystem {
        FieldImageMap imageMap;                 // 0x004

        FieldSystemWorldMap();
        ~FieldSystemWorldMap();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
        void openAreaMap();
        void closeAreaMap();
        bool isAreaMapOpen();
        bool isAreaMapClose();
    };

    struct FieldSystemScreenEffect : args::GameSystem {
        FieldSystemScreenEffect();
        ~FieldSystemScreenEffect();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
    };

    // DQ VI (iOS): the vehicles (FieldVehicleManager); no constructor of its own
    struct FieldSystemVehicle : args::GameSystem {
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
    };

    // DQ VI (iOS): the field characters (FieldCharacterManager); no constructor of its own
    struct FieldSystemCharacter : args::GameSystem {
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
    };

    // DQ VI (iOS): the field effects (FieldEffectManager)
    struct FieldSystemEffect : args::GameSystem {
        FieldSystemEffect();
        ~FieldSystemEffect();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
    };

    // DQ VI (iOS): the shop picture on the top screen
    struct FieldSystemShopDraw : args::GameSystem {
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
    };

    struct FieldSystem {
        enum {
            None = 0,
            CommandPriority = 1,
            ScreenEffectPriority = 2,
            MessagePriority = 3,
            MaterielMenuPriority = 4,
            MenuPriority = 5,
            StagePriority = 6,
            PlayerPriority = 7,
            EncountPriority = 8,
            ScriptPriority = 9,
            MapDrawPriority = 10,
            Max = 11,
        };

        // DQ VI layout (FieldSystem::FieldSystem, 0x0212e424)
        Render render_;                         // 0x000
        int cameraLock_;                        // 0x608 FieldSystem::execute follows the player when 0
        int exitSound_;                         // 0x60C cmd_floor_change sets it
        int scriptLock_;                            // 0x610
        FieldSystemCommand fieldSystemCommand_; // 0x614
        FieldSystemEncount fieldSystemEncount_; // 0x788
        FieldSystemMessage fieldSystemMessage_; // 0x78C
        FieldSystemMenu fieldSystemMenu_;       // 0x790
        FieldSystemStage fieldSystemStage_;     // 0x794
        FieldSystemPlayer fieldSystemPlayer_;   // 0x798
        FieldSystemScript fieldSystemScript_;   // 0x79C
        FieldSystemWorldMap fieldSystemWorldMap_; // 0x7A8
        char unused_1040[0x80];                    // 0x1040
        FieldSystemScreenEffect fieldSystemScreenEffect_; // 0x10C0
        FieldSystemVehicle fieldSystemVehicle_; // 0x10C4
        FieldSystemCharacter fieldSystemCharacter_; // 0x10C8
        FieldSystemEffect fieldSystemEffect_;   // 0x10CC
        FieldSystemShopDraw fieldSystemShopDraw_; // 0x10D0

        FieldSystem();
        static FieldSystem* getSingleton();
        void setExitSound(int flag);
        static int getFloorBgmIndex();
        void initialize();
        void terminate();
        void execute();
        void draw();
        void setLookAtPos(dss::Fix32Vector3 pos);
        void setLockCameraFlag(bool flag);
        FieldSystemScript& getScriptSystem();   // DQ VI: at 0x79C (the layout above is DQ V's)
        // DQ VI: FieldSystemWorldMap::imageMap, at 0x7AC (the layout above is DQ V's)
        FieldImageMap& getImageMap() { return *(FieldImageMap*)((char*)this + 0x7AC); }
        FieldSystemWorldMap& getWorldMapSystem() { return *(FieldSystemWorldMap*)((char*)this + 0x7A8); }   // DQ VI
    };
} // namespace fld
