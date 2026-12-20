#include "main/text/TextAPI.hpp"
#include "main/dss/DssUtils.hpp"
#include <string.h>
#include "main/dss/TextConvert.hpp"
#include "main/dss/MainHeap.hpp"

THUMB void MsgVar::set(int def, int array_index_no, int type, int no, int fake, int opt)
{
    m_def = def;
    m_array_index_no = array_index_no;
    m_type = type;
    m_no = no;
    m_fake = fake;
    m_opt = opt;
    m_macro_stat = MST_NULL;
}

THUMB void MsgVar::set(int def, int array_index_no, int type, int no, int opt)
{
    set(def, array_index_no, type, no, 0, opt);
}

THUMB int MsgVar::matches(int def, int array_index_no)
{
    if (m_def != def) {
        return 0;
    }
    if (m_array_index_no == array_index_no) {
        return 1;
    }
    return 0;
}

THUMB int MsgVar::extract_var(char* dst, int size, int ex)
{
    unsigned char letter[8];
    char buf[8];
    char* work = (char*)allocAppHeap(&g_MainHeap, 0x202, 0x20);
    char* fake = (char*)allocAppHeap(&g_MainHeap, 0x202, 0x20);
    const char* prefix = "";
    const char* suffix = prefix;
    int plural = (m_opt != -1) ? 1 : 0;
    if (TextAPI::m_lang != 1) {
        plural = 0;
    }
    int ret = g_text_extractor.extract_text(work, 0x200, m_type, m_no, ex, plural);
    m_macro_stat = g_text_extractor.m_macro_stat;
    // DQ VI: the "copy of" text comes from the messages
    if (m_fake != 0) {
        int no = (m_macro_stat & MST_VOWEL_FR) ? 0x46 : 0x47;
        m_macro_stat = (MACRO_STAT)(m_macro_stat & ~MST_PROPER);
        m_macro_stat = (MACRO_STAT)(m_macro_stat & ~MST_VOWEL_FR);
        m_macro_stat = (MACRO_STAT)(m_macro_stat & ~MST_FEMALE);
        m_macro_stat = (MACRO_STAT)(m_macro_stat | MST_MALE);
        g_text_extractor.extract_text(fake, 0x200, 0xe0000000, no, ex, plural);
        if (TextAPI::m_lang == 0) {
            suffix = fake;
        } else {
            prefix = fake;
        }
    }
    dss::strcpy(dst, prefix);
    dss::strcat(dst, work);
    dss::strcat(dst, suffix);
    if (m_opt != -1) {
        const unsigned char* alphabet = 0;
        switch (TextAPI::m_lang) {
            case 0:
                alphabet = (const unsigned char*)"ABCDEFGHIJKLMNOPQRSTUVWXYZ";
                break;
            case 1:
                alphabet = (const unsigned char*)"ABCDEFGHIJKLMNOPQRSTUVWXYZ";
                break;
            case 2:
                alphabet = (const unsigned char*)"ABCDEFGHIJKLMNOPQRSTUVWXYZ";
                break;
            case 3:
                alphabet = (const unsigned char*)"ABCDEFGHIJKLMNOPQRSTUVWXYZ";
                break;
            case 4:
                alphabet = (const unsigned char*)"ABCDEFGHIJKLMNOPQRSTUVWXYZ";
                break;
            case 5:
                alphabet = (const unsigned char*)"ABCDEFGHIJKLMNOPQRSTUVWXYZ";
                break;
        }
        if (alphabet != 0) {
            letter[0] = alphabet[m_opt];
            letter[1] = 0;
            if (TextAPI::m_lang == 0) {
                translateText(g_widthTable[0], g_widthTable[1], buf, 8, (char*)letter);
            } else {
                dss::sprintf_s(buf, 8, " %s", letter);
            }
            dss::strcat(dst, buf);
        }
    }
    freeAppHeap(&g_MainHeap, fake);
    freeAppHeap(&g_MainHeap, work);
    return ret;
}

THUMB int MsgVar::isNumber()
{
    if (m_type == 0xf0000000) {
        return 1;
    }
    return 0;
}
