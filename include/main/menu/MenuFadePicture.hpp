#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/data/DataObject.hpp"

// DQ VI: a menu that shows a 16-color picture (tiles and palette files) and fades it in
// (methods at 0x020854d0, global in MenuInstances.cpp)
struct MenuFadePicture : menu::MenuBase {
    DataObject tiles_;                          // 0x1C
    DataObject palette_;                        // 0x2C
    int brightness_;                            // 0x3C fixed point, raised by 0x844 each frame up to 0x1f000
    int x_;                                     // 0x40
    int y_;                                     // 0x44
    int w_;                                     // 0x48
    int h_;                                     // 0x4C

    ~MenuFadePicture();
    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void load(const char* tilesPath, const char* palettePath);
    void cleanup();                             // releases both files
};

extern MenuFadePicture gMenuFadePicture;
