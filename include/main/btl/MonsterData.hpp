#pragma once
#include <globaldefs.h>

namespace btl {
    int getMonsterWidthInt(int monsterIndex);
    extern short MonsterLinkList[288][2];       // DQ VI: defined in the battle, town and field overlays (same address)
    extern unsigned char MonsterAtTaiData[0x1220];  // DQ VI: monster_at.bin, then monster_tai.bin at 0x910
}

void loadMonsterAtTai(void* buffer);            // main 0x0202029c: DATA/MONSTER/monster_at.bin and monster_tai.bin

extern short MonsterData[311][5];
extern short MonsterTaiData[310][5];
// DQ VI: monster_tai.bin records (8 bytes, at MonsterAtTaiData + 0x910)
int getMonsterTaiWidth(void* data, int monster);    // main 0x020202f8: byte 2 - byte 4
int getMonsterTaiHeight(void* data, int monster);   // main 0x020202e0: byte 3 - byte 5
int getMonsterTaiOffset(void* data, int monster);   // main 0x02020310: byte 4
