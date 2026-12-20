#pragma ipa file
#include "main/menu/MaterielMenu_NameEdit.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/RegionInitializer.hpp"
#include "main/dss/TextConvert.hpp"
#include "main/dss/Utf8Iterator.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuJournalDraw.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/status/GameStatus.hpp"
#include "main/text/TextAPI.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov001/ngword/NgWord.hpp"

// DQ VI: the name entry menu is ARM code built without optimization; the small
// accessors of the headers stay THUMB (optimized) and are emitted out of line.


#pragma thumb on

inline void MaterielMenu_NameEdit::setStatus(EDIT_STATUS status)
{
    status_ = status;
}

inline Language status::GameStatus::getLanguage()
{
    return language_;
}

MaterielMenu_NameEdit::EDIT_STATUS MaterielMenu_NameEdit::status_;
static int s_maxCount;
static int s_count;

inline void MaterielMenu_NameEdit::setMaxCount(int count)
{
    s_maxCount = count;
}

inline void MaterielMenu_NameEdit::setInputType(INPUT_TYPE type)
{
    inputType_ = type;
}

inline int MaterielMenu_NameEdit::isCloseFlag()
{
    return closeFlag_;
}

inline int MaterielMenu_NameEdit::getMaxCount()
{
    return s_maxCount;
}

inline MaterielMenu_NameEdit::EDIT_STATUS MaterielMenu_NameEdit::getStatus()
{
    return status_;
}

inline int NameKeyboard::getIndex()
{
    return index_;
}

inline unsigned int NameKeyboard::getSpace()
{
    return space_;
}

inline void NameKeyboard::resetPage()
{
    page_ = 0;
}

#pragma thumb off

inline int menu::MenuBase::isRedraw()
{
    return redraw_;
}

inline void menu::MenuBase::setRedraw(int flag)
{
    redraw_ = flag;
}

inline int menu::MenuItem::getActive()
{
    return active_;
}

inline void menu::MenuItem::resetResult()
{
    result_ = 0;
    lastresult_ = 0;
}

inline void menu::MenuItem::setActive(int active)
{
    active_ = active;
}

#pragma optimization_level 0
#pragma dont_inline on
#pragma global_optimizer off

static int s_index[45];
static unsigned int s_nameText[45];
static unsigned int s_code[45];
static int s_keyText[66];

void MaterielMenu_NameEdit::menuSetup()
{
    setStatus(EDIT_INIT);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    keyboard_.setup();
    unused_88 = 0;
    language_ = status::g_Game.getLanguage();
    inputType_ = TYPE_NAME_EDIT;
    setMaxCount(getNameMaxCount());
    closeFlag_ = 0;
    cancelLock_ = 0;
}

void MaterielMenu_NameEdit::setMessageMode()
{
    setInputType(TYPE_MESSAGE);
    setMaxCount(0x2d);
}

void MaterielMenu_NameEdit::menuExecute()
{
    if (!isCloseFlag()) {
        if (inputType_ == TYPE_MESSAGE) {
            menu::MenuTemplate_materiel::MATERIEL_KEYBOARD_JAP_MESSAGE(&menuItem_);
        }
        else {
            menu::MenuTemplate_materiel::MATERIEL_KEYBOARD_JAP(&menuItem_);
        }
    }
}

void MaterielMenu_NameEdit::menuDraw()
{
    if (!isCloseFlag() && !gTownMenu_MESSAGE.isOpen()) {
        int message = 0;
        getNamePointer(s_nameText);
        message = getPromptMessage();
        int isMessage;
        if (inputType_ == TYPE_MESSAGE) {
            isMessage = 1;
        }
        else {
            isMessage = 0;
        }
        if (isMessage) {
            drawMenuFrame(0, 0x48, 0x100, 0x78, 0x60, -1);
            drawMessageInput(message);
        }
        else {
            drawMenuFrame(0x38, 0x10, 0xa0, 0x20, -1, -1);
            drawNameInput(message);
        }
        if (isRedraw()) {
            for (int i = 0; i < 0x42; i++) {
                s_keyText[i] = 0;
            }
            buildKeyLabels();
            drawNameEditCharTable(s_keyText, isMessage);
        }
        menuItem_.drawActive();
    }
}

