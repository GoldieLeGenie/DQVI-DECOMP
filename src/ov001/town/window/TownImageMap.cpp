#pragma ipa file
#include "ov001/town/TownImageMap.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/data/FileLoader.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/MapCamera.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/window/MapPoint.hpp"

inline dq6::level::MapCamera* dq6::level::MapCamera::getRecord(int index)
{
    return (MapCamera*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline int Global::getMapNameId()
{
    return nextMapNameId;
}

inline int Global::getPrevMapNameId()
{
    return prevMapNameId;
}

inline int Global::getNowAreaNo()
{
    return areaNo_;
}

inline void status::StageInfo::setOverviewTempPosition(dss::Fix32Vector3& pos)
{
    overviewTempPosition_ = pos;
}

// the area whose map is shown: DQ VI areas 2, 3 and 11 use the maps of 0x14, 0x15 and 0x16
static inline int getMapArea()
{
    int area = g_Global.getNowAreaNo();
    if (area == 2) {
        area = 0x14;
    } else if (area == 3) {
        area = 0x15;
    } else if (area == 11) {
        area = 0x16;
    }
    return area;
}

THUMB twn::TownImageMap::TownImageMap()
{
    isEnable_ = false;
    frame_ = 0;
    map2d_ = 0;
}

THUMB twn::TownImageMap::~TownImageMap()
{
}

THUMB twn::TownImageMap* twn::TownImageMap::getSingleton()
{
    static TownImageMap m_singleton;
    return &m_singleton;
}

THUMB void twn::TownImageMap::setup()
{
    checkData();
    map2d_ = 0;
    if (isEnable_) {
        black_.setSize(0x100, 0xc0);
        black_.setAlpha(0);
        black_.setSubScreen();
        black_.setColor(0, 0, 0);
        black_.setPolygonID(0x3f);
        map_.loadFile(fileName_, 1);
        map_.setSubScreen();
        map_.setAlpha(0);
        map_.setPolygonID(0x3f);
        map_.sprite_.color0Opaque_ = 1;
        point_.loadFile("data/field/2d/point_s.tex", 0);
        point_.setSubScreen();
        point_.setAlpha(0);
        point_.setPolygonID(0x3d);
        point_.setDepth(0x18);
        point_.setTexCoords(0, 0, 0x10, 0x10);
        point_.setSize(0x10, 0x10);
    }
}

THUMB void twn::TownImageMap::cleanup()
{
    if (isEnable_) {
        map_.unload();
        point_.unload();
    }
    isEnable_ = false;
}

THUMB void twn::TownImageMap::execute()
{
    if (isEnable_) {
        switch (map2d_) {
        case 0:
            frame_ = 0;
            break;
        case 1:
            gMapPointsShown = true;
            gMapPointsKeepOutside = 0;
            calcTargetPos();
            map_.setEnabled(true);
            if (frame_ >= 2) {
                point_.setEnabled(true);
                getTargetPos();
            }
            frame_++;
            if (frame_ == 0x1f) {
                map2d_ = 2;
            }
            map_.setAlpha(frame_);
            point_.setAlpha(frame_);
            break;
        case 3:
            frame_--;
            map_.setAlpha(frame_);
            point_.setAlpha(frame_);
            if (frame_ <= 0) {
                gMapPointsShown = false;
                gMapPointsKeepOutside = 0;
                map_.setEnabled(false);
                cleanup();
                map2d_ = 0;
                black_.setAlpha(0);
            }
            break;
        case 5:
            frame_--;
            black_.setAlpha(0x1f - frame_);
            if (frame_ <= 0) {
                gMapPointsShown = false;
                gMapPointsKeepOutside = 0;
                map_.setEnabled(false);
                cleanup();
                map2d_ = 0;
                map_.setAlpha(0);
                point_.setAlpha(0);
            }
            break;
        }
        int x = targetPos_.vx;
        int y = targetPos_.vy;
        if (x > 0xf0) {
            x = 0xf0;
        }
        if (y > 0xc0) {
            y = 0xc0;
        }
        if (y < 0x10 && y > 0) {
            y = 0x10;
        }
        point_.setPosition(x, y - 0x10);
    }
}

THUMB void twn::TownImageMap::exitFloor()
{
    if (g_Global.isNextPart(11)) {
        return;
    }
    int index = dq6::level::g_LevelDataUtility.getOverviewFloor(g_Global.getPrevMapNameId());
    if (index >= 0) {
        dss::Fix32Vector3& pos = TownPlayerManager::getSingleton().getPosition();
        status::g_StageInfo.setOverviewTempPosition(pos);
    }
}

THUMB void twn::TownImageMap::checkData()
{
    if (status::g_StageAttribute.isMapIcon()) {
        int index = dq6::level::g_LevelDataUtility.getOverviewArea(getMapArea());
        if (index < 0) {
            dss::sprintf_s(fileName_, 0x80, "data/map2d/m01dout_map1.tex");
            isEnable_ = true;
            return;
        }
        dss::sprintf_s(fileName_, 0x80, "data/map2d/%s.tex", dq6::level::MapCamera::getRecord(index)->fileNo);
        if (dss::g_File.isExist(fileName_, dss::File::Switching)) {
            isEnable_ = true;
        } else {
            isEnable_ = false;
        }
    } else {
        isEnable_ = false;
    }
}

THUMB void twn::TownImageMap::draw()
{
    if (isEnable_) {
        setupOrtho2D();
        map_.draw();
        point_.draw();
        setupOrtho2DFine();
        black_.draw();
        camera_.applyCamera();
    }
}

THUMB int twn::TownImageMap::open()
{
    setup();
    if (!isEnable_) {
        return 0;
    }
    camera_.applyCamera();
    setupOrtho2D();
    map2d_ = 1;
    return 1;
}

THUMB void twn::TownImageMap::close()
{
    map2d_ = 3;
}

THUMB void twn::TownImageMap::closeBlack()
{
    map2d_ = 5;
}

THUMB bool twn::TownImageMap::isOpen()
{
    return map2d_ == 2;
}

THUMB bool twn::TownImageMap::isClose()
{
    return map2d_ == 0;
}

THUMB void twn::TownImageMap::calcTargetPos()
{
    dss::Fix32Vector3 pos;
    int index = dq6::level::g_LevelDataUtility.getOverviewFloor(g_Global.getMapNameId());
    if (index >= 0) {
        pos = TownPlayerManager::getSingleton().getPosition();
    } else {
        pos = dss::Fix32Vector3(status::g_StageInfo.overviewTempPosition_);
    }
    setProjectedPointPos(2, pos);
}

THUMB void twn::TownImageMap::getTargetPos()
{
    targetPos_ = *getProjectedPointScreenPos(2);
}

THUMB void twn::TownImageMap::setOverview()
{
    dss::Fix32Vector3 target(0, 0, 0);
    dss::Fix32Vector3 angleFx;
    dss::Fix32 distance(0L);
    dss::Vector3<short> angle;
    dss::Fix32Vector3 pos;
    camera_ = TownCamera::getSingleton()->camera_.m_camera0;
    camera_.setTarget(target);
    int index = dq6::level::g_LevelDataUtility.getOverviewArea(getMapArea());
    if (index >= 0) {
        angleFx.vx = dq6::level::MapCamera::getRecord(index)->angleX;
        angleFx.vy = dq6::level::MapCamera::getRecord(index)->angleY;
        angleFx.vz = dq6::level::MapCamera::getRecord(index)->angleZ;
        distance = dq6::level::MapCamera::getRecord(index)->distance;
        pos.vx = dq6::level::MapCamera::getRecord(index)->x;
        pos.vy = dq6::level::MapCamera::getRecord(index)->y;
        pos.vz = dq6::level::MapCamera::getRecord(index)->z;
    } else {
        // DQ VI: no overview camera for this area, the default one
        angleFx.vx = -0x25000;
        angleFx.vy = -0xb333;
        angleFx.vz = 0;
        distance = 0x118cd;
        pos.vx = 0x1733;
        pos.vy = 0x1000;
        pos.vz = 0x270a;
    }
    angle.vx = angleFx.vx.value * 0xb6 / 0x1000;
    angle.vy = angleFx.vy.value * 0xb6 / 0x1000;
    angle.vz = angleFx.vz.value * 0xb6 / 0x1000;
    camera_.setTarget(pos);
    camera_.setAngle(angle);
    camera_.setDistance(distance);
}

THUMB int twn::TownImageMap::isEnable()
{
    return isEnable_;
}
