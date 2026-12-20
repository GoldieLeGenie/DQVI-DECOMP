#include "ov019/townmenu/town_status/TownMenu_STATUS.hpp"

#pragma thumb on

int getRootMenuKind(int index)
{
    int kind = 0;
    switch (index) {
        case 0:
            kind = 8;
            break;
        case 1:
            kind = 2;
            break;
        case 2:
            kind = 3;
            break;
        case 3:
            kind = 0;
            break;
        case 4:
            kind = 4;
            break;
        case 5:
            kind = 1;
            break;
    }
    return kind;
}

int getRootMenuName(int index)
{
    int name = 0;
    switch (index) {
        case 0:
            name = 0xf5244;
            break;
        case 1:
            name = 0xf5245;
            break;
        case 2:
            name = 0xf5246;
            break;
        case 3:
            name = 0xf5247;
            break;
        case 4:
            name = 0xf5248;
            break;
        case 5:
            name = 0xf5249;
            break;
    }
    return name;
}

int getItemCommandNameList(int* list, int type)
{
    int tactics[6] = {0xf5281, 0xf5282, 0xf5283, 0xf5284, 0xf5285, 0xf5286};
    int i = 0;
    switch (type) {
        case 0:
            list[0] = tactics[0];
            list[1] = tactics[1];
            list[2] = tactics[2];
            list[3] = tactics[5];
            return 4;
        case 1:
            list[0] = tactics[0];
            list[1] = tactics[1];
            list[2] = tactics[2];
            list[3] = tactics[3];
            list[4] = tactics[5];
            return 5;
        case 2:
            list[0] = tactics[0];
            list[1] = tactics[1];
            list[2] = tactics[2];
            list[3] = tactics[4];
            list[4] = tactics[5];
            return 5;
        case 3:
            for (; i < 6; i++) {
                list[i] = tactics[i];
            }
            i = 6;
            break;
    }
    return i;
}

int getOperationName(int index)
{
    int name = 0;
    switch (index) {
        case 0:
            name = 0xf533e;
            break;
        case 1:
            name = 0xf533f;
            break;
        case 2:
            name = 0xf5340;
            break;
        case 3:
            name = 0xf5341;
            break;
        case 4:
            name = 0xf5342;
            break;
        case 5:
            name = 0xf5343;
            break;
        case 6:
            name = 0xf5344;
            break;
        case 7:
            name = 0xf5345;
            break;
    }
    return name;
}

int getEquipTypeName(int type)
{
    int name = 0;
    switch (type) {
        case 0:
            name = 0xf51f9;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            name = 0xf51fa;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            name = 0xf52f1;
            break;
    }
    return name;
}

