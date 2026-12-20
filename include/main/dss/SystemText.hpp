#pragma once
#include <globaldefs.h>



// DQ VI: the system text resources are an object (DQ V:  and free functions).
class SystemText
{
public:
    void* resources_[5];                       // character, font, palettes

    void initialize(void* res0, void* res1, void* res2, void* res3, void* res4);   // set the resources
    void* getData(int index);                  // character resource
    void* getPalette(int index);               // palette resource
    void loadChars(int type, int screen1, int screen2);     // transfer the characters
    void loadPalettes(int type, int screen1, int screen2);  // transfer the palettes
};
extern SystemText g_SystemText;
