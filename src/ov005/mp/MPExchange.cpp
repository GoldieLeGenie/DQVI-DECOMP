#pragma ipa file
#include "ov005/mp/MPExchange.hpp"
#include "main/debug/DebugConsole.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/RegionInitializer.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/text/TextAPI.hpp"
#include "nitro/os.h"
#include "nitro/os/os_owner.h"

#pragma thumb on

static const u8 s_anyBssid[6] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };

int MPExchange::debugFrameCount_;
int MPExchange::indicationCounter_;
int MPExchange::connected_[16];
int MPExchange::scanning_;
int MPExchange::parentCount_;

void MPExchange::printChildren()
{
    char buf[0x20];
    char line[0x20];
    MPExchangePacket* send = SEND_PACKET;
    dss::sprintf_s(buf, sizeof(buf), "    0x%04x 0x%04x", send->pad_, (u16)send->frame_);
    debugConsolePrint(1, 0, buf);
    for (int i = 0; i < 16; i++) {
        if (connected_[i]) {
            MPExchangePacket* packet = RECV_PACKET(i);
            dss::sprintf_s(line, sizeof(line), "%2d  0x%04x 0x%04x  %02x %s", i, packet->pad_, (u16)packet->frame_,
                           packet->data_[0x9f], packet->data_);
        } else {
            dss::sprintf_s(line, sizeof(line), "%2d  NO CHILD", i);
        }
        debugConsolePrint(1, i + 2, line);
    }
}

void MPExchange::setSendData(status::DREAM_DATA* data)
{
    receiveCount_ = 0;
    dss::memset(sendData_, 0, 0xdc);
    dss::memset(receiveData_, 0, 0xdc);
    dss::memcpy(sendData_, data, 0xdc);
}

status::DREAM_DATA* MPExchange::getReceivedData()
{
    if (receiveCount_ == 0) {
        return NULL;
    }
    return (status::DREAM_DATA*)receiveData_;
}

void MPExchange::start()
{
    OSOwnerInfo info;
    printEnable_ = g_DebugPrintEnable;
    role_.mode_ = g_DebugMPRoleMode;
    forceError_ = g_DebugMPForceError;
    setWhForceError(forceError_);
    func_02092064(&info);
    nickNameLength_ = info.nickNameLength;
    dss::memcpy(nickName_, info.nickName, info.nickNameLength);
    cancelRequest_ = 0;
    fatalErrorStep_ = 0;
    frame_ = 0;
    tgid_ = func_02012868();
    channel_ = 0;
    dataSharingFailed_ = 0;
    parentCount_ = 0;
    indicationCounter_ = 0;
    MI_CpuSet(bssDesc_, 0, sizeof(bssDesc_));
    MI_CpuSet(sendBuffer_, 0, sizeof(sendBuffer_));
    MI_CpuSet(recvBuffer_, 0, sizeof(recvBuffer_));
    MI_CpuSet(connected_, 0, sizeof(connected_));
    setMode(SYSMODE_STOP_toREADY00);
}

void MPExchange::startRoleSelection()
{
    role_.buildTable();
    setMode(SYSMODE_SELECT_ROLE);
}

void MPExchange::update()
{
    prevMode_ = mode_;
    switch (getWhSysState()) {
    case WH_SYSSTATE_FATAL:
        setMode(SYSMODE_FATAL_ERROR);
        break;
    case WH_SYSSTATE_ERROR:
        setMode(SYSMODE_LIGHT_ERRORINIT);
        break;
    case WH_SYSSTATE_MEASURECHANNEL: {
        MI_CpuSet(bssDesc_, 0, sizeof(bssDesc_));
        u16 channel = getWhBestChannel();
        connectWhParent(4, tgid_, channel, 0);
        break;
    }
    }
    updateCommon();
    clearDebugConsole(getModeName(mode_));
    switch (mode_) {
    case SYSMODE_STOP:
        break;
    case SYSMODE_STOP_toREADY00:
        updateStopToReady0();
        break;
    case SYSMODE_STOP_toREADY01:
        updateStopToReady1();
        break;
    case SYSMODE_READY:
        break;
    case SYSMODE_SELECT_ROLE:
        updateSelectRole();
        break;
    case SYSMODE_SELECT_SCAN:
        updateSelectScan();
        break;
    case SYSMODE_SELECT_NEXT:
        updateSelectNext();
        break;
    case SYSMODE_PARENT_LOBBY:
        updateParentLobby();
        break;
    case SYSMODE_PARENT_EXEC:
        updateParentExec();
        break;
    case SYSMODE_CHILD_SCAN:
        updateChildScan();
        break;
    case SYSMODE_CHILD_CONNECT:
        updateChildConnect();
        break;
    case SYSMODE_CHILD_READY:
        updateChildReady();
        break;
    case SYSMODE_CHILD_EXEC:
        updateChildExec();
        break;
    case SYSMODE_FINISH_READY:
        updateFinishReady();
        break;
    case SYSMODE_FINISH_WAIT:
        break;
    case SYSMODE_LIGHT_ERRORINIT:
        updateLightErrorInit();
        break;
    case SYSMODE_LIGHT_ERRORWAIT:
        updateLightErrorWait();
        break;
    case SYSMODE_LIGHT_ERROR:
        break;
    case SYSMODE_FATAL_ERROR:
        updateFatalError();
        break;
    }
}

