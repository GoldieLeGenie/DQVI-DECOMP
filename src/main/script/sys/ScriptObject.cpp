#include "main/script/sys/ScriptObject.hpp"
#include "main/dss/Archive.hpp"

void (*ScriptObject::setCtrlIdFunction_)(int);

THUMB ScriptObject::ScriptObject()
{
}

THUMB ScriptObject::~ScriptObject()
{
}

THUMB void ScriptObject::setup(void* addr)
{
    dataObject_.setup(addr);
    setup();
}

THUMB void ScriptObject::setup()
{
    placeParam_.setup(getArchiveFile(dataObject_.getAddr(), 0));
    initializeScriptParam_.setup(getArchiveFile(dataObject_.getAddr(), 1));
    executeScriptParam_.setup(getArchiveFile(dataObject_.getAddr(), 2));
    terminateScriptParam_.setup(getArchiveFile(dataObject_.getAddr(), 3));
}

THUMB void ScriptObject::cleanup()
{
    placeParam_.cleanup();
    initializeScriptParam_.cleanup();
    executeScriptParam_.cleanup();
    terminateScriptParam_.cleanup();
    dataObject_.cleanup();
}

THUMB int ScriptObject::place()
{
    return ctrlId_ = placeParam_.execute();
}

THUMB void ScriptObject::initialize()
{
    setCtrlIdFunction_(ctrlId_);
    initializeScriptParam_.execute();
}

THUMB void ScriptObject::terminate()
{
    setCtrlIdFunction_(ctrlId_);
    terminateScriptParam_.execute();
}

THUMB void ScriptObject::execute()
{
    setCtrlIdFunction_(ctrlId_);
    executeScriptParam_.execute();
}

THUMB void ScriptObject::setSetCtrlIdFunction(void (*fc)(int))
{
    setCtrlIdFunction_ = fc;
}
