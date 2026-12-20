#pragma ipa file

#include "main/dss/TextConvert.hpp"


#pragma force_active on

// Unicode tables of the Shift-JIS lead bytes 0x81-0x9F and 0xE0-0xEF (file data, set by initSjisTables)
int s_size81;
unsigned short* s_table81;
unsigned short* s_tableE0;
int s_sizeE0;
unsigned char g_sjisWorkBuffer[0x800];

unsigned short g_widthTable[2][96] = {
    {
        0x3000, 0xff01, 0x201d, 0xff03, 0xff04, 0xff05, 0xff06, 0x2019,
        0xff08, 0xff09, 0xff0a, 0xff0b, 0xff0c, 0xff0d, 0xff0e, 0xff0f,
        0xff10, 0xff11, 0xff12, 0xff13, 0xff14, 0xff15, 0xff16, 0xff17,
        0xff18, 0xff19, 0xff1a, 0xff1b, 0xff1c, 0xff1d, 0xff1e, 0xff1f,
        0xff20, 0xff21, 0xff22, 0xff23, 0xff24, 0xff25, 0xff26, 0xff27,
        0xff28, 0xff29, 0xff2a, 0xff2b, 0xff2c, 0xff2d, 0xff2e, 0xff2f,
        0xff30, 0xff31, 0xff32, 0xff33, 0xff34, 0xff35, 0xff36, 0xff37,
        0xff38, 0xff39, 0xff3a, 0xff3b, 0xffe5, 0xff3d, 0xff3e, 0xff3f,
        0xff40, 0xff41, 0xff42, 0xff43, 0xff44, 0xff45, 0xff46, 0xff47,
        0xff48, 0xff49, 0xff4a, 0xff4b, 0xff4c, 0xff4d, 0xff4e, 0xff4f,
        0xff50, 0xff51, 0xff52, 0xff53, 0xff54, 0xff55, 0xff56, 0xff57,
        0xff58, 0xff59, 0xff5a, 0xff5b, 0xff5c, 0xff5d, 0xffe3, 0x0000,
    },
    {
        0x0020, 0x0021, 0x0022, 0x0023, 0x0024, 0x0025, 0x0026, 0x0027,
        0x0028, 0x0029, 0x002a, 0x002b, 0x002c, 0x002d, 0x002e, 0x002f,
        0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037,
        0x0038, 0x0039, 0x003a, 0x003b, 0x003c, 0x003d, 0x003e, 0x003f,
        0x0040, 0x0041, 0x0042, 0x0043, 0x0044, 0x0045, 0x0046, 0x0047,
        0x0048, 0x0049, 0x004a, 0x004b, 0x004c, 0x004d, 0x004e, 0x004f,
        0x0050, 0x0051, 0x0052, 0x0053, 0x0054, 0x0055, 0x0056, 0x0057,
        0x0058, 0x0059, 0x005a, 0x005b, 0x005c, 0x005d, 0x005e, 0x005f,
        0x0060, 0x0061, 0x0062, 0x0063, 0x0064, 0x0065, 0x0066, 0x0067,
        0x0068, 0x0069, 0x006a, 0x006b, 0x006c, 0x006d, 0x006e, 0x006f,
        0x0070, 0x0071, 0x0072, 0x0073, 0x0074, 0x0075, 0x0076, 0x0077,
        0x0078, 0x0079, 0x007a, 0x007b, 0x007c, 0x007d, 0x007e, 0x0000,
    },
};

