#pragma ipa file
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov013/materielmenu/shop/MaterielMenu_SHOP_MANAGER.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuDataCommon.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/UseItem.hpp"
#include "ov012/casino/PokerManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/leveldata/DreamSpeakingList.hpp"
#include "main/text/TextAPI.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/leveldata/JobTraitMessage.hpp"
#include "main/leveldata/ArenaParam.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/SlimeCurlingData.hpp"
#include "main/leveldata/CharacterInitData.hpp"
#include "main/leveldata/CurlingCourceMenu.hpp"

using menu::MaterielMenuPlayerControl;
using menu::MenuStatusInfo;
using menu::MenuDataCommon;

#define PARTS_END {0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00}

struct Int4 {
    int v[4];
};
extern const Int4 s_paramInit_0217e24c;
extern const Int4 s_paramInit_0217e64c;
extern const Int4 s_paramInit_0217e764;
extern const Int4 s_paramInit_0217ed60;

// parts lists, value strings and dummy arrays (their definition order sets the .data/.rodata layout)
extern MenuParts s_parts_021857f8[];
extern char s_str_02184c0c[];
extern MenuParts s_parts_02184e20[];
extern MenuParts s_parts_02184e90[];
union U_s_parts_0218608c {
    MenuParts parts[6];
    int align;
};
extern U_s_parts_0218608c s_parts_0218608c;
extern MenuParts s_parts_02185830[];

static char s_str_02184c1c[8] = "\xff\xfe\xa7$";

static MenuParts s_parts_02184fe0[] = {
    {0x19, 0x08, (short)0xf000, 0, 0x08, 0x70, 0xa0, 0x18},
    PARTS_END,
};

static union {
    MenuParts parts[6];
    int align;
} s_parts_02185e40 = {{
    {0x0c, 0xf4, 0x0000, 0, 0xb0, 0x00, 0x18, 0x18},
    {0x0f, 0x0a, (short)0xf000, 1, 0xca, 0x0a, 0x08, 0x0c},
    {0x0d, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x78, 0x0c},
    {0x0f, 0x0a, (short)0xf000, 3, 0xda, 0x0a, 0x08, 0x0c},
    {0x0c, 0xf4, 0x0000, 4, 0xe0, 0x00, 0x18, 0x18},
    PARTS_END,
}};

static MenuParts s_parts_021852fe[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x00, 0x30, 0x0a},
    {0x0d, 0x08, (short)0xf000, 1, 0x40, 0x00, 0x48, 0x0a},
    PARTS_END,
};

static MenuParts s_parts_02184eac[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x0c, 0x00, 0x08, 0x0c},
    PARTS_END,
};

static union {
    MenuParts parts[5];
    int align;
} s_parts_02185b28 = {{
    {0x0f, 0x08, (short)0xf000, 0, 0x0c, 0x00, 0x0a, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x0a, 0x10},
    {0x0f, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x0a, 0x10},
    {0x0c, 0xf4, 0x0000, 3, 0x10, 0x08, 0x18, 0x18},
    PARTS_END,
}};

static MenuParts s_parts_02184cb4[] = {
    {0x0d, 0x08, (short)0xf100, 0, 0x18, 0x08, 0x6c, 0x0a},
    PARTS_END,
};

static MenuParts s_parts_02185328[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x7c, 0x30, 0x0a},
    {0x0d, 0x08, (short)0xf000, 1, 0x34, 0x7c, 0x48, 0x0a},
    PARTS_END,
};

static char s_str_02184bfc[8] = "\xff\xfe\xa7$";

static union {
    MenuParts parts[8];
    int align;
} s_parts_021861a8 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x08, 0x28, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x58, 0x08, 0x10, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x68, 0x08, 0x28, 0x10},
    {0x0d, 0x08, (short)0xf000, 3, 0x3a, 0x20, 0x58, 0x10},
    {0x0d, 0x08, (short)0xf000, 4, 0x42, 0x2c, 0x28, 0x10},
    {0x0d, 0x0b, (short)0xf000, 5, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0b, (short)0xf000, 6, 0x00, 0x00, 0x28, 0x10},
    PARTS_END,
}};

static MenuParts s_parts_0218537c[] = {
    {0x0c, 0xf0, 0x0000, 0, 0x00, 0xa0, 0x20, 0x20},
    {0x0d, 0x08, (short)0xf000, 1, 0x28, 0xaa, 0x50, 0x10},
    PARTS_END,
};

static union {
    MenuParts parts[5];
    int align;
} s_parts_02185bb8 = {{
    {0x0f, 0x0a, (short)0xf000, 0, 0x20, 0x8c, 0x10, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x30, 0x8c, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0x30, 0x8c, 0x10, 0x10},
    {0x0c, 0xf4, 0x0000, 3, 0x40, 0x84, 0x18, 0x18},
    PARTS_END,
}};

static MenuParts s_parts_021853a6[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x14, 0x00, 0x60, 0x0c},
    {0x0d, 0x0a, (short)0xf000, 1, 0x78, 0x00, 0x50, 0x0c},
    PARTS_END,
};

static char s_str_02184c2c[8] = "\xff\xfe\xa7$";

static union {
    MenuParts parts[5];
    int align;
} s_parts_02185c48 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0xb8, 0x88, 0x50, 0x10},
    {0x0d, 0x09, (short)0xf000, 1, 0xa5, 0x88, 0x50, 0x10},
    {0x0d, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0b, (short)0xf000, 3, 0x00, 0x00, 0x08, 0x10},
    PARTS_END,
}};

// not in the ROM (unreferenced, dead-stripped): only shapes mwcc's object order
char s_unusedLayout15[37];

static union {
    MenuParts parts[19];
    int align;
} s_parts_0218663c = {{
    {0x0f, 0x0a, (short)0xf000, 0, 0x08, 0x18, 0x28, 0x0a},
    {0x0d, 0x08, (short)0xf000, 1, 0x38, 0x18, 0x68, 0x0a},
    {0x0d, 0x08, (short)0xf000, 2, 0x98, 0x18, 0x50, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 3, 0x98, 0x18, 0x50, 0x0a},
    {0x0d, 0x08, (short)0xf000, 4, 0x98, 0x28, 0x38, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 5, 0x98, 0x28, 0x50, 0x0a},
    {0x0d, 0x08, (short)0xf000, 6, 0x98, 0x38, 0x50, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 7, 0x98, 0x38, 0x50, 0x0a},
    {0x0d, 0x08, (short)0xf000, 8, 0x98, 0x48, 0x50, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 9, 0x98, 0x48, 0x50, 0x0a},
    {0x0d, 0x08, (short)0xf000, 10, 0x98, 0x58, 0x50, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 11, 0x98, 0x58, 0x50, 0x0a},
    {0x0d, 0x08, (short)0xf000, 12, 0x98, 0x68, 0x50, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 13, 0x98, 0x68, 0x50, 0x0a},
    {0x0d, 0x0a, (short)0xf000, 14, 0x88, 0x78, 0x60, 0x0a},
    {0x0d, 0x0a, (short)0xf000, 15, 0x88, 0x88, 0x60, 0x0a},
    {0x0d, 0x08, (short)0xf000, 16, 0xa8, 0x98, 0x40, 0x0a},
    {0x0d, 0x08, (short)0xf000, 17, 0x30, 0x18, 0x68, 0x0a},
    PARTS_END,
}};

static char s_str_02184be4[8] = "\xff\xfe\xa9$";

static MenuParts s_parts_02184d78[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x10, 0x0c, 0x78, 0x0c},
    PARTS_END,
};

static MenuParts s_parts_021853d0[] = {
    {0x14, 0xc0, 0x0000, -1, 0x04, 0x10, 0x20, 0x18},
    {0x0c, 0xf1, 0x0000, 0, 0x00, 0x00, 0x20, 0x20},
    PARTS_END,
};

static MenuParts s_parts_02184de8[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x88, 0x08, 0x60, 0x0a},
    PARTS_END,
};

static MenuParts s_parts_021853fa[] = {
    {0x0f, 0x0a, (short)0xf000, 0, 0x14, 0x80, 0x30, 0x0a},
    {0x0d, 0x0a, (short)0xf000, 1, 0x28, 0x80, 0x28, 0x0a},
    PARTS_END,
};

static MenuParts s_parts_02185424[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x3a, 0x38, 0x50, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x42, 0x44, 0x50, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02184ffc[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0xaa, 0x04, 0x58, 0x10},
    PARTS_END,
};

static char s_str_02184bd4[8] = "\xff\xfe\xac$";

static MenuParts s_parts_02184e58[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x88, 0x10, 0x70, 0x10},
    PARTS_END,
};

static char s_str_02184bbc[4] = ":";

static MenuParts s_parts_02185478[] = {
    {0x0d, 0x09, (short)0xf100, 0, 0x00, 0x78, 0x100, 0x0a},
    {0x0d, 0x09, (short)0xf100, 1, 0x00, 0x92, 0x100, 0x2e},
    PARTS_END,
};

static char s_str_02184bc0[4] = ":";

static char s_str_02184c24[8] = "\xff\xfe\xa7$";

static char s_str_02184c14[8] = "\xff\xfe\xa7$";

static MenuParts s_parts_02184f00[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0xaa, 0xa0, 0x10},
    PARTS_END,
};

static union {
    MenuParts parts[6];
    int align;
} s_parts_02185ee8 = {{
    {0x0c, 0xf4, 0x0000, 0, 0xb0, 0x00, 0x18, 0x18},
    {0x0f, 0x0a, (short)0xf000, 1, 0xca, 0x0a, 0x08, 0x0c},
    {0x0d, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x78, 0x0c},
    {0x0f, 0x0a, (short)0xf000, 3, 0xda, 0x0a, 0x08, 0x0c},
    {0x0c, 0xf4, 0x0000, 4, 0xe0, 0x00, 0x18, 0x18},
    PARTS_END,
}};

static MenuParts s_parts_02184f1c[] = {
    {0x0c, 0xf4, 0x0000, 0, 0x18, 0x08, 0x18, 0x18},
    PARTS_END,
};

static MenuParts s_parts_021858a0[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x1c, 0x16, 0x70, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x1c, 0x28, 0x70, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x1c, 0x3a, 0x70, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02184f38[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x48, 0x18, 0x0e, 0x0e},
    PARTS_END,
};

static MenuParts s_parts_021858d8[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0xa0, 0x6a, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x10, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0xc0, 0x6a, 0x38, 0x10},
    PARTS_END,
};

static char s_str_02184bec[8] = "\xff\xfe\xa7$";

static MenuParts s_parts_02184f70[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0x08, 0x8c, 0x88, 0x10},
    PARTS_END,
};

static char s_str_02184c04[8] = "\xff\xfe\xa7$";

static MenuParts s_parts_021854cc[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x14, 0x08, 0x10, 0x0a},
    {0x0d, 0x08, (short)0xf000, 1, 0x28, 0x08, 0x60, 0x0a},
    PARTS_END,
};

static MenuParts s_parts_021854f6[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x00, 0x98, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0xa0, 0x00, 0x58, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02185520[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x88, 0x08, 0x40, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0xc0, 0x08, 0x38, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02184ec8[] = {
    {0x0f, 0x08, (short)0xf000, 0, 0x00, 0x00, 0x08, 0x10},
    PARTS_END,
};

static MenuParts s_parts_0218554a[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x88, 0x1a, 0x38, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0xc0, 0x1a, 0x38, 0x10},
    PARTS_END,
};

// not in the ROM (unreferenced, dead-stripped): only shapes mwcc's object order
char s_unusedLayout45[6];

static MenuParts s_parts_02185948[] = {
    {0x14, 0xc0, 0x0000, -1, 0x00, 0x08, 0x68, 0x18},
    {0x0e, 0x08, (short)0xf000, 0, 0x04, 0x08, 0x40, 0x18},
    {0x0c, 0xf0, 0x0000, 1, 0x48, 0x00, 0x20, 0x20},
    PARTS_END,
};

static union {
    MenuParts parts[5];
    int align;
} s_parts_02185d20 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x70, 0x80, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0x08, 0x80, 0x1c, 0x10},
    {0x0d, 0x0a, (short)0xf000, 2, 0x28, 0x80, 0x0c, 0x10},
    {0x0f, 0x0a, (short)0xf000, 3, 0x10, 0x80, 0x44, 0x10},
    PARTS_END,
}};

static MenuParts s_parts_02184d40[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x12, 0x0a, 0x48, 0x10},
    PARTS_END,
};

static union {
    MenuParts parts[6];
    int align;
} s_parts_02185f90 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x08, 0x80, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x0c, 0x14, 0x10, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x18, 0x14, 0x40, 0x10},
    {0x0d, 0x0a, (short)0xf000, 3, 0x80, 0x08, 0x50, 0x10},
    {0x0c, 0xf0, 0x0000, 4, 0xd8, 0x04, 0x20, 0x20},
    PARTS_END,
}};

static MenuParts s_parts_021855c8[] = {
    {0x14, 0xc0, 0x0000, -1, 0x04, 0x00, 0x21, 0x10},
    {0x0d, 0x09, (short)0xf000, 0, 0x00, 0x02, 0x29, 0x10},
    PARTS_END,
};

// not in the ROM (unreferenced, dead-stripped): only shapes mwcc's object order
char s_unusedLayout51[91];

static MenuParts s_parts_02184fa8[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x88, 0x1a, 0x38, 0x10},
    PARTS_END,
};

static union {
    MenuParts parts[12];
    int align;
} s_parts_02186418 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x1c, 0x1c, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x1c, 0x28, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x1c, 0x34, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 3, 0x1c, 0x40, 0x40, 0x10},
    {0x1c, 0x08, (short)0xf000, 5, 0x6c, 0x1c, 0x80, 0x10},
    {0x1c, 0x08, (short)0xf000, 6, 0x6c, 0x28, 0x80, 0x10},
    {0x1c, 0x08, (short)0xf000, 4, 0x6c, 0x34, 0x80, 0x10},
    {0x0d, 0x08, (short)0xf000, 7, 0x6c, 0x40, 0x80, 0x10},
    {0x0d, 0x08, (short)0xf000, 8, 0x1c, 0x54, 0xc0, 0x10},
    {0x0d, 0x08, (short)0xf000, 9, 0x1c, 0x68, 0xc0, 0x10},
    {0x19, 0x08, (short)0xf000, 10, 0x2c, 0x7c, 0x98, 0x30},
    PARTS_END,
}};

static MenuParts s_parts_021855f2[] = {
    {0x01, 0x00, (short)0xf000, 0, 0xb8, 0x00, 0x48, 0x30},
    {0x0d, 0x08, (short)0xf000, 0, 0xc0, 0x0a, 0x38, 0x10},
    PARTS_END,
};

