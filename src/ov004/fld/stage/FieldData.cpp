#pragma ipa file
#include "ov004/fld/FieldStage.hpp"
#include "main/dss/DssVectorDefault.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/dss/Archive.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/FieldSymbolExist.hpp"
#include "main/object/DSSAObject.hpp"
#include "nitro/fx.hpp"
#include "nitro/fx/fx_trig.h"
#include "nitro/g3.hpp"

#pragma thumb on

static unsigned char s_symbolBuffer[0xdc00];
static unsigned char s_pattern24Buffer[0x180e0];

static const VecFx32 s_playerCameraUp = { 0, FX32_ONE, 0 };
static const VecFx32 s_playerCameraTarget = { 0, 0, -FX32_ONE };
static const VecFx32 s_fieldCameraTarget = { 0, 0, -FX32_ONE };
static const VecFx32 s_fieldCameraPos = { FX32_ONE, 0, 0 };
static const VecFx32 s_fieldCameraUp = { FX32_ONE, FX32_ONE, FX32_ONE };

inline LZDataObject::LZDataObject()
{
}

inline unsigned short CWorldMap::getWorldEdgeX()
{
    return m_syn->mapx * m_syn->wldx;
}

inline unsigned short CWorldMap::getWorldEdgeY()
{
    return m_syn->mapy * m_syn->wldy;
}

void fld::FieldCamera::calcPosition()
{
    m_up.setFix32(FX_SinIdx((unsigned short)m_angle.vz), -FX_CosIdx((unsigned short)m_angle.vz), 0);
    dss::Camera::calcPosition();
}

fld::FieldData::FieldData()
    : baseX_(0), baseY_(0), ofsX_(0L), ofsY_(0L)
{
}

fld::FieldData::~FieldData()
{
}

void fld::FieldData::setup(int map, int ch)
{
    frame_ = 0;
    drawMargin_ = 4;
    setupBlock(map, ch);
    if (map == 2) {
        drawMargin_ = 1;
        setupBlock2();
    }
    setupSymbol(map);
    animCounter8_ = 0;
    animCounter24_ = 0;
    position_.vx.value = 0;
    position_.vy.value = 0;
    offset_ = 0;
    waveOffset_ = 0;
    animWait8_ = 0x10;
    animWait24_ = 8;
    if (map == 2 || map == 3) {
        animWait24_ = 4;
    }
    flat_ = 1;
    setupCamera();
    layerAlpha_ = 7;
}

void fld::FieldData::setupCamera()
{
    dss::Fix32Vector3 pos;
    cameraDistance_.value = -(FX_Divide(FX_CosIdx(0x1555), FX_SinIdx(0x1555)) * ((offset_ * 2 + 0xc0) / 16 / 2));
    pos = position_;
    pos.vx.value = (position_.vx.value + 0x80000) / 16;
    pos.vy.value = (position_.vy.value + 0x60000) / 16;
    pos.vz.value = cameraDistance_.value;
    camera_.setup();
    camera_.setFOV2(0x3c);
    camera_.m_noUpdate = 1;
    dss::Vector3<short> angle;
    angle.vx = 0;
    angle.vy = 0;
    angle.vz = 0;
    camera_.setAngle(angle);
    camera_.setPosition(pos);
    pos.vz.value = 0;
    camera_.setTarget(pos);
    camera_.setDistance(cameraDistance_);
    camera_.m_up.setFix32(0, -1, 0);
    cameraAngle_ = 0;
    waveCounter_ = 0;
    camera_.applyCamera();
}

