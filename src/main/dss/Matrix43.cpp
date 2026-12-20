#include "main/dss/Matrix43.hpp"
#include <nitro/fx/fx_trig.h>

ARM dss::Matrix43::Matrix43()
{
    MTX_Identity43_(this);
}

ARM void dss::Matrix43::setIdentity()
{
    MTX_Identity43_(this);
}

ARM dss::Matrix43& dss::Matrix43::operator=(const Matrix43& o)
{
    *(MtxFx43*)this = o;
    return *this;
}

ARM dss::Matrix43 dss::Matrix43::operator*(const Matrix43& o) const
{
    Matrix43 m;
    MTX_Concat43(this, &o, &m);
    return m;
}

ARM dss::Fix32Vector3 dss::Matrix43::operator*(const Fix32Vector3& v) const
{
    Fix32Vector3 r;
    MTX_MultVec43((const VecFx32*)&v, this, (VecFx32*)&r);
    return r;
}

ARM void dss::Matrix43::setRotX(short angle)
{
    MTX_RotX43_(this, FX_SinIdx((unsigned short)angle), FX_CosIdx((unsigned short)angle));
}

ARM void dss::Matrix43::setRotY(short angle)
{
    MTX_RotY43_(this, FX_SinIdx((unsigned short)angle), FX_CosIdx((unsigned short)angle));
}

ARM void dss::Matrix43::setRotZ(short angle)
{
    MTX_RotZ43_(this, FX_SinIdx((unsigned short)angle), FX_CosIdx((unsigned short)angle));
}