static MenuParts s_parts_021850f8[] = {
    {0x0d, 0x09, (short)0xf100, 0, 0x31, 0xaa, 0x50, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02185018[] = {
    {0x0f, 0x08, (short)0xf000, 0, 0x00, 0x00, 0x10, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02185034[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x10, 0x58, 0x0c},
    PARTS_END,
};

static MenuParts s_parts_02185168[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0xa0, 0xa8, 0x50, 0x10},
    PARTS_END,
};

static MenuParts s_parts_021859b8[] = {
    {0x01, 0x00, (short)0xf000, 0, 0xb8, 0x00, 0x48, 0x30},
    {0x0d, 0x08, (short)0xf000, 0, 0xc0, 0x0a, 0x38, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0xc0, 0x1a, 0x38, 0x0c},
    PARTS_END,
};

static MenuParts s_parts_0218506c[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0xaa, 0xa0, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02185088[] = {
    {0x19, 0x08, (short)0xf000, 0, 0x0c, 0x0c, 0xe8, 0x30},
    PARTS_END,
};

static char s_str_02184c3c[8] = "\xff\xfe\xa9$";

static MenuParts s_parts_021850c0[] = {
    {0x0d, 0x0a, (short)0xf000, 0, 0x98, 0x98, 0x50, 0x0a},
    PARTS_END,
};

static union {
    MenuParts parts[5];
    int align;
} s_parts_02185db0 = {{
    {0x0f, 0x0a, (short)0xf000, 0, 0x20, 0x8c, 0x10, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x30, 0x8c, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0x30, 0x8c, 0x10, 0x10},
    {0x0c, 0xf4, 0x0000, 3, 0x40, 0x84, 0x18, 0x18},
    PARTS_END,
}};

static union {
    MenuParts parts[5];
    int align;
} s_parts_02185df8 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0xc4, 0x0a, 0x34, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0xc4, 0x22, 0x34, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0xc4, 0x3a, 0x34, 0x10},
    {0x0d, 0x08, (short)0xf000, 3, 0xc4, 0x52, 0x34, 0x10},
    PARTS_END,
}};

static MenuParts s_parts_021850dc[] = {
    {0x0f, 0x09, (short)0xf000, 0, 0xb0, 0x0a, 0x10, 0x0c},
    PARTS_END,
};

static char s_str_02184bb0[4] = ":";

static union {
    MenuParts parts[13];
    int align;
} s_parts_021864c0 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x68, 0x0a, 0x60, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0xc0, 0x0a, 0x10, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0xd0, 0x0a, 0x28, 0x10},
    {0x0d, 0x08, (short)0xf000, 3, 0x68, 0x22, 0x40, 0x10},
    {0x0d, 0x0b, (short)0xf000, 4, 0x00, 0x00, 0x08, 0x10},
    {0x0d, 0x08, (short)0xf000, 5, 0x70, 0x30, 0x88, 0x28},
    {0x0d, 0x08, (short)0xf000, 6, 0x68, 0x60, 0x68, 0x10},
    {0x0d, 0x0b, (short)0xf000, 7, 0x00, 0x00, 0x08, 0x10},
    {0x0d, 0x08, (short)0xf000, 8, 0x70, 0x6c, 0x88, 0x28},
    {0x0d, 0x08, (short)0xf000, 9, 0x68, 0x9c, 0x60, 0x10},
    {0x0d, 0x0b, (short)0xf000, 10, 0x00, 0x00, 0x08, 0x10},
    {0x0d, 0x08, (short)0xf000, 11, 0x70, 0xa8, 0x88, 0x10},
    PARTS_END,
}};

// not in the ROM (unreferenced, dead-stripped): only shapes mwcc's object order
char s_unusedLayout69[675];

static MenuParts s_parts_02185a28[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x18, 0x0a, 0xd4, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x18, 0x22, 0xd4, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x18, 0x3a, 0xd4, 0x10},
    PARTS_END,
};

static MenuParts s_parts_0218561c[] = {
    {0x0f, 0x0a, (short)0xf000, 0, 0xb8, 0x08, 0x28, 0x0a},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x08, 0x0a},
    PARTS_END,
};

static MenuParts s_parts_02185646[] = {
    {0x0d, 0x0a, (short)0xf000, 1, 0x58, 0xa2, 0x28, 0x0c},
    {0x0f, 0x0b, (short)0xf000, 0, 0x03, 0x00, 0x10, 0x0c},
    PARTS_END,
};

static MenuParts s_parts_02185114[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x94, 0x02, 0x64, 0x10},
    PARTS_END,
};

static MenuParts s_parts_0218569a[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x90, 0x08, 0x60, 0x0a},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x60, 0x0a},
    PARTS_END,
};

static MenuParts s_parts_021856c4[] = {
    {0x14, 0xc0, 0x0000, -1, 0x00, 0x10, 0x20, 0x18},
    {0x0c, 0xf1, 0x0000, 0, 0x00, 0x00, 0x20, 0x20},
    PARTS_END,
};

static MenuParts s_parts_0218514c[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x20, 0x00, 0x80, 0x10},
    PARTS_END,
};

static MenuParts s_parts_021856ee[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0x08, 0x0a, 0xf0, 0x10},
    {0x0e, 0x08, (short)0xf000, 1, 0x10, 0x9c, 0xe8, 0x20},
    PARTS_END,
};

static MenuParts s_parts_02184db0[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x02, 0x68, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02184cec[] = {
    {0x14, 0xc0, 0x0000, -1, 0x00, 0x10, 0x20, 0x18},
    PARTS_END,
};

static union {
    MenuParts parts[9];
    int align;
} s_parts_02186218 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x0c, 0x0a, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x0c, 0x18, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x0c, 0x26, 0x40, 0x10},
    {0x1c, 0x08, (short)0xf000, 4, 0x5c, 0x0a, 0x80, 0x10},
    {0x1c, 0x08, (short)0xf000, 5, 0x5c, 0x18, 0x80, 0x10},
    {0x1c, 0x08, (short)0xf000, 3, 0x5c, 0x26, 0x80, 0x10},
    {0x19, 0x08, (short)0xf000, 6, 0x0c, 0x4c, 0xe8, 0x30},
    {0x19, 0x08, (short)0xf000, 7, 0x0c, 0x8c, 0xe8, 0x30},
    PARTS_END,
}};

static MenuParts s_parts_02184cd0[] = {
    {0x1c, 0x08, (short)0xf000, 0, 0x5c, 0x00, 0x80, 0x10},
    PARTS_END,
};

static MenuParts s_parts_021851ae[] = {
    {0x14, 0xc0, 0x0000, -1, 0x08, 0x0c, 0x28, 0x1c},
    {0x0c, 0xf5, 0x0000, 0, 0x08, 0x00, 0x20, 0x20},
    PARTS_END,
};

static MenuParts s_parts_02184d08[] = {
    {0x0d, 0x08, (short)0xf100, 0, 0x10, 0xaa, 0xa0, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02184d5c[] = {
    {0x0f, 0x0a, (short)0xf000, 0, 0x50, 0x18, 0x18, 0x08},
    PARTS_END,
};

static MenuParts s_parts_02184c60[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x20, 0x80, 0x50, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02184c44[] = {
    {0x0c, 0xf5, 0x0000, 0, 0x00, 0x00, 0x20, 0x20},
    PARTS_END,
};

static MenuParts s_parts_02185202[] = {
    {0x0d, 0x05, (short)0xf000, 0, 0x40, 0x18, 0x80, 0x0c},
    {0x0d, 0x08, (short)0xf000, 1, 0x10, 0x3c, 0xa0, 0x0c},
    PARTS_END,
};

static MenuParts s_parts_02184c7c[] = {
    {0x1c, 0x08, (short)0xf000, 0, 0x08, 0x02, 0x68, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02185750[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0xa0, 0x08, 0x30, 0x10},
    {0x0d, 0x0a, (short)0xf000, 1, 0xd8, 0x08, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0xe0, 0x08, 0x18, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02184ee4[] = {
    {0x0d, 0x0a, (short)0xf000, 0, 0x08, 0x80, 0x48, 0x0a},
    PARTS_END,
};

static MenuParts s_parts_02185788[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x0c, 0x0a, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x0c, 0x18, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x0c, 0x26, 0x40, 0x10},
    PARTS_END,
};

static union {
    MenuParts parts[5];
    int align;
} s_parts_02185ae0 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0xa2, 0x0a, 0x54, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0xa2, 0x22, 0x54, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0xa2, 0x3a, 0x54, 0x10},
    {0x0d, 0x08, (short)0xf000, 3, 0xa2, 0x52, 0x54, 0x10},
    PARTS_END,
}};

static MenuParts s_parts_02185256[] = {
    {0x0d, 0x09, (short)0xf100, 0, 0x90, 0x40, 0x68, 0x0a},
    {0x0d, 0x09, (short)0xf100, 1, 0x90, 0x5a, 0x68, 0x0c},
    PARTS_END,
};

static union {
    MenuParts parts[9];
    int align;
} s_parts_02186318 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x28, 0x80, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0x10, 0x34, 0x1c, 0x10},
    {0x0d, 0x0a, (short)0xf000, 2, 0x30, 0x34, 0x0c, 0x10},
    {0x0f, 0x0a, (short)0xf000, 3, 0x18, 0x34, 0x44, 0x10},
    {0x0d, 0x08, (short)0xf000, 4, 0x80, 0x28, 0x80, 0x10},
    {0x0f, 0x0a, (short)0xf000, 5, 0x88, 0x34, 0x1c, 0x10},
    {0x0d, 0x0a, (short)0xf000, 6, 0xa8, 0x34, 0x0c, 0x10},
    {0x0f, 0x0a, (short)0xf000, 7, 0x90, 0x34, 0x44, 0x10},
    PARTS_END,
}};

static MenuParts s_parts_02185280[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x00, 0x30, 0x0a},
    {0x0d, 0x08, (short)0xf000, 1, 0x50, 0x00, 0x48, 0x0a},
    PARTS_END,
};

static MenuParts s_parts_02184d94[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x02, 0x54, 0x10},
    PARTS_END,
};

static char s_str_02184bc4[8] = "\xff\xfe\xa7$";

static MenuParts s_parts_021852aa[] = {
    {0x14, 0xc0, 0x0000, -1, 0x00, 0x10, 0x20, 0x18},
    {0x0c, 0xf5, 0x0000, 0, 0x00, 0x00, 0x20, 0x20},
    PARTS_END,
};

static MenuParts s_parts_02184dcc[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x28, 0x80, 0x10},
    PARTS_END,
};

static MenuParts s_parts_021852d4[] = {
    {0x14, 0xc0, 0x0000, -1, 0x04, 0x10, 0x20, 0x18},
    {0x0c, 0xf1, 0x0000, 0, 0x00, 0x00, 0x20, 0x20},
    PARTS_END,
};

// not in the ROM (only used by a dead-stripped function)
static const int s_unusedZero[] = {0};

static char s_str_02184c34[8] = "\xff\xfe\xa7$";

static MenuParts s_parts_021857c0[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0xcc, 0xa6, 0x28, 0x08},
    {0x07, 0x00, (short)0xf000, 17, 0xc8, 0xa0, 0x30, 0x08},
    {0x11, 0x00, 0x0000, 1, 0xc0, 0xb0, 0x00, 0x00},
    PARTS_END,
};

static MenuParts s_parts_02184e3c[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0x00, 0x0c, 0x100, 0x10},
    PARTS_END,
};

static union {
    MenuParts parts[5];
    int align;
} s_parts_02185b70 = {{
    {0x0f, 0x0a, (short)0xf000, 0, 0x08, 0x00, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0x18, 0x00, 0x10, 0x10},
    {0x0c, 0xf4, 0x0000, 3, 0x10, 0x08, 0x18, 0x18},
    PARTS_END,
}};

static MenuParts s_parts_02184e04[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x68, 0x78, 0x50, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02185352[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x10, 0x6a, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x60, 0x10},
    PARTS_END,
};

static union {
    MenuParts parts[6];
    int align;
} s_parts_02185e94 = {{
    {0x0c, 0xf4, 0x0000, 0, 0xa8, 0x30, 0x18, 0x18},
    {0x0f, 0x0a, (short)0xf000, 1, 0xc8, 0x3c, 0x08, 0x0c},
    {0x0d, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x78, 0x0c},
    {0x0f, 0x0a, (short)0xf000, 3, 0xd8, 0x3c, 0x08, 0x0c},
    {0x0c, 0xf4, 0x0000, 4, 0xe0, 0x30, 0x18, 0x18},
    PARTS_END,
}};

static union {
    MenuParts parts[5];
    int align;
} s_parts_02185c00 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x00, 0x30, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 1, 0x30, 0x00, 0x20, 0x0a},
    {0x0d, 0x0a, (short)0xf000, 2, 0x50, 0x00, 0x10, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 3, 0x58, 0x00, 0x20, 0x0a},
    PARTS_END,
}};

static union {
    MenuParts parts[7];
    int align;
} s_parts_021860e0 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x10, 0x3c, 0x98, 0x0c},
    {0x0c, 0xf4, 0x0000, 1, 0xa8, 0x30, 0x18, 0x18},
    {0x0f, 0x0a, (short)0xf000, 2, 0xc8, 0x3c, 0x08, 0x0c},
    {0x0d, 0x0b, (short)0xf000, 3, 0x00, 0x00, 0x78, 0x0c},
    {0x0f, 0x0a, (short)0xf000, 4, 0xd8, 0x3c, 0x08, 0x0c},
    {0x0c, 0xf4, 0x0000, 5, 0xe0, 0x30, 0x18, 0x18},
    PARTS_END,
}};

static MenuParts s_parts_02185868[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x7c, 0x30, 0x0a},
    {0x0d, 0x0a, (short)0xf000, 1, 0x50, 0x7c, 0x10, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 2, 0x58, 0x7c, 0x20, 0x0a},
    PARTS_END,
};

static union {
    MenuParts parts[5];
    int align;
} s_parts_02185c90 = {{
    {0x0f, 0x0a, (short)0xf000, 0, 0x04, 0x00, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x10, 0x10},
    {0x0c, 0xf4, 0x0000, 3, 0x18, 0x08, 0x18, 0x18},
    PARTS_END,
}};

static MenuParts s_parts_02184e74[] = {
    {0x15, 0xb5, 0x0000, 0, 0x00, 0x00, 0x00, 0x00},
    PARTS_END,
};

static union {
    MenuParts parts[7];
    int align;
} s_parts_02186144 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x28, 0x80, 0x10},
    {0x0d, 0x0a, (short)0xf000, 1, 0x30, 0x34, 0x0c, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0x18, 0x34, 0x44, 0x10},
    {0x0d, 0x08, (short)0xf000, 3, 0x80, 0x28, 0x80, 0x10},
    {0x0d, 0x0a, (short)0xf000, 4, 0xa8, 0x34, 0x0c, 0x10},
    {0x0f, 0x0a, (short)0xf000, 5, 0x90, 0x34, 0x44, 0x10},
    PARTS_END,
}};

static MenuParts s_parts_0218544e[] = {
    {0x19, 0x08, (short)0xf000, 0, 0x08, 0x58, 0xa0, 0x10},
    {0x19, 0x08, (short)0xf000, 1, 0x08, 0x98, 0xf0, 0x18},
    PARTS_END,
};

static MenuParts s_parts_02184f54[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0xa4, 0x8a, 0x50, 0x10},
    PARTS_END,
};

static union {
    MenuParts parts[5];
    int align;
} s_parts_02185cd8 = {{
    {0x0f, 0x0a, (short)0xf000, 0, 0x14, 0x80, 0x30, 0x0a},
    {0x0d, 0x0a, (short)0xf000, 1, 0x28, 0x80, 0x28, 0x0a},
    {0x0d, 0x08, (short)0xf000, 2, 0x60, 0x80, 0x08, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 3, 0x60, 0x80, 0x20, 0x0a},
    PARTS_END,
}};

static MenuParts s_parts_021854a2[] = {
    {0x0d, 0x0a, (short)0xf000, 0, 0xc0, 0x5e, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0xc8, 0x5e, 0x18, 0x10},
    PARTS_END,
};