void fld::FieldData::setupBlock(int map, int ch)
{
    char path[0x80];
    char name[0x20];
    char suffix[0x20];
    switch (map) {
    case 0:
        dss::strcpy_s(name, sizeof(name), "fieldu");
        break;
    case 1:
        dss::strcpy_s(name, sizeof(name), "fieldd");
        break;
    case 3:
        dss::strcpy_s(name, sizeof(name), "fieldm");
        break;
    case 2:
        dss::strcpy_s(name, sizeof(name), "fields");
        break;
    case 4:
        dss::strcpy_s(name, sizeof(name), "fielddebug");
        break;
    }
    if (map == 0) {
        switch (ch) {
        case 0:
            dss::strcpy_s(suffix, sizeof(suffix), "");
            break;
        case 1:
            dss::strcpy_s(suffix, sizeof(suffix), "_a");
            break;
        case 2:
            dss::strcpy_s(suffix, sizeof(suffix), "_b");
            break;
        case 3:
            dss::strcpy_s(suffix, sizeof(suffix), "_c");
            break;
        case 4:
            dss::strcpy_s(suffix, sizeof(suffix), "_d");
            break;
        }
    } else {
        dss::strcpy_s(suffix, sizeof(suffix), "");
    }
    dss::sprintf_s(path, sizeof(path), "data/field/stage/bin/%s%s.bin.lz", name, suffix);
    dataObject_.setup(path, 1, 1);
    dss::sprintf_s(path, sizeof(path), "data/field/stage/%s.tex.lz", name);
    blockData_.setup(path, 1, 1);
    worldData_.setup(dataObject_.getAddr());
    ((CWorldSymbol*)&symbol_)->setup(worldData_.m_sym_data);
    TextureObject* texture = (TextureObject*)blockData_.getAddr();
    texture->loadToVram(1);
    dss::memcpy(&blockTextureObject_, texture, sizeof(TextureObject));
    blockTexture_ = &blockTextureObject_;
    dss::memcpy(blockPaletteOrg_, (void*)blockTexture_->getPlttData(), blockTexture_->getPlttSize());
    if (map != 0) {
        blockData_.cleanup();
    }
    dss::sprintf_s(path, sizeof(path), "data/field/stage/texture/%s8.pack", name);
    pattern8_.setup(path, 1, 1);
    dss::sprintf_s(path, sizeof(path), "data/field/stage/texture/%s24.pack", name);
    pattern24_.setup(s_pattern24Buffer);
    pattern24_.reload(path, 1);
    pattern8Block_ = g_VramTransferManager.allocTexVram(getArchiveFileSize(pattern8_.getAddr(), 0));
    pattern24Block_ = g_VramTransferManager.allocTexVram(getArchiveFileSize(pattern24_.getAddr(), 0));
    nextAnimation8();
    nextAnimation24();
}

void fld::FieldData::setupBlock2()
{
    char path[0x80];
    dss::sprintf_s(path, sizeof(path), "data/field/stage/bin/fieldsd.bin.lz");
    dataObject2_.setup(path, 1, 1);
    worldData2_.setup(dataObject2_.getAddr());
}

void fld::FieldData::setupSymbol(int map)
{
    char path[0x80];
    dss::sprintf_s(path, sizeof(path), "data/field/stage/symbol/symbol.pack");
    symbolPack_.setup(s_symbolBuffer);
    symbolPack_.reload(path, 1);
    for (int i = 0; i < SYMBOL_TEXTURE_MAX; i++) {
        if (getFieldSymbolExist(map, i)) {
            symbolTexture_[i] = (TextureObject*)getArchiveFile(symbolPack_.getAddr(), i);
            symbolTexture_[i]->loadToVram(1);
        } else {
            symbolTexture_[i] = NULL;
        }
    }
    for (int i = 0; i < SYMBOL_DRAW_MAX; i++) {
        if (i < symbolCount_) {
            FieldSymbolData* data = &symbol_[i];
            symbolSprite_[i].texture_ = symbolTexture_[data->type_];
            symbolSprite_[i].setSize(data->w_, data->h_);
            symbolSprite_[i].setTexCoord(0, 0, data->w_, data->h_);
            symbolSprite_[i].screens_ = 1;
            symbolSprite_[i].depth_ = 3;
            if (symbolTexture_[data->type_] == NULL) {
                symbolSprite_[i].setAlpha(0);
            }
        } else {
            symbolSprite_[i].setPosition(0x100, 0xc0);
            symbolSprite_[i].setSize(8, 8);
            symbolSprite_[i].setTexCoord(0, 0, 8, 8);
            symbolSprite_[i].screens_ = 1;
            symbolSprite_[i].texture_ = symbolTexture_[0];
            symbolSprite_[i].depth_ = 3;
        }
    }
}

