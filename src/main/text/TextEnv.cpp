#include "main/text/TextAPI.hpp"
#include "main/text/TextHook.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/MainHeap.hpp"

extern MacroName s_macro_name_tbl[];

static char s_macro_buf[0x200];
static char s_hook_buf[0x200];

THUMB TextEnv::TextEnv()
{
    m_text_hook = 0;
}

THUMB void TextEnv::resetMacro()
{
    m_msg_var_length = 0;
}

THUMB void TextEnv::add_msg_var(int def, int array_index_no, int type, int no)
{
    add_msg_var(def, array_index_no, type, no, 0, -1);
}

THUMB void TextEnv::add_msg_var(int def, int array_index_no, int type, int no, int opt)
{
    add_msg_var(def, array_index_no, type, no, 0, opt);
}

THUMB void TextEnv::add_msg_var(int def, int array_index_no, int type, int no, int fake, int opt)
{
    MsgVar* var = search_msg_var(def, array_index_no);
    if (var != 0) {
        var->set(def, array_index_no, type, no, fake, opt);
        return;
    }
    m_msg_var[m_msg_var_length].set(def, array_index_no, type, no, opt);
    m_msg_var_length++;
}

THUMB void TextEnv::process_msg(char* dst, int size, const char* src)
{
    MessageMacro macro;
    char* tmp = (char*)allocAppHeap(&g_MainHeap, 0x802, 0x20);
    macro.processMessage(tmp, 0x800, src);
    expandVars(dst, size, (unsigned char*)tmp);
    freeAppHeap(&g_MainHeap, tmp);
}

THUMB void TextEnv::expandVars(char* dst, int size, unsigned char* src)
{
    char tmp[0x200];
    int cap = 0;
    unsigned int n = 0;     // DQ VI: never advanced
    while (n < size) {
        int c = *src++;
        if (c == 0) {
            break;
        }
        if (c == '%') {
            c = *src++;
            if (c == '0') {
                cap = 1;
                c = 0;
            }
            if (c == '1') {
                cap = 2;
                c = 0;
            }
            if (c == '2') {
                cap = 3;
                c = 0;
            }
            if (c == 'a') {
                int ex = (src[0] - '0') * 10 + (src[1] - '0');
                int def = (src[2] - '0') * 100 + (src[3] - '0') * 10 + (src[4] - '0');
                src += 5;
                int idx = *src++ - '0';
                char* str;
                if (g_show_macro_names != 0) {
                    str = getUndefinedMacroText(def, idx);
                } else {
                    MsgVar* var = search_msg_var(def, idx);
                    if (var != 0) {
                        var->extract_var(tmp, 0x200, ex);
                        str = tmp;
                    } else {
                        str = check_text_hook(def, idx);
                        if (str == 0) {
                            str = getUndefinedMacroText(def, idx);
                        }
                    }
                }
                dst = copyWithCase(dst, size, (unsigned char*)str, cap);
                cap = 0;
                c = 0;
            }
            if (c != 0) {
                *dst++ = '%';
                *dst++ = c;
            }
        } else {
            cap = 0;
            *dst++ = c;
        }
    }
    *dst = 0;
}

THUMB MsgVar* TextEnv::search_msg_var(int def, int array_index_no)
{
    MsgVar* var = m_msg_var;
    for (int i = 0; i < m_msg_var_length; i++, var++) {
        if (var->matches(def, array_index_no)) {
            return var;
        }
    }
    return 0;
}

THUMB char* TextEnv::check_text_hook(int def, int array_index_no)
{
    s_hook_buf[0] = 0;
    if (m_text_hook == 0) {
        return 0;
    }
    if (m_text_hook->extractDefaultText(s_hook_buf, 0x200, def, array_index_no) == 0) {
        return 0;
    }
    return s_hook_buf;
}

THUMB MACRO_STAT TextEnv::getHookMacroStat(int def, int array_index_no)
{
    if (m_text_hook == 0) {
        return MST_NULL;
    }
    return (MACRO_STAT)m_text_hook->getMacroStat(def, array_index_no);
}