unsigned short g_letterCaseTable[2][52] = {
    {
        0x0041, 0x0042, 0x0043, 0x0044, 0x0045, 0x0046, 0x0047, 0x0048,
        0x0049, 0x004a, 0x004b, 0x004c, 0x004d, 0x004e, 0x004f, 0x0050,
        0x0051, 0x0052, 0x0053, 0x0054, 0x0055, 0x0056, 0x0057, 0x0058,
        0x0059, 0x005a, 0x0152, 0x00c0, 0x00c1, 0x00c2, 0x00c4, 0x00c7,
        0x00c8, 0x00c9, 0x00ca, 0x00cb, 0x00cc, 0x00cd, 0x00ce, 0x00cf,
        0x00d1, 0x00d2, 0x00d3, 0x00d4, 0x00d5, 0x00d6, 0x00d8, 0x00d9,
        0x00da, 0x00db, 0x00dc, 0x0000,
    },
    {
        0x0061, 0x0062, 0x0063, 0x0064, 0x0065, 0x0066, 0x0067, 0x0068,
        0x0069, 0x006a, 0x006b, 0x006c, 0x006d, 0x006e, 0x006f, 0x0070,
        0x0071, 0x0072, 0x0073, 0x0074, 0x0075, 0x0076, 0x0077, 0x0078,
        0x0079, 0x007a, 0x0153, 0x00e0, 0x00e1, 0x00e2, 0x00e4, 0x00e7,
        0x00e8, 0x00e9, 0x00ea, 0x00eb, 0x00ec, 0x00ed, 0x00ee, 0x00ef,
        0x00f1, 0x00f2, 0x00f3, 0x00f4, 0x00f5, 0x00f6, 0x00f8, 0x00f9,
        0x00fa, 0x00fb, 0x00fc, 0x0000,
    },
};
#pragma force_active reset

THUMB Utf8Iterator::Utf8Iterator()
{
    encoding_ = 1;
}

THUMB unsigned short Utf8Iterator::getChar()
{
    return decodeChar((unsigned char*)buf_ + pos_);
}

THUMB int Utf8Iterator::putChar(int c)
{
    int length = getLength();
    if (length + 4 > (unsigned int)size_) {
        return 0;
    }
    int size = encodeChar((unsigned char*)buf_ + length, c);
    if (length_ + size < (unsigned int)size_) {
        count_++;
        length_ += size;
        return 1;
    }
    buf_[length] = 0;
    return 0;
}

THUMB int Utf8Iterator::nextChar()
{
    int size = getCharSize((unsigned char*)buf_ + pos_);
    if (size == -1) {
        return 0;
    }
    if (size == 0) {
        return 0;
    }
    pos_ += size;
    return 1;
}

THUMB int Utf8Iterator::prevChar()
{
    if (pos_ == 0) {
        return 0;
    }
    while (pos_ != 0) {
        pos_--;
        if (isLeadByte((unsigned char*)buf_ + pos_) == 1) {
            break;
        }
    }
    return 1;
}

THUMB int Utf8Iterator::countChars()
{
    if (buf_ == NULL) {
        return 0;
    }
    int pos = pos_;
    int count = 0;
    pos_ = 0;
    while (nextChar()) {
        count++;
    }
    pos_ = pos;
    return count;
}

THUMB int Utf8Iterator::getByteLength()
{
    if (buf_ == NULL) {
        return 0;
    }
    int length = 0;
    for (const unsigned char* p = (unsigned char*)buf_; *p != 0; p++) {
        length++;
    }
    return length;
}

THUMB int Utf8Iterator::isLeadByte(const unsigned char* p)
{
    return (*p & 0xc0) != 0x80;
}

THUMB int Utf8Iterator::getCharSize(const unsigned char* p)
{
    unsigned char c = *p;
    if (c == 0) {
        return 0;
    }
    if ((c & 0x80) == 0) {
        return 1;
    }
    if ((c & 0xe0) == 0xc0) {
        return 2;
    }
    if ((c & 0xf0) == 0xe0) {
        return 3;
    }
    return -1;
}

THUMB unsigned short Utf8Iterator::decodeChar(const unsigned char* p)
{
    int size = getCharSize(p);
    if (size == 0) {
        return 0;
    }
    if (size == 1) {
        return p[0];
    }
    if (size == 2) {
        unsigned short c0 = p[0] & 0x1f;
        unsigned short c1 = p[1] & 0x3f;
        return (unsigned short)((unsigned short)(c0 << 6) | c1);
    }
    if (size == 3) {
        unsigned short c0 = p[0];
        unsigned short c1 = p[1];
        unsigned short c2 = p[2] & 0x3f;
        c0 = c0 & 0xf;
        c0 = c0 << 12;
        c1 = c1 & 0x3f;
        c1 = c1 << 6;
        return (unsigned short)(c0 | c1 | c2);
    }
    return 0xffff;
}

