#pragma ipa file
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownCamera.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/CharaData.hpp"
#include "main/leveldata/CharacterInitData.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/StageTemporary.hpp"
#include "nitro/os.hpp"

#pragma thumb on

// party separation info (cmn, main .bss)
extern "C" {
extern int g_SeparatedPartyMapId;               // map of the separated party (cmn/PlayerAction.cpp)
extern short g_SeparatedPartyDir[];             // directions of the separated members
extern dss::Fix32Vector3 g_SeparatedPartyPos[]; // positions of the separated members
}

inline dq6::level::CharaData* dq6::level::CharaData::getRecord(int index)
{
    return (CharaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::CharacterInitData* dq6::level::CharacterInitData::getRecord(int index)
{
    return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned short status::PlayerStatus::getIndex()
{
    return haveStatusInfo_.haveStatus_.playerIndex_;
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

inline void twn::TownPartyDraw::setHueChange(int index, int type, int frame)
{
    partyCharacter_[index].setHueChange(type, frame);
}

inline int status::PartyStatusUtility::isSeparate()
{
    return separateFlag_;
}

inline int Global::getMapNameId()
{
    return nextMapNameId;
}

inline int Global::getNowAreaNo()
{
    return areaNo_;
}

static dss::Fix32Vector3 defaultPosition(0, 0, 0);

twn::TownPartyDraw::TownPartyDraw()
{
    for (int i = 0; i < PARTY_MAX; i++) {
        partyDispAlpha_[i] = 31;
        partyCharacter_[i].setBoxTestOff(true);
    }
}

twn::TownPartyDraw::~TownPartyDraw()
{
}

void twn::TownPartyDraw::setup()
{
    for (int i = 0; i < PARTY_MAX; i++) {
        charaIndex_[i] = 0;
    }
    status::g_Party.setDisplayMode();
    count_ = status::g_Party.getCount();
    shadow_ = 0;
    countReal_ = count_;
    effectPosFlag_ = 0;
    if (status::PartyStatusUtility::isSeparate() == true && g_SeparatedPartyMapId == g_Global.getMapNameId()) {
        separateSetup();
    }
    if (status::g_Party.isCarriageEnter()) {
        setBashaDraw();
    } else {
        int skip = 0;
        int no = 0;
        for (int i = 0; i < count_; i++) {
            status::PlayerStatus& playerStatus = status::g_Party.getPlayerStatus(i);
            if (checkCharaDraw(playerStatus.getIndex()) == false) {
                skip++;
            } else {
                charaIndex_[no] = playerStatus.getHaveStatusInfo().getCharaIndex();
                if (playerStatus.getHaveStatusInfo().isDeath()) {
                    charaIndex_[no] = 0x59;
                }
                setCharacterDraw(no);
                no++;
            }
        }
        count_ -= skip;
        countReal_ -= skip;
    }
    if (g_StageTemporary.sepiaFlag_) {
        int count = countReal_;
        for (int i = 0; i < count; i++) {
            setHueChange(i, 1, 1);
        }
    }
}

void twn::TownPartyDraw::setBashaDraw()
{
    count_ += 2;
    countReal_ = count_;
    int skip = 0;
    int no = 0;
    int player = 0;
    for (int i = 0; i < count_; i++) {
        switch (no) {
        case 0: {
            status::PlayerStatus& playerStatus = status::g_Party.getPlayerStatus(player);
            if (checkCharaDraw(playerStatus.getIndex()) == false) {
                player++;
                skip++;
                continue;
            }
            charaIndex_[no] = playerStatus.getHaveStatusInfo().getCharaIndex();
            if (playerStatus.getHaveStatusInfo().isDeath()) {
                charaIndex_[no] = 0x59;
            }
            player++;
            break;
        }
        case 1:
            charaIndex_[no] = 0x12d;
            break;
        case 2:
            charaIndex_[no] = 0x12c;
            break;
        default: {
            status::PlayerStatus& playerStatus = status::g_Party.getPlayerStatus(player);
            if (checkCharaDraw(playerStatus.getIndex()) == false) {
                player++;
                skip++;
                continue;
            }
            charaIndex_[no] = playerStatus.getHaveStatusInfo().getCharaIndex();
            if (playerStatus.getHaveStatusInfo().isDeath()) {
                charaIndex_[no] = 0x59;
            }
            player++;
            break;
        }
        }
        setCharacterDraw(no);
        no++;
    }
    count_ -= skip;
    countReal_ -= skip;
    count_ = dss::clamp<int>(count_, 0, 7);
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].enable_ = 1;
    }
}

void twn::TownPartyDraw::setCharacterDraw(int index)
{
    char path[128];
    charaIndex_[index] = getDQ6CharaIndex(charaIndex_[index]);
    dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.pack", charaIndex_[index]);
    BillboardCharacter::setCamera(&TownCamera::getSingleton()->camera_.m_camera0);
    setPlayerSize(index, charaIndex_[index]);
    partyCharacter_[index].setup(path, dq6::level::CharaData::loadSwitch_);
    partyCharacter_[index].setCameraDirection();
    partyCharacter_[index].setPosition(defaultPosition);
    partyCharacter_[index].setRotate(0);
    partyCharacter_[index].setShadowType(0);
    partyCharacter_[index].exec();
}

void twn::TownPartyDraw::cleanup()
{
    for (int i = 0; i < countReal_; i++) {
        partyCharacter_[i].cleanup();
        if (dataObject_[i].getAddr()) {
            dataObject_[i].cleanup();
        }
    }
}

void twn::TownPartyDraw::draw()
{
    execute();
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].draw();
    }
}

