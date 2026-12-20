#include "main/global/Global.hpp"

GlobalGamePartManager g_GlobalGamePartManager;

THUMB GlobalGamePartManager::GlobalGamePartManager()
{
    for (int i = 0; i < 8; i++) {
        part_[i] = 0;
    }
}

THUMB GlobalGamePartManager::~GlobalGamePartManager()
{
}

THUMB void GlobalGamePartManager::updateParts()
{
    for (int i = 0; i < 8; i++) {
        if (part_[i] != 0) {
            part_[i]->update();
            if (part_[i]->isEnd()) {
                part_[i] = 0;
            }
        }
    }
}

THUMB void GlobalGamePartManager::drawParts()
{
    for (int i = 0; i < 8; i++) {
        if (part_[i] != 0) {
            part_[i]->draw();
            if (part_[i]->isEnd()) {
                part_[i] = 0;
            }
        }
    }
}

THUMB void GlobalGamePartManager::addPart(GlobalPart* part)
{
    for (int i = 0; i < 8; i++) {
        if (part_[i] == 0) {
            part_[i] = part;
            return;
        }
    }
}

THUMB void GlobalGamePartManager::removePart(GlobalPart* part)
{
    for (int i = 0; i < 8; i++) {
        if (part_[i] == part) {
            part_[i] = 0;
            return;
        }
    }
}
