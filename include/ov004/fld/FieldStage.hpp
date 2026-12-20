#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/data/DataObject.hpp"
#include "main/dss/Sprite2D.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/dss/Camera.hpp"
#include "main/fld/CWorldMap.hpp"
#include "ov004/fld/FieldActionCalculate.hpp"

namespace fld
{
    // DQ VI: a symbol of the field map (0x0A bytes)
    struct FieldSymbolData {
        unsigned char flags_;                   // 0x00
        unsigned char type_;                    // 0x01 0xB: the symbol checked by FieldActionWalk::search
        unsigned short uid_;                    // 0x02
        short x_;                               // 0x04
        short y_;                               // 0x06
        unsigned char w_;                       // 0x08
        unsigned char h_;                       // 0x09
    };

    // DQ VI: camera of the 3D field (FieldData::camera_)
    struct FieldCamera : dss::Camera {
        FieldCamera() {}
        virtual void calcPosition();
    };

    struct FieldData {
        static const int SYMBOL_MAX = 128;
        static const int SYMBOL_TEXTURE_NUM = 34;
        static const int ANIM_PATTERN8 = 8;
        static const int ANIM_PATTERN24 = 24;
        static const int KANBAN_MAX = 20;

        static const int SYMBOL_DRAW_MAX = 0x180;
        static const int SYMBOL_TEXTURE_MAX = 45;

        // DQ VI layout (0x6044 bytes)
        LZDataObject pattern8_;                      // 0x0000 8 frame block animation pack
        LZDataObject pattern24_;                     // 0x0010 24 frame block animation pack
        LZDataObject symbolPack_;                    // 0x0020 symbol textures
        TextureObject* symbolTexture_[SYMBOL_TEXTURE_MAX];  // 0x0030 ([21]: water gate, CmdFieldSymbolAnim)
        Sprite2D symbolSprite_[SYMBOL_DRAW_MAX];        // 0x00E4
        unsigned short symbolPalette_[SYMBOL_TEXTURE_MAX][16];  // 0x54E4
        LZDataObject dataObject_;                    // 0x5A84 map file
        LZDataObject dataObject2_;                   // 0x5A94 second layer map file (fieldsd, field type 2 only)
        LZDataObject blockData_;                     // 0x5AA4 block texture file
        TextureObject* blockTexture_;                   // 0x5AB4 block texture, copied into the FieldAnaObjects
        TextureObject blockTextureObject_;              // 0x5AB8
        CWorldMap worldData_;                           // 0x5B28
        CWorldMap worldData2_;                          // 0x5B4C second layer (field type 2 only)
        FieldSymbolData* symbol_;                       // 0x5B70 CWorldSymbol
        unsigned short symbolCount_;                    // 0x5B74
        int pattern8Block_;                             // 0x5B78 VRAM block of the 8 frame animation
        int pattern24Block_;                            // 0x5B7C VRAM block of the 24 frame animation
        unsigned short blockPalette_[256];              // 0x5B80
        unsigned short blockPaletteOrg_[256];           // 0x5D80
        int drawMargin_;                                // 0x5F80 blocks drawn around the screen (1 on field type 2, changed by the pegasus warp)
        int animCounter8_;                              // 0x5F84
        int animCounter24_;                             // 0x5F88
        int pause_;                                     // 0x5F8C 1 while the party gets on or off a vehicle
        dss::Fix32Vector3 position_;                    // 0x5F90
        int baseX_;                                     // 0x5F9C first block
        int baseY_;                                     // 0x5FA0
        dss::Fix32 ofsX_;                               // 0x5FA4 offset inside the block
        dss::Fix32 ofsY_;                               // 0x5FA8
        int offset_;                                    // 0x5FAC
        int waveCounter_;                               // 0x5FB0 field type 3: 0..31
        unsigned int frame_;                            // 0x5FB4
        unsigned char layerAlpha_;                      // 0x5FB8 alpha of the second layer
        int waveOffset_;                                // 0x5FBC field type 3: offset of the water layer
        int animWait8_;                                 // 0x5FC0
        int animWait24_;                                // 0x5FC4
        int flat_;                                      // 0x5FC8 2D (orthographic) drawing, copied into the FieldAnaObjects
        short cameraAngle_;                             // 0x5FCC
        FieldCamera camera_;                            // 0x5FD0
        dss::Fix32 cameraDistance_;                     // 0x6040