void MaterielMenu_NameEdit::buildKeyLabels()
{
    static char s_keyChar[0x14a];
    int pos = 0;
    for (int i = 0; i < 0x42; i++) {
        s_keyText[i] = (int)&s_keyChar[pos];
        if (keyboard_.isTextKey(i)) {
            pos += unpackCharCode(keyboard_.getCodeAtPosition(i), &s_keyChar[pos]);
            s_keyChar[pos] = 0;
            pos++;
        }
        else {
            s_keyText[i] = keyboard_.getCodeAtPosition(i);
        }
    }
}

int MaterielMenu_NameEdit::getPromptMessage()
{
    switch (inputType_) {
        case TYPE_MESSAGE:
            return 0xf55a8;
        case TYPE_NAME_EDIT:
            return 0xf54d5;
    }
    return 0;
}

void MaterielMenu_NameEdit::drawMessageInput(int message)
{
    unsigned int text[45];
    for (int i = 0; i < 0x2d; i++) {
        text[i] = 0;
    }
    drawNameEditCommentField(s_nameText, s_count);
    drawMenuFrame(0, 0, 0x100, 0x48, -1, -1);
    drawCenteredMessage(&message, 8, 0x4a, 0xf0, 0x58);
}

void MaterielMenu_NameEdit::drawNameInput(int message)
{
    int blink = 0;
    if (cursorTimer_ == 15) {
        (void)0;
    }
    if (cursorTimer_ > 30) {
        cursorTimer_ = 0;
    }
    if (cursorTimer_ >= 15) {
        blink = 1;
    }
    cursorTimer_++;
    drawNameEditField(language_, s_nameText, s_count, getMaxCount(), blink, 0);
    drawMenuFrame(0, 0x30, 0x100, 0x78, 0x48, -1);
    drawCenteredMessage(&message, 8, 0x4a, 0xf0, 0x2c);
}

void MaterielMenu_NameEdit::menuUpdate()
{
    if (isCloseFlag()) {
        close();
        return;
    }
    if (getStatus() == EDIT_INIT) {
        setStatus(EXEC);
    }
    if (getStatus() == EXEC && !gTownMenu_MESSAGE.isOpen()) {
        commandUpdate();
    }
}

void MaterielMenu_NameEdit::commandUpdate()
{
    int active = menuItem_.getActive();
    int result = menuItem_.execInput();
    if (result != menu::MenuItem::MENUITEM_RESULT_NONE) {
        if (result == menu::MenuItem::MENUITEM_RESULT_OK) {
            menuItem_.resetResult();
            unsigned int code = keyboard_.getPressedCode();
            int index = keyboard_.getIndex();
            if (code & 0x80000000) {
                onSpecialKey();
            }
            else {
                appendChar(index, code);
            }
            setRedraw(1);
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_CANCEL || result == menu::MenuItem::MENUITEM_RESULT_SUPERCANCEL) {
            menuItem_.resetResult();
            if (s_count == 0) {
                if (cancelLock_ == 0) {
                    endMenu(CANCEL);
                }
            }
            else {
                deleteLastChar();
                setRedraw(1);
            }
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_CHANGE) {
            int move = active - menuItem_.getActive();
            if (move == -1) {
                result = menu::MenuItem::MENUITEM_RESULT_RIGHT;
            }
            if (move == 1) {
                result = menu::MenuItem::MENUITEM_RESULT_LEFT;
            }
            if (move < -1) {
                result = menu::MenuItem::MENUITEM_RESULT_DOWN;
            }
            if (move > 1) {
                result = menu::MenuItem::MENUITEM_RESULT_UP;
            }
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_UP) {
            menuItem_.setActive(keyboard_.moveCursorUp());
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_DOWN) {
            menuItem_.setActive(keyboard_.moveCursorDown());
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_LEFT) {
            menuItem_.setActive(keyboard_.moveCursorLeft());
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_RIGHT) {
            menuItem_.setActive(keyboard_.moveCursorRight());
        }
    }
    else if ((dss::g_Pad.edge() & 8) && s_count > 0) {
        int position = keyboard_.setCursorPosition(0x41);
        menuItem_.setActive(position);
    }
}

