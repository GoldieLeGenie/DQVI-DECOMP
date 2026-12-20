#pragma ipa file
#include "ov000/btl/BattleMonsterMask.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "main/btl/MonsterData.hpp"
#include "main/window/MapPoint.hpp"
#include "main/dss/RenderObject.hpp"

namespace dss {
    template <> int abs<int>(int a);       // emitted by ScreenEffectTravelDoor (main)
}

#pragma thumb on

inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index) { return monsters_[index]; }

namespace btl {
    static dss::Fix32 scale(1.0f);
}

int btl::BattleMonsterMask::monsterRectTemp[MONSTER_MAX];

btl::BattleMonsterMask::BattleMonsterMask() : select_(-1), marginX_(8), marginY_(8)
{
}

btl::BattleMonsterMask::~BattleMonsterMask()
{
}

btl::BattleMonsterMask* btl::BattleMonsterMask::getSingleton()
{
    static BattleMonsterMask battleMonsterMask;
    return &battleMonsterMask;
}

void btl::BattleMonsterMask::initialize()
{
    sprite_.screens_ = 3;
    sprite_.setPolygonID(0x3e);
    sprite_.depth_ = 0;
    sprite_.setAlpha(10);
    sprite_.setPosition(0, 0);
    sprite_.setSize(0x80, 0x80);
    sprite_.enable_ = 0;
    sprite_.setColor(0, 0, 0);
    mask_[0].loadFile("data/mask/en02.tex", 0);
    mask_[0].setAlpha(1);
    mask_[1].loadFile("data/mask/en01.tex", 0);
    mask_[1].setAlpha(1);
    for (int i = 0; i < MASK_MAX; i++) {
        mask_[i].setBothScreens();
        mask_[i].setPolygonID(0x3e);
        mask_[i].setDepth(0);
        mask_[i].setPosition(0, 0);
        mask_[i].setEnabled(0);
    }
    gMapPointsShown = 1;
    gMapPointsKeepOutside = 1;
}

void btl::BattleMonsterMask::setup()
{
    select_ = -1;
    int count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        if (status::g_Monster.getMonsterStatus(i).haveStatusInfo_.drawCtrlId_ != -1) {
            calcTargetPos(i);
        }
    }
}

void btl::BattleMonsterMask::terminate()
{
    for (int i = 0; i < MASK_MAX; i++) {
        mask_[i].unload();
    }
    gMapPointsShown = 0;
    gMapPointsKeepOutside = 0;
}

void btl::BattleMonsterMask::execute()
{
}

void btl::BattleMonsterMask::select(int groupId)
{
    select_ = groupId;
}

void btl::BattleMonsterMask::draw()
{
    if (select_ < 0) {
        sprite_.enable_ = 0;
        for (int i = 0; i < MASK_MAX; i++) {
            mask_[i].setEnabled(0);
        }
        return;
    }
    sprite_.enable_ = 1;
    for (int i = 0; i < MASK_MAX; i++) {
        mask_[i].setEnabled(1);
    }
    int count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        if (status::g_Monster.getMonsterStatus(i).isBattleEnable() && select_ == status::g_Monster.getMonsterGroup(i)) {
            targetPos[i] = getTargetPos(i);
        }
    }
    setupOrtho2DFine();
    for (int j = 0; j < MASK_MAX; j++) {
        for (int i = 0; i < MONSTER_MAX; i++) {
            if (select_ == status::g_Monster.getMonsterGroup(i) && status::g_Monster.getMonsterStatus(i).isBattleEnable()) {
                mask_[j].setPosition(targetPos[i].vx / 2, targetPos[i].vy * 2 / 3);
                mask_[j].setRotation(0);
                mask_[j].draw();
            }
        }
    }
    sprite_.draw();
}

void btl::BattleMonsterMask::calcTargetPos(int actorindex)
{
    dss::Fix32 x;
    dss::Fix32 y;
    dss::Fix32Vector3 pos;
    int index = status::g_Monster.getMonsterStatus(actorindex).haveStatusInfo_.drawCtrlId_;
    dss::Fix32Vector3* position = BattleMonsterDraw2::getSingleton().getMonster(index).monsterDraw_.getPosition();
    pos = dss::Fix32Vector3(*position);
    setProjectedPointPos(index, pos);
}

dss::Vector2<int> btl::BattleMonsterMask::getTargetPos(int actorindex)
{
    dss::Vector2<int> screen;
    int width;
    int maskHeight;
    int monster;
    int height;
    int maskWidth;
    if (status::g_Monster.getMonsterStatus(actorindex).haveStatusInfo_.isMosyasExec()) {
        monster = status::g_Monster.getMonsterStatus(actorindex).mosyasMonsterIndex_;
    }
    else {
        monster = status::g_Monster.getMonsterIndex(actorindex);
    }
    width = dss::abs<int>(getMonsterTaiWidth(MonsterAtTaiData, monster));
    height = dss::abs<int>(getMonsterTaiHeight(MonsterAtTaiData, monster));
    screen = *getProjectedPointScreenPos(status::g_Monster.getMonsterStatus(actorindex).haveStatusInfo_.drawCtrlId_);
    status::MonsterStatus& status = status::g_Monster.getMonsterStatus(actorindex);
    screen.vx = BattleMonsterDraw2::getSingleton().getMonsterPositionGround(status.haveStatusInfo_.drawCtrlId_) + 0x80;
    maskWidth = height + marginX_;
    maskHeight = width + marginY_;
    screen.vy += marginY_ / 2;
    maskWidth /= 2;
    screen.vx -= maskWidth;
    screen.vy -= maskHeight;
    screen.vy -= getMonsterTaiOffset(MonsterAtTaiData, monster);
    for (int i = 0; i < MASK_MAX; i++) {
        mask_[i].setSize(maskWidth, maskHeight * 2 / 3);
    }
    return screen;
}

int* btl::BattleMonsterMask::getMonsterTouchRect(int actorindex)
{
    int monster;
    if (status::g_Monster.getMonsterStatus(actorindex).haveStatusInfo_.isMosyasExec()) {
        monster = status::g_Monster.getMonsterStatus(actorindex).mosyasMonsterIndex_;
    }
    else {
        monster = status::g_Monster.getMonsterIndex(actorindex);
    }
    int width = dss::abs<int>(getMonsterTaiWidth(MonsterAtTaiData, monster));
    int height = dss::abs<int>(getMonsterTaiHeight(MonsterAtTaiData, monster));
    dss::Vector2<int> screen = *getProjectedPointScreenPos(status::g_Monster.getMonsterStatus(actorindex).haveStatusInfo_.drawCtrlId_);
    monsterRectTemp[0] = status::g_Monster.getMonsterGroup(actorindex);
    monsterRectTemp[1] = screen.vx - height / 2;
    monsterRectTemp[2] = screen.vy - width - getMonsterTaiOffset(MonsterAtTaiData, monster);
    monsterRectTemp[3] = screen.vx + height / 2;
    monsterRectTemp[4] = screen.vy;
    return monsterRectTemp;
}