static union {
    MenuParts parts[6];
    int align;
} s_parts_02185f3c = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x68, 0x00, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0xa8, 0x00, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0xa8, 0x00, 0x20, 0x10},
    {0x0d, 0x08, (short)0xf000, 3, 0xd0, 0x00, 0x10, 0x10},
    {0x0f, 0x0a, (short)0xf000, 4, 0xd8, 0x00, 0x20, 0x10},
    PARTS_END,
}};

static union {
    MenuParts parts[9];
    int align;
} s_parts_02186398 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x3a, 0x41, 0x18, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0x4a, 0x41, 0x20, 0x10},
    {0x0d, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 3, 0x6a, 0x41, 0x20, 0x10},
    {0x0d, 0x08, (short)0xf000, 4, 0x3a, 0x4e, 0x18, 0x10},
    {0x0f, 0x0a, (short)0xf000, 5, 0x4a, 0x4e, 0x20, 0x10},
    {0x0d, 0x0b, (short)0xf000, 6, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 7, 0x6a, 0x4e, 0x20, 0x10},
    PARTS_END,
}};

static MenuParts s_parts_02185910[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x14, 0x00, 0x60, 0x0c},
    {0x0f, 0x0a, (short)0xf000, 1, 0x88, 0x00, 0x30, 0x0c},
    {0x0d, 0x0a, (short)0xf000, 2, 0x98, 0x00, 0x30, 0x0c},
    PARTS_END,
};

static char s_str_02184bcc[8] = "\xff\xfe\xa7$";

static char s_str_02184bb8[4] = ":";

static MenuParts s_parts_02184f8c[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x02, 0x50, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02185574[] = {
    {0x14, 0xc0, 0x0000, -1, 0x04, 0x00, 0x21, 0x10},
    {0x0d, 0x09, (short)0xf000, 0, 0x00, 0x02, 0x29, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02184fc4[] = {
    {0x0a, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00},
    PARTS_END,
};

static MenuParts s_parts_0218559e[] = {
    {0x14, 0xc0, 0x0000, -1, 0x00, 0x04, 0x21, 0x10},
    {0x0d, 0x09, (short)0xf000, 0, 0x00, 0x06, 0x20, 0x10},
    PARTS_END,
};

static union {
    MenuParts parts[6];
    int align;
} s_parts_02185fe4 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x14, 0x00, 0x60, 0x0c},
    {0x0f, 0x0a, (short)0xf000, 1, 0x88, 0x00, 0x30, 0x0c},
    {0x0d, 0x0a, (short)0xf000, 2, 0x98, 0x00, 0x30, 0x0c},
    {0x0d, 0x08, (short)0xf000, 3, 0xd8, 0x00, 0x08, 0x0c},
    {0x0f, 0x0a, (short)0xf000, 4, 0xe0, 0x00, 0x18, 0x0c},
    PARTS_END,
}};

static union {
    MenuParts parts[5];
    int align;
} s_parts_02185d68 = {{
    {0x14, 0xc0, 0x0000, -1, 0x70, 0x90, 0x20, 0x10},
    {0x14, 0xc0, 0x0000, -1, 0x70, 0xa8, 0x20, 0x10},
    {0x0d, 0x09, (short)0xf000, 0, 0x70, 0x92, 0x20, 0x10},
    {0x0d, 0x09, (short)0xf000, 1, 0x70, 0xaa, 0x20, 0x10},
    PARTS_END,
}};

static MenuParts s_parts_02185980[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x70, 0x80, 0x10},
    {0x0d, 0x0a, (short)0xf000, 1, 0x28, 0x80, 0x0c, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0x10, 0x80, 0x44, 0x10},
    PARTS_END,
};

static char s_str_02184bb4[4] = ":";

static MenuParts s_parts_02185050[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0xa0, 0x88, 0x50, 0x10},
    PARTS_END,
};

static MenuParts s_parts_021850a4[] = {
    {0x0f, 0x0a, (short)0xf000, 0, 0x98, 0x98, 0x50, 0x0a},
    PARTS_END,
};

static union {
    MenuParts parts[14];
    int align;
} s_parts_02186578 = {{
    {0x0d, 0x09, (short)0xf000, 0, 0x08, 0x6a, 0x88, 0x10},
    {0x0d, 0x09, (short)0xf000, 1, 0x08, 0x80, 0x88, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x20, 0x98, 0x30, 0x10},
    {0x0d, 0x0a, (short)0xf000, 3, 0x50, 0x98, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 4, 0x58, 0x98, 0x10, 0x10},
    {0x0d, 0x08, (short)0xf000, 5, 0x20, 0xa2, 0x18, 0x10},
    {0x0f, 0x0a, (short)0xf000, 6, 0x38, 0xa2, 0x20, 0x10},
    {0x0d, 0x0b, (short)0xf000, 7, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 8, 0x58, 0xa2, 0x20, 0x10},
    {0x0d, 0x08, (short)0xf000, 9, 0x20, 0xae, 0x18, 0x10},
    {0x0f, 0x0a, (short)0xf000, 10, 0x38, 0xae, 0x20, 0x10},
    {0x0d, 0x0b, (short)0xf000, 11, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 12, 0x58, 0xae, 0x20, 0x10},
    PARTS_END,
}};

static char s_str_02184bf4[8] = "\xff\xfe\xa7$";

static union {
    MenuParts parts[6];
    int align;
} s_parts_02186038 = {{
    {0x0f, 0x0a, (short)0xf000, 0, 0xcc, 0x78, 0x10, 0x0a},
    {0x0d, 0x08, (short)0xf000, 1, 0xdc, 0x78, 0x08, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 2, 0xe4, 0x78, 0x10, 0x0a},
    {0x0c, 0xf4, 0x0000, 3, 0xc0, 0x84, 0x18, 0x18},
    {0x0c, 0xf4, 0x0000, 4, 0xe0, 0x84, 0x18, 0x18},
    PARTS_END,
}};

static MenuParts s_parts_021859f0[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0x94, 0xa6, 0x28, 0x08},
    {0x07, 0x00, (short)0xf000, 17, 0x90, 0xa0, 0x30, 0x08},
    {0x11, 0x00, 0x0000, 1, 0x88, 0xb0, 0x00, 0x00},
    PARTS_END,
};

static MenuParts s_parts_02185a60[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x9c, 0x0a, 0x5c, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x9c, 0x22, 0x5c, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x9c, 0x3a, 0x5c, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02185670[] = {
    {0x0c, 0xf4, 0x0000, 0, 0x48, 0x98, 0x18, 0x18},
    {0x0c, 0xf4, 0x0000, 1, 0x90, 0x98, 0x18, 0x18},
    PARTS_END,
};

static MenuParts s_parts_02185130[] = {
    {0x15, 0xb6, 0x0000, 0, 0x90, 0x1a, 0x00, 0x00},
    PARTS_END,
};

static char s_str_02184bdc[8] = "\xff\xfe\xa7$";

static MenuParts s_parts_02185718[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0xb4, 0x0a, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0xb4, 0x22, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0xb4, 0x3a, 0x40, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02185184[] = {
    {0x0f, 0x0a, (short)0xf000, 0, 0x14, 0x80, 0x30, 0x10},
    {0x0d, 0x0a, (short)0xf000, 1, 0x28, 0x80, 0x28, 0x10},
    PARTS_END,
};

static MenuParts s_parts_021851d8[] = {
    {0x0d, 0x0a, (short)0xf000, 0, 0x30, 0x80, 0x0c, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0x18, 0x80, 0x44, 0x10},
    PARTS_END,
};

static union {
    MenuParts parts[9];
    int align;
} s_parts_02186298 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x0c, 0x84, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x0c, 0x90, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x0c, 0x9c, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 3, 0x0c, 0xa8, 0x40, 0x10},
    {0x1c, 0x08, (short)0xf000, 5, 0x5c, 0x84, 0x80, 0x10},
    {0x1c, 0x08, (short)0xf000, 6, 0x5c, 0x90, 0x80, 0x10},
    {0x1c, 0x08, (short)0xf000, 4, 0x5c, 0x9c, 0x80, 0x10},
    {0x1c, 0x08, (short)0xf000, 7, 0x5c, 0xa8, 0x80, 0x10},
    PARTS_END,
}};

static MenuParts s_parts_02184c98[] = {
    {0x0f, 0x08, (short)0xf000, 0, 0x00, 0x00, 0x10, 0x10},
    PARTS_END,
};

static union {
    MenuParts parts[5];
    int align;
} s_parts_02185a98 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x58, 0xf0, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x08, 0x98, 0xf0, 0x20},
    {0x0d, 0x08, (short)0xf000, 2, 0x08, 0x70, 0x50, 0x10},
    {0x0f, 0x0a, (short)0xf000, 3, 0x10, 0x80, 0x1c, 0x10},
    PARTS_END,
}};

static MenuParts s_parts_02184d24[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0xaa, 0xa0, 0x10},
    PARTS_END,
};

static MenuParts s_parts_0218522c[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0x08, 0x12, 0xb0, 0x10},
    {0x19, 0x08, (short)0xf000, 1, 0x0c, 0x38, 0x98, 0x30},
    PARTS_END,
};
// functions defined later in the unit
int getCommandText(int type, int index);
void setHighLowCommandTexts(int* param, int flag);
void setChurchCommandTexts(int* param, int flag);
int getDreamElementText(int kind, int index);
int getDreamListTitle(int kind);
int getScriptChoiceText(int kind, int index);
int getJobChangeStatus(int chara, int index, int job);
void drawDreamRootCommands();
int getShopHeldCount(int chara, int* values, int itemID);
int getSellListRow(int* param, int chara, int index, int type);
int getShopEquipCompare(int chara, int itemID, int* before, int* after);

// not in the ROM (dead-stripped), its parts list is still in the unit
THUMB void unusedDrawMaterielParts()
{
    drawMenuPartsPlain(s_parts_021853d0, 0);
}

// ---- 1
THUMB int getCommandText(int type, int index)
{
    int text = 0;
    switch (type) {
        case 0:
            if (index == 0) {
                text = 0xf53f2;
            }
            if (index == 1) {
                text = 0xf53f3;
            }
            if (index == 2) {
                text = 0xf53f4;
            }
            break;
        case 1:
            if (index == 0) {
                text = 0xf544c;
            }
            if (index == 1) {
                text = 0xf544d;
            }
            if (index == 2) {
                text = 0xf544e;
            }
            break;
        case 2:
            if (index == 0) {
                text = 0xf548b;
            }
            if (index == 1) {
                text = 0xf548c;
            }
            if (index == 2) {
                text = 0xf548d;
            }
            break;
        case 3:
            if (index == 0) {
                text = 0xf5488;
            }
            if (index == 1) {
                text = 0xf5489;
            }
            if (index == 2) {
                text = 0xf548a;
            }
            if (index == 3) {
                text = 0xf548d;
            }
            break;
        case 4:
            if (index == 0) {
                text = 0xf5451;
            }
            if (index == 1) {
                text = 0xf5452;
            }
            if (index == 2) {
                text = 0xf5453;
            }
            break;
    }
    return text;
}

THUMB void setHighLowCommandTexts(int* param, int flag)
{
    if (flag) {
        param[0] = 0xf54e2;
        param[1] = 0xf54e2 + 1;
    } else {
        param[0] = 0xf553f;
        param[1] = 0xf553f + 1;
    }
}

THUMB int getPokerHandText(int index)
{
    int text = 0;
    switch (index) {
        case 11:
            text = 0xf5541;
            break;
        case 10:
            text = 0xf5542;
            break;
        case 9:
            text = 0xf5543;
            break;
        case 8:
            text = 0xf5544;
            break;
        case 7:
            text = 0xf5545;
            break;
        case 6:
            text = 0xf5546;
            break;
        case 5:
            text = 0xf5547;
            break;
        case 4:
            text = 0xf5548;
            break;
        case 3:
            text = 0xf5549;
            break;
        case 2:
            text = 0xf554a;
            break;
    }
    return text;
}

THUMB void setChurchCommandTexts(int* param, int flag)
{
    if (flag) {
        param[0] = 0xf5439;
        param[1] = 0xf5439 + 1;
        param[2] = 0xf5439 + 2;
        param[3] = 0xf5439 + 4;
    } else {
        param[0] = 0xf5438;
        param[1] = 0xf5438 + 1;
        param[2] = 0xf5438 + 2;
        param[3] = 0xf5438 + 3;
        param[4] = 0xf5438 + 5;
    }
}

THUMB int getDreamElementText(int type, int index)
{
    int text = 0;
    switch (type) {
        case 0:
            text = index + 0xf57bc;
            break;
        case 1:
            text = index + 0xf5820;
            break;
        case 2:
            text = index + 0xf5884;
            break;
        case 3:
            text = index + 0xf58e8;
            break;
        case 6:
            text = index + 0xf594c;
            break;
        case 4:
            text = index + 0xf57bc;
            break;
    }
    return text;
}

THUMB int getDreamListTitle(int index)
{
    if (status::g_Game.language_ == 0) {
        switch (index) {
            case 1:
                return 0xf55a5;
            case 2:
                return 0xf55a6;
            case 3:
                return 0xf55a7;
            case 5:
                return 0xf55a8;
            case 6:
                return 0xf55a9;
            case 4:
                return 0xf55b3;
        }
    } else {
        switch (index) {
            case 1:
                return 0xf55a7;
            case 2:
                return 0xf55a5;
            case 3:
                return 0xf55a6;
            case 5:
                return 0xf55a8;
            case 6:
                return 0xf55a9;
            case 4:
                return 0xf55b3;
        }
    }
    return 0;
}

THUMB int getScriptChoiceText(int type, int index)
{
    int text = 0;
    switch (type) {
        case 0:
            text = index + 0xf56f8;
            break;
        case 1:
            text = index + 0xf56fc;
            break;
        case 2:
            text = index + 0xf56ff;
            break;
        case 3:
            text = index + 0xf5702;
            break;
        case 4:
            text = index + 0xf5709;
            break;
        case 5:
            text = index + 0xf570c;
            break;
        case 6:
            text = index + 0xf570f;
            break;
        case 7:
            text = index + 0xf5713;
            break;
    }
    return text;
}

THUMB int getJobChangeStatus(int chara, int index, int job)
{
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(chara);
    int value = 0;
    switch (index) {
        case MenuDataCommon::STRENGTH:
            value = info.getJobChangeStrength((DQ6_PLAYER_JOB)job);
            break;
        case MenuDataCommon::AGILITY:
            value = info.getJobChangeAgility((DQ6_PLAYER_JOB)job);
            break;
        case MenuDataCommon::PROTECTION:
            value = info.getJobChangeProtection((DQ6_PLAYER_JOB)job);
            break;
        case MenuDataCommon::WISDOM:
            value = info.getJobChangeWisdom((DQ6_PLAYER_JOB)job);
            break;
        case MenuDataCommon::LUCK:
            value = info.getJobChangeCool((DQ6_PLAYER_JOB)job);
            break;
        case MenuDataCommon::ATTACK:
            value = info.getJobChangeAttack((DQ6_PLAYER_JOB)job);
            break;
        case MenuDataCommon::DEFENCE:
            value = info.getJobChangeDefence((DQ6_PLAYER_JOB)job);
            break;
        case MenuDataCommon::MAXHP:
            value = info.getJobChangeHpMax((DQ6_PLAYER_JOB)job);
            break;
        case MenuDataCommon::MAXMP:
            value = info.getJobChangeMpMax((DQ6_PLAYER_JOB)job);
            break;
    }
    return value;
}

