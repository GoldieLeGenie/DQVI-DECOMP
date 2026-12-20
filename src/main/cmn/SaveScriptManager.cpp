#include "main/cmn/SaveScriptManager.hpp"
#include "main/status/StageTemporary.hpp"

#pragma thumb on

cmn::SaveScript::SaveScript()
{
    unused_10 = 0;
    chara_ = 0;
    command_ = 0;
    saveCommand_ = -1;
    animation_ = 0;
}

void cmn::SaveScript::addCommand()
{
    command_++;
}

bool cmn::SaveScript::isSkipCommand()
{
    if (saveCommand_ == -1) {
        return false;
    }
    if (command_ < saveCommand_) {
        return true;
    }
    return false;
}

bool cmn::SaveScript::isReturnCommand()
{
    if (saveCommand_ == -1) {
        return false;
    }
    if (command_ == saveCommand_) {
        return true;
    }
    return false;
}

void cmn::SaveScript::save(dss::Fix32Vector3& pos, short dir, short anim)
{
    saveCommand_ = command_;
    position_ = pos;
    direction_ = dir;
    animation_ = anim;
}

void cmn::SaveScript::set(dss::Fix32Vector3& pos, short& dir, short& anim)
{
    anim = animation_;
    dir = direction_;
    pos = position_;
    saveCommand_ = -1;
}

void cmn::SaveScript::clear()
{
    chara_ = 0;
    animation_ = 0;
    command_ = 0;
    saveCommand_ = -1;
}

cmn::SaveScriptManager* cmn::SaveScriptManager::getSingleton()
{
    static SaveScriptManager manager;
    return &manager;
}

void cmn::SaveScriptManager::initialize()
{
    if (g_StageTemporary.battleReturnFlag_ == 0) {
        for (int i = 0; i < SAVE_SCRIPT_MAX; i++) {
            script_[i].clear();
        }
    }
}

void cmn::SaveScriptManager::setupChara(int chara)
{
    int index = -1;
    for (int i = 0; i < SAVE_SCRIPT_MAX; i++) {
        if (chara == script_[i].chara_) {
            script_[i].command_ = 0;
            return;
        }
        if (script_[i].chara_ == 0 && index == -1) {
            index = i;
        }
    }
    if (index != -1) {
        script_[index].clear();
        script_[index].chara_ = chara;
    }
}

void cmn::SaveScriptManager::resetChara(int chara)
{
    for (int i = 0; i < SAVE_SCRIPT_MAX; i++) {
        if (chara == script_[i].chara_) {
            script_[i].clear();
            return;
        }
    }
}

void cmn::SaveScriptManager::addCommand(int chara)
{
    for (int i = 0; i < SAVE_SCRIPT_MAX; i++) {
        if (chara == script_[i].chara_) {
            script_[i].addCommand();
            return;
        }
    }
}

bool cmn::SaveScriptManager::isSkipCommand(int chara)
{
    for (int i = 0; i < SAVE_SCRIPT_MAX; i++) {
        if (chara == script_[i].chara_) {
            return script_[i].isSkipCommand();
        }
    }
    return false;
}

bool cmn::SaveScriptManager::isReturnCommand(int chara)
{
    for (int i = 0; i < SAVE_SCRIPT_MAX; i++) {
        if (chara == script_[i].chara_) {
            return script_[i].isReturnCommand();
        }
    }
    return false;
}

void cmn::SaveScriptManager::save(int chara, dss::Fix32Vector3& pos, short dir, short anim)
{
    for (int i = 0; i < SAVE_SCRIPT_MAX; i++) {
        if (chara == script_[i].chara_) {
            script_[i].save(pos, dir, anim);
            return;
        }
    }
}

void cmn::SaveScriptManager::load(int chara, dss::Fix32Vector3& pos, short& dir, short& anim)
{
    for (int i = 0; i < SAVE_SCRIPT_MAX; i++) {
        if (chara == script_[i].chara_) {
            script_[i].set(pos, dir, anim);
            return;
        }
    }
}
