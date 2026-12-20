#pragma ipa file
#include "ov006/book/BookSystem.hpp"
#include "ov006/book/BookCamera.hpp"
#include "ov006/book/BookMonsterDraw.hpp"
#include "ov006/materielmenu/MaterielMenu_PICTUREBOOK_DETAIL.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/leveldata/DreamActorList.hpp"
#include "main/leveldata/DreamResultList.hpp"
#include "main/leveldata/DreamSpeakingList.hpp"
#include "main/leveldata/EffectParam.hpp"
#include "main/leveldata/MonsterAnim.hpp"
#include "main/leveldata/SurechigaiMessage.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/object/GameMonsterData.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/window/MenuStateControl.hpp"

int loadMonsterLinkList(short (*linkList)[2]);  // main 0x02020320: loads DATA/MONSTER/link_list.dat, returns its size

#pragma thumb on

book::BookSystem::BookSystem()
{
}

book::BookSystem::~BookSystem()
{
}

book::BookSystem* book::BookSystem::getSingleton()
{
    static BookSystem bookSystem;
    return &bookSystem;
}

void book::BookSystem::initialize()
{
    char path[128];
    loadMonsterLinkList(linkList_);
    GameMonsterData::setLinkList(linkList_);
    openMenu_ = 0;
    if (status::g_MenuStatusWork.dreamBook_ == 1) {
        window::gMenuStateControl.setupMaterielMenu(0x1c);
        window::gMenuStateControl.setup();
        dss::sprintf_s(path, sizeof(path), "data/map2d/yumeuranai.tex");
    } else {
        loadWindowOverlay(4, 0);
        DSSAObject::setDefaultScale(dss::Fix32((fx32)0x316));
        DSSAObject::setPriority(1);
        dq6::level::EffectParam::setup();
        dq6::level::MonsterAnim::setup();
        render_.setup();
        BookCamera::getSingleton().initialize();
        BookMonsterDraw::getSingleton().initialize();
        status::g_MenuStatusWork.bookItem_ = 0;
        status::g_MenuStatusWork.bookPage_ = 0;
        window::gMenuStateControl.setupMaterielMenu(0x18);
        window::gMenuStateControl.setup();
        dss::sprintf_s(path, sizeof(path), "data/map2d/encyclopedia.tex");
    }
    sprite_.loadFile(path, 0);
    sprite_.setMainScreen();
    sprite_.setAlpha(0x1f);
    sprite_.setPolygonID(1);
    sprite_.sprite_.color0Opaque_ = 1;
}

void book::BookSystem::terminate()
{
    if (status::g_MenuStatusWork.dreamBook_ == 1) {
        status::g_MenuStatusWork.dreamBook_ = 0;
        dq6::level::DreamActorList::cleanup();
        dq6::level::DreamResultList::cleanup();
        dq6::level::SurechigaiMessage::cleanup();
        dq6::level::DreamSpeakingList::cleanup();
    } else {
        BookMonsterDraw::getSingleton().terminate();
        BookCamera::getSingleton().terminate();
        render_.cleanup();
        dq6::level::EffectParam::cleanup();
        dq6::level::MonsterAnim::cleanup();
    }
    sprite_.unload();
}

void book::BookSystem::execute()
{
    if (gMaterielMenu_PICTUREBOOK_DETAIL.isOpen_) {
        BookMonsterDraw::getSingleton().execute();
    } else if (window::gMenuStateControl.menuEnd_ == 1) {
        if (openMenu_ == 1) {
            loadWindowOverlay(4, 0);
            gMaterielMenu_PICTUREBOOK_DETAIL.open();
            gMaterielMenu_PICTUREBOOK_DETAIL.isOpen_ = 1;
            openMenu_ = 0;
        }
    } else {
        window::gMenuStateControl.execute();
    }
}

void book::BookSystem::draw()
{
    if (status::g_MenuStatusWork.dreamBook_ == 0) {
        BookCamera::getSingleton().draw();
        render_.drawAll();
        if (gMaterielMenu_PICTUREBOOK_DETAIL.isOpen_) {
            BookMonsterDraw::getSingleton().draw();
        }
    }
    setupOrtho2DBackground();
    sprite_.draw();
}
