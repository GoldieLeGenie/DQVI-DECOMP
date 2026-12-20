#include "ov001/town/TownSystem.hpp"
#include "main/btl/Encount.hpp"
#include "main/global/Global.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StoryStatus.hpp"

#pragma thumb on

twn::TownSystemEncount::TownSystemEncount()
{
}

twn::TownSystemEncount::~TownSystemEncount()
{
}

void twn::TownSystemEncount::initialize()
{
    int chapter = status::g_Story.chapter_;
    btl::Encount::getSingleton()->setupDungeon(chapter, status::g_StageInfo.getTimeZone(), g_Global.nextMapNameId);
}

void twn::TownSystemEncount::terminate()
{
}

void twn::TownSystemEncount::execute()
{
}

void twn::TownSystemEncount::draw()
{
}