void fld::FieldData::reload()
{
    ((TextureObject*)blockData_.getAddr())->transferToVram(0);
    nextAnimation8();
    nextAnimation24();
    for (int i = 0; i < SYMBOL_TEXTURE_MAX; i++) {
        if (symbolTexture_[i] != NULL) {
            symbolTexture_[i]->transferToVram(0);
        }
    }
}

void fld::FieldData::cleanup(int map)
{
    g_VramTransferManager.freeTexVram(pattern8Block_);
    g_VramTransferManager.freeTexVram(pattern24Block_);
    pattern8_.cleanup();
    pattern24_.cleanup();
    for (int i = 0; i < SYMBOL_TEXTURE_MAX; i++) {
        if (getFieldSymbolExist(map, i)) {
            symbolTexture_[i]->freeVram();
        }
    }
    symbolPack_.cleanup();
    blockTextureObject_.freeVram();
    if (map == 0) {
        blockData_.cleanup();
    }
    dataObject_.cleanup();
    if (map == 2) {
        dataObject2_.cleanup();
    }
}

bool fld::FieldData::getFieldSymbolExist(int map, int index)
{
    char exist;
    switch (map) {
    case 0:
        exist = dq6::level::FieldSymbolExist::getRecord(index)->exist & 1;
        break;
    case 1:
        exist = (dq6::level::FieldSymbolExist::getRecord(index)->exist & 2) >> 1;
        break;
    case 3:
        exist = (dq6::level::FieldSymbolExist::getRecord(index)->exist & 8) >> 3;
        break;
    case 2:
        exist = (dq6::level::FieldSymbolExist::getRecord(index)->exist & 4) >> 2;
        break;
    case 4:
        exist = (dq6::level::FieldSymbolExist::getRecord(index)->exist & 0x20) >> 5;
        break;
    }
    if (index == 0x23) {
        exist = 0;
    }
    if (exist != 0) {
        return true;
    }
    return false;
}

void fld::FieldData::setPlayerCamera()
{
    G3_Viewport(0, 0, 255, 191);
    int x = position_.vx.value / FX32_ONE;
    int y = position_.vy.value / FX32_ONE;
    func_0200e284(y << 12, (y << 12) + (192 << 12), x << 12, (x << 12) + (256 << 12), -(1024 << 12), 1024 << 12, 1024 << 12, 1, NULL);
    G3_StoreMtx(0);
    G3_MtxMode(1);
    VecFx32 camPos = { 0, 0, 0 };
    VecFx32 camUp = s_playerCameraUp;
    VecFx32 target = s_playerCameraTarget;
    func_0200e2bc(&camPos, &camUp, &target, 1, NULL);
    G3_MaterialColorDiffAmb(0x7fff, 0x4210, 1);
    G3_MaterialColorSpecEmi(0x4210, 0, 0);
    G3_PolygonAttr(0, 0, 0xc0, 0, 31, 0);
}

void fld::FieldData::setFieldCamera()
{
    if (flat_ != 0) {
        G3_Viewport(0, 0, 255, 191);
        int ofs = offset_;
        int left = -ofs;
        int top = -ofs;
        int right = ofs + 256;
        int bottom = ofs + 192;
        int x = position_.vx.value / FX32_ONE;
        int y = position_.vy.value / FX32_ONE;
        func_0200e284((y + top) << 12, (y + bottom) << 12, (x + left) << 12, (x + right) << 12, -(1024 << 12), 1024 << 12, 1024 << 12, 1, NULL);
        G3_StoreMtx(0);
        G3_MtxMode(1);
        VecFx32 camPos = s_fieldCameraPos;
        VecFx32 camUp = s_fieldCameraUp;
        VecFx32 target = s_fieldCameraTarget;
        func_0200e2bc(&camPos, &camUp, &target, 1, NULL);
        G3_MaterialColorDiffAmb(0x7fff, 0x4210, 1);
        G3_MaterialColorSpecEmi(0x4210, 0, 0);
        G3_PolygonAttr(0, 0, 0xc0, 0, 31, 0);
        return;
    }
    dss::Fix32Vector3 pos;
    pos = position_;
    pos.vx.value = (position_.vx.value + 0x80000) / 16;
    pos.vy.value = (position_.vy.value + 0x60000) / 16;
    pos.vz.value = cameraDistance_.value;
    camera_.setPosition(pos);
    pos.vz.value = 0;
    camera_.setTarget(pos);
    camera_.setDistance(cameraDistance_);
    dss::Vector3<short> angle;
    angle.vz = cameraAngle_;
    camera_.setAngle(angle);
    camera_.applyCamera();
}

