#pragma thumb on
#include "main/status/GameFlag.hpp"
#pragma always_inline off

THUMB status::GameFlag::GameFlag()
{
    clear();
}

THUMB status::GameFlag::~GameFlag()
{
  return;
}

THUMB void status::GameFlag::initialize()
{
    clear();
}

THUMB void status::GameFlag::set(unsigned int index) {
    this->flag_[index >> 5].flag_ |= 1 << (index & 0x1f);
    return;
}


THUMB void status::GameFlag::remove(unsigned int index)
{
    unsigned int word_offset = index >> 5;
    unsigned int bit_mask = 1u << (index & 0x1f);

    this->flag_[word_offset].flag_ &= ~bit_mask;
    return;
}

THUMB bool status::GameFlag::check(unsigned int index)
{
    const unsigned int word_offset = index >> 5;
    const unsigned int bit_position = index & 0x1f;
    const unsigned int word_value = this->flag_[word_offset].flag_;
    const unsigned int bit_mask = 1u << bit_position;

    return (word_value & bit_mask) != 0;
}


THUMB void status::GameFlag::clear() {
    for (int i = 0; i < sizeof(flag_) / sizeof(flag_[0]); i++)
    {
        flag_[i].clear();
    }
    return;
}

THUMB status::GameFlag& status::GameFlag::operator=(GameFlag& other)
{
    for (int i = 0; i < sizeof(flag_) / sizeof(flag_[0]); i++) {
        flag_[i] = other.flag_[i];
    }
    return *this;
}
