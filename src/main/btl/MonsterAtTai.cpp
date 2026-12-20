#pragma thumb on
#include "main/btl/MonsterData.hpp"
#include "main/data/FileLoader.hpp"

int getMonsterAtWidth(void* data, int index);
int getMonsterLinkIndex(short (*linkList)[2], int monster);
int loadMonsterLinkList(short (*linkList)[2]);

int btl::getMonsterWidthInt(int monsterIndex)
{
    int index = getMonsterLinkIndex(MonsterLinkList, monsterIndex);
    int width = getMonsterAtWidth(MonsterAtTaiData, index);
    if (width & 1) {
        width++;
    }
    return width;
}

void loadMonsterAtTai(void* buffer)
{
    dss::g_File.loadToBuffer("DATA/MONSTER/monster_at.bin", buffer, 1);
    dss::g_File.getSize();
    dss::g_File.loadToBuffer("DATA/MONSTER/monster_tai.bin", (unsigned char*)buffer + 0x910, 1);
    dss::g_File.getSize();
}

int getMonsterAtWidth(void* data, int index)
{
    return ((short*)data)[index * 4];
}

int getMonsterTaiHeight(void* data, int monster)
{
    signed char* tai = (signed char*)data + 0x910 + monster * 8;
    return tai[3] - tai[5];
}

int getMonsterTaiWidth(void* data, int monster)
{
    signed char* tai = (signed char*)data + 0x910 + monster * 8;
    return tai[2] - tai[4];
}

int getMonsterTaiOffset(void* data, int monster)
{
    return ((signed char*)data + monster * 8)[0x914];
}

int loadMonsterLinkList(short (*linkList)[2])
{
    dss::g_File.loadToBuffer("DATA/MONSTER/link_list.dat", linkList, 1);
    return dss::g_File.getSize();
}

int getMonsterLinkIndex(short (*linkList)[2], int monster)
{
    return *(short*)((char*)linkList + (monster * 4 + 2));
}
