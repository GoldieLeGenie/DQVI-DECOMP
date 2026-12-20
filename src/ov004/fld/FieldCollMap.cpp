#include "ov004/fld/FieldCollMapManager.hpp"

#pragma thumb on

fld::FieldCollMap::FieldCollMap()
{
    type_ = 0;
    header_ = 0;
    bits_ = 0;
    blockW_ = 16;
    blockH_ = 16;
}

void fld::FieldCollMap::setup(int type, int fieldType, char* name)
{
    char path[0x80];
    type_ = type;
    fieldType_ = fieldType;
    dss::sprintf_s(path, sizeof(path), "data/FIELD/COLLMAP/%s.bin", name);
    data_.setup(path, 1, 0);
    header_ = (Header*)data_.getAddr();
    bits_ = (char*)header_ + 8;
}

bool fld::FieldCollMap::isEnable(int x, int y)
{
    bool ret = false;
    int mask = 0x80;
    int index = x + y * header_->width_;
    if (bits_[index / 8] & (mask >> (index % 8))) {
        ret = true;
    }
    return ret;
}

void fld::FieldCollMap::setEnable(int x, int y, int flag)
{
    int index = x + y * header_->width_;
    int byte = index / 8;
    int bit = index % 8;
    if (flag == true) {
        bits_[byte] |= (0x80 >> bit);
    } else {
        bits_[byte] &= ~(0x80 >> bit);
    }
}

void fld::FieldCollMap::cleanup()
{
    type_ = 0;
    header_ = 0;
    bits_ = 0;
    data_.cleanup();
}

void fld::FieldCollMap::reload(int type, int fieldType, char* name)
{
    char path[0x80];
    type_ = type;
    fieldType_ = fieldType;
    dss::sprintf_s(path, sizeof(path), "data/FIELD/COLLMAP/%s.bin", name);
    data_.reload(path, 1);
    header_ = (Header*)data_.getAddr();
    bits_ = (char*)header_ + 8;
}
