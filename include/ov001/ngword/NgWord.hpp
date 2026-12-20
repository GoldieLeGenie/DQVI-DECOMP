#pragma once
#include <globaldefs.h>

// DQ VI: the bad word check of the name entry (ARM code built without optimization).
// The patterns of data/G2D/SYSTEM/ngworddata.txt (one per line) are small regular expressions:
// '.', "[...]" ("[^...]", ranges a-z), '+', '*', '?', "{min,max}", '^' and '$' anchors, ".*" prefix/suffix.

// one element of a pattern: the set of characters it accepts and how many times
struct NgRegexNode {
    unsigned char table_[0x101];                // 0x000 nonzero: the character is accepted
    int min_;                                   // 0x104
    int max_;                                   // 0x108
    int not_;                                   // 0x10C "[^...]"
    NgRegexNode* prev_;                         // 0x110
    NgRegexNode* next_;                         // 0x114
    unsigned char ch_;                          // 0x118 first character of the element

    NgRegexNode();
    ~NgRegexNode();
    void init();
    const unsigned char* setAny(const unsigned char* p);
    const unsigned char* setClass(const unsigned char* p);
    const unsigned char* setChar(const unsigned char* p);
    const unsigned char* set(const unsigned char* p);
    const unsigned char* setRepeat(const unsigned char* p);
    const unsigned char* match(const unsigned char* str);
    inline void setPrev(NgRegexNode* node) { prev_ = node; }
    inline void setNext(NgRegexNode* node) { next_ = node; }
    inline NgRegexNode* getNext() { return next_; }
};

// one pattern
struct NgRegex {
    enum {
        TYPE_NONE = 0,
        TYPE_ANY = 1,                           // ".*xxx": anywhere
        TYPE_HEAD = 2,                          // "^xxx": at the start
        TYPE_TAIL = 3,                          // ".*xxx$": at the end
        TYPE_ALL = 4,                           // "^xxx$": the whole name
    };
    static const int NODE_MAX = 0x20;

    int type_;                                  // 0x0000
    NgRegexNode nodes_[NODE_MAX];               // 0x0004
    int nodeCount_;                             // 0x2384
    int wordCount_;                             // 0x2388 words of the pattern (spaces + 1)
    char pattern_[0x80];                        // 0x238C
    const unsigned char* matchStart_;           // 0x240C
    const unsigned char* matchEnd_;             // 0x2410

    NgRegex();
    ~NgRegex();
    void parseAnchor(unsigned char* out, int size, const unsigned char* pattern);
    void compile(const unsigned char* p);
    int set(const char* pattern);
    const unsigned char* matchAll(const unsigned char* str);
    int search(const unsigned char* str);
    inline int getWordCount() { return wordCount_; }
};

// the words of the name (converted by convertChar, separated by spaces)
struct NgWordList {
    unsigned char buf_[0x200];                  // 0x000
    unsigned char* start_[0x40];                // 0x200
    unsigned char* end_[0x40];                  // 0x300
    int count_;                                 // 0x400

    NgWordList();
    ~NgWordList();
    static int convertChar(unsigned int c);
    void set(const unsigned char* str);
    int getWords(unsigned char* out, int size, int index, int num);
    inline int getCount() { return count_; }
};

// reads data/G2D/SYSTEM/ngworddata.txt line by line
struct NgWordFile {
    static void reset();
    static unsigned char* readLine();
    static void open();
    static void close();
};

int CheckBadWord(char* name, ...);