void MaterielMenu_NameEdit::appendChar(int index, unsigned int code)
{
    if (s_count < getMaxCount()) {
        s_count++;
    }
    s_code[s_count - 1] = code;
    s_index[s_count - 1] = index;
    if (s_count == getMaxCount()) {
        int position = keyboard_.setCursorPosition(0x41);
        menuItem_.setActive(position);
    }
}

void MaterielMenu_NameEdit::replaceLastChar(int index, unsigned int code)
{
    if (s_count > 0) {
        s_code[s_count - 1] = code;
        s_index[s_count - 1] = index;
    }
    else {
        s_code[0] = code;
        s_index[0] = index;
    }
    if (s_count == getMaxCount()) {
        int position = keyboard_.setCursorPosition(0x41);
        menuItem_.setActive(position);
    }
}

void MaterielMenu_NameEdit::deleteLastChar()
{
    if (s_count > 0) {
        s_count--;
        s_code[s_count] = 0;
        s_index[s_count] = 0;
    }
}

bool MaterielMenu_NameEdit::judgeNameEnable()
{
    bool space = true;
    int badWord = 0;
    if (inputType_ == TYPE_NAME_EDIT) {
        trimSpaces();
    }
    for (int i = 0; i < s_count; i++) {
        if (s_code[i] != keyboard_.getSpace()) {
            space = false;
        }
    }
    if (space) {
        clearName();
        menuItem_.setActive(0);
        keyboard_.setCursorPosition(0);
        endMenu(ERROR_S);
        return false;
    }
    char name[0x100];
    Utf8Iterator src;
    src.setText(getNameUTF8());
    Utf8Iterator dst;
    dst.initBuffer(name, 0x100);
    int c = src.getChar();
    while (c != 0) {
        c = src.getChar();
        src.nextChar();
        if (c == 0) {
            break;
        }
        c = NgWordList::convertChar(c);
        if (c == '.') {
            c = ' ';
        }
        dst.putChar(c);
    }
    dst.putChar(0);
    if (CheckBadWord(name)) {
        badWord = 1;
    }
    if (inputType_ == TYPE_NAME_EDIT) {
        if (isNameTooWide(getNameUTF8())) {
            badWord = 1;
        }
    }
    if (badWord) {
        endMenu(ERROR_S);
        return false;
    }
    if (s_count > 0) {
        return true;
    }
    return false;
}

void MaterielMenu_NameEdit::trimSpaces()
{
    int found = 0;
    int trailing = 0;
    int leading = 0;
    int count = 0;
    for (int i = 0; i < s_count; i++) {
        if (s_code[i] == keyboard_.getSpace()) {
            if (found == 0) {
                leading++;
            }
            else {
                trailing = 1;
                count++;
            }
        }
        else {
            found = 1;
            trailing = 0;
            count = 0;
        }
    }
    for (int i = 0; i < s_count; i++) {
        int src = i + leading;
        if (src < 0x2d) {
            s_code[i] = s_code[i + leading];
            s_index[i] = s_index[i + leading];
        }
        else {
            s_code[i] = 0;
            s_index[i] = 0;
        }
    }
    s_count -= leading;
    if (trailing) {
        for (int i = 0; i < count; i++) {
            s_count--;
            s_code[s_count] = 0;
            s_index[s_count] = 0;
        }
    }
}

