#pragma once
#include <globaldefs.h>
#include "main/cmn/VehicleBase.hpp"
#include "main/object/DSSAObject.hpp"
#include "ov004/fld/FieldCarrierDraw.hpp"

namespace fld {
    // DQ VI (iOS fld::FieldVehicleBase): a field vehicle drawn by the FieldVehicleManager; same data as
    // cmn::VehicleBase, whose first word is this vtable
    struct FieldVehicleBase : cmn::VehicleBase {
        int rideVehicle_;                       // 0x0C
        int drawHeight_;                             // 0x10 height of the drawn vehicle

        FieldVehicleBase();
        ~FieldVehicleBase();
        virtual void setup();                               // 0x0C
        virtual void cleanup();                             // 0x10
        virtual void draw() = 0;                            // 0x14
        virtual void execute();                             // 0x18
        virtual void setDisplay(int flag) = 0;              // 0x1C
        virtual int isDisplay() = 0;                        // 0x20
        virtual void setRideVehicle(bool flag);             // 0x24
        virtual void setDepth(int depth) = 0;               // 0x28
        virtual void setShadowAlpha(unsigned char alpha);   // 0x2C
        virtual void setCameraHeight(int height);           // 0x30
        cmn::VehicleBase& getBase() { return *this; }
    };

    // DQ VI (iOS fld::FieldVehicleShip): the ship (FieldVehicleManager + 0x28), it can dive to the sea floor
    struct FieldVehicleShip : FieldVehicleBase {
        static const int SHIP_OFFSET;
        static const int WAVE_OFFSET;

        SpriteVehicleCharacter sprite_;         // 0x014
        SpriteShipCharacter wave_;              // 0x0EC
        LZDataObject anmData_;               // 0x1C4 data/chr/h603.anm.lz
        DSSAObject2D dive_;                     // 0x1D4 dive animation
        LZDataObject texData_;               // 0x274 data/chr/h603.tex.lz
        TextureObject* texture_;                // 0x284
        int counter_;                           // 0x288 rocking of the ship
        int diving_;                            // 0x28C
        int diveCounter_;                       // 0x290
        int diveSink_;                          // 0x294
        int diveMessage_;                       // 0x298 1: the dive animation waits for the message

        FieldVehicleShip();                     // 0x0213953c
        ~FieldVehicleShip();                    // 0x021395a4
        virtual void setDirection(unsigned short dir);
        virtual void setup();
        virtual void cleanup();
        virtual void draw();
        virtual void setDisplay(int flag);
        virtual int isDisplay();
        virtual void setDepth(int depth);
        virtual void setRideVehicle(bool flag);
        DSSAObject& getDiveObject() { return dive_; }
        int& diveMessage() { return diveMessage_; }
        void startDiveAnimation();                      // 0x02139720
        bool isEndDive();                               // 0x0213978c
    };

    // DQ VI (iOS fld::FieldVehiclePegasus): the pegasus (FieldVehicleManager + 0x904)
    struct FieldVehiclePegasus : FieldVehicleBase {
        SpriteVehicleCharacter sprite_;         // 0x014
        SpriteVehicleCharacter shadow_;         // 0x0EC
        SpriteCharacter* cart_;                 // 0x1C4 the carriage drawn by the party (FieldPartyDraw::getBashaDraw)
        SpriteCharacter cartShadow_;            // 0x1C8
        int unused_2a0;                            // 0x2A0
        int unused_2a4;                            // 0x2A4
        dss::Fix32 speed_;                     // 0x2A8
        dss::Fix32 unused_2ac;                     // 0x2AC
        dss::Fix32 unused_2b0;                     // 0x2B0
        int blur_;                              // 0x2B4
        int warpFog_;                           // 0x2B8 FieldData::drawMargin_ during the warp
        int warpFrame_;                         // 0x2BC
        int warp_;                              // 0x2C0
        int landing_;                           // 0x2C4
        int counter_;                           // 0x2C8
        int stageOffset_;                       // 0x2CC
        dss::Fix32 unused_2d0;                     // 0x2D0
        int shadowOffset_;                      // 0x2D4
        int cartShadowOffset_;                  // 0x2D8
        dss::Fix32Vector3 cartPos_;             // 0x2DC
        int cartDepth_;                         // 0x2E8
        unsigned short cartDir_;                // 0x2EC

        FieldVehiclePegasus();                  // 0x0213a0b0
        ~FieldVehiclePegasus();                 // 0x0213a118
        virtual void setDirection(unsigned short dir);
        virtual void setup();
        virtual void cleanup();
        virtual void draw();
        virtual void execute();
        virtual void setDisplay(int flag);
        virtual int isDisplay();
        virtual void setDepth(int depth);
        virtual void setRideVehicle(bool flag);
        void setCartPosition(const dss::Fix32Vector3& pos);
        void startWarpAnimation();                      // 0x0213a450
        void startLandingAnimation();                   // 0x0213a4a8
        int isEndWarp();                                // 0x0213a500
        void setupCartShadow();
        void cleanupCartShadow();
    };

    // DQ VI (iOS fld::FieldVehicleIsland): FieldVehicleManager + 0x2C4, field type 0
    struct FieldVehicleIsland : FieldVehicleBase {
        SpriteVehicleCharacter sprite_;         // 0x014