THUMB void drawShopRootCommands(int type, int flag)
{
    int param = 0;
    int color = 0;
    if (flag == 1) {
        color = 3;
    }
    for (int i = 0; i < 3; i++) {
        param = getCommandText(type, i);
        drawMenuPartsIndexAt(s_parts_02184d94, &param, 0xa4, i * 16 + 8 + i * 8, color);
    }
    drawMenuFrame(0x98, 0, 0x68, 0x50, -1, -1);
}

THUMB void drawShopEquipCompare()
{
    resetMenuDrawOffset();
    int param[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; i++) {
        param[i] = 0;
    }
    MenuParts* parts = 0;
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    int itemID = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(control->activeItem_);
    for (int i = 0; i < count; i++) {
        int value1 = 0;
        int value2 = 0;
        param[0] = MenuStatusInfo::getPlayerIndex(i) + 0x50000000;
        switch (getShopEquipCompare(i, itemID, &value1, &value2)) {
            case 0:
                param[1] = 0xf540d;
                parts = s_parts_02185280;
                break;
            case 1:
                parts = s_parts_02185c00.parts;
                param[1] = value1;
                param[2] = (int)"\xff\xfe\xaf\x24";
                param[3] = value2;
                break;
            case 2:
                parts = s_parts_021857f8;
                param[1] = 0xf521c;
                param[2] = value2;
                break;
        }
        drawMenuPartsIndexAt(parts, param, (i % 2) * 0x78, ((i / 2) << 4) + 0x28, 0);
    }
    drawShopItemHeader(-1);
    drawMenuFrame(0, 0, 0x100, 0x90, 0x20, -1);
    drawMenuFrame(0, 0x90, 0x100, 0x30, -1, -1);
}

THUMB void drawShopHeldCounts()
{
    resetMenuDrawOffset();
    int param[3] = {0, 0, 0};
    for (int j = 0; j < 3; j++) {
        param[j] = 0;
    }
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    for (int i = 0; i < count; i++) {
        MenuParts* parts;
        if (getShopHeldCount(i, param, -1)) {
            parts = s_parts_02185830;
        } else {
            parts = s_parts_021852fe;
        }
        drawMenuPartsIndexAt(parts, param, (i % 2) * 0x78, ((i / 2) << 4) + 0x28, 0);
    }
    drawShopItemHeader(-1);
    drawMenuFrame(0, 0, 0x100, 0x90, 0x20, -1);
    drawMenuFrame(0, 0x90, 0x100, 0x30, -1, -1);
}

THUMB void drawShopSackCount(int itemID)
{
    resetMenuDrawOffset();
    MenuParts* parts = s_parts_02185868;
    int have = MenuStatusInfo::isFukuroHaveItem(itemID);
    int param[3] = {0, (int)s_str_02184be4, 0};
    param[2] = have;
    param[0] = 0x5000001f;
    if (have == 0) {
        param[1] = 0xf52c4;
        parts = s_parts_02185328;
    }
    drawMenuPartsColorIndex(parts, param, 0);
}

THUMB void drawShopItemKind()
{
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    int itemID = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(control->activeItem_);
    int param[2] = {0, 0xf5246};
    param[0] = itemID;
    int type = status::UseItem::getEquipItemType(itemID);
    if (type <= 4) {
        param[1] = MenuDataCommon::getEquipKind(type);
    }
    drawMenuPartsColorIndex(s_parts_0218537c, param, 0);
    drawMenuFrame(0, 0xa0, 0x88, 0x20, -1, -1);
}

THUMB void drawShopBuyList(int flag)
{
    MenuParts partsA[] = {
        {0x0d, 0x08, (short)0xf000, 0, 0x0a, 0x02, 0x80, 0x0c},
        {0x0d, 0x08, (short)0xf000, 1, 0x9c, 0x02, 0x08, 0x0c},
        {0x0f, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x08, 0x0c},
        {0x0f, 0x0a, (short)0xf000, 3, 0xa8, 0x02, 0x38, 0x0c},
        {0x0d, 0x0b, (short)0xf000, 4, 0x00, 0x00, 0x08, 0x0c},
        {0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00},
    };
    MenuParts partsB[] = {
        {0x0d, 0x08, (short)0xf000, 0, 0x0a, 0x02, 0x80, 0x0c},
        {0x0f, 0x0a, (short)0xf000, 1, 0xa8, 0x02, 0x38, 0x0c},
        {0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00},
    };
    int param[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < 5; i++) {
        param[i] = 0;
    }
    MaterielMenu_SHOP_MANAGER* shop = MaterielMenu_SHOP_MANAGER::getSingleton();
    int count = shop->getSellItemCount();
    for (int i = 0; i < count; i++) {
        MenuParts* parts;
        int y = i * 16 + 0xc + i * 8;
        param[0] = shop->getItem(i) + 0x40000000;
        if (flag == 0) {
            param[1] = (int)"\xff\xfe\xa9\x24";
            param[2] = shop->getItemQuantity(i);
            param[3] = shop->getItemPriceSum(i);
            param[4] = 0xf5251;
            parts = partsA;
        } else {
            param[1] = shop->getItemPriceSum(i);
            parts = partsB;
        }
        drawMenuPartsIndexAt(parts, param, 0xc, y, 0);
    }
    drawMenuFrame(0, 0, 0x100, 0xa0, -1, -1);
}

MenuParts s_parts_021857f8[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x00, 0x30, 0x0a},
    {0x0d, 0x0a, (short)0xf000, 1, 0x50, 0x00, 0x10, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 2, 0x58, 0x00, 0x20, 0x0a},
    PARTS_END,
};

char s_str_02184c0c[8] = "\xff\xfe\xaf$";

THUMB void drawShopGiveCompare()
{
    MenuParts* parts = s_parts_02184dcc;
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    int chara = control->activeChara_;
    int itemID = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(control->activeItem_);
    int fukuro = control->activeFukuro_;
    int header[5] = {0, (int)s_str_02184c0c, 0, 0, 0};
    header[0] = itemID + 0x40000000;
    header[2] = 0x5000001f;
    header[3] = MenuDataCommon::getItemTypeMessageNo(itemID);
    header[4] = itemID;
    if (fukuro == 0) {
        header[2] = MenuStatusInfo::getPlayerIndex(chara) + 0x50000000;
    }
    drawMenuPartsColorIndex(s_parts_02185f90.parts, header, 0);
    int param[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    for (int i = 0; i < 8; i++) {
        param[i] = 0;
    }
    if (status::UseItem::getEquipItemType(itemID) <= 4 && fukuro == 0) {
        int value1 = 0;
        int value2 = 0;
        switch (getShopEquipCompare(chara, itemID, &value1, &value2)) {
            case 0:
                param[0] = 0xf52be;
                break;
            case 1: {
                parts = s_parts_02186318.parts;
                param[0] = MenuDataCommon::getItemCommentType(itemID);
                param[1] = value1;
                char* sep = "\xff\xfe\xaf\x24";
                param[2] = (int)sep;
                param[3] = value2;
                param[4] = MenuDataCommon::getAbilityKind(MenuDataCommon::LUCK);
                param[5] = MenuDataCommon::getStatus(chara, MenuDataCommon::LUCK, 0);
                param[6] = (int)sep;
                param[7] = MenuStatusInfo::getHaveStatusInfo(chara).getChangeCool(itemID);
                break;
            }
            case 2:
                parts = s_parts_02186144.parts;
                param[0] = MenuDataCommon::getItemCommentType(itemID);
                param[1] = 0xf521c;
                param[2] = value2;
                param[3] = MenuDataCommon::getAbilityKind(MenuDataCommon::LUCK);
                param[4] = 0xf521c;
                param[5] = MenuDataCommon::getStatus(chara, MenuDataCommon::LUCK, 0);
                break;
        }
    } else if (fukuro == 1) {
        if (MenuStatusInfo::isFukuroHaveItem(itemID)) {
            param[0] = 0xf52c3;
        } else {
            param[0] = 0xf52c4;
        }
    } else {
        if (MenuStatusInfo::isPlayerHaveItem(chara, itemID) == true) {
            param[0] = 0xf52c1;
        } else {
            param[0] = 0xf52c2;
        }
    }
    drawMenuPartsColorIndex(parts, param, 0);
    drawMenuFrame(0, 0, 0x100, 0x48, 0x20, -1);
}

// ---- 2
THUMB void drawPartyIcons(int y, int flag)
{
    int param = 0;
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int outCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    for (int i = 0; i < count; i++) {
        drawCharaIconWithCondition(i, ((i % 5) << 5) + 0x10 + ((i % 5) << 3), (i / 5) * 0x28 + 0x48 - y);
    }
    if (flag == 1) {
        MenuStatusInfo::ACCESS_MODE mode = MenuStatusInfo::getMode();
        MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
        int n = 0;
        for (int i = 0; i < outCount; i++) {
            int x = ((n % 5) << 5) + 0xc + ((n % 5) << 3);
            if (MenuStatusInfo::isPlayerType(i, MenuStatusInfo::TYPE_BATTLE_NPC) == true) {
                param = i + 1;
                drawMenuPartsIndexAt(s_parts_02185018, &param, x, 0x50 - y, getActorConditionColor(i));
                n++;
            }
        }
        MenuStatusInfo::setMode(mode);
    } else {
        for (int i = 0; i < outCount; i++) {
            int m = i % 5;
            param = i + 1;
            drawMenuPartsIndexAt(s_parts_02185018, &param, (m << 5) + 0xc + (m << 3), 0x50 - y, getActorConditionColor(i));
        }
    }
    if (y == 0) {
        drawCharaIconWithCondition(-1, ((count % 5) << 5) + 0x10 + ((count % 5) << 3), (count / 5) * 0x28 + 0x48);
    }
    drawMenuFrame(0, 0x48 - y, 0xe0, 0x58, -1, -1);
}

THUMB void drawSellPriceList(int flag)
{
    resetMenuDrawOffset();
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    int param[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < 5; i++) {
        param[i] = 0;
    }
    if (chara == MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL)) {
        int count = MenuStatusInfo::getFukuroItemCount();
        if (count > 12) {
            count = 12;
        }
        for (int i = 0; i < count; i++) {
            MenuParts* parts;
            if (getSellListRow(param, chara, i, flag) == 0) {
                parts = s_parts_021853a6;
            } else {
                parts = s_parts_02185fe4.parts;
            }
            drawMenuPartsIndexAt(parts, param, 0, i * 14 + 0xc, 0);
        }
    } else {
        int count = MenuStatusInfo::getPlayerItemCount(chara);
        for (int i = 0; i < count; i++) {
            MenuParts* parts;
            if (getSellListRow(param, chara, i, flag) == 0) {
                parts = s_parts_021853a6;
            } else {
                parts = s_parts_02185910;
            }
            drawMenuPartsIndexAt(parts, param, 0, i * 14 + 0xc, 0);
            if (MenuStatusInfo::isPlayerEquipItemIndex(chara, i) == true) {
                int equip = 0xf521c;
                drawMenuPartsIndexAt(s_parts_02184eac, &equip, 0, i * 14 + 0xc, 0);
            }
        }
    }
    drawMenuFrame(0, 0, 0x100, 0xc0, -1, -1);
}

THUMB void drawItemPage()
{
    int page = MaterielMenuPlayerControl::getSingleton()->activeItemPage_;
    int param[2] = {0, 0};
    for (int i = 0; i < 2; i++) {
        param[i] = 0;
    }
    int n = 0;
    int end = (page + 1) * 6;
    if (MaterielMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
        int count = MenuStatusInfo::getFukuroItemCount();
        if (end > count) {
            end = count;
        }
        for (int i = page * 6; i < end; i++) {
            int itemID = MenuStatusInfo::getFukuroItemID(i, 0);
            int x = (n % 2) * 0x78 + 0x14;
            int y = (n / 2) << 5;
            param[0] = itemID + 0x40000000;
            param[1] = itemID;
            drawMenuPartsIndexAt(s_parts_02185948, param, x, y + 4, 0);
            if (MenuStatusInfo::getFukuroItemCount(i) > 1) {
                int quantity = MenuStatusInfo::getFukuroItemCount(i);
                drawMenuPartsIndexAt(s_parts_02184d5c, &quantity, x, y + 4, 0);
            }
            n++;
        }
    } else {
        int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
        int count = MenuStatusInfo::getPlayerItemCount(chara);
        if (end > count) {
            end = count;
        }
        for (int i = page * 6; i < end; i++) {
            int itemID = MenuStatusInfo::getPlayerItemID(chara, i);
            int x = (n % 2) * 0x78 + 0x14;
            int y = (n / 2) << 5;
            param[0] = itemID + 0x40000000;
            param[1] = itemID;
            drawMenuPartsIndexAt(s_parts_02185948, param, x, y + 4, 0);
            if (MenuStatusInfo::isPlayerEquipItemIndex(chara, i) == true) {
                int equip = 0xf521c;
                drawMenuPartsIndexAt(s_parts_02184f38, &equip, x, y + 4, 0);
            }
            n++;
        }
    }
    drawMenuFrame(0, 0, 0x100, 0xa0, 0x70, -1);
}

THUMB void drawSellPrice()
{
    MenuParts* parts = s_parts_02185cd8.parts;
    int param[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; i++) {
        param[i] = 0;
    }
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    int base;
    int item = control->activeItem_;
    base = control->activeItemPage_ * 6;
    if (control->activeFukuro_ == 1) {
        int itemID = MenuStatusInfo::getFukuroItemID(item + base, 0);
        if (status::UseItem::getSellType(itemID) == 1) {
            param[0] = 0xf5411;
            parts = s_parts_02184ee4;
        } else {
            param[0] = status::UseItem::getSellPrice(itemID);
            param[1] = 0xf5251;
            param[2] = (int)"\xff\xfe\xa9\x24";
            param[3] = MenuStatusInfo::getFukuroItemCount(item + base);
            if (param[3] > 99) {
                param[3] = 99;
            }
        }
    } else {
        int itemID = MenuStatusInfo::getPlayerItemID(control->activeChara_, item + base);
        if (status::UseItem::getSellType(itemID) == 1) {
            param[0] = 0xf5411;
            parts = s_parts_02184ee4;
        } else {
            parts = s_parts_021853fa;
            param[0] = status::UseItem::getSellPrice(itemID);
            param[1] = 0xf5251;
        }
    }
    drawMenuPartsColorIndex(parts, param, 0);
}

THUMB void drawItemPageNumber()
{
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    int param[5] = {0, (int)s_str_02184c04, 0, 0xc, 0xd};
    param[0] = control->activeItemPage_ + 1;
    param[2] = (MenuStatusInfo::getFukuroItemCount() - 1) / 6 + 1;
    if (control->activeFukuro_ == 1) {
        if (MenuStatusInfo::getFukuroItemCount() <= 6) {
            return;
        }
    } else {
        int count = MenuStatusInfo::getPlayerItemCount(control->activeChara_);
        if (count <= 6) {
            return;
        }
        param[2] = count / 6 + 1;
        if (count == 12) {
            param[2] = 2;
        }
    }
    drawMenuPartsColorIndex(s_parts_02186038.parts, param, 0);
}

