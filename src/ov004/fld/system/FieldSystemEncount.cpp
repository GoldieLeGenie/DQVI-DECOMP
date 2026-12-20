#include "ov004/fld/FieldSystem.hpp"
#include "main/btl/Encount.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/Global.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StoryStatus.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldPlayerUtility.hpp"

#pragma thumb on

static bool isRange(int value, int min, int max);

fld::FieldSystemEncount::FieldSystemEncount()
{
}

fld::FieldSystemEncount::~FieldSystemEncount()
{
}

void fld::FieldSystemEncount::initialize()
{
    int chapter = status::g_Story.chapter_;
    btl::Encount::getSingleton()->setupField(chapter, status::g_StageInfo.getTimeZone());
}

void fld::FieldSystemEncount::terminate()
{
}

void fld::FieldSystemEncount::execute()
{
    dss::Fix32Vector3 pos = FieldPlayerManager::getSingleton().getPosition();
    pos += g_FieldPlayerUtility.getCollOffset();
    int tx = pos.vx.value / 0x100000;
    int ty = pos.vy.value / 0x100000;
    dss::clamp<int>(tx - 4, 0, 3);
    dss::clamp<int>(ty - 4, 0, 3);
    int land = FieldPlayerManager::getSingleton().getLandType();
    int fieldType = g_Global.getFieldType();
    status::g_StageAttribute.setBtlMapNameOnField(fieldType, land);
    if (g_Global.getFieldType() == 1) {
        bool inside = false;
        if (isRange(pos.vx.value / 0x1000, 0x18f, 0x252) && isRange(pos.vy.value / 0x1000, 0x886, 0x898)) {
            inside = true;
        }
        if (isRange(pos.vx.value / 0x1000, 0x153, 0x25c) && isRange(pos.vy.value / 0x1000, 0x898, 0x936)) {
            inside = true;
        }
        if (isRange(pos.vx.value / 0x1000, 0x141, 0x1ef) && isRange(pos.vy.value / 0x1000, 0x936, 0x9d0)) {
            inside = true;
        }
        if (inside) {
            if (land == 6) {
                status::g_StageAttribute.setBtlMapNameOnField(fieldType, 9);
            } else if (land == 7) {
                status::g_StageAttribute.setBtlMapNameOnField(fieldType, 10);
            } else {
                status::g_StageAttribute.setBtlMapNameOnField(fieldType, 9);
            }
        }
    }
    btl::Encount::getSingleton()->setBlock(g_Global.getFieldType(), land, tx, ty);
}

static bool isRange(int value, int min, int max)
{
    if (value >= min && value <= max) {
        return true;
    }
    return false;
}

void fld::FieldSystemEncount::draw()
{
}
