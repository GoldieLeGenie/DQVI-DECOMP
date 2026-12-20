#pragma once
#include <globaldefs.h>
#include "main/menu/MenuDisplay.hpp"
#include "main/text/TextAPI.hpp"

struct MenuTextDisplay;
struct MenuWindowFrame;

// Message window layout, one per eMessageWindow type
struct MessageWindowConfig {
    int type_;                                  // 0x00
    int x_;                                     // 0x04
    int y_;                                     // 0x08
    int width_;                                 // 0x0C
    int height_;                                // 0x10
    int margin_;                                // 0x14
    int nameX_;                                 // 0x18
    int nameY_;                                 // 0x1C
    int lineCount_;                             // 0x20
    int extraHeight_;                                 // 0x24
    int intervalCursor_;                        // 0x28
    int lastCursor_;                            // 0x2C
    int font_;                                  // 0x30
    int fontHeight_;                            // 0x34
    int lineSpace_;                             // 0x38
    int scrollSpeed_;                           // 0x3C
    int frameType_;                             // 0x40
    int printSpeed_;                            // 0x44
    int wait_;                                  // 0x48
    int waitProgFrames_;                                 // 0x4C
    int sound_;                                 // 0x50
    int keySe_;                                 // 0x54 DQ VI: the key sound plays (DQ V: centerText_)
    int centerText_;                            // 0x58 DQ VI
    int clearLines_;                            // 0x5C DQ VI: 1: the lines are cleared instead of scrolled
};

// Message window drawn on the sub screen (gMenuDisplays.message_)
struct MessageWindow : MenuDisplay {
    int windowType_;                            // 0x030
    MessageWindowConfig* config_;            // 0x034 DQ VI: points to configCopy_
    MessageWindowConfig configCopy_;         // 0x038 DQ VI: the window works on a copy of its config
    int messageSpeed_;                          // 0x098 DQ VI: 1..3 change the scroll / print speeds of window 1
    int centerText_;                            // 0x09C
    int lineCount_;                             // 0x0A0
    int lineHeight_;                            // 0x0A4
    int scrollSpeed_;                           // 0x0A8
    int width_;                                 // 0x0AC
    int height_;                                // 0x0B0
    MenuWindowFrame* frame_;                    // 0x0B4
    MenuTextDisplay* namePlate_;             // 0x0B8
    MenuTextDisplay* lines_[4];              // 0x0BC
    MenuTextDisplay* freeLines_[4];          // 0x0CC
    char name_[0x104];                          // 0x0DC
    char text_[0x800];                          // 0x1E0
    int unused_9e0;                                // 0x9E0
    Utf8Iterator iterator_;                  // 0x9E4
    int state_;                                 // 0xA08
    MenuTextDisplay* waitLine_;              // 0xA0C
    int intervalCursor_;                        // 0xA10
    int lastCursor_;                            // 0xA14
    int cursor_;                                // 0xA18
    int scroll_;                                // 0xA1C
    int clearLines_;                            // 0xA20 DQ VI: 1: clear instead of scroll; restart(0) sets 2
    int keyWait_;                               // 0xA24
    int keySound_;                              // 0xA28
    int keyTimer_;                              // 0xA2C
    int wait_;                                  // 0xA30
    int waitProgFlag_;                          // 0xA34
    int waitProg_;                              // 0xA38
    int shakeRequest_;                          // 0xA3C
    int shake_;                                 // 0xA40
    int shakeCount_;                            // 0xA44
    int shakeRepeat_;                           // 0xA48
    int shakeX_;                                // 0xA4C
    int shakeY_;                                // 0xA50
    int printDelayRequest_;                     // 0xA54
    int printDelayCount_;                       // 0xA58
    int printDelay_;                            // 0xA5C
    int waitRequest_;                           // 0xA60 DQ VI: next window's configCopy_.wait_
    int sound_;                                 // 0xA64
    int soundTimer_;                            // 0xA68
    int soundSpeed_;                            // 0xA6C
    int nameIndex_;                             // 0xA70
    int nameCount_;                             // 0xA74
    int keySe_;                                 // 0xA78 DQ VI: config keySe_ != 0
    char names_[32][0x80];                      // 0xA7C

    MessageWindow();
    virtual void setup(int id);
    virtual void update(OamBuffer* main, OamBuffer* sub);
    virtual void execute(OamBuffer* main, OamBuffer* sub);
    virtual void draw(OamBuffer* main, OamBuffer* sub);
    void setName(const char* name);
    void setText(const char* text);
    void appendText(const char* text);
    void setWindowType(int type);
    void startWindow();
    void updateNameFrame();
    void executeState();
    void stateIdle();
    void stateNextLine();
    void statePrint();
    void stateScroll();
    void stateWaitKey();
    void stateWaitProg();
    void stateFinish();
    void initLines();
    MenuTextDisplay* allocLine();
    MenuTextDisplay* getFirstLine();
    MenuTextDisplay* getLastLine();
    void releaseFirstLine();
    int isEndChar(int c);
    int isNewlineChar(int c);
    int isControlCode(int c);
    void skipNewlines(TextIterator* it);
    void openWindow(int type, const char* name, const char* text);
    void addText(const char* text);
    void addWaitKey();
    void addWaitProg();
    void addControlCode(int code);
    void clearNames();
    void addName(const char* name);
    void nextName();
    const char* getCurrentName();
    void restart(int flag);                     // DQ VI: flag
    void setCursor(int cursor);                 // DQ VI
    int isWaitTrigger();
    int isFinish();
    int isEnd();
    bool isWaitProg();
    void clearWaitTriggerSE();
    void clearWaitTriggerNoSE();
    void setWaitProg(int flag);

    TextIterator* getIterator();
};


extern int gMessageShakeX[8];             // shake offsets x
extern int gMessageShakeY[8];             // shake offsets y
