#pragma ipa file
#include "ov001/ngword/NgWord.hpp"
#include "main/dss/DssUtils.hpp"

#pragma thumb off
#pragma optimization_level 0
#pragma dont_inline on
#pragma global_optimizer off

static NgRegex s_ngRegex;

int CheckBadWord(char* name, ...)
{
    int ret = 0;
    unsigned char words[0x400];
    NgWordList list;
    int lineNo = 0;
    list.set((const unsigned char*)name);
    int wordCount = list.getCount();
    NgWordFile::open();
    NgWordFile::reset();
    for (;;) {
        unsigned char* line = NgWordFile::readLine();
        if (line == 0) {
            break;
        }
        s_ngRegex.set((const char*)line);
        int num = s_ngRegex.getWordCount();
        for (int i = 0; i < wordCount; i++) {
            if (list.getWords(words, 0x400, i, num) != 0) {
                int pos = s_ngRegex.search(words);
                if (pos >= 0) {
                    ret = 1;
                    break;
                }
            }
        }
        lineNo++;
        if (ret == 1) {
            break;
        }
    }
    NgWordFile::close();
    return ret;
}

NgRegex::NgRegex()
{
}

NgRegex::~NgRegex()
{
}

void NgRegex::parseAnchor(unsigned char* out, int size, const unsigned char* pattern)
{
    out[0] = 0;
    type_ = TYPE_NONE;
    if (pattern[0] == '^') {
        type_ = TYPE_HEAD;
        dss::strcpy((char*)out, (const char*)pattern + 1);
    }
    if (pattern[0] == '.' && pattern[1] == '*') {
        type_ = TYPE_ANY;
        dss::strcpy((char*)out, (const char*)pattern + 2);
    }
    int len = dss::strlen((const char*)out);
    if (out[len - 1] == '$') {
        out[len - 1] = 0;
        if (type_ == TYPE_ANY) {
            type_ = TYPE_TAIL;
        } else {
            type_ = TYPE_ALL;
        }
    }
    if (out[len - 2] == '.' && out[len - 1] == '*') {
        out[len - 2] = 0;
    }
    if (type_ == TYPE_NONE) {
        type_ = TYPE_ANY;
        dss::strcpy((char*)out, (const char*)pattern);
    }
}

void NgRegex::compile(const unsigned char* p)
{
    nodeCount_ = 0;
    wordCount_ = 1;
    for (int i = 0; i < NODE_MAX; i++) {
        nodes_[i].init();
    }
    NgRegexNode* prev = 0;
    NgRegexNode* node = nodes_;
    while (*p != 0) {
        if (*p == '+' || *p == '*' || *p == '?' || *p == '{') {
            if (prev != 0) {
                p = prev->setRepeat(p);
            } else {
                return;
            }
        } else {
            if (*p == ' ') {
                wordCount_++;
            }
            p = node->set(p);
            node->setPrev(prev);
            if (prev != 0) {
                prev->setNext(node);
            }
            prev = node;
            node++;
            nodeCount_++;
        }
    }
}

int NgRegex::set(const char* pattern)
{
    unsigned char buf[0x80];
    dss::strcpy(pattern_, pattern);
    parseAnchor(buf, 0x80, (const unsigned char*)pattern);
    compile(buf);
    return 1;
}

const unsigned char* NgRegex::matchAll(const unsigned char* str)
{
    NgRegexNode* node = nodes_;
    while (node != 0) {
        str = node->match(str);
        if (str == 0) {
            return 0;
        }
        node = node->getNext();
    }
    return str;
}

int NgRegex::search(const unsigned char* str)
{
    const unsigned char* end = 0;
    int i;
    for (i = 0; str[i] != 0; i++) {
        end = matchAll(str + i);
        if (end != 0) {
            break;
        }
    }
    if (end == 0) {
        i = -1;
        matchStart_ = 0;
        matchEnd_ = 0;
    } else {
        matchStart_ = str + i;
        matchEnd_ = end;
        int len = dss::strlen((const char*)str);
        int matchLen = matchEnd_ - matchStart_;
        switch (type_) {
        case TYPE_NONE:
        case TYPE_ANY:
            break;
        case TYPE_HEAD:
            if (i != 0) {
                i = -1;
            }
            break;
        case TYPE_TAIL:
            if (str + len != matchEnd_) {
                i = -1;
            }
            break;
        case TYPE_ALL:
            if (len != matchLen) {
                i = -1;
            }
            break;
        }
    }
    return i;
}
