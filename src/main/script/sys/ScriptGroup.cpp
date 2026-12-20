#include "main/script/sys/ScriptGroup.hpp"
#include "main/dss/Archive.hpp"

bool (*ScriptGroup::scriptObjectEnableFunction_)(int);
void (*ScriptGroup::scriptObjectCtrlFunction_)(int, int);

THUMB ScriptGroup::ScriptGroup()
{
}

THUMB ScriptGroup::~ScriptGroup()
{
}

THUMB void ScriptGroup::setup(void* addr)
{
    dataObject_.setup(addr);
    setup();
}

THUMB void ScriptGroup::setup()
{
    mainScriptObject_.setup(getArchiveFile(dataObject_.getAddr(), 0));
    scriptObjectCount_ = getArchiveFileCount(dataObject_.getAddr()) - 1;
    for (int i = 0; i < scriptObjectCount_; i++) {
        scriptObject_[i].setup(getArchiveFile(dataObject_.getAddr(), i + 1));
    }
    for (int i = 0; i < SCRIPT_OBJECT_MAX; i++) {
        scriptObjectEnableFlag_[i] = 0;
    }
}

THUMB void ScriptGroup::cleanup()
{
    mainScriptObject_.cleanup();
    for (int i = 0; i < scriptObjectCount_; i++) {
        scriptObject_[i].cleanup();
    }
    scriptObjectCount_ = 0;
    dataObject_.cleanup();
}

THUMB void ScriptGroup::initialize()
{
    mainScriptObject_.initialize();
    for (int i = 0; i < SCRIPT_OBJECT_MAX; i++) {
        if (scriptObjectEnableFunction_(i)) {
            scriptObjectEnableFlag_[i] = 1;
        } else {
            scriptObjectEnableFlag_[i] = 0;
        }
    }
    for (int i = 0; i < scriptObjectCount_; i++) {
        if (scriptObjectEnableFlag_[i]) {
            int ctrl = scriptObject_[i].place();
            scriptObjectCtrlFunction_(ctrl, i);
            scriptObject_[i].initialize();
        }
    }
}

THUMB void ScriptGroup::terminate()
{
    mainScriptObject_.terminate();
    for (int i = 0; i < scriptObjectCount_; i++) {
        if (scriptObjectEnableFlag_[i]) {
            scriptObject_[i].terminate();
        }
    }
}

THUMB void ScriptGroup::execute()
{
    mainScriptObject_.execute();
    for (int i = 0; i < scriptObjectCount_; i++) {
        if (scriptObjectEnableFlag_[i]) {
            scriptObject_[i].execute();
        }
    }
}

THUMB void ScriptGroup::setScriptObjectEnableFunction(bool (*fc)(int))
{
    scriptObjectEnableFunction_ = fc;
}

THUMB void ScriptGroup::setScriptObjectCtrlFunction(void (*fc)(int, int))
{
    scriptObjectCtrlFunction_ = fc;
}
