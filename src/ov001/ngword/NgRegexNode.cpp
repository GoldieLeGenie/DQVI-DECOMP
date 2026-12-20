#pragma ipa file
#include "ov001/ngword/NgWord.hpp"
#include <ctype.h>

#pragma thumb off

// MSL isprint (not in the ctype.h of this project)
extern "C" {
static inline int isprint(int c)
{
    return ((c < 0) || (c >= __msl_cmap_size)) ? 0 : (int)(_MSL_CMAP_ACCESS[c] & __msl_print);
}
}

#pragma optimization_level 0
#pragma dont_inline on
#pragma global_optimizer off

NgRegexNode::NgRegexNode()
{
}

NgRegexNode::~NgRegexNode()
{
}

void NgRegexNode::init()
{
    for (int i = 0; i < 0x101; i++) {
        table_[i] = 0;
    }
    min_ = 1;
    max_ = 1;
    not_ = 0;
    prev_ = 0;
    next_ = 0;
    ch_ = 0;
}

const unsigned char* NgRegexNode::setAny(const unsigned char* p)
{
    unsigned char c = *p++;
    ch_ = c;
    for (int i = 0; i < 0x100; i++) {
        if (isprint(i)) {
            table_[i] = i;
        }
    }
    return p;
}

const unsigned char* NgRegexNode::setClass(const unsigned char* p)
{
    unsigned char c = *p++;
    if (*p == '^') {
        not_ = 1;
        p++;
    }
    c = *p++;
    ch_ = c;
    while (c != ']') {
        if (*p == '-') {
            p++;
            unsigned char end = *p++;
            for (int i = c; i <= end; i++) {
                table_[i] = i;
            }
        } else {
            table_[c] = c;
            c = *p++;
        }
    }
    return p;
}

const unsigned char* NgRegexNode::setChar(const unsigned char* p)
{
    unsigned char c = *p++;
    ch_ = c;
    table_[c] = c;
    return p;
}

const unsigned char* NgRegexNode::set(const unsigned char* p)
{
    unsigned char c = *p;
    if (c == '.') {
        return setAny(p);
    } else if (c == '[') {
        return setClass(p);
    } else {
        return setChar(p);
    }
}

const unsigned char* NgRegexNode::setRepeat(const unsigned char* p)
{
    unsigned char c = *p++;
    if (c == '+') {
        min_ = 1;
        max_ = 0x10;
    }
    if (c == '*') {
        min_ = 0;
        max_ = 0x10;
    }
    if (c == '?') {
        min_ = 0;
        max_ = 1;
    }
    if (c == '{') {
        min_ = 0;
        for (;;) {
            c = *p++;
            if (c == ',') {
                break;
            }
            min_ = c - '0' + min_ * 10;
        }
        max_ = 0;
        for (;;) {
            c = *p++;
            if (c == '}') {
                break;
            }
            max_ = c - '0' + max_ * 10;
        }
    }
    return p;
}

const unsigned char* NgRegexNode::match(const unsigned char* str)
{
    int i = 0;
    unsigned char c;
    int last = -1;
    int unused = 0;
    for (; i < max_; i++) {
        if (*str == 0) {
            break;
        }
        if (min_ <= i && next_ != 0 && next_->match(str + i) != 0) {
            last = i;
        }
        c = str[i];
        if (not_ == 0) {
            if (table_[c] == 0) {
                break;
            }
        } else {
            if (table_[c] != 0) {
                break;
            }
        }
    }
    if (last != -1) {
        i = last;
    }
    if (min_ <= i) {
        return str + i;
    }
    return 0;
}
