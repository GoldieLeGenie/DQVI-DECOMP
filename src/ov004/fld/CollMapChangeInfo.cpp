#include "ov004/fld/FieldCollMapManager.hpp"

#pragma thumb on

void fld::CollMapChangeInfo::initialize()
{
    count_ = 0;
}

void fld::CollMapChangeInfo::setData(int type, int fieldType, int x, int y, int flag)
{
    if (count_ >= CHANGE_MAX) {
        return;
    }
    for (int i = 0; i < count_; i++) {
        if (type == data_[i].type_ && fieldType == data_[i].fieldType_ && x == data_[i].x_ && y == data_[i].y_) {
            data_[i].flag_ = flag;
            return;
        }
    }
    data_[count_].type_ = type;
    data_[count_].fieldType_ = fieldType;
    data_[count_].flag_ = flag;
    data_[count_].x_ = x;
    data_[count_].y_ = y;
    count_++;
}

void fld::CollMapChangeInfo::setCollMap(FieldCollMap* map)
{
    for (int i = 0; i < count_; i++) {
        Data* data = &data_[i];
        if (data->type_ == map->type_ && data->fieldType_ == map->fieldType_) {
            map->setEnable(data->x_, data->y_, data->flag_);
        }
    }
}
