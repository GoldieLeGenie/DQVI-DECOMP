#include "main/script/sys/ScriptEngine.hpp"
#include "main/dss/Archive.hpp"

THUMB ScriptEngine::ScriptEngine()
{
    chapter_ = 0;
    enable_ = 0;
}

THUMB ScriptEngine::~ScriptEngine()
{
}

THUMB void ScriptEngine::setup(void* addr, int chapter)
{
    dataObject_.setup(addr);
    chapter_ = chapter;
    setup();
}

THUMB void ScriptEngine::setup()
{
    scriptGroup_.setup(getArchiveFile(dataObject_.getAddr(), chapter_));
    enable_ = 1;
}

THUMB void ScriptEngine::cleanup()
{
    scriptGroup_.cleanup();
    dataObject_.cleanup();
}

THUMB void ScriptEngine::initialize()
{
    if (enable_ == 0) {
        return;
    }
    scriptGroup_.initialize();
}

THUMB void ScriptEngine::terminate()
{
    if (enable_ == 0) {
        return;
    }
    scriptGroup_.terminate();
}

THUMB void ScriptEngine::execute()
{
    if (enable_ == 0) {
        return;
    }
    scriptGroup_.execute();
}