void fld::FieldData::drawBlock()
{
    unsigned short edgeX = worldData_.getWorldEdgeX();
    unsigned short edgeY = worldData_.getWorldEdgeY();
    int nx;
    int px;
    int address;
    unsigned char* uv_tbl;
    CNK_TEX* data;
    int x;
    int y;
    int ny;
    int num;
    unsigned short no;
    address = 0;
    G3_PushMtx();
    blockTexture_->applyTexImageParam();
    blockTexture_->applyPlttBase();
    G3_PolygonAttr(0, 0, 0xc0, 0, 31, 0);
    x = baseX_ - drawMargin_;
    y = baseY_ - drawMargin_;
    do {
        do {
            nx = x;
            ny = y;
            px = x << 4;
            if (x >= edgeX) {
                nx = x - edgeX;
            } else if (x < 0) {
                nx = x + edgeX;
            }
            if (y >= edgeY) {
                ny -= edgeY;
            } else if (y < 0) {
                ny += edgeY;
            }
            num = worldData_.getWorldNo(nx, ny);
            data = &worldData_.m_tex[num];
            uv_tbl = worldData_.getUV(nx, ny);
            if (data->aflag == 0) {
                address = blockTexture_->getTexAddr();
                no = data->no;
            } else {
                if (data->aflag == 8) {
                    address = g_VramTransferManager.getTexVramAddr(pattern8Block_);
                } else if (data->aflag == 24) {
                    address = g_VramTransferManager.getTexVramAddr(pattern24Block_);
                }
                no = data->ano;
            }
            G3_TexImageParam(blockTexture_->texFormat_, GX_TEXGEN_TEXCOORD, blockTexture_->sizeS_, blockTexture_->sizeT_, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_TRNS, address);
            drawChip(px, y << 4, (no & 0xf) * 16, (no / 16) * 16, uv_tbl, 0x3fe);
            x++;
        } while (x - baseX_ <= drawMargin_ + 16);
        x = baseX_ - drawMargin_;
        y++;
    } while (y - baseY_ <= drawMargin_ + 12);
    G3_PopMtx(1);
}

void fld::FieldData::drawBlockLayer()
{
    unsigned short edgeX = worldData_.getWorldEdgeX();
    unsigned short edgeY = worldData_.getWorldEdgeY();
    int y;
    int nx;
    int px;
    int address;
    unsigned char* uv_tbl;
    CNK_TEX* data;
    CNK_TEX* data2;
    int x;
    int ny;
    unsigned short num;
    unsigned short no2;
    address = 0;
    G3_PushMtx();
    blockTexture_->applyTexImageParam();
    blockTexture_->applyPlttBase();
    x = baseX_ - drawMargin_;
    y = baseY_ - drawMargin_;
    do {
        do {
            nx = x;
            ny = y;
            px = x << 4;
            if (x >= edgeX) {
                nx = x - edgeX;
            } else if (x < 0) {
                nx = x + edgeX;
            }
            if (y >= edgeY) {
                ny -= edgeY;
            } else if (y < 0) {
                ny += edgeY;
            }
            if (worldData_.getAttr(nx, ny) != 0x10) {
                num = worldData_.getWorldNo(nx, ny);
                data = &worldData_.m_tex[num];
                uv_tbl = worldData_.getUV(nx, ny);
                if (data->aflag == 0) {
                    address = blockTexture_->getTexAddr();
                    num = data->no;
                } else {
                    if (data->aflag == 8) {
                        address = g_VramTransferManager.getTexVramAddr(pattern8Block_);
                    } else if (data->aflag == 24) {
                        address = g_VramTransferManager.getTexVramAddr(pattern24Block_);
                    }
                    num = data->ano;
                }
                blockTexture_->applyPlttBase();
                G3_PolygonAttr(0, 0, 0xc0, 0, 31, 0);
                G3_TexImageParam(blockTexture_->texFormat_, GX_TEXGEN_TEXCOORD, blockTexture_->sizeS_, blockTexture_->sizeT_, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_TRNS, address);
                drawChip(px, y << 4, (num & 0xf) * 16, (num / 16) * 16, uv_tbl, 0x400);
            }
            if (worldData2_.getAttr(nx, ny) != 0x10 && layerAlpha_ != 0) {
                num = worldData2_.getWorldNo(nx, ny);
                data2 = &worldData2_.m_tex[num];
                uv_tbl = worldData2_.getUV(nx, ny);
                address = g_VramTransferManager.getTexVramAddr(pattern8Block_);
                no2 = data2->ano;
                blockTexture_->applyPlttBase();
                G3_PolygonAttr(0, 0, 0xc0, 0, layerAlpha_, 0);
                G3_TexImageParam(blockTexture_->texFormat_, GX_TEXGEN_TEXCOORD, blockTexture_->sizeS_, blockTexture_->sizeT_, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_TRNS, address);
                drawChip(px, y << 4, (no2 & 0xf) * 16, (no2 / 16) * 16, uv_tbl, 0x3f2);
            }
            x++;
        } while (x - baseX_ <= drawMargin_ + 16);
        x = baseX_ - drawMargin_;
        y++;
    } while (y - baseY_ <= drawMargin_ + 12);
    G3_PopMtx(1);
}

