#include "ov004/fld/FieldPlayerManager.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/fld/CWorldMap.hpp"
#include "main/global/Global.hpp"
#include "main/global/StageLink.hpp"
#include "main/leveldata/CharacterWidth.hpp"
#include "main/leveldata/FieldSymbol.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StageTemporary.hpp"
#include "ov004/fld/FieldActionCalculate.hpp"
#include "ov004/fld/FieldCollMapManager.hpp"
#include "ov004/fld/FieldPlayerDoku.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"
#include "ov004/fld/FieldPlayerUtility.hpp"
#include "ov004/fld/FieldStage.hpp"
#include "ov004/fld/FieldSymbolManager.hpp"

#pragma thumb on

inline void cmn::PartyMoveAction::setPartyState(PARTY_ACTION_STATE state)
{
    state_ = state;
}

inline cmn::PartyMoveAction::PARTY_ACTION_STATE cmn::PartyMoveAction::getPartyState()
{
    return state_;
}

inline void cmn::PartyMoveAction::setSpeed(dss::Fix32 speed)
{
    memberSpeed_ = speed;
}

inline void fld::FieldSymbolManager::setResetFlag(bool flag)
{
    resetFlag_ = flag;
}

inline void fld::FieldPlayerManager::setDrawNone()
{
    partyDraw_.setDrawNone();
}