        FieldVehicleIsland();                   // 0x02139cdc
        ~FieldVehicleIsland();                  // 0x02139d00
        virtual void setDirection(unsigned short dir);
        virtual void setup();
        virtual void cleanup();
        virtual void draw();
        virtual void setDisplay(int flag);
        virtual int isDisplay();
        virtual void setDepth(int depth);
        virtual void setRideVehicle(bool flag);
    };

    // DQ VI (iOS fld::FieldVehicleBed): FieldVehicleManager + 0x3B0
    struct FieldVehicleBed : FieldVehicleBase {
        SpriteVehicleCharacter sprite_;         // 0x014
        SpriteVehicleCharacter shadow_;         // 0x0EC
        int unused_1c4;                            // 0x1C4

        FieldVehicleBed();                      // 0x0213a824
        ~FieldVehicleBed();                     // 0x0213a850
        virtual void setDirection(unsigned short dir);
        virtual void setup();
        virtual void cleanup();
        virtual void draw();
        virtual void setDisplay(int flag);
        virtual int isDisplay();
        virtual void setDepth(int depth);
        virtual void setRideVehicle(bool flag);
    };

    // DQ VI (iOS fld::FieldVehicleBubble): FieldVehicleManager + 0x578, field type 2
    struct FieldVehicleBubble : FieldVehicleBase {
        SpriteVehicleCharacter sprite_;         // 0x014
        SpriteVehicleCharacter shadow_;         // 0x0EC

        FieldVehicleBubble();                   // 0x0213a674
        ~FieldVehicleBubble();                  // 0x0213a6a0
        virtual void setDirection(unsigned short dir);
        virtual void setup();
        virtual void cleanup();
        virtual void draw();
        virtual void setDisplay(int flag);
        virtual int isDisplay();
        virtual void setDepth(int depth);
    };

    // DQ VI (iOS fld::FieldVehicleCarpet): FieldVehicleManager + 0x73C
    struct FieldVehicleCarpet : FieldVehicleBase {
        SpriteVehicleCharacter sprite_;         // 0x014 the carpet
        SpriteVehicleCharacter shadow_;         // 0x0EC
        int offset_;                            // 0x1C4

        FieldVehicleCarpet();                   // 0x02139b60
        ~FieldVehicleCarpet();                  // 0x02139b8c
        virtual void setDirection(unsigned short dir);
        virtual void setup();
        virtual void cleanup();
        virtual void draw();
        virtual void setDisplay(int flag);
        virtual int isDisplay();
        virtual void setDepth(int depth);
    };

    // DQ VI (iOS fld::FieldVehicleLiner): FieldVehicleManager + 0xBF4, the ship of the 0x1B menu action
    struct FieldVehicleLiner : FieldVehicleBase {
        static const int SHIP_OFFSET;
        static const int WAVE_OFFSET;

        SpriteVehicleCharacter sprite_;         // 0x014
        SpriteShipCharacter wave_;              // 0x0EC
        int counter_;                           // 0x1C4 rocking of the ship

        FieldVehicleLiner();                    // 0x0213c778
        ~FieldVehicleLiner();                   // 0x0213c7a4
        virtual void setDirection(unsigned short dir);
        virtual void setup();
        virtual void cleanup();
        virtual void draw();
        virtual void setDisplay(int flag);
        virtual int isDisplay();
        virtual void setDepth(int depth);
        virtual void setRideVehicle(bool flag);
    };

    // DQ VI (iOS fld::FieldVehicleManager), ov004, 0xDBC bytes (0x02175cd0)
    struct FieldVehicleManager {
        enum { VEHICLE_MAX = 9 };

        FieldVehicleBase* vehicles_[VEHICLE_MAX];   // 0x000 the vehicles of the current field
        int count_;                                 // 0x024
        FieldVehicleShip ship_;                     // 0x028
        FieldVehicleIsland island_;                 // 0x2C4
        FieldVehicleBed bed_;                       // 0x3B0
        FieldVehicleBubble bubble_;                 // 0x578
        FieldVehicleCarpet carpet_;                 // 0x73C
        FieldVehiclePegasus pegasus_;               // 0x904
        FieldVehicleLiner liner_;                   // 0xBF4

        // the ship seen as a cmn::VehicleBase (its first word is the vtable)
        cmn::VehicleBase& vehicleBase() { return *(cmn::VehicleBase*)&ship_; }
        FieldVehicleBase* getVehicle(int offset) { return (FieldVehicleBase*)((char*)this + offset); }
        FieldVehicleShip* getShip() { return (FieldVehicleShip*)getVehicle(0x28); }       // field type 1
        FieldVehicleBase* getVehicle2C4() { return getVehicle(0x2C4); } // field type 0
        FieldVehicleBase* getVehicle578() { return getVehicle(0x578); } // field type 2
        FieldVehicleBase* getCarpet() { return getVehicle(0x73C); }
        FieldVehiclePegasus* getPegasus() { return (FieldVehiclePegasus*)getVehicle(0x904); }
        FieldVehicleBase* getVehicleBF4() { return getVehicle(0xBF4); } // ship of the 0x1B menu action
        static FieldVehicleManager* getSingleton(); // 0x021392a4
        void initialize();
        void setup(int type);
        void terminate();
        void execute();
        void drawStage();
        void drawPlayer();
    };
}