THUMB void drawItemDetail(int itemID)
{
    resetMenuDrawOffset();
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    int param[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    for (int i = 0; i < 8; i++) {
        param[i] = 0;
    }
    int base;
    int item = control->activeItem_;
    base = control->activeItemPage_ * 6;
    int chara = control->activeChara_;
    int partyCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    if (itemID == -1) {
        if (chara == partyCount) {
            itemID = MenuStatusInfo::getFukuroItemID(item + base, 0);
        } else {
            itemID = MenuStatusInfo::getPlayerItemID(chara, item + base);
        }
    }
    if (status::UseItem::getEquipItemType(itemID) <= 4) {
        param[0] = MenuDataCommon::getEquipKind(status::UseItem::getEquipItemType(itemID));
    } else {
        param[0] = MenuDataCommon::getItemTypeMessageNo(itemID);
    }
    param[1] = status::UseItem::getMenuMessage(itemID);
    drawMenuPartsColorIndex(s_parts_0218544e, param, 0);
    if (status::UseItem::getEquipItemType(itemID) <= 4 && chara != partyCount) {
        int value = 0;
        int change = 0;
        switch (getShopEquipCompare(chara, itemID, &value, &change)) {
            case 0:
                param[0] = 0xf52be;
                drawMenuPartsColorIndex(s_parts_02184fe0, param, 0);
                break;
            case 1:
                if (status::UseItem::getCommentType(itemID) != 11) {
                    param[0] = MenuDataCommon::getItemCommentType(itemID);
                    param[1] = value;
                    param[2] = (int)"\xff\xfe\xaf\x24";
                    param[3] = change;
                    drawMenuPartsColorIndex(s_parts_02185d20.parts, param, 0);
                }
                param[0] = MenuDataCommon::getAbilityKind(MenuDataCommon::LUCK);
                param[1] = MenuDataCommon::getStatus(chara, MenuDataCommon::LUCK, 0);
                param[2] = (int)"\xff\xfe\xaf\x24";
                param[3] = MenuStatusInfo::getHaveStatusInfo(chara).getChangeCool(itemID);
                drawMenuPartsIndexAt(s_parts_02185d20.parts, param, 0x78, 0, 0);
                break;
            case 2:
                if (status::UseItem::getCommentType(itemID) != 11) {
                    param[0] = MenuDataCommon::getItemCommentType(itemID);
                    param[1] = 0xf5306;
                    param[2] = change;
                    drawMenuPartsColorIndex(s_parts_02185980, param, 0);
                }
                param[0] = MenuDataCommon::getAbilityKind(MenuDataCommon::LUCK);
                param[1] = 0xf5306;
                param[2] = MenuDataCommon::getStatus(chara, MenuDataCommon::LUCK, 0);
                drawMenuPartsIndexAt(s_parts_02185980, param, 0x78, 0, 0);
                break;
        }
    } else {
        param[0] = MenuDataCommon::getItemCommentType(itemID);
        drawMenuPartsColorIndex(s_parts_02184fe0, param, 0);
    }
    drawMenuFrame(0, 0x50, 0x100, 0x70, 0x68, 0x90);
}

THUMB void drawSellQuantity(int value)
{
    int param[2] = {(int)s_str_02184c3c, 0};
    param[1] = value;
    drawMenuPartsColorIndex(s_parts_021854a2, param, 0);
    drawMenuFrame(0x98, 0x50, 0x68, 0x28, -1, -1);
}

MenuParts s_parts_02184e20[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x12, 0x0a, 0x48, 0x10},
    PARTS_END,
};

THUMB void drawPokerPayTable()
{
    resetMenuDrawOffset();
    int rate[10] = {1, 1, 2, 4, 5, 10, 20, 50, 100, 500};
    int text[10] = {0xf554a, 0xf5549, 0xf5548, 0xf5547, 0xf5546, 0xf5545, 0xf5544, 0xf5543, 0xf5542, 0xf5541};
    int param[2] = {2, 0};
    casino::PokerManager* poker = casino::PokerManager::getSingleton();
    int hand = poker->winningCombination_ - 2;
    int bet = poker->betCoin_;
    if (bet == 0) {
        bet = 1;
    }
    for (int i = 9; i >= 0; i--) {
        int color = 0;
        param[0] = text[i];
        param[1] = rate[i] * bet;
        if (i == hand) {
            color = 5;
        }
        drawMenuPartsIndexAt(s_parts_021854f6, param, 0, 0xa4 - i * 16, color);
    }
    drawMenuFrame(0, 0, 0x100, 0xc0, -1, -1);
}

THUMB void drawPokerCoinWindow(int coin, int bet, int win, int type)
{
    int param[2] = {0xf532a, 0};
    int color = 0;
    param[1] = coin;
    drawMenuPartsColorIndex(s_parts_02185520, param, color);
    param[1] = bet;
    if (win == 1) {
        param[0] = 0xf5535;
        color = 5;
    } else {
        param[0] = 0xf5534;
    }
    drawMenuPartsColorIndex(type == 1 ? s_parts_02184fa8 : s_parts_0218554a, param, color);
    drawMenuFrame(0x80, 0, 0x80, 0x30, -1, -1);
}

THUMB void drawHighLowCommands(int flag)
{
    int param[2] = {-1};
    for (int i = 0; i < 2; i++) {
        param[i] = -1;
    }
    setHighLowCommandTexts(param, flag);
    drawMenuPartsColorIndex(s_parts_02185d68.parts, param, 0);
}

THUMB void drawPokerHoldLabels()
{
    int param = 0;
    for (int i = 0; i < 5; i++) {
        param = 0xf553c;
        if (casino::PokerManager::getSingleton()->gameCard_[i].change_ == 1) {
            param = 0xf553d;
        }
        drawMenuPartsIndexAt(s_parts_02185574, &param, i * 0x30 + 0xb, 0x7a, 0);
    }
    param = 0xf553e;
    drawMenuPartsIndexAt(s_parts_0218559e, &param, 0x6f, 0x8c, 0);
}

THUMB void drawPokerSelectCards()
{
    int param = 0xf5539;
    for (int i = 0; i < 4; i++) {
        drawMenuPartsIndexAt(s_parts_021855c8, &param, i * 0x30 + 0x3c, 0x7a, 0);
    }
}

THUMB void drawSlotCoins(int coin, int flag)
{
    MenuParts* parts = s_parts_021859b8;
    int param[2] = {0xf5532, 0};
    param[1] = coin;
    if (coin > 9999999) {
        param[1] = 9999999;
    }
    if (flag != 0) {
        parts = s_parts_021855f2;
    }
    drawMenuPartsColorIndex(parts, param, 0);
}

THUMB void drawMonsterBookScreen(int flag)
{
    int param[2] = {-1};
    for (int i = 0; i < 2; i++) {
        param[i] = -1;
    }
    int page = status::g_MenuStatusWork.bookPage_;
    int count = 0xc5 - page * 16;
    int base = page * 16;
    count = dss::clamp<int>(count, 1, 16);
    for (int i = 0; i < count; i++) {
        if (status::g_BattleResult.isMonsterEncount(i + page * 16u) == true) {
            param[0] = status::g_BattleResult.getMonsterIndex(base + i) + 0x60000000;
        } else {
            param[0] = 0xf5501;
        }
        drawMenuPartsIndexAt(s_parts_02185034, param, (i % 2) * 0x70 + 0x20, (i / 2) * 12 + (i / 2) * 4 + 0xd, 4);
    }
    param[0] = page + 1;
    param[1] = 0xf5500;
    drawMenuPartsColorIndex(s_parts_02185646, param, 4);
    if (flag == 0) {
        param[0] = 0xc;
        param[1] = 0xd;
        drawMenuPartsColorIndex(s_parts_02185670, param, 0);
    }
}

THUMB void drawMonsterBookDetailScreen(int index)
{
    if (status::g_Game.language_ == French) {
        s_parts_0218663c.parts[0].x_ = 5;
    } else {
        s_parts_0218663c.parts[0].x_ = 8;
    }
    int count = status::g_BattleResult.result_[index].monsterCount_;
    int item = status::g_BattleResult.getMonsterItemIndex(index);
    int level = status::g_BattleResult.result_[index].level_;
    int param[18] = {
        0, 0, 0xf550d, 0, 0xf550e, 0, 0xf550f, 0, 0xf5510, 0, 0xf5511, 0, 0xf5512, 0, 0xf5513, 0xf5514, 0xf5515, (int)s_str_02184bb0,
    };
    param[0] = index + 1;
    param[1] = status::g_BattleResult.getMonsterIndex(index) + 0x60000000;
    param[3] = count;
    param[5] = status::g_BattleResult.getMonsterExp(index);
    param[7] = status::g_BattleResult.getMonsterTotalExp(index);
    param[9] = status::g_BattleResult.getMonsterGold(index);
    param[11] = status::g_BattleResult.getMonsterTotalGold(index);
    param[13] = status::g_BattleResult.result_[index].itemCount_;
    if (item == 0) {
        param[14] = (int)"";
    } else if (item != -1) {
        param[14] = item + 0x40000000;
    }
    drawMenuPartsColorIndex(s_parts_0218663c.parts, param, 4);
    if (level == 0) {
        level = (int)"@\x81\\";
        drawMenuPartsColorIndex(s_parts_021850c0, &level, 4);
    } else {
        drawMenuPartsColorIndex(s_parts_021850a4, &level, 4);
    }
}

// ---- 3
THUMB void drawChurchCommands()
{
    int text[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < 5; i++) {
        text[i] = 0;
    }
    int count = MaterielMenuPlayerControl::getSingleton()->churchCommandNum_;
    int flag = 0;
    if (count != 5) {
        flag = 1;
    }
    setChurchCommandTexts(text, flag);
    for (int i = 0; i < count; i++) {
        drawMenuPartsIndexAt(s_parts_02184f8c, &text[i], 0x7c, i * 0x14 + 0xe, 0);
    }
    drawMenuFrame(0x70, 0, 0x90, 0x78, -1, -1);
}

THUMB void drawBankDigits(int value, int flag)
{
    int y = 0;
    int digit = 0;
    int div = 100000;
    if (flag == 1) {
        y = 0x50;
    }
    for (int i = 0; i < 6; i++) {
        digit = value / div;
        if (flag == 0 && i == 0) {
            value = value % div;
            div = div / 10;
        } else {
            drawMenuPartsIndexAt(s_parts_021850dc, &digit, i * 10 + 5, y, 0);
            value = value % div;
            div = div / 10;
        }
    }
    drawMenuFrame(0xa8, y, 0x58, 0x20, -1, -1);
}

THUMB void drawMemberCommandHeader(int type)
{
    int param[2] = {0, 0};
    for (int i = 0; i < 2; i++) {
        param[i] = 0;
    }
    if (type == 4) {
        param[0] = getCommandText(2, 0);
    } else if (type < 0) {
        param[0] = getCommandText(2, type);
    } else {
        param[0] = getCommandText(3, type);
    }
    drawMenuPartsDefault(s_parts_021850f8, param);
    drawMenuFrame(0x28, 0xa0, 0x60, 0x20, -1, -1);
    drawCommandCursor(0x28, 0xb0);
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    int hp = MenuDataCommon::getStatus(chara, MenuDataCommon::NOWHP, false);
    int maxHp = MenuDataCommon::getStatus(chara, MenuDataCommon::MAXHP, false);
    param[0] = MenuStatusInfo::getPlayerIndex(chara) + 0x50000000;
    param[1] = hp * 100 / maxHp;
    if (param[1] <= 0 && hp > 0) {
        param[1] = 1;
    }
    if (param[1] != 0 && !MenuStatusInfo::isPlayerCondition(chara, MenuStatusInfo::CONDITION_NEARDEATH) &&
        param[1] < 26) {
        param[1] = 26;
    }
    drawMenuFrame(0x88, 0xa0, 0x40, 0x20, -1, -1);
    drawMenuPartsColorIndex(s_parts_021859f0, param, getActorConditionColor(chara));
}

THUMB void drawCommandCursor(int x, int y)
{
    drawMenuPartsAtDefault(s_parts_02184e74, 0, x, y);
}

THUMB void drawCharaIconFrame(int chara, int y)
{
    int icon = 0x13;
    if (chara != -1) {
        icon = MenuStatusInfo::getPlayerIconIndex(chara);
    }
    drawMenuPartsAtDefault(s_parts_021856c4, &icon, 0xc, y);
    drawMenuFrame(0, y, 0x38, 0x30, -1, -1);
}

THUMB void drawTagModeRootMenu()
{
    drawMenuPartsColorIndex(s_parts_02185130, 0, 0);
    int param[] = {0xf55a0, 0xf55a1, 0xf55a2, 0xf55a3, 0xf55a4};
    drawMenuPartsColorIndex(s_parts_0218608c.parts, param, 0);
    drawMenuFrame(0, 8, 0xa8, 0x70, -1, -1);
}

THUMB void drawDreamActorList(int page)
{
    int actor;
    int i = 0;
    int index = page * 12;
    for (; i < 12; i++, index++) {
        actor = index + 1;
        int x = (i % 6) * 0x28 + 0xc;
        int y = (i / 6) * 0x28 + 0x20;
        if (status::g_DreamStatus.characterFlag_[(unsigned)index] == 1) {
            drawMenuPartsIndexAt(s_parts_02184c44, &actor, x, y, 0);
        }
        drawMenuPartsIndexAt(s_parts_02184cec, 0, x, y, 0);
    }
    int param[] = {0xc, 0, (int)s_str_02184c1c, 5, 0xd};
    param[1] = page + 1;
    drawMenuPartsColorIndex(s_parts_02185e40.parts, param, 0);
    drawMenuFrame(0, 0, 0x100, 0x78, 0x20, -1);
}

THUMB void drawDreamElementList(int kind, int page)
{
    int i;
    int index = page * 8;
    int count = 0x40 - index;
    if (kind == 4) {
        count = 0x20 - index;
    }
    count = dss::clamp<int>(count, 0, 8);
    i = 0;
    while (i < count) {
        int text = getDreamElementText(kind, index + 1);
        int x = (i % 2) * 0x78 + 0x10;
        int y = (i / 2) * 0x18 + 0x5c;
        if (kind == 6 && status::g_DreamStatus.placeFlag_[(unsigned)index] == 0) {
            text = 0xf52f1;
        }
        if (kind != 0) {
            drawMenuPartsIndexAt(s_parts_02184c7c, &text, x, y, 0);
        }
        i++;
        index++;
    }
    int actor = status::g_DreamStatus.playerDream_.actor_;
    drawMenuPartsColorIndex(s_parts_021851ae, &actor, 0);
    int pageParam[] = {0xc, 0, (int)s_str_02184bfc, 8, 0xd};
    pageParam[1] = page + 1;
    if (kind == 4) {
        pageParam[3] = 4;
    }
    drawMenuPartsColorIndex(s_parts_02185e94.parts, pageParam, 0);
    int title[] = {0xf55ab, 0};
    title[1] = getDreamListTitle(kind);
    drawMenuPartsColorIndex(s_parts_02185202, title, 0);
    drawMenuFrame(0, 0x30, 0x100, 0x90, 0x50, -1);
    drawMenuFrame(0, 0, 0x38, 0x30, -1, -1);
    drawMenuFrame(0x38, 0x10, 0x90, 0x20, -1, -1);
}

MenuParts s_parts_02184e90[] = {
    {0x0e, 0x08, (short)0xf000, 0, 0x08, 0x98, 0xf0, 0x18},
    PARTS_END,
};

U_s_parts_0218608c s_parts_0218608c = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x1c, 0x16, 0x70, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x1c, 0x28, 0x70, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x1c, 0x3a, 0x70, 0x10},
    {0x0d, 0x08, (short)0xf000, 3, 0x1c, 0x4c, 0x70, 0x10},
    {0x0d, 0x08, (short)0xf000, 4, 0x1c, 0x5e, 0x70, 0x10},
    PARTS_END,
}};

