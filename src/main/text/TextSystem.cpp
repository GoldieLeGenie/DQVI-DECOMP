#include "main/text/TextAPI.hpp"

MsgData g_msg_data_default;
static int s_bufferSize[9];
MsgData g_msg_data[9];   // DQ VI: 9 (only 2..8 are used)
TextEnv g_text_env;
TextExtractor g_text_extractor;
BadWordList g_bad_word_list;
MsgFile g_msg_file;

// DQ VI: buffer sizes of the message blocks (allLang: room for every language)
THUMB void TextAPI::load(int allLang)
{
    s_bufferSize[2] = getMsgBufferSize(1000000, 0, 0x4c00, 1000, allLang);
    s_bufferSize[3] = getMsgBufferSize(1001000, 0, 0x400, 1000, allLang);
    s_bufferSize[4] = getMsgBufferSize(1002000, 0, 0x4000, 1000, allLang);
    s_bufferSize[5] = getMsgBufferSize(1003000, 0, 0x1400, 1000, allLang);
    s_bufferSize[6] = getMsgBufferSize(1004000, 0, 0x10, 1000, allLang);
    s_bufferSize[7] = getMsgBufferSize(1005000, 0, 0x2c00, 1000, allLang);
    s_bufferSize[8] = getMsgBufferSize(1006000, 0, 0x2400, 1000, allLang);
}

THUMB void TextAPI::Init()
{
    g_msg_data_default.msg_setup(0, 1999999, 0xc800, 1000);
    g_msg_data[2].msg_setup(1000000, 0, s_bufferSize[2], 1000);
    g_msg_data[3].msg_setup(1001000, 0, s_bufferSize[3], 1000);
    g_msg_data[4].msg_setup(1002000, 0, s_bufferSize[4], 1000);
    g_msg_data[5].msg_setup(1003000, 0, s_bufferSize[5], 1000);
    g_msg_data[6].msg_setup(1004000, 0, s_bufferSize[6], 1000);
    g_msg_data[7].msg_setup(1005000, 0, s_bufferSize[7], 1000);
    g_msg_data[8].msg_setup(1006000, 0, s_bufferSize[8], 1000);
    g_msg_file.init();
}

THUMB void TextAPI::start()
{
}

THUMB void TextAPI::terminate()
{
    g_msg_data_default.cleanup();
    g_msg_data[2].cleanup();
    g_msg_data[3].cleanup();
    g_msg_data[4].cleanup();
    g_msg_data[5].cleanup();
    g_msg_data[6].cleanup();
    g_msg_data[7].cleanup();
    g_msg_data[8].cleanup();
    g_msg_file.cleanup();
}

THUMB void TextAPI::update()
{
    resetMacro();
}

THUMB void TextAPI::execute()
{
}

THUMB void TextAPI::draw()
{
}

THUMB MsgData* findMsgData(int msg_id)
{
    MsgData* msg = 0;
    if (g_msg_data_default.containsId(msg_id)) {
        msg = &g_msg_data_default;
    }
    if (g_msg_data[2].containsId(msg_id)) {
        msg = &g_msg_data[2];
    }
    if (g_msg_data[3].containsId(msg_id)) {
        msg = &g_msg_data[3];
    }
    if (g_msg_data[4].containsId(msg_id)) {
        msg = &g_msg_data[4];
    }
    if (g_msg_data[5].containsId(msg_id)) {
        msg = &g_msg_data[5];
    }
    if (g_msg_data[6].containsId(msg_id)) {
        msg = &g_msg_data[6];
    }
    if (g_msg_data[7].containsId(msg_id)) {
        msg = &g_msg_data[7];
    }
    if (g_msg_data[8].containsId(msg_id)) {
        msg = &g_msg_data[8];
    }
    return msg;
}

THUMB int msgExists(int msg_id, int lang)
{
    return g_msg_file.hasMessage(msg_id, lang);
}

THUMB int loadMessageFile(int msg_id, int lang)
{
    return g_msg_file.loadMessage(msg_id, lang);
}

THUMB char* msg_get_head()
{
    return (char*)g_msg_file.getField(10);
}

THUMB char* msg_get_body()
{
    return (char*)g_msg_file.getField(11);
}

THUMB unsigned char msg_get_sound()
{
    return *g_msg_file.getField(12);
}

THUMB int isNameTooWide(char* name)
{
    setBgTextFontSize(10);
    drawBgTextWrapped(NULL, 0, 0, 0, name, 0);
    if (getBgTextWidth() > 0x30) {
        return 1;
    }
    return 0;
}
