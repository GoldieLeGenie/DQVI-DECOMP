// thumb from the top: the inline Vector2<int> constructor it emits is thumb code in DQ VI
#pragma thumb on
#include "main/window/MapPoint.hpp"
#include "main/dss/DisplayManager.hpp"
#include "nnsys/g3d.hpp"

int gMapPointsShown;
int gMapPointsKeepOutside;
static dss::Fix32Vector3 s_pointPos[64];
static dss::Vector2<int> s_pointScreenPos[64][2];

void setProjectedPointPos(int index, dss::Fix32Vector3& pos)
{
    s_pointPos[index] = pos;
}

dss::Vector2<int>* getProjectedPointScreenPos(int index)
{
    return &s_pointScreenPos[index][getDisplayFrame() & 1];
}

extern "C" void projectMapPoints(void)
{
    if (gMapPointsShown) {
        int screen = (getDisplayFrame() & 1) ? 1 : 0;
        for (int i = 0; i < 64; i++) {
            if (func_020165b0((VecFx32*)&s_pointPos[i], &s_pointScreenPos[i][screen].vx, &s_pointScreenPos[i][screen].vy) == -1 && gMapPointsKeepOutside == 0) {
                s_pointScreenPos[i][screen].vx = -1;
                s_pointScreenPos[i][screen].vy = -1;
            }
        }
    }
}