void fld::FieldData::drawBlockWater()
{
    unsigned short edgeX = worldData_.getWorldEdgeX();
    unsigned short edgeY = worldData_.getWorldEdgeY();
    unsigned char waveUV[8] = { 0, 0, 0, 15, 15, 15, 15, 0 };
    int y;
    int nx;
    int px;
    int address;
    unsigned char* uv_tbl;
    CNK_TEX* data;
    int x;
    int ny;
    int num;
    int attr;
    unsigned short no;
    address = 0;
    G3_PushMtx();
    blockTexture_->applyTexImageParam();
    blockTexture_->applyPlttBase();
    x = baseX_ - drawMargin_;
    y = baseY_ - drawMargin_;
    do {
        do {
            nx = x;
            ny = y;
            px = x << 4;
            if (x >= edgeX) {
                nx = x - edgeX;
            } else if (x < 0) {
                nx = x + edgeX;
            }
            if (y >= edgeY) {
                ny -= edgeY;
            } else if (y < 0) {
                ny += edgeY;
            }
            attr = worldData_.getAttr(nx, ny);
            if (attr != 0x10 && attr != 8) {
                num = worldData_.getWorldNo(nx, ny);
                data = &worldData_.m_tex[num];
                uv_tbl = worldData_.getUV(nx, ny);
                if (data->aflag == 0) {
                    address = blockTexture_->getTexAddr();
                    no = data->no;
                } else {
                    if (data->aflag == 8) {
                        address = g_VramTransferManager.getTexVramAddr(pattern8Block_);
                    } else if (data->aflag == 24) {
                        address = g_VramTransferManager.getTexVramAddr(pattern24Block_);
                    }
                    no = data->ano;
                }
                blockTexture_->applyPlttBase();
                G3_PolygonAttr(0, 0, 0xc0, 0, 31, 0);
                G3_TexImageParam(blockTexture_->texFormat_, GX_TEXGEN_TEXCOORD, blockTexture_->sizeS_, blockTexture_->sizeT_, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_TRNS, address);
                drawChip(px, y << 4, (no & 0xf) * 16, (no / 16) * 16, uv_tbl, 0x3fe);
            }
            int wave = waveOffset_ / 16;
            int wx = x + wave;
            int wy = y + wave;
            if (wx >= edgeX) {
                wx -= edgeX;
            } else if (wx < 0) {
                wx += edgeX;
            }
            if (wy >= edgeY) {
                wy -= edgeY;
            } else if (wy < 0) {
                wy += edgeY;
            }
            no = wx % 4 + (wy % 4) * 4;
            blockTexture_->applyPlttBase();
            G3_PolygonAttr(0, 0, 0xc0, 0, 31, 0);
            address = g_VramTransferManager.getTexVramAddr(pattern24Block_);
            G3_TexImageParam(blockTexture_->texFormat_, GX_TEXGEN_TEXCOORD, blockTexture_->sizeS_, blockTexture_->sizeT_, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_TRNS, address);
            drawChip(px + waveOffset_, (y << 4) + waveOffset_, (no & 0xf) * 16, (no / 16) * 16, waveUV, 0x3ff);
            x++;
        } while (x - baseX_ <= drawMargin_ + 16);
        x = baseX_ - drawMargin_;
        y++;
    } while (y - baseY_ <= drawMargin_ + 12);
    G3_PopMtx(1);
}

