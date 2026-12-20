#pragma ipa file
#include "ov004/fld/FieldSystem.hpp"
#include "main/global/Global.hpp"
#include "main/script/ScriptSystem.hpp"
#include "main/status/StoryStatus.hpp"

#pragma thumb on

fld::FieldSystemScript::FieldSystemScript()
{
}

fld::FieldSystemScript::~FieldSystemScript()
{
}

void fld::FieldSystemScript::initialize()
{
    eventLock_ = 0;
    search_ = 0;
    ScriptSystem* system = ScriptSystem::getSingleton();
    int chapter = status::g_Story.chapter_;
    switch (g_Global.getFieldType()) {
        case 0:
            system->initialize(chapter, "fieldu");
            break;
        case 1:
            system->initialize(chapter, "fieldd");
            break;
        case 3:
            system->initialize(chapter, "fieldm1");
            break;
        case 2:
            system->initialize(chapter, "fields");
            break;
    }
}

void fld::FieldSystemScript::terminate()
{
    ScriptSystem::getSingleton()->terminate();
}

void fld::FieldSystemScript::execute()
{
    ScriptSystem::getSingleton()->execute();
    search_ = 0;
}

void fld::FieldSystemScript::draw()
{
}

bool fld::FieldSystemScript::isEventLock()
{
    return eventLock_ > 0;
}

void fld::FieldSystemScript::setEventLock(bool flag)
{
    if (flag == true) {
        eventLock_++;
    } else {
        eventLock_--;
    }
}
