#include "main/menu/CommonMenu_YESNO.hpp"
#include "main/text/TextAPI.hpp"

// DQ VI
THUMB void CommonMenu_MESSAGE::menuSetup()
{
}

// DQ VI
THUMB void CommonMenu_MESSAGE::menuExecute()
{
}

// DQ VI
THUMB void CommonMenu_MESSAGE::menuDraw()
{
}

// DQ VI
THUMB void CommonMenu_MESSAGE::menuUpdate()
{
    nextMessage();
}

// DQ VI: takes the next queued message (closes when there is none)
THUMB void CommonMenu_MESSAGE::nextMessage()
{
    if (message_ != 0) {
        return;
    }
    for (int i = 0; i < 8; i++) {
        if (queue_[i] != 0) {
            message_ = queue_[i];
            queue_[i] = 0;
            lineCount_ = TextAPI::splitMessage(message_, (unsigned char*)line_[0], (unsigned char*)line_[1], (unsigned char*)line_[2],
                                               (unsigned char*)line_[3], NULL, NULL, NULL, NULL);
            displayLine_ = 0;
            displayCounter_ = 0;
            return;
        }
    }
    stat_ = MENUBASE_STAT_OK;
}