THUMB int Utf8Iterator::encodeChar(unsigned char* p, int c)
{
    if ((unsigned int)c <= 0x7f) {
        p[0] = c & 0x7f;
        p[1] = 0;
        return 1;
    }
    if ((unsigned int)c <= 0x7ff) {
        p[0] = ((c >> 6) & 0x1f) | 0xc0;
        p[1] = (c & 0x3f) | 0x80;
        p[2] = 0;
        return 2;
    }
    p[0] = ((c >> 12) & 0xf) | 0xe0;
    p[1] = ((c >> 6) & 0x3f) | 0x80;
    p[2] = (c & 0x3f) | 0x80;
    p[3] = 0;
    return 3;
}

THUMB TextIterator::TextIterator()
{
    encoding_ = 0;
    buf_ = NULL;
    pos_ = 0;
    count_ = 0;
    length_ = 0;
    size_ = 0;
    countValid_ = 0;
    lengthValid_ = 0;
}

THUMB void TextIterator::setText(const char* text)
{
    buf_ = (char*)text;
    pos_ = 0;
    count_ = 0;
    countValid_ = 0;
    length_ = 0;
    lengthValid_ = 0;
    size_ = 0;
}

THUMB void TextIterator::setBuffer(char* text, int size)
{
    buf_ = text;
    pos_ = 0;
    count_ = 0;
    countValid_ = 0;
    length_ = 0;
    lengthValid_ = 0;
    size_ = size;
}

THUMB void TextIterator::initBuffer(char* buf, int size)
{
    buf_ = buf;
    pos_ = 0;
    count_ = 0;
    countValid_ = 0;
    length_ = 0;
    lengthValid_ = 0;
    size_ = size;
    buf_[pos_] = 0;
    buf_[pos_ + 1] = 0;
}

THUMB int TextIterator::getCount()
{
    if (countValid_ == 0) {
        count_ = countChars();
        countValid_ = 1;
    }
    return count_;
}

THUMB int TextIterator::getLength()
{
    if (lengthValid_ == 0) {
        length_ = getByteLength();
        lengthValid_ = 1;
    }
    return length_;
}

THUMB void TextIterator::truncate(int pos)
{
    buf_[pos] = 0;
    countValid_ = 0;
    lengthValid_ = 0;
}

THUMB Utf16Iterator::Utf16Iterator()
{
    encoding_ = 2;
}

THUMB unsigned short Utf16Iterator::getChar()
{
    return (unsigned short)(((unsigned char)buf_[pos_ + 1] << 8) | (unsigned char)buf_[pos_]);
}

THUMB int Utf16Iterator::putChar(int c)
{
    int length = getLength();
    if (length + 4 > (unsigned int)size_) {
        return 0;
    }
    buf_[length] = c;
    (buf_ + length)[1] = c >> 8;
    (buf_ + length)[2] = 0;
    (buf_ + length)[3] = 0;
    count_++;
    length_ += 2;
    return 1;
}

THUMB int Utf16Iterator::nextChar()
{
    if (Utf16Iterator::getChar() == 0) {
        return 0;
    }
    pos_ += 2;
    return 1;
}

THUMB int Utf16Iterator::prevChar()
{
    if (pos_ == 0) {
        return 0;
    }
    pos_ -= 2;
    return 1;
}

THUMB int Utf16Iterator::countChars()
{
    if (buf_ == NULL) {
        return 0;
    }
    int pos = pos_;
    int count = 0;
    pos_ = 0;
    while (nextChar()) {
        count++;
    }
    pos_ = pos;
    return count;
}

THUMB int Utf16Iterator::getByteLength()
{
    if (buf_ == NULL) {
        return 0;
    }
    return Utf16Iterator::countChars() * 2;
}

THUMB void initSjisTables(unsigned short* table81, int size81, unsigned short* tableE0, int sizeE0)
{
    s_table81 = table81;
    s_tableE0 = tableE0;
    s_size81 = size81;
    s_sizeE0 = sizeE0;
    g_sjisWorkBuffer[0] = '\0';
}

THUMB int convertUtf16ToUtf8(char* dst, int size, const char* src)
{
    Utf8Iterator out;
    out.initBuffer(dst, size);
    Utf16Iterator in;
    in.setText(src);
    while (true) {
        int c = in.getChar();
        in.nextChar();
        if (c == 0) {
            break;
        }
        if (c == 0xffff) {
            return 0;
        }
        out.putChar(c);
    }
    return 1;
}

