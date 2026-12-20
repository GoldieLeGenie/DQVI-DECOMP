#pragma once
#include <globaldefs.h>
#include "ov002/curling/CurlingBehavior.hpp"
#include "ov002/curling/CurlingEntityData.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): one entity of the course (stone, pin, monster, wall...) and its three behaviors
    struct CurlingEntity {
        int active_;                            // 0x00
        CurlingBehavior* move_;                 // 0x04
        CurlingBehavior* reaction_;             // 0x08
        CurlingBehavior* draw_;                 // 0x0C
        CurlingEntityData* data_;               // 0x10

        CurlingEntity();
        ~CurlingEntity();
        void initialize();
        void move();
        void reaction();
        void draw();
        void cleanup();
    };

    // DQ VI (ov002, iOS name): every entity of the course
    struct CurlingEntityCollection {
        enum { ENTITY_MAX = 32 };

        int count_;                             // 0x000
        CurlingEntity entities_[ENTITY_MAX];    // 0x004

        CurlingEntityCollection();
        ~CurlingEntityCollection();
        void initialize();
        void terminate();
        void move();
        void initCollInfo();
        void reaction();
        void draw();
        CurlingEntity* createEntity();
    };
}