void fld::FieldData::drawChip(int x, int y, int u, int v, unsigned char* uv, int z)
{
    if (flat_ != 0) {
        draw2DField(x, y, u, v, uv, z);
    } else {
        draw3DField(x, y, u, v, uv);
    }
}

void fld::FieldData::draw2DField(int x, int y, int u, int v, unsigned char* uv, int z)
{
    G3_Identity();
    G3_Translate(ofsX_.value + ((short)x << 12), ofsY_.value + ((short)y << 12), -(z << 12));
    G3_Scale(16 << 12, 16 << 12, FX32_ONE);
    G3_Begin(1);
    G3_TexCoord((u + uv[0]) << 12, (v + uv[1]) << 12);
    G3_Vtx(0, 0, 0);
    G3_TexCoord((u + uv[2]) << 12, (v + uv[3]) << 12);
    G3_Vtx(0, 0x1000, 0);
    G3_TexCoord((u + uv[4]) << 12, (v + uv[5]) << 12);
    G3_Vtx(0x1000, 0x1000, 0);
    G3_TexCoord((u + uv[6]) << 12, (v + uv[7]) << 12);
    G3_Vtx(0x1000, 0, 0);
    G3_End();
}

void fld::FieldData::draw3DField(int x, int y, int u, int v, unsigned char* uv)
{
    G3_PushMtx();
    G3_Translate(ofsX_.value / 16 + (x << 8), ofsY_.value / 16 + (y << 8), 0);
    G3_Begin(1);
    G3_Color(0x7fff);
    G3_TexCoord((u + uv[0]) << 12, (v + uv[1]) << 12);
    G3_Vtx(0, 0, 0);
    G3_TexCoord((u + uv[2]) << 12, (v + uv[3]) << 12);
    G3_Vtx(0, 0x1010, 0);
    G3_TexCoord((u + uv[4]) << 12, (v + uv[5]) << 12);
    G3_Vtx(0x1010, 0x1010, 0);
    G3_TexCoord((u + uv[6]) << 12, (v + uv[7]) << 12);
    G3_Vtx(0x1010, 0, 0);
    G3_End();
    G3_PopMtx(1);
}