THUMB unsigned short unicodeToSjis(unsigned short c)
{
    unsigned short* table;
    unsigned int n;
    unsigned int i;
    if (c <= 0x1f) {
        return c;
    }
    if (c <= 0x7f) {
        return c;
    }
    if (c <= 0xff) {
        return 0x3f;
    }
    table = s_table81;
    n = (unsigned int)s_size81 / 2;
    for (i = 0; i < n; i++) {
        if (c == table[i]) {
            return (unsigned short)(i + 0x8100);
        }
    }
    table = s_tableE0;
    n = (unsigned int)s_sizeE0 / 2;
    for (i = 0; i < n; i++) {
        if (c == table[i]) {
            return (unsigned short)(i + 0xe000);
        }
    }
    return 0x3f;
}

THUMB int convertUtf8ToSjis(char* dst, unsigned int size, const char* src)
{
    Utf8Iterator in;
    in.setText(src);
    unsigned int length = 0;
    while (true) {
        unsigned short c = in.getChar();
        in.nextChar();
        if (c == 0) {
            break;
        }
        if (c == 0xffff) {
            return 0;
        }
        unsigned short code = unicodeToSjis(c);
        if (code <= 0xff) {
            *dst++ = code;
            length++;
        } else {
            *dst++ = code >> 8;
            *dst++ = code;
            length += 2;
        }
        if (length > size - 2) {
            return 0;
        }
    }
    dst[0] = 0;
    dst[1] = 0;
    return 1;
}

THUMB int convertSjisToUtf8(char* dst, int size, const char* src)
{
    Utf8Iterator out;
    out.initBuffer(dst, size);
    const unsigned char* p = (const unsigned char*)src;
    while (*p != 0) {
        if (*p <= 0x7f) {
            out.putChar(*p++);
        } else {
            unsigned char lead = *p++;
            unsigned char trail = *p++;
            unsigned short* table = NULL;
            if (lead >= 0x81 && lead <= 0x9f) {
                lead -= 0x81;
                table = s_table81;
            }
            if (lead >= 0xe0 && lead <= 0xef) {
                lead -= 0xe0;
                table = s_tableE0;
            }
            if (table != NULL && table[trail + (lead << 8)] != 0) {
                out.putChar(table[trail + (lead << 8)]);
            }
        }
    }
    return 1;
}

THUMB int translateChar(unsigned short* from, unsigned short* to, int c)
{
    while (*to != 0) {
        if (c == *to) {
            return *from;
        }
        to++;
        from++;
    }
    return c;
}

THUMB int translateText(unsigned short* from, unsigned short* to, char* dst, int size, const char* src)
{
    Utf8Iterator in;
    in.setText(src);
    Utf8Iterator out;
    out.initBuffer(dst, size);
    while (true) {
        int c = in.getChar();
        if (c == 0) {
            break;
        }
        if (c == 0xffff) {
            return 0;
        }
        in.nextChar();
        out.putChar(translateChar(from, to, c));
    }
    return 1;
}

THUMB int translateTextPrefix(unsigned short* from, unsigned short* to, char* dst, int size, const char* src, int count)
{
    Utf8Iterator in;
    in.setText(src);
    Utf8Iterator out;
    out.initBuffer(dst, size);
    while (true) {
        int c = in.getChar();
        if (c == 0) {
            break;
        }
        if (c == 0xffff) {
            return 0;
        }
        in.nextChar();
        if (count > 0) {
            c = translateChar(from, to, c);
            count--;
        }
        out.putChar(c);
    }
    return 1;
}

THUMB char* convertUtf8ToSjisWork(const char* src)
{
    convertUtf8ToSjis((char*)g_sjisWorkBuffer, sizeof(g_sjisWorkBuffer), src);
    for (int i = 0; g_sjisWorkBuffer[i] != 0; i++) {
        if (g_sjisWorkBuffer[i] == 0xa) {
            g_sjisWorkBuffer[i] = 0x7c;
        }
    }
    return (char*)g_sjisWorkBuffer;
}
