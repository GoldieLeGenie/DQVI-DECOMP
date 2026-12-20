#pragma ipa file
#pragma thumb on
#include "ov002/curling/CurlingSlingDraw.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/dss/DssVectorDefault.hpp"

inline PolygonQuadVertex::PolygonQuadVertex(const dss::Vector3<dss::Fix16>& v0, const dss::Vector3<dss::Fix16>& v1,
                                            const dss::Vector3<dss::Fix16>& v2, const dss::Vector3<dss::Fix16>& v3)
{
    v[0] = v0;
    v[1] = v1;
    v[2] = v2;
    v[3] = v3;
}

inline BillboardQuadTexCoord::BillboardQuadTexCoord(const dss::Vector2<dss::Fix32>& v0, const dss::Vector2<dss::Fix32>& v1,
                                                      const dss::Vector2<dss::Fix32>& v2, const dss::Vector2<dss::Fix32>& v3)
{
    v[0] = v0;
    v[1] = v1;
    v[2] = v2;
    v[3] = v3;
}

static dss::Vector3<dss::Fix16> s_vertexLeftTop(-1.0f, -0.0f, 0.5f);
static dss::Vector3<dss::Fix16> s_vertexRightTop(1.0f, -0.0f, 0.5f);
static dss::Vector3<dss::Fix16> s_vertexRightBottom(1.0f, -0.0f, -0.5f);
static dss::Vector3<dss::Fix16> s_vertexLeftBottom(-1.0f, -0.0f, -0.5f);
static dss::Vector2<dss::Fix32> s_texCoordLeftTop(0L, 0L);
static dss::Vector2<dss::Fix32> s_texCoordRightTop(64L, 0L);
static dss::Vector2<dss::Fix32> s_texCoordRightBottom(64L, 32L);
static dss::Vector2<dss::Fix32> s_texCoordLeftBottom(0L, 32L);
static PolygonQuadVertex s_vertex(s_vertexLeftTop, s_vertexRightTop, s_vertexRightBottom, s_vertexLeftBottom);
static BillboardQuadTexCoord s_texCoord(s_texCoordLeftBottom, s_texCoordRightBottom, s_texCoordRightTop, s_texCoordLeftTop);
static dss::Fix32 s_polygonScale(0x1000);
static dss::Fix32 s_scale(0x333);
float curling::CurlingSlingDraw::DEFAULT_RATE = 1.0f;

namespace curling {

void CurlingSlingDraw::setup()
{
    data_.setup("data/minigame/curling/sling.tex", 0, 0);
    texture_ = (TextureObject*)data_.getAddr();
    texture_->loadToVram(1);
    polygon_.setScale(dss::Fix32(s_polygonScale));
    scale_ = s_scale;
    dss::Fix32Vector3 pos(0, 0, 0);
    pos.vy.value = 0x100;
    pos.vz = pos.vz + scale_;
    polygon_.setPosition(pos);
    polygon_.setVertex(&s_vertex);
    polygon_.setTexCoord(&s_texCoord);
    polygon_.texture_ = texture_;
}

void CurlingSlingDraw::cleanup()
{
    texture_->freeVram();
    data_.cleanup();
}

void CurlingSlingDraw::draw()
{
    polygon_.draw();
}

}