void MPExchange::updateDataSharing()
{
    if (getWhSysState() != WH_SYSSTATE_STOP) {
        receivePackets();
        sendPacket();
        int state = getWhSysState();
        debugConsolePrintfIfEnabled(0, 23, "%02d %02d %s", state, debugFrameCount_, getWhSysStateName());
        if (++debugFrameCount_ == 100) {
            debugFrameCount_ = 0;
        }
    }
    if (prevMode_ == mode_) {
        counter_++;
    }
}

void MPExchange::setMode(int mode)
{
    if (mode_ != mode) {
        mode_ = mode;
        counter_ = 0;
    }
}

const char* MPExchange::getModeName(int mode)
{
    switch (mode) {
    case SYSMODE_STOP:
        return "SYSMODE_STOP";
    case SYSMODE_STOP_toREADY00:
        return "SYSMODE_STOP_toREADY00";
    case SYSMODE_STOP_toREADY01:
        return "SYSMODE_STOP_toREADY01";
    case SYSMODE_READY:
        return "SYSMODE_READY";
    case SYSMODE_SELECT_ROLE:
        return "SYSMODE_SELECT_ROLE";
    case SYSMODE_SELECT_SCAN:
        return "SYSMODE_SELECT_SCAN";
    case SYSMODE_SELECT_NEXT:
        return "SYSMODE_SELECT_NEXT";
    case SYSMODE_PARENT_LOBBY:
        return "SYSMODE_PARENT_LOBBY";
    case SYSMODE_PARENT_EXEC:
        return "SYSMODE_PARENT_EXEC";
    case SYSMODE_CHILD_SCAN:
        return "SYSMODE_CHILD_SCAN";
    case SYSMODE_CHILD_CONNECT:
        return "SYSMODE_CHILD_CONNECT";
    case SYSMODE_CHILD_READY:
        return "SYSMODE_CHILD_READY";
    case SYSMODE_CHILD_EXEC:
        return "SYSMODE_CHILD_EXEC";
    case SYSMODE_FINISH_READY:
        return "SYSMODE_FINISH_READY";
    case SYSMODE_FINISH_WAIT:
        return "SYSMODE_FINISH_WAIT";
    case SYSMODE_LIGHT_ERRORINIT:
        return "SYSMODE_LIGHT_ERRORINIT";
    case SYSMODE_LIGHT_ERRORWAIT:
        return "SYSMODE_LIGHT_ERRORWAIT";
    case SYSMODE_LIGHT_ERROR:
        return "SYSMODE_LIGHT_ERROR";
    case SYSMODE_FATAL_ERROR:
        return "SYSMODE_FATAL_ERROR";
    }
    return "UNKNOW STATE";
}

void MPExchange::updateCommon()
{
}

void MPExchange::updateGameInfo(int entry)
{
    gameInfoUpdateCount_++;
    childCount_ = func_0200ee68(getWhConnectBitmap()) - 1;
    u32 ggid = getGgid();
    func_02013704(onSetGameInfoCallback, nickName_, 0x18, ggid, tgid_, entry ? 1 : 0);
}

void MPExchange::onSetGameInfoCallback(void* arg)
{
}

void MPExchange::onIndicationCallback(void* arg)
{
    if (((u16*)arg)[2] == 0x10) {
        indicationCounter_ = 2;
    }
}

void MPExchange::onScanCallback(WMBssDesc* desc)
{
    char line[0x20];
    char name[0x15];
    int count;
    scanning_ = SCAN_CALLBACK_RUNNING;
    if (desc->gameInfoLength != 0 && desc->gameInfo.userGameInfoLength == 0x18) {
        u8* userInfo = (u8*)desc->gameInfo.userGameInfo;
        MI_CpuCopyU8(userInfo, name, userInfo[0x14] * 2);
        count = userInfo[0x15];
    } else {
        STD_CopyLString(name, "unknown", sizeof(name));
        count = 0;
    }
    int i;
    for (i = 0; i < parentCount_; i++) {
        WMBssDesc* bss = &bssDesc_[i];
        if (bss->bssid[0] == desc->bssid[0] && bss->bssid[1] == desc->bssid[1] && bss->bssid[2] == desc->bssid[2] && bss->bssid[3] == desc->bssid[3] && bss->bssid[4] == desc->bssid[4] && bss->bssid[5] == desc->bssid[5]) {
            break;
        }
    }
    dss::sprintf_s(line, sizeof(line), "[%d]channel%d %s %d/%d", i + 1, desc->channel, name, count, 1);
    if (i >= parentCount_ && parentCount_ < 4) {
        bssDesc_[parentCount_] = *desc;
        parentCount_++;
        printWhBssDesc(desc);
    }
    scanning_ = SCAN_CALLBACK_IDLE;
}