static inline int getDreamSpeaking(int index)
{
    using dq6::level::DreamSpeakingList;
    return *(int*)DreamSpeakingList::binary_.getRecord(index, DreamSpeakingList::addr_, DreamSpeakingList::filename_,
                                                       DreamSpeakingList::loadSwitch_);
}

THUMB void drawPlayerDreamElements(int kind)
{
    resetMenuDrawOffset();
    int y = 0;
    if (kind != 4) {
        y = 0x80;
    }
    int param[] = {0xf55ad, 0xf55ae, 0xf55af};
    drawMenuPartsIndexAt(s_parts_02185788, param, 0, y, 0);
    status::DreamBase& dream = status::g_DreamStatus.playerDream_;
    int text = 0;
    if (dream.hobby_ != 0) {
        text = getDreamElementText(1, dream.hobby_);
        drawMenuPartsIndexAt(s_parts_02184cd0, &text, 0, y + 0x26, 0);
    }
    if (dream.disposition_ != 0) {
        text = getDreamElementText(2, dream.disposition_);
        drawMenuPartsIndexAt(s_parts_02184cd0, &text, 0, y + 0xa, 0);
    }
    if (dream.occupation_ != 0) {
        text = getDreamElementText(3, dream.occupation_);
        drawMenuPartsIndexAt(s_parts_02184cd0, &text, 0, y + 0x18, 0);
    }
    drawMenuFrame(0, y, 0x100, 0x40, -1, -1);
    if (kind == 4) {
        TextAPI::setMACRO0(0xf4, 0x90000000, dream.hobby_ + 600);
        TextAPI::setMACRO0(0xf5, 0x90000000, dream.disposition_ + 700);
        TextAPI::setMACRO0(0xf6, 0x90000000, dream.occupation_ + 800);
        MaterielMenuPlayerControl* ctrl = MaterielMenuPlayerControl::getSingleton();
        int speak = getDreamSpeaking(ctrl->activeChara_ + 1);
        int speak2 = speak + 1;
        drawMenuPartsIndexAt(s_parts_02185088, &speak, 0, 0x40, 0);
        drawMenuPartsIndexAt(s_parts_02185088, &speak2, 0, 0x80, 0);
        drawMenuFrame(0, 0x40, 0x100, 0x40, -1, -1);
        drawMenuFrame(0, 0x80, 0x100, 0x40, -1, -1);
    }
}

THUMB void drawPlayerDreamSpeaking()
{
    resetMenuDrawOffset();
    int speak = getDreamSpeaking(status::g_DreamStatus.playerDream_.speechStyle_);
    int param[] = {0xf55ad, 0xf55ae, 0xf55af, 0, 0, 0, 0, 0};
    param[3] = getDreamElementText(1, status::g_DreamStatus.playerDream_.hobby_);
    param[4] = getDreamElementText(2, status::g_DreamStatus.playerDream_.disposition_);
    param[5] = getDreamElementText(3, status::g_DreamStatus.playerDream_.occupation_);
    param[6] = speak;
    param[7] = speak + 1;
    TextAPI::setMACRO0(0xf4, 0x90000000, status::g_DreamStatus.playerDream_.hobby_ + 600);
    TextAPI::setMACRO0(0xf5, 0x90000000, status::g_DreamStatus.playerDream_.disposition_ + 700);
    TextAPI::setMACRO0(0xf6, 0x90000000, status::g_DreamStatus.playerDream_.occupation_ + 800);
    drawMenuPartsColorIndex(s_parts_02186218.parts, param, 0);
    drawMenuFrame(0, 0, 0x100, 0x40, -1, -1);
    drawMenuFrame(0, 0x40, 0x100, 0x40, -1, -1);
    drawMenuFrame(0, 0x80, 0x100, 0x40, -1, -1);
}

THUMB void drawPlayerDreamMessage()
{
    char line1[0x100];
    char line2[0x40];
    char line3[0x40];
    MenuDataCommon::splitString3Line(line1, line2, line3, status::g_DreamStatus.playerDream_.message_);
    int param[] = {0xf55b0, 0, 0, 0};
    param[1] = (int)line1;
    param[2] = (int)line2;
    param[3] = (int)line3;
    drawMenuPartsColorIndex(s_parts_0218522c, param, 0);
    drawMenuFrame(0, 8, 0xc0, 0x70, 0x20, -1);
}

THUMB void drawPlayerDreamDetail()
{
    resetMenuDrawOffset();
    char line1[0x100];
    char line2[0x40];
    char line3[0x40];
    MenuDataCommon::splitString3Line(line1, line2, line3, status::g_DreamStatus.playerDream_.message_);
    int param[] = {0xf55ad, 0xf55ae, 0xf55af, 0xf55ac, 0, 0, 0, 0, 0xf55b1, 0xf55b0, 0, 0, 0};
    param[4] = getDreamElementText(1, status::g_DreamStatus.playerDream_.hobby_);
    param[5] = getDreamElementText(2, status::g_DreamStatus.playerDream_.disposition_);
    param[6] = getDreamElementText(3, status::g_DreamStatus.playerDream_.occupation_);
    param[7] = getDreamElementText(4, status::g_DreamStatus.playerDream_.speechStyle_);
    param[10] = (int)line1;
    param[11] = (int)line2;
    param[12] = (int)line3;
    drawMenuPartsColorIndex(s_parts_02186418.parts, param, 0);
    drawMenuFrame(0, 0x10, 0x100, 0xb0, -1, -1);
}

THUMB void drawReceivedDreamList(int page, int maxPage)
{
    int i;
    int index = page * 12;
    int count = dss::clamp<int>(status::g_DreamStatus.getDreamCount() - index, 0, 12);
    int param[2] = {0, 0};
    for (int k = 0; k < 2; k++) {
        param[k] = 0;
    }
    i = 0;
    while (i < count) {
        param[0] = ((status::DREAM_DATA*)status::g_DreamStatus.dream_)[(unsigned)index].dreamParam_[0];
        drawMenuPartsIndexAt(s_parts_021852aa, param, (i % 6) * 0x28 + 0xc, (i / 6) * 0x28 + 0x20, 0);
        i++;
        index++;
    }
    MaterielMenuPlayerControl* ctrl = MaterielMenuPlayerControl::getSingleton();
    status::DreamBase* dream = &status::g_DreamStatus.dream_[ctrl->activeChara_];
    TextAPI::setUserString(0, dream->author_);
    TextAPI::setMACRO0(0x1f, 0xd0000000, 0);
    int title = 0xf55b7;
    drawMenuPartsColorIndex(s_parts_02184d78, &title, 0);
    if (maxPage > 1) {
        int pageParam[] = {0xc, 0, (int)s_str_02184bcc, 0, 0xd};
        pageParam[1] = page + 1;
        pageParam[3] = maxPage;
        drawMenuPartsColorIndex(s_parts_02185ee8.parts, pageParam, 0);
    }
    drawMenuFrame(0, 0, 0x100, 0x78, 0x20, -1);
}

THUMB void drawReceivedDreamDetail()
{
    resetMenuDrawOffset();
    status::DreamBase* dream = &status::g_DreamStatus.dream_[MaterielMenuPlayerControl::getSingleton()->activeChara_];
    int param[] = {0xf55ad, 0xf55ae, 0xf55af, 0xf55ac, 0, 0, 0, 0};
    param[4] = getDreamElementText(1, dream->hobby_);
    param[5] = getDreamElementText(2, dream->disposition_);
    param[6] = getDreamElementText(3, dream->occupation_);
    param[7] = getDreamElementText(4, dream->speechStyle_);
    drawMenuPartsColorIndex(s_parts_02186298.parts, param, 0);
    drawMenuFrame(0, 0x78, 0x100, 0x48, -1, -1);
}

THUMB void drawDreamPlaceList(int page)
{
    int i;
    int index = page * 8;
    int count = dss::clamp<int>(0x40 - index, 0, 8);
    i = 0;
    while (i < count) {
        int text = 0xf59c3;
        if (status::g_DreamStatus.placeFlag_[index] == 1) {
            text = getDreamElementText(6, index + 1);
        }
        drawMenuPartsIndexAt(s_parts_02184db0, &text, (i % 2) * 0x78 + 0x10, (i / 2) * 0x18 + 0x5c, 0);
        i++;
        index++;
    }
    int param[] = {0xf55aa, 0xc, 0, (int)s_str_02184bf4, 8, 0xd};
    param[2] = page + 1;
    drawMenuPartsColorIndex(s_parts_021860e0.parts, param, 0);
    drawMenuFrame(0, 0x30, 0x100, 0x90, 0x50, -1);
}

THUMB void drawDreamRootCommands()
{
    int param[] = {0xf55b5, 0xf55b4, 0xf55b6};
    drawMenuPartsColorIndex(s_parts_021858a0, param, 0);
    drawMenuFrame(0, 8, 0xa8, 0x48, -1, -1);
}

// ---- 4
static inline int* getJobTraitRecord(int job)
{
    return (int*)dq6::level::JobTraitMessage::binary_.getRecord(job, dq6::level::JobTraitMessage::addr_,
                                                                 dq6::level::JobTraitMessage::filename_,
                                                                 dq6::level::JobTraitMessage::loadSwitch_);
}

static inline unsigned short* getArenaRecord(int index)
{
    return (unsigned short*)dq6::level::ArenaParam::binary_.getRecord(index, dq6::level::ArenaParam::addr_,
                                                                       dq6::level::ArenaParam::filename_,
                                                                       dq6::level::ArenaParam::loadSwitch_);
}

THUMB void drawLuidaRootCommands()
{
    int param = 0;
    for (int i = 0; i < 4; i++) {
        param = getCommandText(3, i);
        drawMenuPartsIndexAt(s_parts_02184ffc, &param, 0, i * 0x10 + 8 + i * 8, 0);
    }
    drawMenuFrame(0x90, 0, 0x70, 0x70, -1, -1);
}

THUMB void drawMemberIconList(int page, int maxPage, int monster)
{
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    if (page == maxPage) {
        count -= page * 5;
    }
    else if (count > 5) {
        count = 5;
    }
    count = dss::clamp<int>(count, 0, 5);
    for (int i = 0; i < count; i++) {
        drawCharaIconWithCondition(page * 5 + i, 8 + i * 0x28, 0x70);
    }
    if (status::g_MenuStatusWork.ruidaMode_ == 0 && page == 0) {
        int outCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
        int param = 0;
        for (int i = 0; i < outCount; i++) {
            param = i + 1;
            drawMenuPartsIndexAt(s_parts_02184ec8, &param, 8 + i * 0x28, 0x78, getActorConditionColor(i));
        }
    }
    if (maxPage > 0) {
        int param[4] = {0, (int)s_str_02184c14, 0, 0xd};
        param[0] = page + 1;
        param[2] = maxPage + 1;
        drawMenuPartsIndexAt(s_parts_02185c90.parts, param, 0xcc, 0x78, 0);
        if (monster == 0) {
            param[0] = 0xc;
            drawMenuPartsIndexAt(s_parts_02184f1c, param, 0xb4, 0x78, 0);
        }
    }
    drawMenuFrame(0, 0x70, 0x100, 0x30, -1, -1);
}

THUMB void drawCommandListWindow(int type)
{
    int param;
    for (int i = 0; i < 3; i++) {
        param = getCommandText(type, i);
        drawMenuPartsIndexAt(s_parts_02185114, &param, 0, i * 0x10 + 8 + i * 8, 0);
    }
    drawMenuFrame(0x80, 0, 0x80, 0x50, -1, -1);
}

THUMB void drawPartyIconGrid()
{
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    for (int i = 0; i < count; i++) {
        if (MenuStatusInfo::isPlayerType(i, MenuStatusInfo::TYPE_NORMAL_NPC) == true) {
            continue;
        }
        if (MenuStatusInfo::isPlayerType(i, (MenuStatusInfo::PLAYER_TYPE)4) == true) {
            continue;
        }
        drawCharaIconWithCondition(i, (i % 6) * 0x28 + 8, (i / 6) * 0x28 + 0x30);
    }
    drawMenuFrame(0, 0x30, 0x100, 0x70, -1, -1);
}

THUMB void drawChangeNamePrompt()
{
    int param = 0xf54ab;
    if (MaterielMenuPlayerControl::getSingleton()->activeMagic_ == 1) {
        param = 0xf54ac;
    }
    drawMenuPartsColorIndex(s_parts_0218506c, &param, 0);
    drawMenuFrame(0, 0xa0, 0xc0, 0x20, -1, -1);
}

THUMB void drawCharaCareerWindow(int chara)
{
    resetMenuDrawOffset();
    int param[13] = {0, 0, 0xf5497, (int)s_str_02184bb4, 0, 0xf5498, 0, (int)s_str_02184bdc, 0, 0xf5499, 0, (int)s_str_02184bc4, 0};
    param[0] = MenuStatusInfo::getPlayerIndex(chara) + 0x50000000;
    param[1] = MenuDataCommon::getCareerParam(chara);
    param[4] = MenuDataCommon::getStatus(chara, MenuDataCommon::LEVEL, 0);
    param[6] = MenuDataCommon::getStatus(chara, MenuDataCommon::NOWHP, 0);
    param[8] = MenuDataCommon::getStatus(chara, MenuDataCommon::MAXHP, 0);
    param[10] = MenuDataCommon::getStatus(chara, MenuDataCommon::NOWMP, 0);
    param[12] = MenuDataCommon::getStatus(chara, MenuDataCommon::MAXMP, 0);
    drawMenuPartsColorIndex(s_parts_02186578.parts, param, getActorConditionColor(chara));
    if (MenuStatusInfo::getPlayerJob(chara) != 0) {
        int job = MenuDataCommon::getPlayerJobParam(MenuStatusInfo::getPlayerIndex(chara),
                                                    (DQ6_PLAYER_JOB)MenuStatusInfo::getPlayerJob(chara));
        drawMenuPartsColorIndex(s_parts_02184f70, &job, getActorConditionColor(chara));
    }
    drawMenuFrame(0, 0x60, 0x98, 0x60, 0x78, -1);
}

THUMB void drawJobHelpList()
{
    MaterielMenuPlayerControl::getSingleton();
    int page = MaterielMenuPlayerControl::getSingleton()->activeItemPage_;
    int param[4];
    *(Int4*)param = s_paramInit_0217e24c;
    param[0] = page + 1;
    for (int i = 0; i < 9; i++) {
        int job = page * 9 + i + 1;
        int text = MenuDataCommon::getPlayerJobParam(
            MenuStatusInfo::getPlayerIndex(MaterielMenuPlayerControl::getSingleton()->activeChara_), (DQ6_PLAYER_JOB)job);
        if ((job == 0x11 && !MenuStatusInfo::isExperienceDoragon()) ||
            (job == 0x12 && !MenuStatusInfo::isExperienceHagure())) {
            text = 0xf59c3;
        }
        drawMenuPartsIndexAt(s_parts_02184e20, &text, 0, i * 0xe, 0);
    }
    drawMenuPartsColorIndex(s_parts_02185db0.parts, param, 0);
    drawMenuFrame(0, 0, 0x60, 0xa0, -1, -1);
}

const Int4 s_paramInit_0217ed60 = {{0, (int)s_str_02184c24, 2, 0xd}};

