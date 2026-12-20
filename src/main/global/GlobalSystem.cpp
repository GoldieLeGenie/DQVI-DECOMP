#include "main/global/GlobalSystem.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/dss/HeapLog.hpp"
#include "main/dss/ArrayWarning.hpp"

GlobalSystem gGlobalSystem;
static void (*s_endHook)();
static GameTaskHook s_hook;

THUMB GlobalSystem::GlobalSystem()
{
    currentTask_ = 0;
    part_id_ = 0;
    prevPartId_ = -1;
    nextPartId_ = -1;
    unused_70 = 1;
    taskSetupPending_ = 1;
    frameCount_ = 0;
}

THUMB GlobalSystem::~GlobalSystem()
{
}

THUMB void GlobalSystem::run(int partId)
{
    part_id_ = partId;
    g_HeapLog.markLoggedEntries();
    while (1) {
        int id = part_id_;
        if (id >= 24) {
            reportArrayError(id, 24);
        }
        if (id < 0) {
            reportArrayError(id, 24);
        }
        currentTask_ = task_[id];
        startTask(currentTask_);
        while (true) {
            executeTask(currentTask_);
            if (s_hook.frameHook_ != 0) {
                s_hook.frameHook_();
            }
            if (nextPartId_ != -1) {
                break;
            }
            frameCount_++;
        }
        endTask(currentTask_);
        prevPartId_ = part_id_;
        part_id_ = nextPartId_;
        nextPartId_ = -1;
        if (callChangeHook_ != 0) {
            callChangeHook_ = 0;
            if (s_hook.changeHook_ != 0) {
                s_hook.changeHook_();
            }
        }
    }
}

THUMB void GlobalSystem::registerTask(int partId, GameTask* task)
{
    if (partId >= 24) {
        reportArrayError(partId, 24);
    }
    if (partId < 0) {
        reportArrayError(partId, 24);
    }
    task_[partId] = task;
}

THUMB void GlobalSystem::setNextPart(int partId)
{
    nextPartId_ = partId;
}

THUMB int GlobalSystem::getNextPart()
{
    return nextPartId_;
}

THUMB int GlobalSystem::getCurrentPart()
{
    return part_id_;
}

THUMB int GlobalSystem::isCurrentPart(int partId)
{
    return part_id_ == partId;
}

THUMB void GlobalSystem::setFrameHook(void (*func)())
{
    s_hook.frameHook_ = func;
}

THUMB void GlobalSystem::setTaskChangeHook(void (*func)())
{
    s_hook.changeHook_ = func;
}

THUMB void GlobalSystem::setTaskEndHook(void (*func)())
{
    s_endHook = func;
}

THUMB void GlobalSystem::startTask(GameTask* task)
{
    task->vf00();
}

THUMB void GlobalSystem::endTask(GameTask* task)
{
    task->vf04();
    if (s_endHook != 0) {
        s_endHook();
    }
}

THUMB void GlobalSystem::executeTask(GameTask* task)
{
    task->vf08();
    task->vf0c();
    task->vf10();
}

THUMB void GameTaskHook::vf00()
{
}

THUMB void GameTaskHook::vf04()
{
}

THUMB void GameTaskHook::vf08()
{
}

THUMB void GameTaskHook::vf10()
{
}

THUMB void GameTaskHook::vf0c()
{
}
