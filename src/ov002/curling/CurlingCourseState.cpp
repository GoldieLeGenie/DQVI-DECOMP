#pragma thumb on
#include "ov002/curling/CurlingCourseState.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/leveldata/CurlingLevelData.hpp"

inline dq6::level::CurlingCource* dq6::level::CurlingCource::getRecord(int index)
{
    return (CurlingCource*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

curling::CurlingCourseState data_ov002_021392c8;

namespace curling {

CurlingCourseState::CurlingCourseState()
{
    int score[CIRCLE_MAX] = { 100, 70, 40, 20, 10 };
    circleRadius_[0] = 0xa66;
    circleScore_[0] = score[0];
    circleRadius_[1] = 0x14cd;
    circleScore_[1] = score[1];
    circleRadius_[2] = 0x1e66;
    circleScore_[2] = score[2];
    circleRadius_[3] = 0x2800;
    circleScore_[3] = score[3];
    circleRadius_[4] = 0x2f33;
    circleScore_[4] = score[4];
    gravity_ = 0x29;
    pinMoveFrame_ = 0xf;
    stampDir_ = 0x1555;
    stampPower_ = 0x4cd;
    noPinCheckZ_ = 0L;
}

CurlingCourseState::~CurlingCourseState()
{
}

void CurlingCourseState::setup(int course)
{
    courseIndex_ = course;
    score_ = 0;
    slope_ = 0L;
    phaseWait_ = 1;
    bustCount_ = 0;
    unused_174 = 0;
    startPos_.set(0, 0, 0);
    stoneErased_ = 0;
    centerCircle_ = 0;
    stampRate_[0] = 0x1666;
    stampRate_[1] = 0x199a;
    stampRate_[2] = 0x1ccd;
    dq6::level::CurlingCource* cource = dq6::level::CurlingCource::getRecord(courseIndex_);
    targetPos_.vx.value = cource->targetX << 12;
    targetPos_.vy.value = 0;
    targetPos_.vz.value = cource->targetZ << 12;
    goalZ_.value = cource->cameraStartZ << 12;
    slideEnd_ = -0x3800;
    needScore_ = cource->needScore;
    initCourseSetting();
}

void CurlingCourseState::initCourseSetting()
{
    dq6::level::CurlingCource* cource = dq6::level::CurlingCource::getRecord(courseIndex_);
    param_[0].type = (signed char)((cource->flags5A & 0xc) >> 2);
    param_[0].index = cource->paramData[0x0];
    param_[0].count = cource->paramData[0x1];
    param_[0].useCount = cource->paramData[0x1d];
    param_[0].uid = cource->paramUid[0];
    param_[1].type = (signed char)((cource->flags5A & 0x30) >> 4);
    param_[1].index = cource->paramData[0x2];
    param_[1].count = cource->paramData[0x3];
    param_[1].useCount = cource->paramData[0x18];
    param_[1].uid = cource->paramUid[1];
    param_[2].type = (signed char)((cource->flags5A & 0xc0) >> 6);
    param_[2].index = cource->paramData[0x4];
    param_[2].count = cource->paramData[0x5];
    param_[2].useCount = cource->paramData[0x1e];
    param_[2].uid = cource->paramUid[2];
    param_[3].type = (signed char)(cource->flags5B & 0x3);
    param_[3].index = cource->paramData[0x6];
    param_[3].count = cource->paramData[0x7];
    param_[3].useCount = cource->paramData[0x1f];
    param_[3].uid = cource->paramUid[3];
    param_[4].type = (signed char)((cource->flags5B & 0xc) >> 2);
    param_[4].index = cource->paramData[0x8];
    param_[4].count = cource->paramData[0x9];
    param_[4].useCount = cource->paramData[0x20];
    param_[4].uid = cource->paramUid[4];
    param_[5].type = (signed char)((cource->flags5B & 0x30) >> 4);
    param_[5].index = cource->paramData[0xa];
    param_[5].count = cource->paramData[0xb];
    param_[5].useCount = cource->paramData[0x21];
    param_[5].uid = cource->paramUid[5];
    param_[6].type = (signed char)((cource->flags5B & 0xc0) >> 6);
    param_[6].index = cource->paramData[0xc];
    param_[6].count = cource->paramData[0xd];
    param_[6].useCount = cource->paramData[0x22];
    param_[6].uid = cource->paramUid[6];
    param_[7].type = (signed char)(cource->flags5C & 0x3);
    param_[7].index = cource->paramData[0xe];
    param_[7].count = cource->paramData[0xf];
    param_[7].useCount = cource->paramData[0x23];
    param_[7].uid = cource->paramUid[7];
    param_[8].type = (signed char)((cource->flags5C & 0xc) >> 2);
    param_[8].index = cource->paramData[0x10];
    param_[8].count = cource->paramData[0x14];
    param_[8].useCount = cource->paramData[0x19];
    param_[8].uid = cource->paramUid[8];
    param_[9].type = (signed char)((cource->flags5C & 0x30) >> 4);
    param_[9].index = cource->paramData[0x11];
    param_[9].count = cource->paramData[0x15];
    param_[9].useCount = cource->paramData[0x1a];
    param_[9].uid = cource->paramUid[9];
    param_[10].type = (signed char)((cource->flags5C & 0xc0) >> 6);
    param_[10].index = cource->paramData[0x12];
    param_[10].count = cource->paramData[0x16];
    param_[10].useCount = cource->paramData[0x1b];
    param_[10].uid = cource->paramUid[10];
    param_[11].type = (signed char)(cource->flags5D & 0x3);
    param_[11].index = cource->paramData[0x13];
    param_[11].count = cource->paramData[0x17];
    param_[11].useCount = cource->paramData[0x1c];
    param_[11].uid = cource->paramUid[11];
}

int CurlingCourseState::getCourseType()
{
    return (signed char)((dq6::level::CurlingCource::getRecord(courseIndex_)->flags5D & 0xe0) >> 5);
}

int CurlingCourseState::getNeedBustCount()
{
    return dq6::level::CurlingCource::getRecord(courseIndex_)->needBustCount;
}

void CurlingCourseState::addScore(int score)
{
    setScore(score_ + score);
}

void CurlingCourseState::setScore(int score)
{
    if (score < 0) {
        score = 0;
    }
    if (score > 0xffff) {
        score = 0xffff;
    }
    score_ = score;
}

bool CurlingCourseState::calcCircleScore(dss::Fix32Vector3& pos)
{
    dss::Fix32 length = (pos - targetPos_).length();
    for (int i = 0; i < CIRCLE_MAX; i++) {
        if (length < circleRadius_[i]) {
            addScore(circleScore_[i]);
            if (i == 0) {
                centerCircle_ = 1;
            }
            return true;
        }
    }
    return false;
}

void CurlingCourseState::calcJumpScore(dss::Fix32Vector3& pos)
{
    int score = (goalZ_.value - pos.vz.value) * 3 / 4096;
    if (score > 0) {
        addScore(score);
    }
}

dss::Fix32Vector3 CurlingCourseState::getHighScorePosition(int score)
{
    dss::Fix32Vector3 pos;
    pos.vz.value = goalZ_.value - (score << 12) / 3;
    pos.vy = courseHeight_;
    return pos;
}

bool CurlingCourseState::isJumpSuccess(dss::Fix32Vector3& pos)
{
    if (pos.vz.value < goalZ_.value) {
        return true;
    }
    return false;
}

void CurlingCourseState::shuffleParam(CourseParam& param, int* uid)
{
    int table[32] = { 0 };
    for (int i = 0; i < 32; i++) {
        table[i] = 0;
    }
    for (int j = 0; j < param.count; j++) {
        table[j] = param.uid + j;
        uid[j] = 0;
    }
    int offset = DssRand::rand(param.count);
    int front = 0;
    int back = 0;
    int bits = 0;
    for (int k = 0; k < param.count; k++) {
        int bit = k % 8;
        if (bit == 0) {
            bits = DssRand::rand(0xffff);
        }
        int count = param.count;
        int index = (k + offset) % count;
        if (bits & (1 << (bit + 1))) {
            uid[front] = table[index];
            front++;
        } else {
            uid[count - 1 - back] = table[index];
            back++;
        }
    }
}

CurlingCourseState::CourseParam* CurlingCourseState::getCourseParaFromId(int uid)
{
    for (int i = 0; i < PARAM_MAX; i++) {
        if (uid >= param_[i].uid && uid < param_[i].uid + param_[i].count) {
            return &param_[i];
        }
    }
    return &param_[0];
}

int CurlingCourseState::isCameraEndMove()
{
    return (signed char)((dq6::level::CurlingCource::getRecord(courseIndex_)->flags5A & 2) >> 1);
}

dss::Fix32 CurlingCourseState::getStopCameraPosZ()
{
    return dss::Fix32(dq6::level::CurlingCource::getRecord(courseIndex_)->stopCameraPosZ);
}

dss::Fix32 CurlingCourseState::getStopCameraDistance()
{
    return dss::Fix32(dq6::level::CurlingCource::getRecord(courseIndex_)->stopCameraDistance);
}

int CurlingCourseState::getStopCameraFrame()
{
    return dq6::level::CurlingCource::getRecord(courseIndex_)->stopCameraFrame;
}

}