THUMB char* TextEnv::getUndefinedMacroText(int def, int array_index_no)
{
    for (int i = 0; s_macro_name_tbl[i].id != -1; i++) {
        if (def == s_macro_name_tbl[i].id) {
            if (array_index_no == 0) {
                dss::sprintf_s(s_macro_buf, 0x200, "<%s>", s_macro_name_tbl[i].name);
            } else {
                dss::sprintf_s(s_macro_buf, 0x200, "<%s%d>", s_macro_name_tbl[i].name, array_index_no);
            }
            return s_macro_buf;
        }
    }
    dss::sprintf(s_macro_buf, "<NDEF MACRO %d>", def);
    return s_macro_buf;
}THUMB char* TextEnv::copyWithCase(char* dst, int size, unsigned char* src, int cap)
{
    unsigned char tmp[0x200];
    switch (cap) {
        case 1:
            translateTextPrefix(g_letterCaseTable[0], g_letterCaseTable[1], (char*)tmp, 0x200, (char*)src, 1);
            src = tmp;
            break;
        case 2:
            translateText(g_letterCaseTable[0], g_letterCaseTable[1], (char*)tmp, 0x200, (char*)src);
            src = tmp;
            break;
        case 3:
            translateText(g_letterCaseTable[1], g_letterCaseTable[0], (char*)tmp, 0x200, (char*)src);
            src = tmp;
            break;
    }
    while (*src != 0) {
        *dst++ = *src++;
    }
    *dst = 0;
    return dst;
}

THUMB MACRO_STAT TextEnv::macro_getMacroStat(int def, int array_index_no)
{
    char tmp[0x200];
    char* ptr;
    MACRO_STAT result = MST_NULL;
    result = (MACRO_STAT)(result | macro_checkActorTarget());
    MsgVar* var = search_msg_var(def, array_index_no);
    if (var != 0) {
        if (var->isNumber()) {
            int no = var->m_no;
            if (no >= 0) {
                result = (MACRO_STAT)(result | MST_PLUS);
            }
            if (no == 1) {
                result = (MACRO_STAT)(result | MST_SINGLE);
                result = (MACRO_STAT)(result | MST_SINGLE_FR);
            }
            if (no == 0) {
                result = (MACRO_STAT)(result | MST_SINGLE_FR);
            }
            return result;
        }
        var->extract_var(tmp, 0x200, 0);
        ptr = tmp;
        result = (MACRO_STAT)(result | var->m_macro_stat);
    } else {
        ptr = check_text_hook(def, array_index_no);
        result = (MACRO_STAT)(result | getHookMacroStat(def, array_index_no));
    }
    result = (MACRO_STAT)(result | macro_checkVowel(ptr));
    return (MACRO_STAT)(macro_checkLastS(ptr) | result);
}

THUMB MACRO_STAT TextEnv::macro_checkActorTarget()
{
    MsgVar* pA = search_msg_var(1, 0);
    MsgVar* pB = search_msg_var(0x12, 0);
    if (pA == 0) {
        return MST_NULL;
    }
    if (pB == 0) {
        return MST_NULL;
    }
    if (pA->m_type != pB->m_type) {
        return MST_NULL;
    }
    if (pA->m_no != pB->m_no) {
        return MST_NULL;
    }
    return MST_ACTTGT;
}

THUMB MACRO_STAT TextEnv::macro_checkVowel(char* text)
{
    int result = MST_NULL;
    if (text == 0) {
        return (MACRO_STAT)result;
    }
    Utf8Iterator it;
    it.setText(text);
    switch (it.getChar()) {
        case 'A': case 'E': case 'I': case 'O': case 'U':
        case 'a': case 'e': case 'i': case 'o': case 'u':
        case 0xc0: case 0xc1: case 0xc2: case 0xc4: case 0xc8: case 0xc9: case 0xca: case 0xcb:
        case 0xcc: case 0xcd: case 0xce: case 0xcf: case 0xd2: case 0xd3: case 0xd4: case 0xd6:
        case 0xd9: case 0xda: case 0xdb: case 0xdc:
        case 0xe0: case 0xe1: case 0xe2: case 0xe4: case 0xe8: case 0xe9: case 0xea: case 0xeb:
        case 0xec: case 0xed: case 0xee: case 0xef: case 0xf2: case 0xf3: case 0xf4: case 0xf6:
        case 0xf9: case 0xfa: case 0xfb: case 0xfc:
            result |= MST_VOWEL | MST_VOWEL_FR;
            break;
    }
    return (MACRO_STAT)result;
}

THUMB MACRO_STAT TextEnv::macro_checkLastS(char* text)
{
    int result = MST_NULL;
    if (text == 0) {
        return (MACRO_STAT)result;
    }
    Utf8Iterator it;
    it.setText(text);
    int c = it.getChar();
    int last = 0;
    while (c != 0) {
        last = c;
        c = it.getChar();
        it.nextChar();
    }
    switch (last) {
        case 'S': case 'X': case 'Z':
        case 's': case 'x': case 'z':
        case 0xdf:
            result |= MST_LASTLETTER_S | MST_LASTLETTER_S_DE;
            break;
    }
    return (MACRO_STAT)result;
}
