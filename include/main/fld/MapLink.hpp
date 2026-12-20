#pragma once
#include <globaldefs.h>

struct MAP_LINK_IDX {
    unsigned short map_id;                      // 0x00
    unsigned short n_exit;                      // 0x02
    unsigned short tbl_ofs;                     // 0x04
};

struct MAP_LINK_TBL {
    int exit_id;                                // 0x00
    int target_id;                              // 0x04
    unsigned short map_id;                      // 0x08
    unsigned short pad;                         // 0x0A
};

struct CMapLink {
    struct chunk {
        unsigned int id;                        // 0x00
        unsigned int size;                      // 0x04
    };

    MAP_LINK_TBL* m_oneway;                     // 0x00
    void* m_data;                               // 0x04
    void* m_idx;                                // 0x08
    unsigned short m_ndata;                     // 0x0C
    int m_unk10;                                // 0x10
    unsigned int m_noneway;                     // 0x14

    void setup(void* data);
    void setup_oneway(void* data, unsigned int size);
    MAP_LINK_TBL search(int map_id, int exit_id);
    int search_oneway_out(int exit_id, int index);
};
