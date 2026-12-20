#pragma ipa file
#include "main/ceremony/CeremonyEndingSystem.hpp"
#include "main/ceremony/CeremonySetting.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/RegionInitializer.hpp"
#include "main/leveldata/EndrollSeparate.hpp"
#include "main/sound/SoundManager.hpp"

inline LZDataObject::LZDataObject()
{
}

inline dq6::level::EndrollSeparate* dq6::level::EndrollSeparate::getRecord(int index)
{
    return (EndrollSeparate*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

THUMB ceremony::CeremonyEndingSystem::CeremonyEndingSystem()
{
}

THUMB ceremony::CeremonyEndingSystem::~CeremonyEndingSystem()
{
}

THUMB ceremony::CeremonyEndingSystem* ceremony::CeremonyEndingSystem::getSingleton()
{
    static CeremonyEndingSystem m_singleton;
    return &m_singleton;
}

THUMB void ceremony::CeremonyEndingSystem::initialize()
{
    int line = 0;
    for (unsigned int i = 0; i < dq6::level::EndrollSeparate::binary_.record_; i++) {
        rollStart_[i] = line;
        line += dq6::level::EndrollSeparate::getRecord(i)->lineCount_;
        rollEnd_[i] = line - 1;
    }
    if (getGameRegion() == 1) {
        rollEnd_[2] = 0xd;
        rollStart_[3] = 0xe;
        rollEnd_[3] = 0x1a;
        rollStart_[4] = 0x1b;
        rollEnd_[4] = 0x47;
    }
    if (getGameRegion() == 2) {
        rollEnd_[2] = 0xe;
        rollStart_[3] = 0xf;
        rollEnd_[3] = 0x1b;
        rollStart_[4] = 0x1c;
        rollEnd_[4] = 0x49;
    }
    if (getGameRegion() == 3) {
        rollEnd_[2] = 0xe;
        rollStart_[3] = 0xf;
        rollEnd_[3] = 0x1b;
        rollStart_[4] = 0x1c;
        rollEnd_[4] = 0x49;
    }
    index_ = g_CeremonySetting.staffrollIndex_;
    if (index_ != dq6::level::EndrollSeparate::binary_.record_ - 1) {
        lineCount_ = rollEnd_[index_] - rollStart_[index_] + 3;
    } else {
        lineCount_ = rollEnd_[index_] - rollStart_[index_] + 1;
    }
    for (int i = 0; i < lineCount_; i++) {
        lineY_[i] = 0x180 + i * 0xc0;
    }
    for (int i = 0; i < DIVISION; i++) {
        pageY_[i] = i * 0xc0;
        rollSprite_[i].enable_ = 0;
    }
    phase_ = ENDING_PHASE_FADEIN;
    counter_ = 0;
    endStaff_ = 0;
}

THUMB void ceremony::CeremonyEndingSystem::terminate()
{
    for (int i = 0; i < DIVISION; i++) {
        if (rollData_[i].getAddr() != NULL) {
            rollTexture_[i]->freeVram();
            rollData_[i].cleanup();
        }
    }
}

THUMB void ceremony::CeremonyEndingSystem::execute()
{
    char path[128];
    switch (phase_) {
    case ENDING_PHASE_FADEIN: {
        int wait = 30;
        if (getGameRegion() == 2) {
            wait = 30;
        }
        if (getGameRegion() == 3) {
            wait = 30;
        }
        if (counter_ == wait) {
            setNextPhase(ENDING_PHASE_KEYWAIT);
            counter_ = 0;
        }
        counter_++;
        break;
    }
    case ENDING_PHASE_KEYWAIT:
        for (int i = 0; i < lineCount_; i++) {
            if (lineY_[i] == 0x180) {
                int page = i % DIVISION;
                if (rollStart_[index_] + i <= rollEnd_[index_]) {
                    if (getGameRegion() == 1) {
                        dss::sprintf_s(path, sizeof(path), "data/ending/jp/endroll%02d.tex.lz", rollStart_[index_] + i);
                    } else if (getGameRegion() == 2) {
                        dss::sprintf_s(path, sizeof(path), "data/ending/na/endroll%03d.tex.lz", rollStart_[index_] + i);
                    } else {
                        dss::sprintf_s(path, sizeof(path), "data/ending/eu/endroll%03d.tex.lz", rollStart_[index_] + i);
                    }
                } else {
                    if (getGameRegion() == 1) {
                        dss::sprintf_s(path, sizeof(path), "data/ending/jp/dummy.tex.lz");
                    } else if (getGameRegion() == 2) {
                        dss::sprintf_s(path, sizeof(path), "data/ending/na/dummy.tex.lz");
                    } else {
                        dss::sprintf_s(path, sizeof(path), "data/ending/eu/dummy.tex.lz");
                    }
                }
                if (rollSprite_[page].enable_) {
                    LZDataObject data;
                    data.setup(path, 0, 1);
                    TextureObject* texture = (TextureObject*)data.getAddr();
                    dss::memcpy((void*)rollTexture_[page]->getTexData(), (char*)texture + texture->getTexData(), 0x6000);
                    dss::memcpy((void*)rollTexture_[page]->getPlttData(), (char*)texture + texture->getPlttData(), 0x20);
                    rollTexture_[page]->transferToVram(0);
                    data.cleanup();
                } else {
                    rollData_[page].setup(path, 0, 1);
                    rollTexture_[page] = (TextureObject*)rollData_[page].getAddr();
                    rollSprite_[page].texture_ = rollTexture_[page];
                    rollSprite_[page].enable_ = 1;
                    rollTexture_[page]->loadToVram(0);
                }
                rollSprite_[page].screens_ = 3;
                rollSprite_[page].setTexCoord(0, 0, 0x100, 0xc0);
                rollSprite_[page].setSize(0x100, 0xc0);
            }
            lineY_[i]--;
        }
        if (lineY_[lineCount_ - 1] <= 0xc0 && index_ == dq6::level::EndrollSeparate::binary_.record_ - 1) {
            rollSprite_[(lineCount_ - 3) % DIVISION].setAlpha(0);
            setNextPhase(ENDING_PHASE_LASTROLL);
            endStaff_ = 0;
            counter_ = 0;
            return;
        }
        if (lineY_[lineCount_ - 1] <= 0x120 && endStaff_ == 0 && index_ != dq6::level::EndrollSeparate::binary_.record_ - 1) {
            cmn::g_BasicMapLink.setDirectLinkTownPosition(g_CeremonySetting.nextActMap_, g_CeremonySetting.nextActPosition_, 0);
            endStaff_ = 1;
        }
        counter_++;
        break;
    case ENDING_PHASE_LASTROLL:
        if (counter_ > 0xc0 && !SoundManager::isBgmPlay()) {
            cmn::g_BasicMapLink.setDirectLinkTownPosition(g_CeremonySetting.nextActMap_, g_CeremonySetting.nextActPosition_, 0);
            setNextPhase(ENDING_PHASE_STOP);
            endStaff_ = 1;
            return;
        }
        counter_++;
        break;
    case ENDING_PHASE_FADEOUT:
        cmn::g_BasicMapLink.setDirectLinkTownPosition(g_CeremonySetting.nextActMap_, g_CeremonySetting.nextActPosition_, 0);
        endStaff_ = 1;
        break;
    }
}

THUMB void ceremony::CeremonyEndingSystem::draw()
{
    setupOrtho2DBackground();
    if (phase_ != ENDING_PHASE_LASTROLL && phase_ != ENDING_PHASE_STOP) {
        for (int i = 0; i < DIVISION; i++) {
            if (getDisplayFrame() & 1) {
                rollSprite_[i].setPosition(0, 0xbf - (counter_ - i * 0xc0) % 0x240);
                if (rollSprite_[i].enable_) {
                    rollSprite_[i].draw();
                }
            } else {
                rollSprite_[i].setPosition(0, 0x17f - (counter_ - i * 0xc0) % 0x240);
                if (rollSprite_[i].enable_ && 0x17f - (counter_ - i * 0xc0) % 0x240 != -0xc0) {
                    rollSprite_[i].draw();
                }
            }
        }
    } else {
        if (getDisplayFrame() & 1) {
            rollSprite_[(lineCount_ - 1) % DIVISION].draw();
        } else {
            rollSprite_[(lineCount_ - 2) % DIVISION].setPosition(0, -counter_);
            rollSprite_[(lineCount_ - 2) % DIVISION].draw();
        }
    }
}

THUMB void ceremony::CeremonyEndingSystem::setNextPhase(int phase)
{
    phase_ = phase;
}

THUMB bool ceremony::CeremonyEndingSystem::isEnd()
{
    if (endStaff_ == 1) {
        return true;
    }
    return false;
}
