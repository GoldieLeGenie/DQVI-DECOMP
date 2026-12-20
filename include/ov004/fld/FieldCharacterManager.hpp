#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/object/SpriteCharacter.hpp"

namespace fld {
    // a field character to set up (same layout as TOWN_CHARACTER)
    struct FIELD_CHARACTER {
        int enable;                             // 0x00
        int charaIndex;                         // 0x04
        int dir;                                // 0x08
        int ctrlNo;                             // 0x0C
        dss::Fix32Vector3 position;             // 0x10
        dss::Flag flag;                         // 0x1C
    };

    // DQ VI (iOS fld::FieldCharacterBase): a field character placed by the scripts
    struct FieldCharacterBase {
        // vtable                               // 0x00
        int moving_;                            // 0x04 1 during setSimpleMove
        cmn::MoveBase move_;                    // 0x08
        int dataIndex_;                         // 0x54 CharaData record
        int containerType_;                             // 0x58
        FIELD_CHARACTER chara_;                 // 0x5C
        int voice_;                             // 0x7C ardq::MESSAGESOUND (0x30 + CharaData::getVoice())

        FieldCharacterBase();
        ~FieldCharacterBase();
        virtual void setup(FIELD_CHARACTER& chara);         // 0x00
        virtual void cleanup() = 0;                         // 0x04
        virtual void execute();                             // 0x08
        virtual void draw() = 0;                            // 0x0C
        virtual void setVisible(int flag) = 0;              // 0x10
        virtual int isVisible() = 0;                        // 0x14
        virtual void setPosition(dss::Fix32Vector3& pos);   // 0x18
        virtual void setDir(int dir);                       // 0x1C
        virtual void setAlpha(unsigned char alpha);         // 0x20
        virtual void setShadow(bool flag);                  // 0x24
        virtual void setDepth(int depth);                   // 0x28
        virtual void setFadeIn(int frame);                  // 0x2C
        virtual void setFadeOut(int frame);                 // 0x30
        virtual bool isFadeEnd();                           // 0x34
        void simpleMove();
        void setSimpleMove(dss::Fix32Vector3& pos, int frame);
        bool isSimpleMoveEnd();
    };
    typedef FieldCharacterBase FieldCharacterObject;

    // DQ VI (iOS fld::FieldCharacterDraw): a field character drawn with a SpriteCharacter
    struct FieldCharacterDraw : FieldCharacterBase {
        SpriteCharacter sprite_;                // 0x080
        unsigned char alpha_;                   // 0x158
        signed char fadeIndex_;                 // 0x159 cmn::g_ControlChangeColor fade (-1: none)

        FieldCharacterDraw();
        ~FieldCharacterDraw();
        virtual void setup(FIELD_CHARACTER& chara);
        virtual void cleanup();
        virtual void execute();
        virtual void draw();
        virtual void setVisible(int flag);
        virtual int isVisible();
        virtual void setPosition(dss::Fix32Vector3& pos);
        virtual void setDir(int dir);
        virtual void setAlpha(unsigned char alpha);
        virtual void setShadow(bool flag);
        virtual void setDepth(int depth);
        virtual void setFadeIn(int frame);
        virtual void setFadeOut(int frame);
        virtual bool isFadeEnd();
    };

    // DQ VI (iOS fld::FieldCharacterStorage): the pool the field characters are taken from
    struct FieldCharacterStorage {
        enum { TYPE_DRAW = 1 };

        int count_;                                     // 0x00
        FieldCharacterDraw draw_[4];                    // 0x04

        FieldCharacterStorage();
        ~FieldCharacterStorage();
        void initialize();
        void terminate();
        FieldCharacterBase* getContainer(int type);
        void restoreContainer(int type);
    };

    struct FieldCharacterManager {
        int count_;                                     // 0x00
        FieldCharacterBase* character_[4];              // 0x04 indexed by ctrl
        FieldCharacterStorage storage_;                 // 0x14

        FieldCharacterManager();
        ~FieldCharacterManager();
        static FieldCharacterManager* getSingleton();
        void initialize();
        void terminate();
        void cleanup(int ctrl);
        void execute();
        void draw();
        FieldCharacterObject* getCharacter(int ctrl);   // inline
        int setup(FIELD_CHARACTER& chara);              // returns the ctrl
        void setPosition(int ctrl, dss::Fix32Vector3& pos);
        dss::Fix32Vector3& getPosition(int ctrl);
        void setDir(int ctrl, int dir);
        void setSimpleMove(int ctrl, dss::Fix32Vector3& pos, int frame);
        int isSimpleMoveEnd(int ctrl);
    };
}