void fld::FieldData::drawSymbol()
{
    int x;
    int y;
    dss::Vector2<dss::Fix16> leftTop;
    dss::Vector2<dss::Fix16> rightTop;
    dss::Vector2<dss::Fix16> rightBottom;
    dss::Vector2<dss::Fix16> leftBottom;
    dss::Vector2<dss::Fix32> texLeftTop(0L, 0L);
    dss::Vector2<dss::Fix32> texRightTop(0L, 0L);
    dss::Vector2<dss::Fix32> texRightBottom(0L, 0L);
    dss::Vector2<dss::Fix32> texLeftBottom(0L, 0L);
    int count = symbolCount_;
    for (int i = 0; i < count; i++) {
        FieldSymbolData* data = &symbol_[i];
        x = data->x_ - data->w_ / 2;
        y = data->y_ - data->h_;
        calcDrawPosition(x, y);
        int margin = offset_ + 0x40;
        if (x >= position_.vx.value / FX32_ONE - margin && x < offset_ + (position_.vx.value / FX32_ONE + 0x100) &&
            y >= position_.vy.value / FX32_ONE - margin && y < offset_ + (position_.vy.value / FX32_ONE + 0xc0)) {
            if (flat_ != 0) {
                dss::Fix32 fx;
                dss::Fix32 fy;
                fx.value = ofsX_.value + (x << 12);
                fy.value = ofsY_.value + (y << 12);
                symbolSprite_[i].setPositionFix32(fx, fy);
                symbolSprite_[i].draw();
            } else if (symbolTexture_[data->type_] != NULL) {
                symbolTexture_[data->type_]->applyTexImageParam();
                symbolTexture_[data->type_]->applyPlttBase();
                G3_TexImageParam(symbolTexture_[data->type_]->texFormat_, GX_TEXGEN_TEXCOORD, symbolTexture_[data->type_]->sizeS_,
                                 symbolTexture_[data->type_]->sizeT_, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_TRNS,
                                 symbolTexture_[data->type_]->getTexAddr());
                G3_PolygonAttr(0, 0, 0xc0, 0, 31, 0);
                rightTop.vx.value = (data->w_ << 12) / 16;
                rightBottom.vx.value = (data->w_ << 12) / 16;
                rightBottom.vy.value = (data->h_ << 12) / 16;
                leftBottom.vy.value = (data->h_ << 12) / 16;
                texRightTop.vx.value = data->w_ << 12;
                texRightBottom.vx.value = data->w_ << 12;
                texRightBottom.vy.value = data->h_ << 12;
                texLeftBottom.vy.value = data->h_ << 12;
                BillboardVertex vertex;
                vertex.v[0] = leftBottom;
                vertex.v[1] = rightBottom;
                vertex.v[2] = rightTop;
                vertex.v[3] = leftTop;
                BillboardTexCoord texCoord;
                texCoord.v[0] = texLeftBottom;
                texCoord.v[1] = texRightBottom;
                texCoord.v[2] = texRightTop;
                texCoord.v[3] = texLeftTop;
                G3_PushMtx();
                G3_Translate(ofsX_.value / 16 + (x << 8), ofsY_.value / 16 + (y << 8), -0x80);
                G3_Begin(GX_BEGIN_QUADS);
                G3_Color(0x7fff);
                for (int j = 0; j < 4; j++) {
                    G3_TexCoord(texCoord.v[j].vx.value, texCoord.v[j].vy.value);
                    G3_Vtx(vertex.v[j].vx.value, vertex.v[j].vy.value, 0);
                }
                G3_End();
                G3_PopMtx(1);
            }
        }
    }
}

void fld::FieldData::nextAnimation8()
{
    void* data = getArchiveFile(pattern8_.getAddr(), animCounter8_);
    if (data != NULL) {
        g_VramTransferManager.transferToVram(0, data, g_VramTransferManager.getTexVramAddr(pattern8Block_), g_VramTransferManager.getTexVramSize(pattern8Block_), 0);
    }
    animCounter8_++;
    if (animCounter8_ >= ANIM_PATTERN8) {
        animCounter8_ = 0;
    }
}

void fld::FieldData::nextAnimation24()
{
    void* data = getArchiveFile(pattern24_.getAddr(), animCounter24_);
    if (data != NULL) {
        g_VramTransferManager.transferToVram(0, data, g_VramTransferManager.getTexVramAddr(pattern24Block_), g_VramTransferManager.getTexVramSize(pattern24Block_), 0);
    }
    animCounter24_++;
    if (animCounter24_ >= ANIM_PATTERN24) {
        animCounter24_ = 0;
    }
}

void fld::FieldData::draw()
{
    if (flat_ == 0) {
        VecFx32 scale = { FX32_ONE, FX32_ONE, FX32_ONE };
        VecFx32 trans = { 0, 0, 0 };
        func_0201410c(&scale);
        func_020140e8((dss::Fix32Vector3*)&trans);
        func_020140bc();
    }
    if (getDisplayFrame() & 1) {
        setFieldCamera();
        drawSymbol();
        if (g_Global.getFieldType() == 2) {
            drawBlockLayer();
        } else if (g_Global.getFieldType() == 3) {
            drawBlockWater();
        } else {
            drawBlock();
        }
        if (pause_ == 0) {
            if (g_Global.getFieldType() == 3) {
                waveCounter_++;
                if (waveCounter_ >= 0x20) {
                    waveCounter_ = 0;
                }
            }
            if (frame_ % animWait8_ == 0) {
                nextAnimation8();
            }
            if ((frame_ + 1) % animWait24_ == 0) {
                nextAnimation24();
            }
            frame_++;
        }
    }
}