void twn::TownPartyDraw::execute()
{
    if (exe_ == 0) {
        return;
    }
    if (getDisplayFrame() & 1) {
        for (int i = 0; i < PARTY_MAX; i++) {
            partyCharacter_[i].setVisibleFlag(1);
            partyCharacter_[i].setBoxTestOff(true);
        }
    } else {
        for (int i = 0; i < PARTY_MAX; i++) {
            partyCharacter_[i].setVisibleFlag(0);
        }
    }
}

void twn::TownPartyDraw::setPosition(int ctrl, const dss::Fix32Vector3& pos)
{
    dss::Fix32Vector3 newPos(pos);
    newPos.vy.value += 0xc0;
    partyCharacter_[ctrl].setPosition(newPos);
}

void twn::TownPartyDraw::setRotate(int index, int dirIdx)
{
    partyCharacter_[index].setRotate(dirIdx);
}

void twn::TownPartyDraw::resetAlpha()
{
    for (int i = 0; i < count_; i++) {
        setAlpha(i, 0x1f);
    }
}

void twn::TownPartyDraw::resetDrawPartyCount()
{
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].setDisplayEnable(1);
    }
}

void twn::TownPartyDraw::setDrawPartyOne()
{
    for (int i = 1; i < count_; i++) {
        partyCharacter_[i].setDisplayEnable(0);
        setAlpha(i, 0);
    }
}

void twn::TownPartyDraw::setDrawPartyNone()
{
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].setDisplayEnable(0);
        setAlpha(i, 0);
    }
}

void twn::TownPartyDraw::setAnimationOne(int flag)
{
    partyCharacter_[0].setAnimFlag(flag);
}

void twn::TownPartyDraw::setAnimation(int flag)
{
    for (int i = 0; i < PARTY_MAX; i++) {
        if (BillboardCharacter::isAllAnimation() == false) {
            partyCharacter_[i].setAnimFlag(flag);
        } else if (flag == 1) {
            partyCharacter_[i].setAnimFlag(2);
        } else {
            partyCharacter_[i].setAnimFlag(flag);
        }
    }
}

void twn::TownPartyDraw::setWriggleCharacter(int flag)
{
    partyCharacter_[0].setWriggleFlag(flag);
}

void twn::TownPartyDraw::setWriggleCharaAll(int flag)
{
    int count = countReal_;
    for (int i = 0; i < count; i++) {
        partyCharacter_[i].setWriggleFlag(flag);
    }
}

void twn::TownPartyDraw::setAlpha(int index, char value)
{
    partyDispAlpha_[index] = value;
    partyCharacter_[index].setAlpha((unsigned char)value);
}

void twn::TownPartyDraw::setAlphaAll(char value)
{
    for (int i = 0; i < count_; i++) {
        partyDispAlpha_[i] = value;
        partyCharacter_[i].setAlpha((unsigned char)value);
    }
}

void twn::TownPartyDraw::addAlpha(int index, char value)
{
    partyDispAlpha_[index] += value;
    partyDispAlpha_[index] = dss::max<char>(0, partyDispAlpha_[index]);
    partyDispAlpha_[index] = dss::min<char>(0x1f, partyDispAlpha_[index]);
    partyCharacter_[index].setAlpha((unsigned char)partyDispAlpha_[index]);
}

template <> char dss::min<char>(char a, char b)
{
    return (a < b) ? a : b;
}

template <> char dss::max<char>(char a, char b)
{
    return (a > b) ? a : b;
}

void twn::TownPartyDraw::executeAll()
{
    for (int i = 0; i < PARTY_MAX; i++) {
        partyCharacter_[i].execute();
    }
}

