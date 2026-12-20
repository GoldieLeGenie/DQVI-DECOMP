#include "ov004/fld/FieldStage.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/CLUTCode.hpp"
#include "main/leveldata/FieldAnaData.hpp"
#include "main/leveldata/FieldSymbol.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StoryStatus.hpp"
#include "ov004/fld/FieldVehicleManager.hpp"

#pragma thumb on

inline dq6::level::FieldSymbol* dq6::level::FieldSymbol::getRecord(int index)
{
    return (FieldSymbol*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int dq6::level::FieldSymbol::getArraySize()
{
    return binary_.record_;
}

inline unsigned short dq6::level::FieldSymbol::getUid()
{
    return uid;
}

inline dq6::level::CLUTCode* dq6::level::CLUTCode::getRecord(int index)
{
    return (CLUTCode*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dss::Fix32Vector3 fld::FieldData::getPosition()
{
    return position_;
}

inline int fld::FieldData::getOffset()
{
    return offset_;
}

fld::FieldStage::FieldStage()
{
}

fld::FieldStage::~FieldStage()
{
}

fld::FieldStage* fld::FieldStage::getSingleton()
{
    static FieldStage fieldStage;
    return &fieldStage;
}

void fld::FieldStage::initialize()
{
    map_ = g_Global.getFieldType();
    fieldData.setup(map_, status::g_StageInfo.getFieldChangeIndex());
    if (map_ == 0 || map_ == 4) {
        dss::Fix32Vector3 pos;
        for (int i = 0; i < ANA_MAX; i++) {
            switch (i) {
            case 0:
                ana_[i].setup(i, anaBuffer0_);
                break;
            case 1:
                ana_[i].setup(i, anaBuffer1_);
                break;
            default:
                ana_[i].setup(i, NULL);
                break;
            }
            ana_[i].textured_ = fieldData.flat_;
            ana_[i].texture_ = fieldData.blockTexture_;
            pos.vx.value = dq6::level::FieldAnaData::getRecord(i)->x << 12;
            pos.vy.value = dq6::level::FieldAnaData::getRecord(i)->y << 12;
            ana_[i].setPosition(pos);
        }
    }
    status::g_StageAttribute.setupField(g_Global.getFieldType(), g_Global.getFieldMapId());
    if (g_Global.getFieldType() != 3) {
        status::g_StageAttribute.setMapIcon(1);
    } else {
        status::g_StageAttribute.setMapIcon(0);
    }
}

void fld::FieldStage::terminate()
{
    fieldData.cleanup(map_);
    if (map_ == 0 || map_ == 4) {
        for (int i = 0; i < ANA_MAX; i++) {
            ana_[i].cleanup();
        }
    }
}

void fld::FieldStage::execute()
{
}

void fld::FieldStage::setUnderPosition(dss::Fix32Vector3& pos)
{
    for (int i = 0; i < ANA_MAX; i++) {
        ana_[i].setUnderPosition(pos);
    }
}

void fld::FieldStage::draw()
{
    fieldData.draw();
    FieldVehicleManager::getSingleton()->drawStage();
}

void fld::FieldStage::drawPlayer()
{
    fieldData.setPlayerCamera();
    FieldVehicleManager::getSingleton()->drawPlayer();
    if (map_ == 0) {
        for (int i = 0; i < ANA_MAX; i++) {
            if (!status::g_Story.isFieldChange(i + 1)) {
                ana_[i].draw();
            }
        }
    }
}

void fld::FieldStage::setPosition(dss::Fix32Vector3& pos)
{
    fieldData.setPosition(pos);
}

int fld::FieldStage::getAttr(int x, int y)
{
    return fieldData.getAttr(x, y);
}

dss::Fix32Vector3 fld::FieldStage::getSymbolPosition(int index)
{
    return fieldData.getSymbolPosition(index);
}

void fld::FieldStage::setFieldPaletteRate()
{
    dss::Fix32Vector3 rate;
    int index;
    switch (status::g_StageInfo.getTimeZone()) {
    case 1:
        index = 0xe;
        break;
    case 2:
        index = 1;
        break;
    case 3:
        index = 0xc;
        break;
    case 4:
        index = 0xd;
        break;
    default:
        index = 0;
        break;
    }
    dq6::level::CLUTCode* code = dq6::level::CLUTCode::getRecord(index);
    rate.vx.value = code->colorR;
    rate.vy.value = code->colorG;
    rate.vz.value = code->colorB;
    fieldData.setPaletteRate(g_Global.getFieldType(), rate);
}

dss::Vector2<int> fld::FieldStage::calcDrawPosition(dss::Fix32Vector3& pos)
{
    dss::Fix32Vector3 fieldPos = fieldData.getPosition();
    dss::Vector2<int> posXY;
    int ofs = fieldData.getOffset() + 0x20;
    posXY.vx = pos.vx.value / FX32_ONE;
    posXY.vy = pos.vy.value / FX32_ONE;
    if (posXY.vx < ofs + 0x100 && fieldPos.vx.value / FX32_ONE > 0xf00 - ofs) {
        posXY.vx += 0x1000;
    }
    if (posXY.vx > 0xf00 - ofs && fieldPos.vx.value / FX32_ONE < ofs + 0x100) {
        posXY.vx -= 0x1000;
    }
    if (posXY.vy < ofs + 0xc0 && fieldPos.vy.value / FX32_ONE > 0xf40 - ofs) {
        posXY.vy += 0x1000;
    }
    if (posXY.vy > 0xf40 - ofs && fieldPos.vy.value / FX32_ONE < ofs + 0xc0) {
        posXY.vy -= 0x1000;
    }
    return posXY;
}

void fld::FieldStage::setSymbolFlag(int uid)
{
    for (unsigned int i = 0; i < dq6::level::FieldSymbol::getArraySize(); i++) {
        if (uid == dq6::level::FieldSymbol::getRecord(i)->getUid()) {
            if (dq6::level::FieldSymbol::getRecord(i)->unknown0C == 0) {
                status::g_StageInfo.setSymbolFlag(i);
                return;
            }
            setSymbolFlag(dq6::level::FieldSymbol::getRecord(i)->unknown0C);
            return;
        }
    }
}

void fld::FieldStage::eraseSymbol(int uid)
{
    fieldData.setDispSymbol(uid, 0);
    cmn::g_BasicMapLink.changeLinkData(uid, 0, cmn::NOT_LINK_THIS_TOWN, 0, 0);
}