void fld::FieldData::setPosition(dss::Fix32Vector3& pos)
{
    position_ = pos;
    baseX_ = position_.vx.value / 16 / FX32_ONE;
    baseY_ = position_.vy.value / 16 / FX32_ONE;
    ofsX_.value = position_.vx.value % FX32_ONE;
    ofsY_.value = position_.vy.value % FX32_ONE;
}

int fld::FieldData::getAttr(int x, int y)
{
    return worldData_.getAttr(x, y);
}

dss::Fix32Vector3 fld::FieldData::getSymbolPosition(int index)
{
    dss::Fix32Vector3 pos;
    int count = symbolCount_;
    int i;
    for (i = 0; i < count; i++) {
        FieldSymbolData* data = &symbol_[i];
        if (data->uid_ == (index & 0xffff)) {
            pos.vx.value = data->x_ << 12;
            pos.vy.value = data->y_ << 12;
            pos.vz.value = 0;
            return pos;
        }
    }
    return pos;
}

void fld::FieldData::setPaletteRate(int map, dss::Fix32Vector3& rate)
{
    dss::memcpy(blockPalette_, blockPaletteOrg_, blockTexture_->getPlttSize());
    setPaletteRgbRate(3, rate);
    applyPaletteRgbRate(blockPalette_, blockTexture_->getPlttSize(), rate);
    g_VramTransferManager.transferToVram(1, blockPalette_, blockTexture_->getPlttAddr(), blockTexture_->getPlttSize(), 0);
    for (int i = 0; i < SYMBOL_TEXTURE_MAX; i++) {
        if (getFieldSymbolExist(map, i)) {
            MI_CpuCopyU8((void*)symbolTexture_[i]->getPlttData(), symbolPalette_[i], symbolTexture_[i]->getPlttSize());
            setPaletteRgbRate(3, rate);
            applyPaletteRgbRate(symbolPalette_[i], symbolTexture_[i]->getPlttSize(), rate);
            g_VramTransferManager.transferToVram(1, symbolPalette_[i], symbolTexture_[i]->getPlttAddr(), symbolTexture_[i]->getPlttSize(), 0);
        }
    }
}

void fld::FieldData::calcDrawPosition(int& x, int& y)
{
    dss::Fix32Vector3 pos = position_;
    int offset = offset_ + 0x20;
    int px = x;
    int py = y;
    if (px < offset + 0x100 && pos.vx.value / FX32_ONE > 0xf00 - offset) {
        px += 0x1000;
    }
    if (px > 0xf00 - offset && pos.vx.value / FX32_ONE < offset + 0x100) {
        px -= 0x1000;
    }
    if (py < offset + 0xc0 && pos.vy.value / FX32_ONE > 0xf40 - offset) {
        py += 0x1000;
    }
    if (py > 0xf40 - offset && pos.vy.value / FX32_ONE < offset + 0xc0) {
        py -= 0x1000;
    }
    x = px;
    y = py;
}

void fld::FieldData::setDispSymbol(int uid, int disp)
{
    for (int i = 0; i < SYMBOL_DRAW_MAX; i++) {
        int symbolUid = symbol_[i].uid_;
        if (symbolUid == uid) {
            symbolSprite_[i].enable_ = disp;
        }
    }
}

fld::FieldSymbolData* fld::FieldData::getSearchSymbolAttach(int left, int top, int right, int bottom, const dss::Fix32Vector3& pos)
{
    int px = pos.vx.value / FX32_ONE;
    int py = pos.vy.value / FX32_ONE;
    int count = symbolCount_;
    for (int i = 0; i < count; i++) {
        FieldSymbolData* data = &symbol_[i];
        int dx = px - data->x_;
        if (dx >= left && dx <= right) {
            int dy = py - data->y_;
            if (dy >= top && dy <= bottom) {
                if (!cmn::g_BasicMapLink.checkEraseSymbolNumber(data->uid_)) {
                    return &symbol_[i];
                }
            }
        }
    }
    return NULL;
}
