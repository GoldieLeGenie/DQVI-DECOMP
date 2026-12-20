#pragma once
#include <globaldefs.h>
#include "main/object/SpriteCharacter.hpp"

namespace fld
{
    struct FieldPartyDraw {
        static const int PARTY_DRAW_MAX = 8;

        static const unsigned short colorDoku;
        static const unsigned short colorBarrier;

        SpriteCharacter partyCharacter_[PARTY_DRAW_MAX];   // 0x000
        int drawNone_;                                  // 0x6C0 DQ VI: 1 while the party is hidden (Zoom)
        int count_;                                     // 0x6C4
        int countReal_;                                 // 0x6C8
        int height_;                                    // 0x6CC DQ VI: lifted by the magic carpet
        int depth_[PARTY_DRAW_MAX];                     // 0x6D0
        short charaIndex_[PARTY_DRAW_MAX];              // 0x6F0
        dss::Fix32Vector3 ruraPos_;                     // 0x700 DQ VI: where the party is drawn during Zoom

        FieldPartyDraw();
        ~FieldPartyDraw();
        void setup();
        void cleanup();
        void draw();
        void reload();
        void setPosition(int index, dss::Vector2<int> pos);
        void setRotate(int index, unsigned int dirIdx);
        void setDrawNone();
        void setDrawPartyOne();
        void resetDrawCount();
        void setShadowFlag(int index, int flag);
        void setShadowFlagAll(int flag);
        void setAnimFlag(int flag);
        void setDepth(int index, int value);
        void setMemberColor(int index, unsigned short color);
        unsigned short colorDokuParty();
        unsigned short colorBarrierParty();
        void setupChara(int index, int charaNo);
        void changePlayerPose(int charaId, int charaIndex);
        int getDQ6CharaIndex(int chara);
        int checkCharaDraw(int index);
        SpriteCharacter* getBashaDraw();
    };
} // namespace fld
