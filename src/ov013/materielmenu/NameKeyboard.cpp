#include "main/menu/MaterielMenu_NameEdit.hpp"
#include "main/data/ExcelBinaryData.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/RegionInitializer.hpp"
#include "main/dss/TextConvert.hpp"
#include "main/dss/Utf8Iterator.hpp"
#include "main/leveldata/KeyDataArpha.hpp"
#include "main/leveldata/KeyDataDire.hpp"
#include "main/leveldata/KeyDataJH.hpp"
#include "main/leveldata/KeyDataJK.hpp"
#include "main/leveldata/KeyTableArpha.hpp"
#include "main/leveldata/KeyTableDire.hpp"
#include "main/leveldata/KeyTableJH.hpp"
#include "main/leveldata/KeyTableJK.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuJournalDraw.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/status/GameStatus.hpp"
#include "main/text/TextAPI.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"

inline unsigned int ExcelBinaryData::getRecordCount()
{
    return record_;
}

inline dq6::level::KeyDataJH* dq6::level::KeyDataJH::getRecord(int index)
{
    return (KeyDataJH*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::KeyDataJK* dq6::level::KeyDataJK::getRecord(int index)
{
    return (KeyDataJK*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::KeyDataArpha* dq6::level::KeyDataArpha::getRecord(int index)
{
    return (KeyDataArpha*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::KeyDataDire* dq6::level::KeyDataDire::getRecord(int index)
{
    return (KeyDataDire*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::KeyTableJH* dq6::level::KeyTableJH::getRecord(int index)
{
    return (KeyTableJH*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::KeyTableJK* dq6::level::KeyTableJK::getRecord(int index)
{
    return (KeyTableJK*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::KeyTableArpha* dq6::level::KeyTableArpha::getRecord(int index)
{
    return (KeyTableArpha*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::KeyTableDire* dq6::level::KeyTableDire::getRecord(int index)
{
    return (KeyTableDire*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int dq6::level::KeyDataJH::getArraySize()
{
    return binary_.getRecordCount();
}

inline unsigned int dq6::level::KeyDataJK::getArraySize()
{
    return binary_.getRecordCount();
}

inline unsigned int dq6::level::KeyDataArpha::getArraySize()
{
    return binary_.getRecordCount();
}

inline unsigned int dq6::level::KeyDataDire::getArraySize()
{
    return binary_.getRecordCount();
}

inline unsigned int NameKeyboard::getSpace()
{
    return space_;
}

#pragma thumb on

void NameKeyboard::setup()
{
    index_ = 0;
    keyCount_ = 0x42;
    page_ = 0;
    japanese_ = getGameRegion() == 1;
    if (japanese_) {
        dq6::level::KeyDataJH::setup();
        dq6::level::KeyDataJK::setup();
        dq6::level::KeyTableJH::setup();
        dq6::level::KeyTableJK::setup();
        space_ = 0xe38080;
    }
    else {
        dq6::level::KeyDataArpha::setup();
        dq6::level::KeyDataDire::setup();
        dq6::level::KeyTableArpha::setup();
        dq6::level::KeyTableDire::setup();
        space_ = 0x20;
    }
}

void NameKeyboard::cleanup()
{
    if (japanese_) {
        dq6::level::KeyDataJH::cleanup();
        dq6::level::KeyDataJK::cleanup();
        dq6::level::KeyTableJH::cleanup();
        dq6::level::KeyTableJK::cleanup();
    }
    else {
        dq6::level::KeyDataArpha::cleanup();
        dq6::level::KeyDataDire::cleanup();
        dq6::level::KeyTableArpha::cleanup();
        dq6::level::KeyTableDire::cleanup();
    }
}

unsigned int NameKeyboard::getPressedCode()
{
    switch (getKeyType(index_)) {
        case 0:
            return getCursorCode();
        case 4:
            return switchPage();
    }
    return 0x80000000;
}

unsigned int NameKeyboard::getCursorCode()
{
    if (japanese_) {
        if (page_ == 0) {
            return dq6::level::KeyDataJH::getRecord(index_)->Data;
        }
        else {
            return dq6::level::KeyDataJK::getRecord(index_)->Data;
        }
    }
    else {
        if (page_ == 0) {
            return dq6::level::KeyDataArpha::getRecord(index_)->Data;
        }
        else {
            return dq6::level::KeyDataDire::getRecord(index_)->Data;
        }
    }
}

unsigned int NameKeyboard::getCode(int index)
{
    if (japanese_) {
        if (index < getKeyDataCount()) {
            if (page_ == 0) {
                return dq6::level::KeyDataJH::getRecord(index)->Data;
            }
            else {
                return dq6::level::KeyDataJK::getRecord(index)->Data;
            }
        }
        return 0;
    }
    else {
        if (page_ == 0) {
            return dq6::level::KeyDataArpha::getRecord(index)->Data;
        }
        else {
            return dq6::level::KeyDataDire::getRecord(index)->Data;
        }
    }
}

unsigned short NameKeyboard::getCharNo(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return dq6::level::KeyDataJH::getRecord(index)->No;
        }
        else {
            return dq6::level::KeyDataJK::getRecord(index)->No;
        }
    }
    else {
        if (page_ == 0) {
            return dq6::level::KeyDataArpha::getRecord(index)->No;
        }
        else {
            return dq6::level::KeyDataDire::getRecord(index)->No;
        }
    }
}

unsigned int NameKeyboard::getKeyDataCount()
{
    if (japanese_) {
        if (page_ != 0) {
            return dq6::level::KeyDataJK::getArraySize();
        }
        else {
            return dq6::level::KeyDataJH::getArraySize();
        }
    }
    else {
        if (page_ != 0) {
            return dq6::level::KeyDataDire::getArraySize();
        }
        else {
            return dq6::level::KeyDataArpha::getArraySize();
        }
    }
}

unsigned int NameKeyboard::getCodeOfCharNo(int no)
{
    int count = getKeyDataCount();
    for (int i = 0; i < count; i++) {
        if (no == getCharNo(i)) {
            return getCode(i);
        }
    }
    return -1;
}

int NameKeyboard::getKeyOfCharNo(int no)
{
    unsigned int count = getKeyDataCount();
    for (unsigned int i = 0; i < count; i++) {
        if (no == getCharNo(i)) {
            return i;
        }
    }
    return -1;
}

int NameKeyboard::getKeyOfCode(unsigned int code)
{
    unsigned int count = getKeyDataCount();
    for (unsigned int i = 0; i < count; i++) {
        if (code == getCode(i)) {
            return i;
        }
    }
    switchPage();
    count = getKeyDataCount();
    for (unsigned int i = 0; i < count; i++) {
        if (code == getCode(i)) {
            return i;
        }
    }
    return -1;
}

int NameKeyboard::isTextKey(int position)
{
    int result = 0;
    if (getKeyTypeAtPosition(position) == 0 || getCodeAtPosition(position) == getSpace() || getKeyTypeAtPosition(position) == 2
        || getKeyTypeAtPosition(position) == 3) {
        result = 1;
    }
    return result;
}

int NameKeyboard::getDakutenCharNo(int no)
{
    if (getCursorKeyType() == 2) {
        no += 100;
    }
    if (getCursorKeyType() == 3) {
        no += 200;
    }
    return no;
}

unsigned int NameKeyboard::getDakutenCode(int index, unsigned int code)
{
    if (!japanese_) {
        return -1;
    }
    int switched = 0;
    if (code != getCode(index)) {
        switched = 1;
        switchPage();
    }
    int no = getBaseCharNo(index);
    if (no == -1) {
        if (switched) {
            switchPage();
        }
        return no;
    }
    unsigned int result = getCodeOfCharNo(getDakutenCharNo(no));
    if (switched) {
        switchPage();
    }
    return result;
}

int NameKeyboard::getBaseCharNo(int index)
{
    int no = getCharNo(index);
    if (!japanese_) {
        return no;
    }
    switch (getCursorKeyType()) {
        case 2:
            if (getCharNo(index) > 200) {
                no -= 200;
            }
            else if (getCharNo(index) > 100) {
                return -1;
            }
            break;
        case 3:
            if (getCharNo(index) > 200) {
                return -1;
            }
            if (getCharNo(index) > 100) {
                no -= 100;
            }
            break;
    }
    return no;
}

int NameKeyboard::getDakutenKey(int index, unsigned int code)
{
    if (!japanese_) {
        return -1;
    }
    bool switched = false;
    if (code != getCode(index)) {
        switched = true;
        switchPage();
    }
    int key = getKeyOfCharNo(getDakutenCharNo(getBaseCharNo(index)));
    if (switched) {
        switchPage();
    }
    return key;
}

unsigned int NameKeyboard::switchPage()
{
    if (page_) {
        page_ = 0;
    }
    else {
        page_ = 1;
    }
    return 0x80000000;
}

int NameKeyboard::moveCursorUp()
{
    return moveCursor(0);
}

int NameKeyboard::moveCursorDown()
{
    return moveCursor(1);
}

int NameKeyboard::moveCursorLeft()
{
    return moveCursor(2);
}

int NameKeyboard::moveCursorRight()
{
    return moveCursor(3);
}

int NameKeyboard::moveCursor(int dir)
{
    int i = 0;
    while (!isNeighbourKey(dir, i)) {
        i++;
    }
    index_ = i;
    return getTablePosition(i);
}

unsigned char NameKeyboard::getTableNo(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return dq6::level::KeyTableJH::getRecord(index)->No;
        }
        else {
            return dq6::level::KeyTableJK::getRecord(index)->No;
        }
    }
    else {
        if (page_ == 0) {
            return dq6::level::KeyTableArpha::getRecord(index)->No;
        }
        else {
            return dq6::level::KeyTableDire::getRecord(index)->No;
        }
    }
}

unsigned char NameKeyboard::getTableUp(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return dq6::level::KeyTableJH::getRecord(index)->Up;
        }
        else {
            return dq6::level::KeyTableJK::getRecord(index)->Up;
        }
    }
    else {
        if (page_ == 0) {
            return dq6::level::KeyTableArpha::getRecord(index)->Up;
        }
        else {
            return dq6::level::KeyTableDire::getRecord(index)->Up;
        }
    }
}

unsigned char NameKeyboard::getTableDown(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return dq6::level::KeyTableJH::getRecord(index)->down;
        }
        else {
            return dq6::level::KeyTableJK::getRecord(index)->down;
        }
    }
    else {
        if (page_ == 0) {
            return dq6::level::KeyTableArpha::getRecord(index)->down;
        }
        else {
            return dq6::level::KeyTableDire::getRecord(index)->down;
        }
    }
}

unsigned char NameKeyboard::getTableLeft(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return dq6::level::KeyTableJH::getRecord(index)->left;
        }
        else {
            return dq6::level::KeyTableJK::getRecord(index)->left;
        }
    }
    else {
        if (page_ == 0) {
            return dq6::level::KeyTableArpha::getRecord(index)->left;
        }
        else {
            return dq6::level::KeyTableDire::getRecord(index)->left;
        }
    }
}

unsigned char NameKeyboard::getTableRight(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return dq6::level::KeyTableJH::getRecord(index)->right;
        }
        else {
            return dq6::level::KeyTableJK::getRecord(index)->right;
        }
    }
    else {
        if (page_ == 0) {
            return dq6::level::KeyTableArpha::getRecord(index)->right;
        }
        else {
            return dq6::level::KeyTableDire::getRecord(index)->right;
        }
    }
}

unsigned char NameKeyboard::getTableCommand(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return dq6::level::KeyTableJH::getRecord(index)->command;
        }
        else {
            return dq6::level::KeyTableJK::getRecord(index)->command;
        }
    }
    else {
        if (page_ == 0) {
            return dq6::level::KeyTableArpha::getRecord(index)->command;
        }
        else {
            return dq6::level::KeyTableDire::getRecord(index)->command;
        }
    }
}

unsigned char NameKeyboard::getTablePosition(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return dq6::level::KeyTableJH::getRecord(index)->position;
        }
        else {
            return dq6::level::KeyTableJK::getRecord(index)->position;
        }
    }
    else {
        if (page_ == 0) {
            return dq6::level::KeyTableArpha::getRecord(index)->position;
        }
        else {
            return dq6::level::KeyTableDire::getRecord(index)->position;
        }
    }
}