inline dq6::level::CharacterWidth* dq6::level::CharacterWidth::getRecord(int index)
{
    return (CharacterWidth*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int dq6::level::CharacterWidth::getArraySize()
{
    return binary_.record_;
}

inline unsigned short dq6::level::CharacterWidth::getIndex()
{
    return index;
}

inline fx32 dq6::level::CharacterWidth::getFieldFront()
{
    return fieldFront;
}

inline fx32 dq6::level::CharacterWidth::getFieldBack()
{
    return fieldBack;
}

inline fx32 dq6::level::CharacterWidth::getFieldRight()
{
    return fieldRight;
}

inline fx32 dq6::level::CharacterWidth::getFieldLeft()
{
    return fieldLeft;
}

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

inline char dq6::level::FieldSymbol::getWalkType()
{
    return (byte_2 & 0xf0) >> 4;
}

fld::FieldPlayerManager::FieldPlayerManager()
    : position_(cmn::g_cmnPartyInfo.position_), dirIdx_(cmn::g_cmnPartyInfo.dirIdx_)
{
}

fld::FieldPlayerManager& fld::FieldPlayerManager::getSingleton()
{
    static FieldPlayerManager fieldPlayerManager;
    return fieldPlayerManager;
}

void fld::FieldPlayerManager::initialize()
{
    locked_ = false;
    eventEncount_ = false;
    FieldActionBase::party_ = &party_;
    FieldActionBase::partyDraw_ = &partyDraw_;
    g_FieldPlayerInfo.initialize();
    int index = util::StageLink::getFieldSymbolIndex();
    dss::Fix32Vector3 pos;
    if (index != -1) {
        pos = FieldStage::getSingleton()->getSymbolPosition(index);
    }
    if (dirIdx_ > 7 || dirIdx_ < 0) {
        dirIdx_ = 0;
        position_.set(0, 0, 0);
    }
    setNPCMilayou();
    partyDraw_.setup();
    setVehicle(index & 0xffff, true);
    scriptMoveFlag_ = false;
    SpriteCharacter::setAllCharaAnim(1);
}

void fld::FieldPlayerManager::terminate()
{
    if (g_Global.isNextPart(5) == true) {
        util::StageLinkTarget link = util::StageLink::getLink(g_Global.nextMapNameId, util::StageLink::getTownExitIndex());
        if (link.mapId_ == 9999) {
            setVehicle(link.target_, true);
        }
    }
    partyDraw_.cleanup();
}

void fld::FieldPlayerManager::execute()
{
    searchObject_ = 0;
    cmn::g_cmnPartyInfo.startPos_ = cmn::g_cmnPartyInfo.position_;
    cmn::ActionBase::dirInput_ = player_.padInput_;
    cmn::ActionBase::remote_ = player_.dirInput_;
    normalExec();
    everyExec();
    cmn::wrapFieldPosition(position_.vx, position_.vy);
    party_.execute();
    if (partyDraw_.drawNone_ == 1) {
        position_ = partyDraw_.ruraPos_;
    }
}

void fld::FieldPlayerManager::draw()
{
    int count = partyDraw_.countReal_;
    for (int i = 0; i < count; i++) {
        dss::Vector2<int> pos = FieldStage::getSingleton()->calcDrawPosition((dss::Fix32Vector3&)party_.getMemberPos(i));
        if (i > 0) {
            if (party_.getMemberPos(0).vx.value < party_.getMemberPos(i).vx.value) {
                if (party_.getMemberPos(i).vx.value % 0x1000 + (0x1000 - party_.getMemberPos(0).vx.value % 0x1000) >= 0x1000) {
                    pos.vx++;
                }
            } else if (party_.getMemberPos(i).vx.value < party_.getMemberPos(0).vx.value) {
                if (party_.getMemberPos(0).vx.value % 0x1000 + (0x1000 - party_.getMemberPos(i).vx.value % 0x1000) >= 0x1000) {
                    pos.vx--;
                }
            }
            if (party_.getMemberPos(0).vy.value < party_.getMemberPos(i).vy.value) {
                if (party_.getMemberPos(i).vy.value % 0x1000 + (0x1000 - party_.getMemberPos(0).vy.value % 0x1000) >= 0x1000) {
                    pos.vy++;
                }
            } else if (party_.getMemberPos(i).vy.value < party_.getMemberPos(0).vy.value) {
                if (party_.getMemberPos(0).vy.value % 0x1000 + (0x1000 - party_.getMemberPos(i).vy.value % 0x1000) >= 0x1000) {
                    pos.vy--;
                }
            }
        }
        partyDraw_.setPosition(i, pos);
        partyDraw_.setDepth(i, party_.getMemberPos(i).vy.value);
        if (partyDraw_.partyCharacter_[i].isDisplayEnable() == true) {
            partyDraw_.setRotate(i, (unsigned short)party_.getMemberDir(i));
        }
    }
    partyDraw_.draw();
}

void fld::FieldPlayerManager::setup()
{
    int index = util::StageLink::getFieldSymbolIndex();
    if (index != -1 && g_StageTemporary.battleReturnFlag_ == false && cmn::g_cmnPartyInfo.prevLocation_ == false) {
        dss::Fix32Vector3 pos;
        pos = FieldStage::getSingleton()->getSymbolPosition(index);
        FieldStage::getSingleton()->setSymbolFlag(index & 0xffff);
        dirIdx_ = 4;
        position_ = pos;
    }
    cmn::g_BasicMapLink.moveLink_ = true;
    if (cmn::g_BasicMapLink.linkType_ != 0) {
        position_ = cmn::g_BasicMapLink.getLinkEndPosition(position_);
        dirIdx_ = cmn::g_BasicMapLink.getLinkEndDirection(dirIdx_);
        cmn::g_BasicMapLink.linkType_ = 0;
    }
    dss::Fix32Vector3 target;
    player_.setup();
    party_.setup();
    party_.memberCount_ = partyDraw_.countReal_;
    setDistance();
    if (cmn::g_cmnPartyInfo.rideOnType_ == 2) {
        FieldPlayerManager::getSingleton().setDrawNone();
    }
    if (g_StageTemporary.battleReturnFlag_ != true) {
        FieldPlayerDoku::getSingleton().setup();
    }
    cmn::g_cmnPartyInfo.prevLocation_ = false;
}

void fld::FieldPlayerManager::cleanup()
{
    player_.cleanup();
    party_.cleanup();
}

void fld::FieldPlayerManager::everyExec()
{
}

void fld::FieldPlayerManager::normalExec()
{
    int x;
    int y;
    if (isLock()) {
        if (scriptMoveFlag_ == true) {
            dss::Fix32Vector3 nextPos = position_;
            scriptMove_.execMove(nextPos);
            if (scriptMove_.moveUpdate() == true) {
                scriptMoveFlag_ = false;
                party_.setSpeed(g_FieldPlayerInfo.getSpeed());
            }
            if (position_ != nextPos) {
                dss::Fix32Vector3 vec = nextPos - position_;
                dirIdx_ = FieldActionCalculate::getDir8ByVector3(vec);
            }
            position_ = nextPos;
            cmn::wrapFieldPosition(position_.vx, position_.vy);
            x = position_.vx.value / 16 / 0x1000;
            y = position_.vy.value / 16 / 0x1000;
            status::g_StageInfo.setMapVeil(x, y, g_Global.getFieldType());
        }
        switch (player_.getMoveType()) {
        case 1:
        case 7:
            player_.execute();
            break;
        }
    } else {
        dss::Fix32Vector3 nowPos = position_;
        player_.execute();
        cmn::wrapFieldPosition(position_.vx, position_.vy);
        if (nowPos != position_) {
            FieldSymbolManager::getSingleton().setResetFlag(true);
        }
        x = position_.vx.value / 16 / 0x1000;
        y = position_.vy.value / 16 / 0x1000;
        if (player_.getMoveType() != 2) {
            status::g_StageInfo.setMapVeil(x, y, g_Global.getFieldType());
        }
        if (nowPos != position_ && cmn::ActionBase::padInput_ == false) {
            talkRefresh_++;
            if (talkRefresh_ >= 0xf0) {
                talkRefresh_ = 0;
                cmn::PartyTalk::getSingleton().resetPartyTalk();
            }
            player_.getMoveType();
        }
    }
}

void fld::FieldPlayerManager::setPosition(dss::Fix32Vector3& pos)
{
    position_ = pos;
    party_.setMemberPos(0, pos);
}

void fld::FieldPlayerManager::inputPad(int dir)
{
    player_.inputPad(dir);
}

void fld::FieldPlayerManager::inputClear()
{
    player_.inputClear();
}

dq6::LandType fld::FieldPlayerManager::getLandType()
{
    switch (getAttr()) {
    case WMAP_ATTR_NOT:
        return dq6::Floor;
    case WMAP_ATTR_SOUG:
        return dq6::Field;
    case WMAP_ATTR_SIGE:
        return dq6::Bush;
    case WMAP_ATTR_SUNA:
        return dq6::Desert;
    case WMAP_ATTR_MORI:
        return dq6::Forest;
    case WMAP_ATTR_YAMA1:
        return dq6::Mountain;
    case WMAP_ATTR_YAMA2:
        return dq6::Lock;
    case WMAP_ATTR_KAIG:
        return dq6::Sea;
    case WMAP_ATTR_UMI:
        return dq6::Sea;
    case WMAP_ATTR_ASAS:
        return dq6::Sea;
    case WMAP_ATTR_DOKU:
        return dq6::Pond;
    }
    return dq6::Floor;
}

int fld::FieldPlayerManager::getAttr()
{
    dss::Fix32Vector3 pos = position_ + g_FieldPlayerUtility.getCollOffset();
    return FieldStage::getSingleton()->getAttr(pos.vx.value / 0x10000, pos.vy.value / 0x10000);
}

void fld::FieldPlayerManager::setSimpleMove(dss::Fix32Vector3 target, dss::Fix32 rate, int absFlag)
{
    target = absFlag == true ? target + position_ : target;
    scriptMove_.setActionMove(position_, target);
    dss::Fix32 speed = rate * g_FieldPlayerInfo.getSpeed();
    party_.setSpeed(speed);
    scriptMove_.setMoveSpeed(speed);
    scriptMove_.setRough(true);
    scriptMoveFlag_ = true;
}

void fld::FieldPlayerManager::setDirectionMove(dss::Fix32 target, int dir)
{
    scriptMoveFlag_ = true;
    dss::Fix32 speed(0x1800);
    scriptMove_.setDirMove(target, dir, g_FieldPlayerInfo.getBalSpeed() * speed);
}

void fld::FieldPlayerManager::setMoveToFirstFlag()
{
    party_.setPartyState(cmn::PartyMoveAction::MOVE_TO_FIRST);
}

bool fld::FieldPlayerManager::getMoveToFirstFlag()
{
    return party_.getPartyState() == cmn::PartyMoveAction::MOVE_TO_FIRST;
}

bool fld::FieldPlayerManager::isEqalNextPos(int index)
{
    return true;
}

bool fld::FieldPlayerManager::checkScriptSearch()
{
    dss::Fix32Vector3& pos = position_;
    FieldData& data = FieldStage::getSingleton()->fieldData;
    FieldSymbolData* symbol = data.getSearchSymbolAttach(FieldPlayerInfo::SEARCH_LEFT, FieldPlayerInfo::SEARCH_TOP,
                                                                                           FieldPlayerInfo::SEARCH_RIGHT, FieldPlayerInfo::SEARCH_BOTTOM, pos);
    if (symbol == 0) {
        return false;
    }
    int uid = symbol->uid_;
    for (int i = 0; i < SCRIPT_SEARCH_OBJECT_NUM; i++) {
        if (scriptSearchUid_[i] != 0 && uid == scriptSearchUid_[i]) {
            searchObject_ = scriptSearchUid_[i];
            return true;
        }
    }
    return false;
}

void fld::FieldPlayerManager::resetParty()
{
    if (partyDraw_.countReal_ != 0) {
        partyDraw_.cleanup();
        partyDraw_.setup();
        int count = partyDraw_.countReal_;
        for (int i = 0; i < count; i++) {
            dss::Fix32Vector3 pos = party_.getMemberPos(i);
            FieldStage::getSingleton()->calcDrawPosition(pos);
            partyDraw_.setDepth(0, pos.vy.value);
            partyDraw_.setPosition(0, FieldStage::getSingleton()->calcDrawPosition(pos));
            partyDraw_.setRotate(0, party_.getMemberDir(i));
        }
    }
    setDistance();
    if (player_.getMoveType() == 1) {
        setDrawPartyNone();
    }
    party_.memberCount_ = partyDraw_.countReal_;
}

void fld::FieldPlayerManager::requestCharacterReload()
{
    partyDraw_.reload();
}

int fld::FieldPlayerManager::getPartyDrawCount()
{
    return partyDraw_.countReal_;
}

void fld::FieldPlayerManager::resetDrawPartyCount()
{
    partyDraw_.resetDrawCount();
}

void fld::FieldPlayerManager::setPartyDrawOne()
{
    partyDraw_.setDrawPartyOne();
}

void fld::FieldPlayerManager::setDrawPartyNone()
{
    partyDraw_.setDrawNone();
}

void fld::FieldPlayerManager::setAnimation(int flag)
{
    partyDraw_.setAnimFlag(flag);
}

void fld::FieldPlayerManager::setDistance()
{
    dss::Fix32 distance = g_FieldPlayerInfo.getSpeed() * 7;
    dq6::level::CharacterWidth::setup();
    int dstMax = dq6::level::CharacterWidth::getArraySize();
    dss::Fix32 disF;
    dss::Fix32 disB;
    dss::Fix32 disR;
    dss::Fix32 disL;
    int count = partyDraw_.countReal_;
    for (int i = 0; i < count; i++) {
        int charaIndex = partyDraw_.charaIndex_[i];
        for (int j = 0; j < dstMax; j++) {
            if (charaIndex == dq6::level::CharacterWidth::getRecord(j)->getIndex()) {
                disF = dq6::level::CharacterWidth::getRecord(j)->getFieldFront();
                disB = dq6::level::CharacterWidth::getRecord(j)->getFieldBack();
                disR = dq6::level::CharacterWidth::getRecord(j)->getFieldRight();
                disL = dq6::level::CharacterWidth::getRecord(j)->getFieldLeft();
                if (disF == dss::Fix32(0L)) {
                    disF = distance;
                }
                if (disB == dss::Fix32(0L)) {
                    disB = distance;
                }
                if (disR == dss::Fix32(0L)) {
                    disR = distance;
                }
                if (disL == dss::Fix32(0L)) {
                    disL = distance;
                }
                party_.setCharaDistance(i, disF, disB, disR, disL);
                break;
            }
        }
    }
    dq6::level::CharacterWidth::cleanup();
}

void fld::FieldPlayerManager::setMemberColor(int index, unsigned short color)
{
    partyDraw_.partyCharacter_[index].setColor(color);
}

unsigned short fld::FieldPlayerManager::getDamageColor(int type)
{
    switch (type) {
    case 1:
        return FieldPartyDraw::colorDoku;
    case 0:
        return FieldPartyDraw::colorBarrier;
    case 5:
        return 0x7fff;
    }
    return 0x7fff;
}

void fld::FieldPlayerManager::changePlayerPose(int index, int charaIndex)
{
    partyDraw_.changePlayerPose(index, charaIndex);
}

void fld::FieldPlayerManager::changeAllPartyPose(int pose)
{
}

void fld::FieldPlayerManager::resetAlpha()
{
}

void fld::FieldPlayerManager::setPartyDrawAlpha(int index, char alpha)
{
}

char fld::FieldPlayerManager::getPartyDrawAlpha(int index)
{
    return 0x1f;
}

void fld::FieldPlayerManager::setAlphaAll(char alpha)
{
}

void fld::FieldPlayerManager::addPartyDrawAlpha(int index, char add)
{
}

void fld::FieldPlayerManager::setStartEraseParty()
{
}

void fld::FieldPlayerManager::setVehicle(int uid, int flag)
{
    if (g_StageTemporary.battleReturnFlag_ == true) {
        return;
    }
    if (cmn::g_cmnPartyInfo.prevLocation_ == true) {
        return;
    }
    if (cmn::g_cmnPartyInfo.keepRideOn_ == true) {
        cmn::g_cmnPartyInfo.keepRideOn_ = false;
        return;
    }
    int count = dq6::level::FieldSymbol::getArraySize();
    for (int i = 0; i < count; i++) {
        if (uid == dq6::level::FieldSymbol::getRecord(i)->getUid()) {
            char type;
            if (flag == true) {
                type = dq6::level::FieldSymbol::getRecord(i)->getWalkType();
            } else {
                type = dq6::level::FieldSymbol::getRecord(i)->byte_2 & 0xf;
            }
            if (type == 3 || type == 8) {
                cmn::g_cmnPartyInfo.rideOnType_ = 2;
            } else {
                cmn::g_cmnPartyInfo.rideOnType_ = 0;
            }
        }
    }
    if (flag == true && g_Global.getFieldType() == 2) {
        cmn::g_cmnPartyInfo.rideOnType_ = 2;
    }
}

bool fld::FieldPlayerManager::isGoToFieldSea()
{
    if (g_Global.getFieldType() != 1) {
        return false;
    }
    if (player_.getMoveType() == 1) {
        return true;
    }
    return false;
}

bool fld::FieldPlayerManager::isGoToFieldDown()
{
    if (g_Global.getFieldType() != 2) {
        return false;
    }
    dss::Fix32Vector3 pos = cmn::g_cmnPartyInfo.position_;
    pos.vy -= g_FieldPlayerInfo.getShipHeight();
    if (FieldCollMapManager::getSingleton()->isEnable(2, 1, pos, g_FieldPlayerInfo.getShipR()) == false) {
        return false;
    }
    if (FieldCollMapManager::getSingleton()->checkSeaToDownKanban(pos) == true) {
        return false;
    }
    return true;
}

bool fld::FieldPlayerManager::isGetOffVehicle()
{
    return player_.isGetOffVehicle();
}

void fld::FieldPlayerManager::setNPCMilayou()
{
    if (g_AreaFlag.check(0x7d) != false && g_AreaFlag.check(0x81) != true) {
        status::g_Party.setBattleMode();
        int index = status::g_Party.getSortIndex(0xb);
        int enable = dq6::level::g_LevelDataUtility.isEnablePictureCharaField(0xb, g_Global.getFieldType());
        if (index != -1 && enable == false) {
            status::g_Party.del(index);
        }
        if (index == -1 && enable == true) {
            status::g_Party.add(0xb);
        }
    }
}

short fld::FieldPlayerManager::getDirection()
{
    return dirIdx_;
}

const unsigned short fld::FieldPartyDraw::colorDoku = 0x48f2;
const unsigned short fld::FieldPartyDraw::colorBarrier = 0x1e52;
