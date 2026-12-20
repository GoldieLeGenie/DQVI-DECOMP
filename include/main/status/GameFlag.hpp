#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"


namespace status{
    struct GameFlag
    {
        dss::BitFlag<unsigned int> flag_[32];
        GameFlag();
        ~GameFlag();
        GameFlag& operator=(GameFlag& other);
        void initialize();
        void set(unsigned int index);
        bool check(unsigned int index);
        void clear();
        void remove(unsigned int index);
    };
}
extern status::GameFlag g_AreaFlag; 
extern status::GameFlag g_LocalFlag;
extern status::GameFlag g_GlobalFlag;