THUMB void drawJobHelpTraits()
{
    int item = MaterielMenuPlayerControl::getSingleton()->activeItem_;
    int job = item + MaterielMenuPlayerControl::getSingleton()->activeItemPage_ * 9 + 1;
    if (job == 0x11 && !MenuStatusInfo::isExperienceDoragon()) {
        return;
    }
    if (job == 0x12 && !MenuStatusInfo::isExperienceHagure()) {
        return;
    }
    int index = MenuStatusInfo::getPlayerIndex(MaterielMenuPlayerControl::getSingleton()->activeChara_);
    int* record = getJobTraitRecord(job);
    int param[12] = {0, (int)s_str_02184bd4, 0xf547a, 0xf547b, (int)s_str_02184bc0, 0, 0xf547c, (int)s_str_02184bbc, 0, 0xf547d, (int)s_str_02184bb8, 0};
    param[0] = MenuDataCommon::getPlayerJobParam(index, (DQ6_PLAYER_JOB)job);
    param[5] = record[0];
    param[8] = record[1];
    param[11] = record[2];
    drawMenuPartsColorIndex(s_parts_021864c0.parts, param, 0);
    drawMenuFrame(0x60, 0, 0xa0, 0xc0, 0x18, -1);
}

THUMB void drawJobHelpSpells()
{
    int item = MaterielMenuPlayerControl::getSingleton()->activeItem_;
    int job = item + MaterielMenuPlayerControl::getSingleton()->activeItemPage_ * 9 + 1;
    if ((job == 0x11 && !MenuStatusInfo::isExperienceDoragon()) ||
        (job == 0x12 && !MenuStatusInfo::isExperienceHagure())) {
        return;
    }
    resetMenuDrawOffset();
    int param[2] = {0xf5479, 0};
    param[1] = getJobTraitRecord(job)[3];
    drawMenuPartsColorIndex(s_parts_021856ee, param, 0);
    int list[16] = {0};
    int i;
    for (i = 0; i < 16; i++) {
        list[i] = 0;
    }
    int count = 0;
    int battle1 = 0;
    int battle2 = 0;
    int field1 = 0;
    int field2 = 0;
    for (int level = 1; level < 9; level++) {
        dq6::level::g_LevelDataUtility.getPlayerJobMagic((DQ6_PLAYER_JOB)job, level, true, battle1, battle2);
        dq6::level::g_LevelDataUtility.getPlayerJobMagic((DQ6_PLAYER_JOB)job, level, false, field1, field2);
        if (battle1 != 0) {
            list[count] = battle1;
            count++;
        }
        else if (field1 != 0) {
            list[count] = field1;
            count++;
        }
        if (battle2 != 0) {
            list[count] = battle2;
            count++;
        }
        else if (field2 != 0) {
            list[count] = field2;
            count++;
        }
    }
    for (i = 0; i < count; i++) {
        int magic = list[i] + 0x70000000;
        drawMenuPartsIndexAt(s_parts_0218514c, &magic, (i % 2) * 0x80, (i / 2) * 0xc + 0x24, 0);
    }
    drawMenuFrame(0, 0, 0x100, 0xc0, 0x18, 0x90);
}

THUMB void drawBlacksmithPrice()
{
    int param[2] = {0};
    MenuParts* parts = s_parts_02185184;
    for (int i = 0; i < 2; i++) {
        param[i] = 0;
    }
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    int index = control->activeItem_ + control->activeItemPage_ * 6;
    int itemID;
    if (MaterielMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
        itemID = MenuStatusInfo::getFukuroItemID(index, 0);
    }
    else {
        itemID = MenuStatusInfo::getPlayerItemID(MaterielMenuPlayerControl::getSingleton()->activeChara_, index);
    }
    if (status::UseItem::getBlacksmithPrice(itemID) == 0) {
        param[0] = 0xf5412;
        parts = s_parts_02184c60;
    }
    else {
        param[0] = status::UseItem::getBlacksmithPrice(itemID);
        param[1] = 0xf5251;
    }
    drawMenuPartsColorIndex(parts, param, 0);
}

THUMB void drawBlacksmithItemDetail()
{
    resetMenuDrawOffset();
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    int index = control->activeItem_ + control->activeItemPage_ * 6;
    int itemID;
    if (control->activeFukuro_ == 1) {
        itemID = MenuStatusInfo::getFukuroItemID(index, 0);
    }
    else {
        itemID = MenuStatusInfo::getPlayerItemID(control->activeChara_, index);
    }
    int param[4];
    param[0] = MenuDataCommon::getItemTypeMessageNo(itemID);
    param[1] = status::UseItem::getMenuMessage(itemID) + 0x20000000;
    param[2] = MenuDataCommon::getAbilityKind(MenuDataCommon::LUCK);
    param[3] = status::UseItem::getEquipValueCool(itemID);
    drawMenuPartsColorIndex(s_parts_02185a98.parts, param, 0);
    if (status::UseItem::getBlacksmithPrice(itemID) != 0) {
        int newItem = status::UseItem::getBlacksmithItem(itemID);
        param[0] = (int)"\xff\xfe\xaf\x24";
        param[1] = status::UseItem::getEquipValueCool(newItem);
        drawMenuPartsColorIndex(s_parts_021851d8, param, 0);
    }
    drawMenuFrame(0, 0x50, 0x100, 0x70, 0x68, 0x90);
}

THUMB void drawPartyIconPage()
{
    int page = MaterielMenuPlayerControl::getSingleton()->activeCharaPage_;
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) - page * 5;
    int outCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    count = dss::clamp<int>(count, 0, 5);
    for (int i = 0; i < count; i++) {
        int chara = page * 5 + i;
        int x = i * 0x28 + 0x10;
        drawCharaIconWithCondition(chara, x, 0x70);
        if (chara < outCount && MenuStatusInfo::isPlayerType(chara, MenuStatusInfo::TYPE_BATTLE_NPC) == true) {
            int param = chara + 1;
            drawMenuPartsIndexAt(s_parts_02184c98, &param, x, 0x78, getActorConditionColor(chara));
        }
    }
    if (MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) > 5) {
        int param[4];
        *(Int4*)param = s_paramInit_0217e64c;
        param[0] = page + 1;
        drawMenuPartsIndexAt(s_parts_02185b28.parts, param, 0xd0, 0x78, 0);
    }
    drawMenuFrame(0, 0x70, 0x100, 0x30, -1, -1);
}

const Int4 s_paramInit_0217e764 = {{0, (int)s_str_02184bec, 2, 0xd}};

THUMB void drawDamaPrompt(int type)
{
    int param = 0xf5474;
    if (type == 1) {
        param = 0xf5475;
    }
    if (MaterielMenuPlayerControl::getSingleton()->activeMagic_ == 1) {
        param = 0xf5476;
    }
    drawMenuPartsColorIndex(s_parts_02184d24, &param, 0);
    drawMenuFrame(0, 0xa0, 0xc0, 0x20, -1, -1);
}

THUMB void drawJobChangeList(int* jobs, int count)
{
    int index;
    MaterielMenuPlayerControl::getSingleton();
    int page = MaterielMenuPlayerControl::getSingleton()->activeItemPage_;
    int start = page * 9;
    int n = dss::clamp<int>(count - start, 1, 9);
    index = MenuStatusInfo::getPlayerIndex(MaterielMenuPlayerControl::getSingleton()->activeChara_);
    for (int i = 0; i < n; i++) {
        int param = MenuDataCommon::getPlayerJobParam(index, (DQ6_PLAYER_JOB)jobs[start + i]);
        drawMenuPartsIndexAt(s_parts_02184d40, &param, 0, i * 0xe, 0);
    }
    if (count > 9) {
        int param[4];
        *(Int4*)param = s_paramInit_0217e764;
        param[0] = page + 1;
        drawMenuPartsColorIndex(s_parts_02185bb8.parts, param, 0);
    }
    drawMenuFrame(0, 0, 0x60, 0xa0, -1, -1);
}

const Int4 s_paramInit_0217e64c = {{0, (int)s_str_02184c2c, 2, 0xd}};

struct Int8 {
    int v[8];
};

// initial value of drawRuidaHeroStatus's hpmp list (its position sets the .rodata order)
static const Int8 s_hpmpInit = {{-1, 0, 0, 0, 0, 0, 0, 0}};

THUMB void drawJobChangeStatusCompare(int job)
{
    int kinds[9] = {2, 3, 4, 5, 6, 0, 1, 8, 10};
    int param[5] = {0};
    for (int i = 0; i < 5; i++) {
        param[i] = 0;
    }
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    for (int i = 0; i < 9; i++) {
        param[0] = MenuDataCommon::getAbilityKind((MenuDataCommon::STATUS_INDEX)kinds[i]);
        param[1] = (int)":";
        param[2] = MenuDataCommon::getStatus(chara, (MenuDataCommon::STATUS_INDEX)kinds[i], 0);
        param[3] = (int)"\xff\xfe\xaf\x24";
        param[4] = getJobChangeStatus(chara, kinds[i], job);
        drawMenuPartsIndexAt(s_parts_02185f3c.parts, param, 0, i * 0xc + 8, 0);
    }
    param[0] = 0xf5467;
    drawMenuPartsColorIndex(s_parts_02184e04, param, 0);
    int level = MenuStatusInfo::getPlayerJobLevel(chara, job);
    if (level == 8) {
        param[0] = 0xf5473;
        param[1] = 0xf5469;
        param[2] = (int)"\xff\xfe\xa9\x24";
        param[3] = level;
        drawMenuPartsColorIndex(s_parts_02185c48.parts, param, 0);
    }
    else {
        param[0] = level + 0xf5468;
        drawMenuPartsColorIndex(s_parts_02185050, param, 0);
    }
    drawMenuFrame(0x60, 0, 0xa0, 0xa0, -1, -1);
}

THUMB void drawContestRootMenu()
{
    int param[5] = {0xf547e, 0xf547f, 0xf5480, 0xf5481, 0xf53f4};
    for (int i = 0; i < 5; i++) {
        drawMenuPartsIndexAt(s_parts_02184e58, &param[i], 0, i * 0x14, 0);
    }
    drawMenuFrame(0x70, 0, 0x90, 0x78, -1, -1);
}

THUMB void drawArenaPartyPrompt()
{
    int param = 0xf5484;
    drawMenuPartsColorIndex(s_parts_02184f00, &param, 0);
    drawMenuFrame(0, 0xa0, 0xc0, 0x20, -1, -1);
}

THUMB void drawArenaRankLabels()
{
    int texts[16] = {0xf5571, 0xf5579, 0xf5572, 0xf557a, 0xf5573, 0xf557b, 0xf5574, 0xf557c,
                     0xf5575, 0xf557d, 0xf5576, 0xf557e, 0xf5577, 0xf557f, 0xf5578, 0xf5580};
    int k = 0;
    int param[2] = {0, 0};
    for (int i = 0; i < 8; i++) {
        param[0] = texts[k++];
        param[1] = texts[k++];
        drawMenuPartsIndexAt(s_parts_021854cc, param, 0, i * 0xd, 0);
    }
}

THUMB void drawArenaExplainTexts()
{
    int texts[8] = {0xf42ec, 0xf4261, 0xf427b, 0xf42b0, 0xf426e, 0xf427c, 0xf42da, 0xf433e};
    int param;
    for (int i = 0; i < 8; i++) {
        param = texts[i];
        drawMenuPartsIndexAt(s_parts_02184de8, &param, 0, i * 0xd, 0);
    }
}

THUMB void drawArenaPrizeList()
{
    int param[2] = {0, 0xf5251};
    for (int i = 0; i < 8; i++) {
        param[0] = *getArenaRecord(i + 1);
        drawMenuPartsIndexAt(s_parts_0218561c, param, 0, i * 0xd, 0);
    }
}

THUMB void drawArenaWinMarks()
{
    int marks[16] = {0};
    for (int j = 0; j < 16; j++) {
        marks[j] = 0;
    }
    int i;
    for (i = 0; i < 16; i++) {
        if (status::g_SlimeArenaData.isWinningFlag(i)) {
            if (i == 7) {
                marks[i] = (int)"\xff\xfe\xdc\x24";
            }
            else {
                marks[i] = (int)"\xff\xfe\xb9\x24";
            }
        }
        else {
            marks[i] = (int)"\xff\xfe\xa6\x24";
        }
    }
    int param[2] = {0, 0};
    for (i = 0; i < 8; i++) {
        param[0] = marks[i];
        param[1] = marks[i + 8];
        drawMenuPartsIndexAt(s_parts_0218569a, param, 0, i * 0xd, 0);
    }
}

