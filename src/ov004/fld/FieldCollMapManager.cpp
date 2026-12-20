#pragma ipa file
#include "ov004/fld/FieldCollMapManager.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/global/Global.hpp"
#include "ov004/fld/FieldActionCalculate.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

inline dss::Fix32Vector3::Fix32Vector3(const Fix32& x, const Fix32& y, const Fix32& z)
{
    vx = x;
    vy = y;
    vz = z;
}

fld::FieldCollMapManager* fld::FieldCollMapManager::getSingleton()
{
    static FieldCollMapManager collMapManager;
    return &collMapManager;
}

void fld::FieldCollMapManager::initialzie()
{
    moveColl_ = 0;
    searchColl_ = 0;
    changeInfo_.initialize();
    setupMoveCollMap(1, g_Global.getFieldType());
    setupSearchCollMap(2, 1);
    int count = FieldStage::getSingleton()->fieldData.symbolCount_;
    kanbanCount_ = 0;
    for (int i = 0; i < count; i++) {
        FieldSymbolData* symbol = &FieldStage::getSingleton()->fieldData.symbol_[i];
        if (symbol->type_ == 0xB) {
            kanban_[kanbanCount_].vx.value = symbol->x_ << 12;
            kanban_[kanbanCount_].vy.value = symbol->y_ << 12;
            kanbanCount_++;
        }
    }
    eraseCount_ = 0;
    for (int i = 0; i < ERASE_MAX; i++) {
        eraseSymbol_[i] = 0;
    }
}

void fld::FieldCollMapManager::terminate()
{
    for (int i = 0; i < MAP_MAX; i++) {
        if (map_[i].type_ != 0) {
            map_[i].cleanup();
        }
    }
    moveColl_ = 0;
    searchColl_ = 0;
}

bool fld::FieldCollMapManager::isEnable(int type, int fieldType, int x, int y)
{
    setupSearchCollMap(type, fieldType);
    FieldCollMap::Header* header = searchColl_->header_;
    if (x >= header->width_) {
        x -= header->width_;
    }
    if (y >= header->height_) {
        y -= header->height_;
    }
    if (x < 0) {
        x += header->width_;
    }
    if (y < 0) {
        y += header->height_;
    }
    return searchColl_->isEnable(x, y);
}

bool fld::FieldCollMapManager::isMoveEnable(int x, int y)
{
    return moveColl_->isEnable(x, y);
}

bool fld::FieldCollMapManager::isEnable(int type, int fieldType, const dss::Fix32Vector3& pos, dss::Fix32 r)
{
    setupSearchCollMap(type, fieldType);
    dss::Fix32Vector3 check[4];
    dss::Fix32Vector3 dir[4] = {
        dss::Fix32Vector3(dss::Fix32(-0x1000), dss::Fix32(-0x1000), dss::Fix32(0L)),
        dss::Fix32Vector3(dss::Fix32(0x1000), dss::Fix32(-0x1000), dss::Fix32(0L)),
        dss::Fix32Vector3(dss::Fix32(0x1000), dss::Fix32(0x1000), dss::Fix32(0L)),
        dss::Fix32Vector3(dss::Fix32(-0x1000), dss::Fix32(0x1000), dss::Fix32(0L)),
    };
    for (int i = 0; i < 4; i++) {
        check[i] = pos + dir[i] * r;
        cmn::wrapFieldPosition(check[i].vx, check[i].vy);
        int x = check[i].vx.value / 0x10000;
        dss::Fix32Vector3 org = pos;
        cmn::wrapFieldPosition(org.vx, org.vy);
        int orgX = org.vx.value / 0x10000;
        if (orgX != x && check[i].vx.value % 0x10000 == 0) {
            x = orgX;
        }
        int y = check[i].vy.value / 0x10000;
        int orgY = org.vy.value / 0x10000;
        if (orgY != y && check[i].vy.value % 0x10000 == 0) {
            y = orgY;
        }
        if (!searchColl_->isEnable(x, y)) {
            return false;
        }
    }
    if (checkKanban(pos) == true) {
        return false;
    }
    return true;
}

void fld::FieldCollMapManager::stageColl(int type, dss::Fix32Vector3& nextPos, dss::Fix32Vector3& nowPos, dss::Fix32 r, int flag)
{
    if (type == moveColl_->type_) {
        dss::Fix32Vector3 pos = nextPos;
        pos = symbolCompute(nextPos, nowPos, r, flag);
        pos = collMapCompute(pos, nowPos, r);
        dss::Fix32Vector3 check = symbolCompute(pos, nowPos, r, flag);
        if (check != pos) {
            pos = nowPos;
        }
        nextPos = pos;
    }
}

