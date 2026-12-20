#pragma ipa file
#pragma thumb on
#include "ov002/curling/CurlingLineDraw.hpp"
#include "main/dss/DssVectorDefault.hpp"
#include "main/object/DSSAObject.hpp"
#include "nitro/g3.hpp"

namespace curling {

void LineDraw::draw()
{
    if (!enable_) {
        return;
    }
    func_020140bc();
    func_020163e4();
    G3_PushMtx();
    G3_Translate(0, 0, 0);
    G3_Scale(scale_.vx.value, scale_.vy.value, scale_.vz.value);
    G3_MaterialColorDiffAmb(0x7fff, 0x4210, 1);
    G3_MaterialColorSpecEmi(0x4210, 0, 0);
    disableTexture();
    G3_PolygonAttr(0, 0, 0xc0, polygonID_, alpha_, 0x8000);
    G3_Begin(1);
    for (int i = 0; i < 4; i++) {
        G3_Color(0);
        G3_Vtx(vertex_.v[i].vx.value, vertex_.v[i].vy.value, vertex_.v[i].vz.value);
    }
    G3_End();
    G3_PopMtx(1);
}

void CurlingLineDraw::setup()
{
    dss::Fix32 scale;
    scale.value = 0x1000;
    line_.setScale(scale);
}

void CurlingLineDraw::setPoint(dss::Fix32Vector3& start, dss::Fix32Vector3& end)
{
    PolygonVertex vertex;
    dss::Fix32Vector3 unused;
    vertex.v[0].vx = start.vx;
    vertex.v[0].vy = start.vy;
    vertex.v[0].vz = start.vz;
    vertex.v[1].vx = start.vx;
    vertex.v[1].vy = start.vy;
    vertex.v[1].vz = start.vz;
    vertex.v[1].vy.value += 0x100;
    vertex.v[2].vx = end.vx;
    vertex.v[2].vy = end.vy;
    vertex.v[2].vz = end.vz;
    vertex.v[2].vy.value += 0x100;
    vertex.v[3].vx = end.vx;
    vertex.v[3].vy = end.vy;
    vertex.v[3].vz = end.vz;
    line_.setVertex(&vertex);
}

void CurlingLineDraw::draw()
{
    line_.draw();
}

}
