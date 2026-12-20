#include "main/object/ModelObject.hpp"
#include "main/object/DSSAObject.hpp"
#include "nnsys/g3d.hpp"

ARM void ModelObjectBase::setupModel(ModelFile* member)
{
    member_ = member;
    NNSG3dResMdlSet* mdlSet = func_02016ccc(member->getModelFile());
    func_02014130(0, 0x93d, -0x93d, -0x93d);
    func_02014130(1, -0x93d, 0x93d, 0x93d);
    func_02014130(2, 0x93d, -0x93d, -0x93d);
    func_02014130(3, -0x93d, 0x93d, 0x93d);
    func_02014160(0, 0x7fff);
    func_02014160(1, 0x294a);
    func_02014160(2, 0x10);
    func_02014160(3, 0x210);
    func_02014170(0x2954, 0x18c6, 0);
    func_02014190(0x20a, 0x38c6, 0);
    func_020141b0(0xf, 0, 2, 0, 0x1c, 0x800);
    count_ = mdlSet->dict.numEntry;
    for (int i = 0; i < count_; i++) {
        NNSG3dResMdl* mdl = NNS_G3dGetMdlByIdx(func_02016ccc(member->getModelFile()), i);
        func_02013858(&renderObj_[i], mdl);
        func_02016954(mdl, 1, 0x40);
        func_02016954(mdl, 1, 0x80);
        func_02016954(mdl, 1, 0x200);
        func_02016954(mdl, 1, 0x400);
        func_020169c0(mdl, 1, 0xf);
        func_020169c0(mdl, 1, 0x30);
        func_020169c0(mdl, 1, 0xc0);
        func_020169c0(mdl, 1, 0x3f000000);
        func_020169c0(mdl, 1, 0x1f0000);
    }
    ModelObjectBase::vf00();
}

ARM void ModelObjectBase::vf00()
{
    m_scl.setFix32(1, 1, 1);
    m_pos.setFix32(0, 0, 0);
    m_rgb.setFix32(0, 0, 0);
    m_matrix.setIdentity();
}

ARM void ModelObjectBase::vf04()
{
}

ARM void ModelObjectBase::draw()
{
    for (int i = 0; i < count_; i++) {
        func_0201410c((VecFx32*)&m_scl);
        func_020140e8(&m_pos);
        func_0200f888(&m_matrix, &data_020a67a0.prmBaseRot);
        data_020a67a0.flag &= ~0xa4;
        func_020140bc();
        G3d_Render(&renderObj_[i]);
    }
    func_020140bc();
    func_020163e4();
}

ARM void ModelObjectBase::setLightColor(int light, unsigned short color)
{
    switch (light) {
    case 0:
        func_02014160(0, color);
        break;
    case 1:
        func_02014160(1, color);
        break;
    case 2:
        func_02014160(2, color);
        break;
    case 3:
        func_02014160(3, color);
        break;
    }
}

ARM void ModelObjectBase::setLightVector(int light, dss::Vector3<dss::Fix16> vector)
{
    switch (light) {
    case 0:
        func_02014130(0, vector.vx.value, vector.vy.value, vector.vz.value);
        break;
    case 1:
        func_02014130(1, vector.vx.value, vector.vy.value, vector.vz.value);
        break;
    case 2:
        func_02014130(2, vector.vx.value, vector.vy.value, vector.vz.value);
        break;
    case 3:
        func_02014130(3, vector.vx.value, vector.vy.value, vector.vz.value);
        break;
    }
}

ARM void ModelObjectBase::addAnimation(NNSG3dAnmObj* obj)
{
    func_0201393c(renderObj_, obj);
}

ARM void ModelObjectBase::removeAnimation(NNSG3dAnmObj* obj)
{
    func_020139d4(renderObj_, obj);
}

ARM void ModelObjectBase::setModelScale(dss::Fix32Vector3 scale)
{
    m_scl = scale;
}

ARM void ModelObjectBase::setModelPosition(dss::Fix32Vector3 position)
{
    m_pos = position;
}

ARM void ModelObjectBase::setModelRotation(dss::Vector3<short> rotation)
{
    dss::Matrix43 rotX;
    dss::Matrix43 rotY;
    dss::Matrix43 rotZ;
    m_rot = rotation;
    rotX.setRotX(m_rot.vx);
    rotY.setRotY(m_rot.vy);
    rotZ.setRotZ(m_rot.vz);
    m_matrix = rotX * rotY * rotZ;
}

THUMB void ModelObjectBase::cleanup(int flag)
{
}