void fld::FieldCollMapManager::setupSearchCollMap(int type, int fieldType)
{
    if (searchColl_ != 0 && type == searchColl_->type_ && fieldType == searchColl_->fieldType_) {
        return;
    }
    for (int i = 0; i < MAP_MAX; i++) {
        if (type == map_[i].type_ && fieldType == map_[i].fieldType_) {
            searchColl_ = &map_[i];
            changeInfo_.setCollMap(searchColl_);
            return;
        }
        if (&map_[i] != moveColl_) {
            searchColl_ = &map_[i];
        }
    }
    char name[0x80];
    if (!FieldCollMapUtility::getCollmapName(type, fieldType, name)) {
        searchColl_ = moveColl_;
        changeInfo_.setCollMap(searchColl_);
        return;
    }
    if (searchColl_->type_ != 0) {
        searchColl_->reload(type, fieldType, name);
    } else {
        searchColl_->setup(type, fieldType, name);
    }
    changeInfo_.setCollMap(searchColl_);
}

void fld::FieldCollMapManager::setupMoveCollMap(int type, int fieldType)
{
    bool empty = false;
    for (int i = 0; i < MAP_MAX; i++) {
        if (type == map_[i].type_) {
            moveColl_ = &map_[i];
            changeInfo_.setCollMap(moveColl_);
            return;
        }
        if (map_[i].type_ == 0) {
            moveColl_ = &map_[i];
            empty = true;
        }
        if (empty != true && &map_[i] != moveColl_) {
            moveColl_ = &map_[i];
        }
    }
    char name[0x80];
    FieldCollMapUtility::getCollmapName(type, fieldType, name);
    if (moveColl_->type_ == 0) {
        moveColl_->setup(type, fieldType, name);
    } else {
        moveColl_->reload(type, fieldType, name);
    }
    changeInfo_.setCollMap(moveColl_);
}

void fld::FieldCollMapManager::changeColl(int type, int fieldType, int x, int y, int flag)
{
    changeInfo_.setData(type, fieldType, x, y, flag);
    changeInfo_.setCollMap(moveColl_);
    changeInfo_.setCollMap(searchColl_);
}

dss::Fix32Vector3 fld::FieldCollMapManager::symbolCompute(dss::Fix32Vector3& nextPos, dss::Fix32Vector3& nowPos, dss::Fix32 r, int flag)
{
    if (checkKanban(nextPos) == true) {
        return nowPos;
    }
    return FieldActionCalculate::getSymbolCollPos(nextPos, nowPos, r, flag);
}

