#include "ov004/fld/FieldStage.hpp"
#include "main/dss/DisplayManager.hpp"
#include "nitro/fx.hpp"
#include "nitro/g3.hpp"

#pragma thumb on

// how far from the hole it is still drawn
static int s_drawRangeX = 0x100000;
static int s_drawRangeY = 0xc0000;

static dss::Fix32 s_underRate(0x400);

inline LZDataObject::LZDataObject()
{
}

fld::FieldAnaObject::FieldAnaObject()
    : blockX_(0), blockY_(0), ofsX_(0L), ofsY_(0L), underX_(0L), underY_(0L)
{
}

fld::FieldAnaObject::~FieldAnaObject()
{
}

void fld::FieldAnaObject::setup(int index, void* buffer)
{
    load(index, buffer);
    underX_.value = 0;
    underY_.value = 0;
    loaded_ = 1;
}

void fld::FieldAnaObject::load(int index, void* buffer)
{
    char path[0x80];
    dss::sprintf_s(path, sizeof(path), "data/field/stage/bin/underworld%d.bin.lz", index);
    data_.setup(path, 1, 1);
    buffer_ = buffer;
    if (buffer == NULL) {
        map_.setup(data_.getAddr());
    } else {
        void* addr = data_.getAddr();
        dss::memcpy(buffer_, addr, data_.getSize());
        data_.cleanup();
        map_.setup(buffer_);
    }
}

void fld::FieldAnaObject::cleanup()
{
    if (loaded_ && buffer_ == NULL) {
        data_.cleanup();
    }
}

void fld::FieldAnaObject::drawBlock()
{
    G3_PushMtx();
    G3_TexImageParam(texture_->texFormat_, GX_TEXGEN_TEXCOORD, texture_->sizeS_, texture_->sizeT_, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_TRNS, 0);
    G3_PolygonAttr(0, 0, 0xc0, 0, 30, 0);
    texture_->applyTexImageParam();
    texture_->applyPlttBase();
    int ix;
    int x = blockX_ << 4;
    int y = blockY_ << 4;
    int i = 0;
    int j = 0;
    do {
        do {
            ix = i << 4;
            CNK_TEX* data = &map_.m_tex[map_.getWorldNo(i, j)];
            unsigned char* uv = map_.getUV(i, j);
            texture_->getTexAddr();
            unsigned short no = data->no;
            int u = (no & 0xf) << 4;
            int v = (no / 16) * 16;
            if (textured_) {
                draw2DField(x + ix, y, u, v, uv);
            } else {
                draw2DFieldColor(x + ix, y, u, v, uv);
            }
            i++;
        } while (i < 16);
        j++;
        i = 0;
        y += 16;
    } while (j < 12);
    G3_PopMtx(1);
}

void fld::FieldAnaObject::draw2DField(int x, int y, int u, int v, unsigned char* uv)
{
    G3_Identity();
    G3_Translate(underX_.value + (ofsX_.value + ((short)x << 12)), underY_.value + (ofsY_.value + ((short)y << 12)), -(1024 << 12));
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

void fld::FieldAnaObject::draw2DFieldColor(int x, int y, int u, int v, unsigned char* uv)
{
    G3_PushMtx();
    G3_Translate(x << 8, y << 8, 0x4000);
    G3_Begin(1);
    G3_Color(0x7fff);
    G3_TexCoord((u + uv[0]) << 12, (v + uv[1]) << 12);
    G3_Vtx(0, 0, 0);
    G3_TexCoord((u + uv[2]) << 12, (v + uv[3]) << 12);
    G3_Vtx(0, 0x1000, 0);
    G3_TexCoord((u + uv[4]) << 12, (v + uv[5]) << 12);
    G3_Vtx(0x1000, 0x1000, 0);
    G3_TexCoord((u + uv[6]) << 12, (v + uv[7]) << 12);
    G3_Vtx(0x1000, 0, 0);
    G3_End();
    G3_PopMtx(1);
}

void fld::FieldAnaObject::draw()
{
    if ((getDisplayFrame() & 1) && loaded_) {
        int dx = pos_.vx.value - position_.vx.value;
        if (dx <= s_drawRangeX && dx >= -s_drawRangeX) {
            int dy = pos_.vy.value - position_.vy.value;
            if (dy <= s_drawRangeY && dy >= -s_drawRangeY) {
                drawBlock();
            }
        }
    }
}

void fld::FieldAnaObject::setPosition(dss::Fix32Vector3& pos)
{
    dss::Fix32Vector3 block;
    position_ = pos;
    block = pos;
    block.vx -= dss::Fix32(0x80L);
    block.vy -= dss::Fix32(0x60L);
    blockX_ = block.vx.value / 16 / FX32_ONE;
    blockY_ = block.vy.value / 16 / FX32_ONE;
    ofsX_.value = block.vx.value % FX32_ONE;
    ofsY_.value = block.vy.value % FX32_ONE;
}

void fld::FieldAnaObject::setUnderPosition(dss::Fix32Vector3& pos)
{
    pos_ = pos;
    underX_.value = FX_Mul(-(position_.vx.value - pos.vx.value), s_underRate.value);
    underY_.value = FX_Mul(-(position_.vy.value - pos.vy.value), s_underRate.value);
}
