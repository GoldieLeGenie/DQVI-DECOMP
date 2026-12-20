#include "ov001/town/TownMoveReserve.hpp"

#pragma thumb on

twn::TownMoveReserve twn::g_TownMoveReserve;

void twn::TownMoveReserve::initialize()
{
    for (int i = 0; i < 4; i++) {
        entry_[i].owner = -1;
        entry_[i].state = 0;
    }
}

int twn::TownMoveReserve::reserve(char owner)
{
    for (int i = 0; i < 4; i++) {
        if (entry_[i].owner == -1) {
            entry_[i].owner = owner;
            entry_[i].state = 0;
            return i;
        }
    }
    return 0;
}

void twn::TownMoveReserve::release(int index)
{
    entry_[index].owner = -1;
    entry_[index].state = 0;
}

void twn::TownMoveReserve::check(int index, dss::Fix32Vector3& pos, MoveState* move)
{
    if (entry_[index].state == 2) {
        pos = entry_[index].position;
        move->count_--;
        move->flag_ |= 1;
    } else {
        entry_[index].state = 1;
    }
}