dss::Fix32Vector3 fld::FieldCollMapManager::collMapCompute(dss::Fix32Vector3& nextPos, dss::Fix32Vector3& nowPos, dss::Fix32 r)
{
    dss::Fix32Vector3 ret = nextPos;
    dss::Fix32Vector3 check[4];
    int hit[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; i++) {
        hit[i] = 0;
    }
    int count = 0;
    dss::Fix32Vector3 corner[4] = {
        dss::Fix32Vector3(dss::Fix32(-0x1000), dss::Fix32(-0x1000), dss::Fix32(0L)),
        dss::Fix32Vector3(dss::Fix32(0x1000), dss::Fix32(-0x1000), dss::Fix32(0L)),
        dss::Fix32Vector3(dss::Fix32(0x1000), dss::Fix32(0x1000), dss::Fix32(0L)),
        dss::Fix32Vector3(dss::Fix32(-0x1000), dss::Fix32(0x1000), dss::Fix32(0L)),
    };
    dss::Fix32Vector3 side[4] = {
        dss::Fix32Vector3(dss::Fix32(-0x1000), dss::Fix32(0L), dss::Fix32(0L)),
        dss::Fix32Vector3(dss::Fix32(0L), dss::Fix32(-0x1000), dss::Fix32(0L)),
        dss::Fix32Vector3(dss::Fix32(0x1000), dss::Fix32(0L), dss::Fix32(0L)),
        dss::Fix32Vector3(dss::Fix32(0L), dss::Fix32(0x1000), dss::Fix32(0L)),
    };
    for (int i = 0; i < 4; i++) {
        check[i] = nextPos + corner[i] * r;
        cmn::wrapFieldPosition(check[i].vx, check[i].vy);
        if (!moveColl_->isEnable(check[i].vx.value / (moveColl_->blockW_ << 12), check[i].vy.value / (moveColl_->blockH_ << 12))) {
            hit[i] = 1;
            count++;
        }
        dss::Fix32Vector3 sidePos = nextPos + side[i] * r;
        cmn::wrapFieldPosition(sidePos.vx, sidePos.vy);
        if (!moveColl_->isEnable(sidePos.vx.value / (moveColl_->blockW_ << 12), sidePos.vy.value / (moveColl_->blockH_ << 12))) {
            count += 2;
        }
    }
    if (count == 1) {
        for (int i = 0; i < 4; i++) {
            if (hit[i] == 1) {
                dss::Fix32Vector3 center;
                center.vx.value = ((check[i].vx.value / 0x10000) << 16) + 0x8000;
                center.vy.value = ((check[i].vy.value / 0x10000) << 16) + 0x8000;
                dss::Fix32 dx((fx32)(0x8000 - dss::abs<long>(center.vx.value - check[i].vx.value)));
                dss::Fix32 dy((fx32)(0x8000 - dss::abs<long>(center.vy.value - check[i].vy.value)));
                if (dx < dy) {
                    ret.vx -= corner[i].vx * dx;
                    ret.vy -= corner[i].vy * dx;
                } else {
                    ret.vx -= corner[i].vx * dy;
                    ret.vy -= corner[i].vy * dy;
                }
                return ret;
            }
        }
    } else if (count >= 2) {
        dss::Fix32Vector3 move = nextPos - nowPos;
        for (int i = 0; i < 4; i++) {
            if (move * side[i] <= dss::Fix32(0L)) {
                continue;
            }
            dss::Fix32Vector3 sidePos = nextPos + side[i] * r;
            cmn::wrapFieldPosition(sidePos.vx, sidePos.vy);
            int x = sidePos.vx.value / 0x10000;
            int y = sidePos.vy.value / 0x10000;
            if (!moveColl_->isEnable(x, y)) {
                dss::Fix32Vector3 center;
                center.vx.value = (x << 16) + 0x8000;
                center.vy.value = (y << 16) + 0x8000;
                dss::Fix32 dx;
                dss::Fix32 dy;
                dx.value = r.value + 0x8000 - dss::abs<long>(center.vx.value - nextPos.vx.value);
                dy.value = r.value + 0x8000 - dss::abs<long>(center.vy.value - nextPos.vy.value);
                ret.vx -= side[i].vx * dx;
                ret.vy -= side[i].vy * dy;
            }
        }
    }
    return ret;
}

void fld::FieldCollMapManager::pushEraseCollSymbol(int uid)
{
    if (eraseCount_ < ERASE_MAX) {
        for (int i = 0; i < eraseCount_; i++) {
            if (uid == eraseSymbol_[i]) {
                return;
            }
        }
        eraseSymbol_[eraseCount_] = uid;
        eraseCount_++;
    }
}

void fld::FieldCollMapManager::popEraseCollSymbol(int uid)
{
    for (int i = 0; i < eraseCount_; i++) {
        if (uid == eraseSymbol_[i]) {
            eraseSymbol_[i] = eraseSymbol_[eraseCount_ - 1];
            eraseSymbol_[eraseCount_ - 1] = 0;
            eraseCount_--;
            return;
        }
    }
}

bool fld::FieldCollMapManager::isEraseCollSymbol(int uid)
{
    for (int i = 0; i < eraseCount_; i++) {
        if (uid == eraseSymbol_[i]) {
            return true;
        }
    }
    return false;
}

bool fld::FieldCollMapManager::checkKanban(const dss::Fix32Vector3& pos)
{
    for (int i = 0; i < kanbanCount_; i++) {
        dss::Fix32 dx = pos.vx - kanban_[i].vx;
        if (dx.value >= -0x10000 && dx.value <= 0x10000) {
            dss::Fix32 dy = pos.vy - kanban_[i].vy;
            if (dy.value >= -0x1A000 && dy.value <= 0x6000) {
                return true;
            }
        }
    }
    return false;
}

bool fld::FieldCollMapManager::checkSeaToDownKanban(const dss::Fix32Vector3& pos)
{
    dss::Fix32 kanbanX(0xB48000);
    dss::Fix32 kanbanY(0x2D0000);
    dss::Fix32 dx = pos.vx - kanbanX;
    if (dx.value < -0x10000) {
        return false;
    }
    if (dx.value > 0x10000) {
        return false;
    }
    dss::Fix32 dy = pos.vy - kanbanY;
    if (dy.value < -0x1A000) {
        return false;
    }
    if (dy.value <= 0x6000) {
        return true;
    }
    return false;
}