        FieldData();
        ~FieldData();
        void setup(int map, int ch);
        void setupCamera();
        void setupBlock(int map, int ch);
        void setupBlock2();
        void setupSymbol(int map);
        void reload();
        void cleanup(int map);
        bool getFieldSymbolExist(int map, int index);
        void setPlayerCamera();
        void setFieldCamera();
        void drawBlock();
        void drawBlockLayer();                  // field type 2 (fields): second layer from fieldsd
        void drawBlockWater();                  // field type 3 (fieldm): scrolling water layer
        void drawChip(int x, int y, int u, int v, unsigned char* uv, int z);
        void draw2DField(int x, int y, int u, int v, unsigned char* uv, int z);
        void draw3DField(int x, int y, int u, int v, unsigned char* uv);
        void drawSymbol();
        void nextAnimation8();
        void nextAnimation24();
        void draw();
        void setPosition(dss::Fix32Vector3& pos);
        dss::Fix32Vector3 getPosition();
        void setOffset(int offset);
        int getOffset();
        int getAttr(int x, int y);
        dss::Fix32Vector3 getSymbolPosition(int index);
        void setPaletteRate(int map, dss::Fix32Vector3& rate);
        void calcDrawPosition(int& x, int& y);
        void setDispSymbol(int uid, int disp);
        // DQ VI: the symbol whose block offset from pos is inside [left, right] x [top, bottom], skipping the
        // erased ones
        FieldSymbolData* getSearchSymbolAttach(int left, int top, int right, int bottom, const dss::Fix32Vector3& pos);
    };

    // DQ VI: one hole of the overworld (dq6::level::FieldAnaData), drawn from its own map
    // data/field/stage/bin/underworld%d.bin.lz (0x74 bytes)
    struct FieldAnaObject {
        dss::Fix32Vector3 pos_;                 // 0x00 position given to setUnderPosition
        int textured_;                          // 0x0C FieldData::flat_: draw the blocks flat (2D)
        LZDataObject data_;                  // 0x10 map file
        TextureObject* texture_;                // 0x20 FieldData::blockTexture_
        CWorldMap map_;                         // 0x24
        int blockX_;                            // 0x48 first block
        int blockY_;                            // 0x4C
        dss::Fix32 ofsX_;                       // 0x50 offset inside the block
        dss::Fix32 ofsY_;                       // 0x54
        dss::Fix32 underX_;                     // 0x58
        dss::Fix32 underY_;                     // 0x5C
        dss::Fix32Vector3 position_;            // 0x60 position of the hole
        int loaded_;                            // 0x6C
        void* buffer_;                          // 0x70 keeps the map data (NULL: kept in data_)

        FieldAnaObject();
        ~FieldAnaObject();
        void setup(int index, void* buffer);
        void load(int index, void* buffer);
        void cleanup();
        void drawBlock();
        void draw2DField(int x, int y, int u, int v, unsigned char* uv);
        void draw2DFieldColor(int x, int y, int u, int v, unsigned char* uv);
        void draw();
        void setPosition(dss::Fix32Vector3& pos);
        void setUnderPosition(dss::Fix32Vector3& pos);
    };

    struct FieldStage {
        enum { ANA_MAX = 4 };

        FieldData fieldData;                    // 0x0000
        FieldAnaObject ana_[ANA_MAX];           // 0x6044
        char anaBuffer0_[0x3800];               // 0x6214
        char anaBuffer1_[0x3800];               // 0x9A14
        int map_;                               // 0xD214
        int unused_d218;                           // 0xD218

        FieldStage();
        ~FieldStage();
        static FieldStage* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
        void drawPlayer();
        void reload();
        void ChangeTime(int flag);
        void setFieldPaletteRate();             // DQ VI 0x02135ce4 (iOS name)
        void setUnderPosition(dss::Fix32Vector3& pos);
        int getAttr(int x, int y);
        FieldData& getFieldData();
        void setPosition(dss::Fix32Vector3& pos);
        void setOffset(int offset);
        void pause(int flag);
        int getSearchSymbolAttach(dss::Fix32Vector3 pos, int* id);
        bool getBlockAttr(int x, int y);
        int getBlockAttr2(int x, int y);
        int searchKanban(int x, int y, dss::Vector2<dss::Fix32>* pos);
        void setChipAttr(int x, int y, int* attr);
        void setWalkColl(int x, int y, FieldCollInfo& info);
        void setShipColl(int x, int y, FieldCollInfo& info);
        bool getShipColl(int x, int y);
        void setCarpetColl(int x, int y, FieldCollInfo& info);
        bool isCarpetColl(int x, int y);
        dss::Fix32Vector3 getSymbolPosition(int index);
        dss::Vector2<int> calcDrawPosition(dss::Fix32Vector3& pos);
        void setSymbolFlag(int uid);
        void eraseSymbol(int uid);
        void setSymbolDisp(int uid, int disp);
        void drawRuramoon();
        void setScriptShip(bool flag);
    };
} // namespace fld
