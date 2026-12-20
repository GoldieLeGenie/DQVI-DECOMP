#pragma ipa file
#include "ov004/fld/FieldCarrierDraw.hpp"
#include "main/dss/DssVectorDefault.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/leveldata/CharaData.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "nitro/fx.hpp"
#include "nitro/g3.hpp"

#pragma thumb on

inline dq6::level::CharaData* dq6::level::CharaData::getRecord(int index)
{
    return (CharaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

fld::SpriteVehicleCharacter::SpriteVehicleCharacter()
{
}

fld::SpriteVehicleCharacter::~SpriteVehicleCharacter()
{
}

void fld::SpriteVehicleCharacter::setup(int chara, int frameNum, int pingPongNum)
{
    char path[0x80];
    dq6::level::CharaData* data = dq6::level::CharaData::getRecord(dq6::level::g_LevelDataUtility.getCharaParamIndex(chara));
    dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.pack", chara);
    SpriteCharacter::setup(path, data->width, data->height, 0);
    if (frameNum != 0) {
        frameNum_ = frameNum;
    }
    if (pingPongNum != 0) {
        pingPongNum_ = pingPongNum;
    }
}

void fld::SpriteVehicleCharacter::drawFlat()
{
    if (isDisplayEnable() == 0 || !(getDisplayFrame() & 1)) {
        return;
    }
    dss::Vector2<dss::Fix16> leftTop;
    dss::Vector2<dss::Fix16> rightTop;
    dss::Vector2<dss::Fix16> rightBottom;
    dss::Vector2<dss::Fix16> leftBottom;
    dss::Vector2<dss::Fix32> texLeftTop(0L, 0L);
    dss::Vector2<dss::Fix32> texRightTop(0L, 0L);
    dss::Vector2<dss::Fix32> texRightBottom(0L, 0L);
    dss::Vector2<dss::Fix32> texLeftBottom(0L, 0L);
    int frame = getFrame();
    setTexCoord(frame * frameWidth_, 0, (frame + 1) * frameWidth_, frameHeight_);
    shownTexture_->applyTexImageParam();
    shownTexture_->applyPlttBase();
    G3_TexImageParam(shownTexture_->texFormat_, GX_TEXGEN_TEXCOORD, shownTexture_->sizeS_, shownTexture_->sizeT_, GX_TEXREPEAT_NONE,
                     GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_TRNS, shownTexture_->getTexAddr());
    G3_PolygonAttr(0, 0, 0xc0, 0, 31, 0);
    rightTop.vx.value = frameWidth_ << 8;
    rightBottom.vx.value = frameWidth_ << 8;
    rightBottom.vy.value = frameHeight_ << 8;
    leftBottom.vy.value = frameHeight_ << 8;
    texRightTop.vx.value = frameWidth_ << 12;
    texRightBottom.vx.value = frameWidth_ << 12;
    texRightBottom.vy.value = frameHeight_ << 12;
    texLeftBottom.vy.value = frameHeight_ << 12;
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
    const dss::Vector2<dss::Fix32>& pos = position_;
    G3_Translate(pos.vx.value / 16, pos.vy.value / 16, -0x80);
    G3_Begin(GX_BEGIN_QUADS);
    G3_Color(0x7fff);
    for (int i = 0; i < 4; i++) {
        G3_TexCoord(texCoord.v[i].vx.value, texCoord.v[i].vy.value);
        G3_Vtx(vertex.v[i].vx.value, vertex.v[i].vy.value, 0);
    }
    G3_End();
    G3_PopMtx(1);
}