void twn::TownPartyDraw::setExcute(bool flag)
{
    exe_ = flag;
    if (exe_ == 0) {
        for (int i = 0; i < PARTY_MAX; i++) {
            partyCharacter_[i].setVisibleFlag(1);
            partyCharacter_[i].setBoxTestOff(true);
        }
    }
}

void twn::TownPartyDraw::changePose(int playerIndex, int set)
{
    char path[128];
    int ctrl = -1;
    for (int i = 0; i < count_; i++) {
        if (playerIndex == status::g_Party.getPlayerStatus(i).getIndex()) {
            ctrl = i;
            break;
        }
    }
    if (ctrl >= 0) {
        charaIndex_[ctrl] = set;
        partyCharacter_[ctrl].freeTextureVram();
        if (dataObject_[ctrl].getAddr()) {
            dataObject_[ctrl].cleanup();
        }
        dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.pack", set);
        OS_Wait();
        dataObject_[ctrl].setup(path, dq6::level::CharaData::loadSwitch_, 0);
        setPlayerSize(ctrl, set);
        partyCharacter_[ctrl].setTextureWithHead(dataObject_[ctrl].getAddr());
    }
}

void twn::TownPartyDraw::setPlayerSize(int index, int charaIndex)
{
    int charaparam = dq6::level::g_LevelDataUtility.getCharaParamIndex(charaIndex);
    if (dq6::level::CharaData::getRecord(charaparam)->width < 0x20) {
        dq6::level::CharaData::getRecord(charaparam)->width = 0x20;
    }
    int height = dq6::level::CharaData::getRecord(charaparam)->height;
    partyCharacter_[index].setCharacterSize(dq6::level::CharaData::getRecord(charaparam)->width, height);
}

void twn::TownPartyDraw::setSleep(int flag)
{
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].setSleep(flag);
    }
}

void twn::TownPartyDraw::requestCharacterReload()
{
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].requestReload();
    }
}

void twn::TownPartyDraw::setVanAndBasha()
{
    cleanup();
    status::g_Party.setDisplayMode();
    count_ = 3;
    countReal_ = count_;
    setBashaDraw();
}

void twn::TownPartyDraw::changeAllPose(int set)
{
    char path[128];
    int count = countReal_;
    for (int i = 0; i < count; i++) {
        charaIndex_[i] = set;
        partyCharacter_[i].freeTextureVram();
        if (dataObject_[i].getAddr()) {
            dataObject_[i].cleanup();
        }
    }
    OS_Wait();
    for (int i = 0; i < count; i++) {
        dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.pack", set);
        dataObject_[i].setup(path, dq6::level::CharaData::loadSwitch_, 0);
        setPlayerSize(i, set);
        partyCharacter_[i].setTextureWithHead(dataObject_[i].getAddr());
    }
}

void twn::TownPartyDraw::separatePos()
{
    for (int i = 1; i < count_; i++) {
        g_SeparatedPartyPos[i - 1] = *partyCharacter_[i].getPosition();
        g_SeparatedPartyDir[i - 1] = partyCharacter_[i].getRotate();
    }
}

int twn::TownPartyDraw::getDQ6CharaIndex(int chara)
{
    bool flag = false;
    if (cmn::g_cmnPartyInfo.drawSelfChara_ != 0 && chara != 0x59 && chara != 0x12c && chara != 0x12d) {
        return cmn::g_cmnPartyInfo.drawSelfChara_;
    }
    switch (chara) {
    case 0xC8:
    case 0xCC:
        if (status::g_Story.isHeroVisible() == false) {
            flag = true;
        }
        break;
    case 0xD4:
        if (status::g_Story.isHassanVisible() == false) {
            flag = true;
        }
        break;
    }
    if (flag == true) {
        if (status::g_StageAttribute.isHiddenCharaAlt2() == true) {
            chara += 2;
        } else if (status::g_StageAttribute.isHiddenCharaAlt1() == true) {
            chara += 1;
        }
    }
    return chara;
}

bool twn::TownPartyDraw::checkCharaDraw(int index)
{
    if (g_Global.getNowAreaNo() == 0xfa) {
        return true;
    }
    if (index == 0x10) {
        return false;
    }
    if (dq6::level::CharacterInitData::getRecord(index)->getType() == 4 || dq6::level::CharacterInitData::getRecord(index)->getType() == 3) {
        return dq6::level::g_LevelDataUtility.isEnablePictureCharaArea(index, g_Global.getNowAreaNo());
    }
    return true;
}

void twn::TownPartyDraw::separateSetup()
{
}