void MaterielMenu_NameEdit::onSpecialKey()
{
    unsigned int code = s_code[0];
    int index = s_index[0];
    if (s_count > 0) {
        code = s_code[s_count - 1];
        index = s_index[s_count - 1];
    }
    switch (keyboard_.getCursorKeyType()) {
        case 1:
            deleteLastChar();
            break;
        case 5:
            if (judgeNameEnable()) {
                endMenu(COMPLETE);
            }
            break;
        case 2:
        case 3:
            if (s_count > 0) {
                unsigned int dakuten = keyboard_.getDakutenCode(index, code);
                int key = keyboard_.getDakutenKey(index, code);
                if (dakuten != -1) {
                    replaceLastChar(key, dakuten);
                }
            }
            break;
    }
}

void MaterielMenu_NameEdit::endMenu(EDIT_STATUS status)
{
    keyboard_.cleanup();
    close();
    setStatus(status);
}

void MaterielMenu_NameEdit::clearName()
{
    for (int i = 0; i < 0x2d; i++) {
        s_code[i] = (unsigned int)"@\x81@";
        s_index[i] = 0;
        s_nameText[i] = 0;
    }
    s_count = 0;
}

char* MaterielMenu_NameEdit::getNameUTF8()
{
    static char s_name[0x89];
    static char s_nameUTF8[0x89];
    int length = 0;
    for (int i = 0; i < s_count; i++) {
        length += unpackCharCode(s_code[i], &s_nameUTF8[length]);
    }
    s_nameUTF8[length] = 0;
    convertUtf8ToSjisWork(s_nameUTF8);
    Utf8Iterator src;
    src.setText(s_nameUTF8);
    Utf8Iterator dst;
    dst.initBuffer(s_name, 0x89);
    while (true) {
        int c = src.getChar();
        src.nextChar();
        if (c == 0) {
            break;
        }
        switch (c) {
            case 0x24d5:
                c = 0x80;
                break;
            case 0x24d6:
                c = 0x81;
                break;
            case 0x24d7:
                c = 0x82;
                break;
            case 0x24d8:
                c = 0x83;
                break;
            case 0x24d9:
                c = 0x84;
                break;
            case 0x24c6:
                c = 0x85;
                break;
        }
        dst.putChar(c);
    }
    dst.putChar(0);
    return s_name;
}

void MaterielMenu_NameEdit::getNamePointer(unsigned int* pointer)
{
    static char s_nameChar[0xb5];
    int pos = 0;
    for (int i = 0; i < s_count; i++) {
        pointer[i] = (unsigned int)&s_nameChar[pos];
        pos += unpackCharCode(s_code[i], &s_nameChar[pos]);
        s_nameChar[pos] = 0;
        pos++;
    }
}

int MaterielMenu_NameEdit::unpackCharCode(unsigned int code, char* buf)
{
    int size = 0;
    for (int i = 3; i >= 0; i--) {
        unsigned char c = code >> (i * 8);
        if (c) {
            buf[size] = c;
            size++;
        }
    }
    return size;
}

void MaterielMenu_NameEdit::setDefaultName(const char* str)
{
    unsigned int code = 0;
    int rest = 0;
    for (int i = 0; (unsigned char)str[i] != 0; i++) {
        if (((unsigned char)str[i] | 0x3f) == 0x3f) {
            rest = 0;
        }
        if (((unsigned char)str[i] | 0x1f) == 0xdf) {
            rest = 1;
        }
        if (((unsigned char)str[i] | 0x0f) == 0xef) {
            rest = 2;
        }
        if (rest == 0) {
            code |= (unsigned char)str[i];
        }
        else {
            code |= (unsigned char)str[i] << (rest * 8);
        }
        if (--rest < 0) {
            appendDefaultChar(code);
            code = 0;
            rest = 0;
        }
    }
    keyboard_.resetPage();
}

void MaterielMenu_NameEdit::appendDefaultChar(unsigned int code)
{
    s_code[s_count] = code;
    s_index[s_count] = keyboard_.getKeyOfCode(code);
    s_count++;
}

int MaterielMenu_NameEdit::getNameMaxCount()
{
    if (getGameRegion() == 1) {
        return 4;
    }
    return 8;
}