void MPExchange::startParent(u16 channel, int beaconPeriod)
{
    channel_ = channel;
    if (channel == 0) {
        startWhMeasureChannel();
    } else {
        updateGameInfo(1);
        MI_CpuSet(bssDesc_, 0, sizeof(bssDesc_));
        connectWhParent(4, tgid_, channel_, beaconPeriod);
    }
    setMode(SYSMODE_PARENT_LOBBY);
}

void MPExchange::startScan(int channel)
{
    startWhScan(onScanCallback, s_anyBssid, channel);
    setMode(SYSMODE_CHILD_SCAN);
}

void MPExchange::finish()
{
    finalizeWh();
    setMode(SYSMODE_FINISH_READY);
}

void MPExchange::abort()
{
    resetWh();
    setMode(SYSMODE_FINISH_READY);
}

void MPExchange::updateStopToReady0()
{
    setWhIndicateCallback(onIndicationCallback);
    if (initWh()) {
        setWhJudgeAcceptFunc(NULL);
        setWhGgid(getGgid());
        setMode(SYSMODE_STOP_toREADY01);
    } else {
        setMode(SYSMODE_FATAL_ERROR);
    }
}

void MPExchange::updateStopToReady1()
{
    if (getWhSysState() == WH_SYSSTATE_IDLE) {
        setMode(SYSMODE_READY);
    }
}

void MPExchange::updateLightErrorInit()
{
    finalizeWh();
    setMode(SYSMODE_LIGHT_ERRORWAIT);
}

void MPExchange::updateLightErrorWait()
{
    if (getWhSysState() == WH_SYSSTATE_IDLE) {
        endWh();
        setMode(SYSMODE_LIGHT_ERROR);
    }
}

void MPExchange::updateFatalError()
{
    switch (fatalErrorStep_) {
    case 0:
        resetWh();
        fatalErrorStep_++;
        break;
    case 1:
        if (getWhSysState() == WH_SYSSTATE_IDLE) {
            fatalErrorStep_++;
        }
        break;
    case 2:
        endWh();
        fatalErrorStep_++;
        break;
    }
}

int MPExchangeRole::getNextRole()
{
    if (advance() == 0) {
        buildTable();
        advance();
    }
    return role_;
}

void MPExchangeRole::buildTable()
{
    role_ = 0;
    index_ = 0;
    next_ = 0;
    if (mode_ == 0) {
        for (int i = 0; i < 32; i += 4) {
            table_[i] = table_[i + 1] = table_[i + 2] = table_[i + 3] = 2;
            table_[i + DssRand::rand(4)] = 1;
        }
    }
    if (mode_ == 1) {
        for (int i = 0; i < 32; i += 4) {
            table_[i] = table_[i + 1] = table_[i + 2] = table_[i + 3] = 2;
        }
    }
    if (mode_ == 2) {
        for (int i = 0; i < 32; i += 4) {
            table_[i] = table_[i + 1] = table_[i + 2] = table_[i + 3] = 1;
        }
    }
    table_[32] = 0;
}

int MPExchangeRole::advance()
{
    restartTimer();
    index_ = next_;
    int role = table_[next_];
    if (role == 0) {
        role_ = 0;
        limit_ = 0;
        return 0;
    }
    if (role == 1) {
        role_ = 1;
        limit_ = 150;
        next_++;
        return 1;
    }
    if (role == 2) {
        role_ = 2;
        limit_ = 900;
        next_++;
        while (table_[next_] == 2) {
            limit_ += 900;
            next_++;
        }
        return 1;
    }
    return 0;
}

void MPExchangeRole::printTable()
{
    char line[0x21];
    for (int i = 0; i < 0x21; i++) {
        switch (table_[i]) {
        case 1:
            line[i] = 'C';
            break;
        case 2:
            line[i] = 'P';
            break;
        default:
            line[i] = '-';
            break;
        }
    }
    line[0x20] = 0;
    u32 ms = OS_TicksToMilliSeconds(func_02091e7c() - start_);
    int pos = ms / 900;
    if (table_[index_] == 1) {
        pos = 0;
    }
    debugConsolePrint(0, 4, line);
    debugConsolePrint(index_ + pos, 5, "^");
}

void MPExchangeRole::restartTimer()
{
    start_ = func_02091e7c();
}

int MPExchangeRole::isTimedOut()
{
    now_ = func_02091e7c();
    elapsed_ = now_ - start_;
    return OS_TicksToMilliSeconds(elapsed_) > limit_;
}

u16 MPExchange::sendBuffer_[0xf0] ATTRIBUTE_ALIGN(32);
u16 MPExchange::recvBuffer_[0xf0] ATTRIBUTE_ALIGN(32);
WMBssDesc MPExchange::bssDesc_[4];