int NameKeyboard::getCursorKeyType()
{
    return getKeyType(index_);
}

int NameKeyboard::getKeyType(int index)
{
    switch (getTableCommand(index)) {
        case 1:
            return 0;
        case 5:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        case 6:
            return 5;
        case 4:
            return 4;
    }
    return 6;
}

int NameKeyboard::isNeighbourKey(int dir, int index)
{
    switch (dir) {
        case 0:
            return getTableUp(index_) == getTableNo(index);
        case 1:
            return getTableDown(index_) == getTableNo(index);
        case 2:
            return getTableLeft(index_) == getTableNo(index);
        case 3:
            return getTableRight(index_) == getTableNo(index);
    }
    return 0;
}

int NameKeyboard::setCursorPosition(int position)
{
    for (int i = 0; i < 0x42; i++) {
        if (position == getTablePosition(i)) {
            index_ = i;
            return position;
        }
    }
    return 0;
}

unsigned int NameKeyboard::getCodeAtPosition(int position)
{
    for (int i = 0; i < keyCount_; i++) {
        if (position == getTablePosition(i)) {
            return getCode(i);
        }
    }
    return 0;
}

int NameKeyboard::getKeyTypeAtPosition(int position)
{
    for (int i = 0; i < keyCount_; i++) {
        if (position == getTablePosition(i)) {
            return getKeyType(i);
        }
    }
    return 6;
}
