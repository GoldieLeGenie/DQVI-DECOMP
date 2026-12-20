#include "ov004/fld/FieldImageMap.hpp"
#include "main/data/FileLoader.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/GameFlag.hpp"

#pragma thumb on

fld::FieldLargeMapPatch::FieldLargeMapPatch()
{
}

fld::FieldLargeMapPatch::~FieldLargeMapPatch()
{
}

void fld::FieldLargeMapPatch::setup(int flag, int x, int y, int width, int height, const char* name)
{
    enable_ = 1;
    flag_ = flag;
    x_ = x;
    y_ = y;
    width_ = width;
    height_ = height;
    dss::sprintf_s(path_, sizeof(path_), "data/field/large/%s.bin", name);
}

void fld::FieldLargeMapPatch::cleanup()
{
    enable_ = 0;
}

bool fld::FieldLargeMapPatch::isEnable()
{
    if (enable_ == 0) {
        return false;
    }
    if (g_AreaFlag.check(flag_) != false) {
        return true;
    } else {
        return false;
    }
}

int fld::FieldLargeMapPatch::load(int x, int y, void* buffer)
{
    int index = 0;
    for (int i = x_; i < x_ + width_; i++) {
        for (int j = y_; j < y_ + height_; j++) {
            if (i == x && j == y) {
                dss::g_File.readOffset_ = index << 10;
                dss::g_File.loadToBuffer(path_, buffer, 0);
                return 1;
            }
            index++;
        }
    }
    return 0;
}
