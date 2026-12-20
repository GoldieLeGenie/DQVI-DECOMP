#pragma once
#include <globaldefs.h>
#include "main/cmn/PlayerManager.hpp"
#include "ov004/fld/FieldCarrierDraw.hpp"
#include "ov004/fld/FieldParty.hpp"
#include "ov004/fld/FieldPartyDraw.hpp"
#include "ov004/fld/FieldPlayer.hpp"
#include "main/status/StageAttribute.hpp"

namespace fld {
    // DQ VI (iOS fld::FieldPlayerManager), 0x990 bytes (0x02140560)
    struct FieldPlayerManager : cmn::PlayerManager {
        int eventEncount_;                              // 0x098
        int scriptMoveFlag_;                            // 0x09C
        FieldPlayer player_;                            // 0x0A0
        FieldParty party_;                              // 0x230
        FieldPartyDraw partyDraw_;                      // 0x26C
        dss::Fix32Vector3 dummyPos_;                    // 0x978
        dss::Fix32Vector3& position_;                   // 0x984
        short& dirIdx_;                                 // 0x988
        int searchObject_;                              // 0x98C the script object searched last

        FieldPlayerManager();
        static FieldPlayerManager& getSingleton();
        int getSearchObject();
        void initialize();
        void setVehicle(int uid, int flag);
        void terminate();
        void execute();
        void normalExec();
        void everyExec();
        void draw();
        void setup();
        void cleanup();
        void setNPCMilayou();
        bool isGoToFieldSea();                        // DQ VI: asked by an ExtraAction check on the field
        bool isGoToFieldDown();
        bool isGetOffVehicle();
        virtual void setPosition(dss::Fix32Vector3& pos);
        virtual dss::Fix32Vector3& getPosition();      // DQ VI: virtual inline, returns position_ (0x984)
        virtual short getDirection();
        virtual void setDirection(short idx);
        virtual void resetParty();
        virtual void requestCharacterReload();
        virtual int getPartyDrawCount();
        virtual void resetDrawPartyCount();
        virtual void setPartyDrawOne();
        virtual void setDrawPartyNone();
        virtual void setAnimation(int flag);
        virtual void setDistance();
        virtual void setMemberColor(int index, unsigned short color);
        virtual unsigned short getDamageColor(int type);
        virtual void changePlayerPose(int index, int charaIndex);
        virtual void changeAllPartyPose(int pose);
        virtual void setMoveToFirstFlag();
        virtual bool getMoveToFirstFlag();
        virtual bool isEqalNextPos(int index);
        virtual bool checkScriptSearch();
        virtual void resetAlpha();
        virtual void setPartyDrawAlpha(int index, char alpha);
        virtual char getPartyDrawAlpha(int index);
        virtual void setAlphaAll(char alpha);
        virtual void addPartyDrawAlpha(int index, char add);
        virtual void setStartEraseParty();
        FieldPartyDraw& getPartyDraw() { return *(FieldPartyDraw*)((char*)this + 0x26C); }   // DQ VI: partyDraw_ is at 0x26C
        FieldPlayer& getPlayer() { return *(FieldPlayer*)((char*)this + 0xA0); }   // DQ VI: player_ is at 0x0A0
        cmn::ActionBase* getFieldAction() { return ((cmn::ActionBase**)((char*)this + 0xA4))[*(int*)((char*)this + 0x12C)]; }
        int getAttr();
        void inputPad(int dir);
        void inputClear();
        dq6::LandType getLandType();
        void setSimpleMove(dss::Fix32Vector3 target, dss::Fix32 rate, int absFlag);
        void setDirectionMove(dss::Fix32 target, int dir);
        void setDrawNone();
    };
}