// ---- 5
inline dq6::level::CurlingCourceMenu* dq6::level::CurlingCourceMenu::getRecord(int index)
{
    return (CurlingCourceMenu*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::CharacterInitData* dq6::level::CharacterInitData::getRecord(int index)
{
    return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline int status::BaseStatus::getApathyHp() const
{
    if (HaveStatusInfo::apathy_) {
        if (hp_ == 0) {
            return 0;
        }
        return 1;
    }
    return hp_;
}

inline short status::BaseStatus::getApathyHpMax() const
{
    if (HaveStatusInfo::apathy_) {
        return 1;
    }
    return hpMax_;
}

inline short status::BaseStatus::getApathyMpMax() const
{
    if (HaveStatusInfo::apathy_) {
        return 0;
    }
    return mpMax_;
}



THUMB void drawScriptChoice()
{
    MenuParts* parts = 0;
    int param[4] = {-1, 0, 0, 0};
    for (int i = 0; i < 4; i++) {
        param[i] = -1;
    }
    int count = 0;
    int kind = 0;
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    int type = status::g_MenuStatusWork.choiceType_;
    switch (type) {
        case 1:
        case 7:
            count = 4;
            if (type == 7) {
                kind = 6;
            }
            parts = s_parts_02185df8.parts;
            x = 0xb0;
            y = 0;
            w = 0x50;
            h = 0x68;
            break;
        case 2:
            parts = s_parts_02185a28;
            count = 3;
            w = 0x100;
            kind = 1;
            h = 0x50;
            break;
        case 3:
            parts = s_parts_02185a28;
            count = 3;
            w = 0x100;
            kind = 2;
            h = 0x50;
            break;
        case 4:
            parts = s_parts_02185a28;
            kind = 3;
            w = 0x100;
            count = 3;
            h = 0x50;
            break;
        case 5:
            parts = s_parts_02185a60;
            kind = 4;
            x = 0x88;
            w = 0x78;
            count = 3;
            h = 0x50;
            break;
        case 6:
            parts = s_parts_02185718;
            kind = 5;
            x = 0xa0;
            w = 0x60;
            count = 3;
            h = 0x50;
            break;
        case 8:
            parts = s_parts_02185ae0.parts;
            kind = 7;
            x = 0x90;
            w = 0x70;
            count = 4;
            h = 0x68;
            break;
    }
    for (int i = 0; i < count; i++) {
        param[i] = getScriptChoiceText(kind, i);
    }
    drawMenuPartsColorIndex(parts, param, 0);
    drawMenuFrame(x, y, w, h, -1, -1);
}

THUMB void drawRuidaMemberHeader()
{
    int param[2] = {0, 0};
    for (int i = 0; i < 2; i++) {
        param[i] = 0;
    }
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    int index = status::g_MenuStatusWork.bytes_[chara];
    param[0] = index + 0x50000000;
    int color = 0;
    if (chara == 0) {
        param[1] = 100;
    } else {
        int sort = MenuStatusInfo::getPlayerSortIndex(index);
        int hp = MenuDataCommon::getStatus(sort, MenuDataCommon::NOWHP, 0);
        param[1] = hp * 100 / MenuDataCommon::getStatus(sort, MenuDataCommon::MAXHP, 0);
        if (param[1] <= 0 && hp > 0) {
            param[1] = 1;
        }
        if (param[1] != 0 && !MenuStatusInfo::isPlayerCondition(sort, MenuStatusInfo::CONDITION_NEARDEATH) &&
            param[1] < 0x1a) {
            param[1] = 0x1a;
        }
        color = getActorConditionColor(sort);
    }
    drawMenuFrame(0xc0, 0xa0, 0x40, 0x20, -1, -1);
    drawMenuPartsColorIndex(s_parts_021857c0, param, color);
    int message = 0xf54ad;
    drawMenuPartsDefault(s_parts_02184d08, &message);
    drawMenuFrame(0, 0xa0, 0xc0, 0x20, -1, -1);
}

THUMB void drawRuidaMemberIcons(int index)
{
    int icon;
    int count = 5;
    if (index != 0) {
        count = status::g_MenuStatusWork.byteCount_ - 5;
    }
    for (int i = 0; i < count; i++) {
        int x = i * 0x28 + 0x10;
        int player = status::g_MenuStatusWork.bytes_[index * 5 + i];
        if (index == 0 && i == 0) {
            icon = status::PlayerDataAll::playerData_[player].getIconIndex();
            drawMenuPartsAtDefault(s_parts_021852d4, &icon, x, 0x70);
        } else {
            drawCharaIconWithCondition(MenuStatusInfo::getPlayerSortIndex(player), x, 0x70);
        }
    }
    int param[4];
    *(Int4*)param = s_paramInit_0217ed60;
    param[0] = index + 1;
    drawMenuPartsIndexAt(s_parts_02185b70.parts, param, 0xd0, 0x78, 0);
    drawMenuFrame(0, 0x70, 0x100, 0x30, -1, -1);
}

const Int4 s_paramInit_0217e24c = {{0, (int)s_str_02184c34, 2, 0xd}};

THUMB void drawRuidaHeroStatus()
{
    int status[7] = {-1, 0, 0, 0, 0, 0, 0};
    for (int i = 0; i < 7; i++) {
        status[i] = -1;
    }
    int job[2] = {-1, 0};
    for (int i = 0; i < 2; i++) {
        job[i] = -1;
    }
    int hpmp[8];
    *(Int8*)hpmp = s_hpmpInit;
    for (int i = 0; i < 8; i++) {
        hpmp[i] = -1;
    }
    status[1] = (int)"\xff\xfe\xac\x24";
    status[2] = 0xf5284;
    status[4] = 0xf52f8;
    status[5] = (int)":";
    int jobFlag = 0;
    hpmp[0] = 0xf52fa;
    hpmp[4] = 0xf52fb;
    hpmp[6] = hpmp[2] = (int)"\xff\xfe\xa7\x24";
    int icon = 0;
    int player = status::g_MenuStatusWork.bytes_[0];
    status::PlayerData* data = &status::PlayerDataAll::playerData_[player];
    int y = 0;
    dq6::level::CharacterInitData* record = dq6::level::CharacterInitData::getRecord(player);
    icon = data->getIconIndex();
    status[0] = status::PlayerDataAll::playerData_[player].index_ + 0x50000000;
    status[3] = record->career1 - 0x20000000;
    status[6] = data->baseStatus_.level_;
    hpmp[1] = data->baseStatus_.getApathyHp();
    hpmp[3] = data->baseStatus_.getApathyHpMax();
    hpmp[5] = status::HaveStatusInfo::apathy_ ? 0 : data->baseStatus_.mp_;
    hpmp[7] = data->baseStatus_.getApathyMpMax();
    if (record->getType() == 5) {
        status[3] = record->monsterID + 0x60000000;
    }
    DQ6_PLAYER_JOB playerJob = data->haveJob_.job_;
    if (playerJob != 0) {
        job[0] = MenuDataCommon::getPlayerJobParam(player, playerJob);
        job[1] = MenuDataCommon::getPlayerJobLevelParam(player, playerJob, data->haveJob_.getJobLevel(playerJob));
        y = 0x10;
        jobFlag = 1;
    }
    drawMenuPartsColorIndex(s_parts_021861a8.parts, status, 0);
    drawMenuPartsIndexAt(s_parts_02186398.parts, hpmp, 0, y, 0);
    drawMenuPartsAtDefault(s_parts_02184fc4, &icon, 6, 0x28);
    if (jobFlag == 1) {
        drawMenuPartsColorIndex(s_parts_02185424, job, 0);
    }
    drawMenuFrame(0, 0, 0x98, 0x70, 0x18, -1);
}

// not in the ROM (only used by a dead-stripped function)
static const int s_unusedMinusOne[8] = {-1, 0, 0, 0, 0, 0, 0, 0};

// not in the ROM (dead-stripped), keeps s_unusedZero and s_unusedMinusOne in the unit
THUMB void unusedDrawMaterielPartsConsts()
{
    drawMenuPartsPlain(s_parts_021853d0, (int*)s_unusedZero);
    drawMenuPartsPlain(s_parts_021853d0, (int*)s_unusedMinusOne);
}

THUMB void drawRuidaHeroAbility()
{
    MenuDataCommon::STATUS_INDEX kinds[7] = {
        MenuDataCommon::STRENGTH, MenuDataCommon::AGILITY, MenuDataCommon::PROTECTION, MenuDataCommon::WISDOM,
        MenuDataCommon::LUCK, MenuDataCommon::ATTACK, MenuDataCommon::DEFENCE,
    };
    int param[3] = {-1, 0, 0};
    for (int i = 0; i < 3; i++) {
        param[i] = -1;
    }
    status::PlayerData* data = &status::PlayerDataAll::playerData_[status::g_MenuStatusWork.bytes_[0]];
    for (int i = 0; i < 7; i++) {
        param[0] = MenuDataCommon::getAbilityKind(kinds[i]);
        param[1] = (int)":";
        switch (i) {
            case 0:
                param[2] = status::HaveStatusInfo::apathy_ ? 0 : data->baseStatus_.strength_;
                break;
            case 1:
                param[2] = status::HaveStatusInfo::apathy_ ? 0 : data->baseStatus_.agility_;
                break;
            case 2:
                param[2] = status::HaveStatusInfo::apathy_ ? 0 : data->baseStatus_.protection_;
                break;
            case 3:
                param[2] = status::HaveStatusInfo::apathy_ ? 0 : data->baseStatus_.wisdom_;
                break;
            case 4:
                param[2] = status::HaveStatusInfo::apathy_ ? 0 : data->baseStatus_.cool_;
                break;
            case 5:
                param[2] = data->getAttack();
                break;
            case 6:
                param[2] = data->getDefence();
                break;
        }
        drawMenuPartsIndexAt(s_parts_02185750, param, 0, i * 0xe, 0);
    }
    drawMenuFrame(0x98, 0, 0x68, 0x70, -1, -1);
}

MenuParts s_parts_02185830[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x00, 0x30, 0x0a},
    {0x0d, 0x0a, (short)0xf000, 1, 0x50, 0x00, 0x10, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 2, 0x58, 0x00, 0x20, 0x0a},
    PARTS_END,
};

THUMB void drawRuidaHeroEquip()
{
    resetMenuDrawOffset();
    status::PlayerData* data = &status::PlayerDataAll::playerData_[status::g_MenuStatusWork.bytes_[0]];
    int items[5] = {-1, 0, 0, 0, 0};
    for (int i = 0; i < 5; i++) {
        items[i] = -1;
    }
    for (int i = 0; i < 5; i++) {
        int item = data->haveItem_.getEquipmentItem((ItemType)i, 0);
        if (item != 0) {
            items[i] = item;
        }
    }
    int param[3] = {0, 0, 0};
    for (int i = 0; i < 3; i++) {
        param[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        if (items[i] != -1) {
            param[1] = items[i] + 0x40000000;
            param[0] = 0xf521c;
            drawMenuPartsIndexAt(s_parts_02185352, param, 0, i * 0x10, 0);
        }
    }
    drawMenuFrame(0, 0x60, 0x98, 0x60, -1, -1);
    param[0] = 0xf5304;
    param[1] = (int)":";
    param[2] = data->baseStatus_.exp_;
    drawMenuPartsColorIndex(s_parts_021858d8, param, 0);
    drawMenuFrame(0x98, 0x60, 0x68, 0x20, -1, -1);
    param[0] = 0xf5467;
    drawMenuPartsColorIndex(s_parts_02184f54, param, 0);
    int level = data->haveJob_.getJobLevel((DQ6_PLAYER_JOB)0);
    if (data->haveJob_.job_ == 0) {
        level = 0;
    }
    param[0] = level + 0xf5468;
    drawMenuPartsColorIndex(s_parts_02185168, param, 0);
    drawMenuFrame(0x98, 0x80, 0x68, 0x40, 0x98, -1);
}

THUMB void drawCurlingStageNames(int stageCount)
{
    int param[2] = {0, 0};
    param[0] = 0xf558d;
    drawMenuPartsIndexAt(s_parts_02184cb4, param, 0, 0, 0);
    for (int i = 1; i < stageCount; i++) {
        if (status::g_SlimeCurlingData.isPlayFlag(i)) {
            param[0] = 0xf558d + i;
        } else {
            param[0] = 0xf5598;
        }
        drawMenuPartsIndexAt(s_parts_02184cb4, param, 0, i * 0xf, 0);
    }
    drawMenuFrame(0, 0, 0xa0, stageCount * 16 + 8, -1, -1);
}

THUMB void drawCurlingStageInfo(int active, int stageCount)
{
    resetMenuDrawOffset();
    int param[3] = {0, 0, 0xf5599};
    if (active < stageCount - 1 && status::g_SlimeCurlingData.isPlayFlag(active)) {
        param[0] = 0xf559d;
        param[1] = 0xcd174;
        dq6::level::CurlingCourceMenu* record = dq6::level::CurlingCourceMenu::getRecord(active + 1);
        TextAPI::setMACRO0(0x112, 0xf0000000, *(unsigned short*)record->nextStageScore);
        drawMenuFrame(0x88, 0x38, 0x78, 0x38, 0x50, -1);
        drawMenuPartsIndexAt(s_parts_02185256, param, 0, 0, 0);
    }
    int name[2] = {0, 0};
    name[0] = 0xf559b;
    if (status::g_SlimeCurlingData.isPlayFlag(active)) {
        name[1] = *(int*)dq6::level::CurlingCourceMenu::getRecord(active + 1);
    } else {
        name[1] = (int)"";
    }
    drawMenuPartsIndexAt(s_parts_02185478, name, 0, 0, 0);
    drawMenuFrame(0, 0x70, 0x100, 0x50, 0x88, -1);
}

THUMB void drawShopItemHeader(int itemID)
{
    resetMenuDrawOffset();
    int param = 0;
    int item = MaterielMenuPlayerControl::getSingleton()->activeItem_;
    if (itemID == -1) {
        itemID = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(item);
    }
    if (status::UseItem::getEquipItemType(itemID) <= ITEM_ACCESSORY) {
        param = MenuDataCommon::getItemCommentType(itemID);
    } else {
        param = MenuDataCommon::getItemTypeMessageNo(itemID);
    }
    drawMenuPartsColorIndex(s_parts_02184e3c, &param, 0);
    param = status::UseItem::getMenuMessage(itemID) + 0x20000000;
    drawMenuPartsColorIndex(s_parts_02184e90, &param, 0);
}

THUMB int getShopHeldCount(int chara, int* values, int itemID)
{
    values[0] = MenuStatusInfo::getPlayerIndex(chara) + 0x50000000;
    int count = 0;
    int item = MaterielMenuPlayerControl::getSingleton()->activeItem_;
    if (itemID == -1) {
        itemID = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(item);
    }
    int itemCount = MenuStatusInfo::getPlayerItemCount(chara);
    for (int i = 0; i < itemCount; i++) {
        if (itemID == MenuStatusInfo::getPlayerItemID(chara, i)) {
            count++;
        }
    }
    if (count > 0) {
        values[1] = (int)"\xff\xfe\xa9\x24";
        values[2] = count;
        return 1;
    }
    values[1] = 0xf52c2;
    return 0;
}

THUMB int getSellListRow(int* param, int chara, int index, int type)
{
    int result = 1;
    int item;
    if (chara == MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL)) {
        item = MenuStatusInfo::getFukuroItemID(index, 0);
        if ((type == 0 && status::UseItem::getSellType(item) == status::UseItem::SELL_NG) ||
            (type == 1 && status::UseItem::getBlacksmithPrice(item) == 0)) {
            result = 0;
            if (type == 1) {
                param[1] = 0xf5412;
            } else {
                param[1] = 0xf5411;
            }
        } else {
            if (type == 1) {
                param[1] = status::UseItem::getBlacksmithPrice(item);
            } else {
                param[1] = status::UseItem::getSellPrice(item);
            }
            param[2] = 0xf5251;
            param[3] = (int)"\xff\xfe\xa9\x24";
            param[4] = MenuStatusInfo::getFukuroItemCount(index);
        }
    } else {
        item = MenuStatusInfo::getPlayerItemID(chara, index);
        if ((type == 0 && status::UseItem::getSellType(item) == status::UseItem::SELL_NG) ||
            (type == 1 && status::UseItem::getBlacksmithPrice(item) == 0)) {
            result = 0;
            if (type == 1) {
                param[1] = 0xf5412;
            } else {
                param[1] = 0xf5411;
            }
        } else {
            if (type == 1) {
                param[1] = status::UseItem::getBlacksmithPrice(item);
            } else {
                param[1] = status::UseItem::getSellPrice(item);
            }
            param[2] = 0xf5251;
        }
    }
    param[0] = item + 0x40000000;
    return result;
}

THUMB int getShopEquipCompare(int chara, int itemID, int* before, int* after)
{
    int result = 1;
    if (!MenuStatusInfo::isPlayerEquipEnable(chara, itemID)) {
        return 0;
    }
    int equipped = MenuStatusInfo::isPlayerEquipItem(chara, itemID);
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(chara);
    switch (status::UseItem::getEquipType(itemID)) {
        case Strength: {
            int value = MenuDataCommon::getStatus(chara, MenuDataCommon::STRENGTH, 0);
            if (equipped == 1) {
                *after = value;
                result = 2;
            } else {
                *before = value;
                *after = info.getChangeStrength(itemID);
            }
            break;
        }
        case Attack: {
            int value = MenuDataCommon::getStatus(chara, MenuDataCommon::ATTACK, 0);
            if (equipped == 1) {
                *after = value;
                result = 2;
            } else {
                *before = value;
                *after = info.getChangeAttack(itemID);
            }
            break;
        }
        case Defence: {
            int value = MenuDataCommon::getStatus(chara, MenuDataCommon::DEFENCE, 0);
            if (equipped == 1) {
                *after = value;
                result = 2;
            } else {
                *before = value;
                *after = info.getChangeDefence(itemID);
            }
            break;
        }
        case Agility: {
            int value = MenuDataCommon::getStatus(chara, MenuDataCommon::AGILITY, 0);
            if (equipped == 1) {
                *after = value;
                result = 2;
            } else {
                *before = value;
                *after = info.getChangeAgility(itemID);
            }
            break;
        }
        case Wisdom: {
            int value = MenuDataCommon::getStatus(chara, MenuDataCommon::WISDOM, 0);
            if (equipped == 1) {
                *after = value;
                result = 2;
            } else {
                *before = value;
                *after = info.getChangeWisdom(itemID);
            }
            break;
        }
    }
    return result;
}
