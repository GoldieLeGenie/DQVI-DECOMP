#pragma ipa file
#include "ov001/ngword/NgWord.hpp"
#include "main/data/DataObject.hpp"

#pragma thumb off
#pragma optimization_level 0
#pragma dont_inline on
#pragma global_optimizer off

struct NgWordFileInfo {
    unsigned char* cur;
    unsigned char* end;
};

static NgWordFileInfo s_ngFile;
static DataObject s_ngData;
static unsigned char s_ngLine[0x20];

NgWordList::NgWordList()
{
}

NgWordList::~NgWordList()
{
}

int NgWordList::convertChar(unsigned int c)
{
    if (c > 0xff) {
        return '.';
    }
    // Latin-1 -> lower case ASCII, '.' for the other characters
    unsigned char table[] =
        "................"
        "................"
        " !.............."
        "0123456789......"
        "@abcdefghijklmno"
        "pqrstuvwxyz....."
        "`abcdefghijklmno"
        "pqrstuvwxyz....."
        "............c.z."
        "............c.zy"
        "................"
        "................"
        "aaaaaaaceeeeiiii"
        "dnoooooxouuuuy.s"
        "aaaaaaaceeeeiiii"
        "onooooo.ouuuuypy";
    return table[c];
}

void NgWordList::set(const unsigned char* str)
{
    unsigned char* dst = buf_;
    int c = *str;
    count_ = 0;
    start_[count_] = dst;
    while (*str != 0) {
        c = *str++;
        c = convertChar(c);
        if (c == ' ') {
            end_[count_] = dst;
            count_++;
            *dst++ = ' ';
            while (c == ' ') {
                c = convertChar(*str++);
            }
            str--;
            start_[count_] = dst;
        } else if (c != '.') {
            *dst++ = c;
        }
    }
    *dst = 0;
    end_[count_] = dst;
    count_++;
}

int NgWordList::getWords(unsigned char* out, int size, int index, int num)
{
    unsigned char* p = out;
    *p = 0;
    if (index > count_) {
        return 0;
    }
    int last = index + num - 1;
    if (last >= count_) {
        last = count_ - 1;
    }
    unsigned char* s = start_[index];
    unsigned char* e = end_[last];
    while (s != e) {
        *p++ = *s++;
    }
    *p = 0;
    return 1;
}

void NgWordFile::reset()
{
    s_ngLine[0] = 0;
    s_ngFile.cur = (unsigned char*)s_ngData.getAddr();
}

unsigned char* NgWordFile::readLine()
{
    unsigned char* dst = s_ngLine;
    for (;;) {
        if (s_ngFile.cur >= s_ngFile.end) {
            return 0;
        }
        if (*s_ngFile.cur == '\r') {
            break;
        }
        if (*s_ngFile.cur == '\n') {
            s_ngFile.cur++;
            continue;
        }
        *dst++ = *s_ngFile.cur++;
    }
    *dst = 0;
    s_ngFile.cur++;
    if (s_ngFile.cur <= s_ngFile.end && *s_ngFile.cur == '\n') {
        s_ngFile.cur++;
    }
    return s_ngLine;
}

void NgWordFile::open()
{
    s_ngData.setup("data/G2D/SYSTEM/ngworddata.txt", 0, 0);
    reset();
    s_ngFile.end = s_ngFile.cur + s_ngData.getSize();
}

void NgWordFile::close()
{
    s_ngData.cleanup();
}
