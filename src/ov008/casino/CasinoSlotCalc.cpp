#pragma ipa file
#include "ov012/casino/CasinoSlotCalc.hpp"
#include "ov012/casino/CasinoSlot.hpp"
#include "ov012/casino/Casino_SlotMachine.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/leveldata/SlotDrum.hpp"

template <> int dss::abs<int>(int a);

inline dq6::level::SlotDrum3Reel* dq6::level::SlotDrum3Reel::getRecord(int index) { return (SlotDrum3Reel*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline dq6::level::SlotDrum5Reel* dq6::level::SlotDrum5Reel::getRecord(int index) { return (SlotDrum5Reel*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

THUMB int casino::CasinoSlotCalc::getResultCoin(Casino_SlotMachine& machine, int type, int bet)
{
    if (type <= 9) {
        return getResult5Reel(machine, type, bet);
    }
    return getResult3Reel(machine, type, bet);
}

THUMB int casino::CasinoSlotCalc::getResult5Reel(Casino_SlotMachine& machine, int type, int bet)
{
    int lines = bet / getDiameter(type);
    int coin = 0;
    for (int i = 0; i < 9; i++) {
        if (lines <= i) {
            break;
        }
        coin += getResult5ReelLine(machine, i) * getDiameter(type);
    }
    if (coin >= 500) {
        CasinoSlot::getSingleton()->judgeBingoType(1);
    }
    if (coin >= 5000) {
        CasinoSlot::getSingleton()->judgeBingoType(2);
    }
    return coin;
}

THUMB int casino::CasinoSlotCalc::getResult3Reel(Casino_SlotMachine& machine, int type, int bet)
{
    int coin = 0;
    for (int i = 0; i < bet; i++) {
        coin += getResult3ReelLine(machine, type, i);
    }
    if (coin >= 500) {
        CasinoSlot::getSingleton()->judgeBingoType(1);
    }
    if (coin >= 5000) {
        CasinoSlot::getSingleton()->judgeBingoType(2);
    }
    return coin;
}

THUMB int casino::CasinoSlotCalc::getResult5ReelLine(Casino_SlotMachine& machine, int line)
{
    static const int bingoBonusTable[18] = {
        100, 20, 10, 8, 5, 3,
        1000, 200, 100, 50, 20, 6,
        10000, 2000, 1000, 200, 100, 20,
    };
    int result[5] = {0};
    for (int i = 0; i < 5; i++) {
        result[i] = 0;
    }
    const Casino_SlotReel::REEL_POS poslist[9] = {
        Casino_SlotReel::REEL_POS_CENTER, Casino_SlotReel::REEL_POS_TOP, Casino_SlotReel::REEL_POS_BOTTOM,
        Casino_SlotReel::REEL_POS_CENTER, Casino_SlotReel::REEL_POS_TOP, Casino_SlotReel::REEL_POS_BOTTOM,
        Casino_SlotReel::REEL_POS_CENTER, Casino_SlotReel::REEL_POS_TOP, Casino_SlotReel::REEL_POS_BOTTOM,
    };
    int bingo = 0;
    int image;
    int coin;
    int hitCount;
    int i;
    int hitLine;
    hitCount = 0;
    image = -1;
    coin = 0;
    hitLine = line % 3;
    i = 0;
    for (; i < 5; i++) {
        result[i] = machine.getResult(i, poslist[hitLine]);
        result[i] = get5DrumData(machine.slotTable_, result[i], i);
        if (image == result[i]) {
            hitCount++;
        } else {
            if (hitCount >= 2) {
                bingo = 1;
                break;
            }
            hitCount = 0;
            image = result[i];
        }
    }
    if (hitCount >= 2) {
        bingo = 1;
    }
    if (bingo) {
        coin = bingoBonusTable[image + (hitCount - 2) * 6];
        CasinoSlot::getSingleton()->setBingoAnim(image, hitCount, hitLine);
        CasinoSlot::getSingleton()->judgeBingoType(0);
    }
    if (coin > 0) {
        CasinoSlot::getSingleton()->setLineBingo(line);
    }
    return coin;
}

THUMB int casino::CasinoSlotCalc::getResult3ReelLine(Casino_SlotMachine& machine, int type, int line)
{
    static const int bingoBonusTable[14] = {
        0, 0, 0, 0, 0, 0, 5,
        1000, 500, 200, 100, 50, 20, 10,
    };
    int result[3] = {0};
    for (int i = 0; i < 3; i++) {
        result[i] = 0;
    }
    const Casino_SlotReel::REEL_POS poslist[15] = {
        Casino_SlotReel::REEL_POS_CENTER, Casino_SlotReel::REEL_POS_CENTER, Casino_SlotReel::REEL_POS_CENTER,
        Casino_SlotReel::REEL_POS_TOP, Casino_SlotReel::REEL_POS_TOP, Casino_SlotReel::REEL_POS_TOP,
        Casino_SlotReel::REEL_POS_BOTTOM, Casino_SlotReel::REEL_POS_BOTTOM, Casino_SlotReel::REEL_POS_BOTTOM,
        Casino_SlotReel::REEL_POS_TOP, Casino_SlotReel::REEL_POS_CENTER, Casino_SlotReel::REEL_POS_BOTTOM,
        Casino_SlotReel::REEL_POS_BOTTOM, Casino_SlotReel::REEL_POS_CENTER, Casino_SlotReel::REEL_POS_TOP,
    };
    int bingo = 0;
    int seven = 0;
    int hitCount = 0;
    int image = -1;
    int coin = 0;
    int i = 0;
    const Casino_SlotReel::REEL_POS* pos = &poslist[line * 3];
    for (; i < 3; i++) {
        result[i] = machine.getResult(i, *pos);
        result[i] = get3DrumData(type, result[i], i);
        if (image == result[i]) {
            hitCount++;
        } else if (hitCount >= 2) {
            bingo = 1;
            break;
        } else if (hitCount > 0 && image == 6) {
            bingo = 1;
            seven = 1;
            break;
        } else {
            hitCount = 0;
            image = result[i];
        }
        pos++;
    }
    if (hitCount >= 2) {
        bingo = 1;
    }
    if (seven) {
        bingo = 1;
    }
    if (image == 7) {
        image = 0;
    }
    if (bingo) {
        coin = bingoBonusTable[image + (hitCount - 1) * 7];
        if (hitCount == 1) {
            image++;
        }
        CasinoSlot::getSingleton()->setBingoAnim(image, hitCount, line);
        CasinoSlot::getSingleton()->judgeBingoType(0);
    }
    if (coin > 0) {
        CasinoSlot::getSingleton()->setLineBingo(line);
    }
    return coin;
}

THUMB int casino::CasinoSlotCalc::getDiameter(int type)
{
    int diameter = 1;
    switch (type) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        diameter = 10;
        break;
    case 9:
        diameter = 100;
        break;
    }
    return diameter;
}

THUMB int casino::CasinoSlotCalc::get3DrumData(int type, int image, int reel)
{
    int max = 0x10;
    if (type == 0xe) {
        max = 0x20;
    }
    if (image != 0) {
        image -= max;
    }
    image = dss::abs<int>(image);
    int base = (type - 10) * 16;
    switch (reel) {
    case 0:
        return dq6::level::SlotDrum3Reel::getRecord(base + image)->drum1;
    case 1:
        return dq6::level::SlotDrum3Reel::getRecord(base + image)->drum2;
    case 2:
        return dq6::level::SlotDrum3Reel::getRecord(base + image)->drum3;
    }
    return 0;
}

THUMB int casino::CasinoSlotCalc::get5DrumData(int table, int image, int reel)
{
    if (image != 0) {
        image -= 0x10;
    }
    image = dss::abs<int>(image);
    int base = table * 16;
    switch (reel) {
    case 0:
        return dq6::level::SlotDrum5Reel::getRecord(base + image)->drum1;
    case 1:
        return dq6::level::SlotDrum5Reel::getRecord(base + image)->drum2;
    case 2:
        return dq6::level::SlotDrum5Reel::getRecord(base + image)->drum3;
    case 3:
        return dq6::level::SlotDrum5Reel::getRecord(base + image)->drum4;
    case 4:
        return dq6::level::SlotDrum5Reel::getRecord(base + image)->drum5;
    }
    return 0;
}

THUMB bool casino::CasinoSlotCalc::isReel3Slot(int type)
{
    switch (type) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        return false;
    }
    return true;
}

THUMB int casino::CasinoSlotCalc::getReelCount(int type)
{
    int count = 5;
    if (isReel3Slot(type)) {
        count = 3;
    }
    return count;
}

THUMB int casino::CasinoSlotCalc::getMaxBetCoin(int type)
{
    int bet = 9;
    if (isReel3Slot(type)) {
        bet = 5;
    }
    return bet;
}

THUMB int casino::CasinoSlotCalc::getImageSize(int type)
{
    unsigned int size = 0x1000;
    if (type == 0xe) {
        size >>= 1;
    }
    return size;
}

THUMB int casino::CasinoSlotCalc::getMaxReelImage(int type)
{
    int max = 0x10;
    if (type == 0xe) {
        max = 0x20;
    }
    return max;
}

THUMB int casino::CasinoSlotCalc::getBingoLineMax(int type)
{
    int max = 3;
    if (isReel3Slot(type)) {
        max = 5;
    }
    return max;
}
