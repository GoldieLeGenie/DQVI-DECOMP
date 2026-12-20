#pragma thumb on
#include "ov002/curling/CurlingStorage.hpp"

namespace curling {

CurlingStorage::CurlingStorage()
{
}

CurlingStorage::~CurlingStorage()
{
}

CurlingStorage* CurlingStorage::getSingleton()
{
    static CurlingStorage m_singleton;
    return &m_singleton;
}

CurlingBehavior* CurlingStorage::getContainer(int type)
{
    switch (type) {
        case 4:
            if (stoneDraw_.isAvailable()) {
                return &stoneDraw_;
            }
            break;
        case 13:
            for (int i = 0; i < ATTACHMENT_MAX; i++) {
                if (attachmentDraw_[i].isAvailable()) {
                    return &attachmentDraw_[i];
                }
            }
            break;
        case 14:
            for (int i = 0; i < BAKUDANIWA_MAX; i++) {
                if (bakudaniwaDraw_[i].isAvailable()) {
                    return &bakudaniwaDraw_[i];
                }
            }
            break;
        case 7:
            for (int i = 0; i < MONSTER_MAX; i++) {
                if (monsterDraw_[i].isAvailable()) {
                    return &monsterDraw_[i];
                }
            }
            break;
        case 3:
            return &stoneMove_;
        case 5:
            return &wallAction_;
        case 1:
            return &defaultMove_;
        case 2:
            return &shuttleMove_;
        case 6:
            return &monsterAction_;
        case 8:
            return &itemAction_;
        case 10:
            return &cliffAction_;
        case 11:
            return &equipAction_;
        case 12:
            return &magicAction_;
        case 15:
            return &accelerateAction_;
        case 16:
            return &eraseAction_;
        case 17:
            return &stampAction_;
        case 18:
            return &landingAction_;
    }
    return 0;
}

CurlingEntityData* CurlingStorage::getData(int type)
{
    if (type == 0x13) {
        for (int i = 0; i < DATA_MAX; i++) {
            if (data_[i].free_) {
                return &data_[i];
            }
        }
    }
    return 0;
}

}
