#include "main/task/BaseTask.hpp"

THUMB args::BaseTask::BaseTask()
{
    flag_.clear();
}

THUMB args::BaseTask::~BaseTask()
{
}

THUMB bool args::BaseTask::exec()
{
    if (!flag_.check(1)) {
        flag_.clear();
        flag_.flag_ |= 1;
        initialize();
    }
    execute();
    if (isEnd()) {
        terminate();
        flag_.clear();
        return false;
    }
    return true;
}

THUMB void args::BaseTask::initialize()
{
}

THUMB void args::BaseTask::terminate()
{
}

THUMB void args::BaseTask::execute()
{
}

THUMB int args::BaseTask::isEnd()
{
    return true;
}

THUMB args::RandomTaskManager::RandomTaskManager()
{
    currentTask_ = NULL;
    currentTaskID_ = 0;
    previousTaskID_ = -1;
    nextTaskID_ = -1;
    sleepTaskID_ = -1;
}

THUMB args::RandomTaskManager::~RandomTaskManager()
{
}

THUMB void args::RandomTaskManager::initialize()
{
    currentTask_ = NULL;
    currentTaskID_ = 0;
    previousTaskID_ = -1;
    nextTaskID_ = -1;
    sleepTaskID_ = -1;
}

THUMB void args::RandomTaskManager::run()
{
    if (currentTask_ != NULL) {
        currentTask_->execute();
    }
    if (sleepTaskID_ != -1) {
        if (currentTaskID_ != -1) {
            return;
        }
        previousTaskID_ = currentTaskID_;
        currentTaskID_ = nextTaskID_;
        nextTaskID_ = -1;
        currentTask_ = parts_[currentTaskID_];
        currentTask_->initialize();
        return;
    }
    if (nextTaskID_ == -1) {
        return;
    }
    if (currentTask_ != NULL) {
        currentTask_->terminate();
    }
    previousTaskID_ = currentTaskID_;
    currentTaskID_ = nextTaskID_;
    nextTaskID_ = -1;
    currentTask_ = parts_[currentTaskID_];
    currentTask_->initialize();
}

THUMB void args::RandomTaskManager::registerTask(int id, BaseTask* task)
{
    parts_[id] = task;
}

THUMB void args::RandomTaskManager::setNextTask(int id)
{
    nextTaskID_ = id;
}

THUMB int args::RandomTaskManager::getNextTask()
{
    return nextTaskID_;
}

THUMB int args::RandomTaskManager::getCurrentTask()
{
    return currentTaskID_;
}

THUMB bool args::RandomTaskManager::checkTask(int id)
{
    return currentTaskID_ == id;
}

THUMB int args::RandomTaskManager::getPreviousTask()
{
    return previousTaskID_;
}

THUMB void args::RandomTaskManager::setNextTaskWithSleep(int id)
{
    sleepTaskID_ = currentTaskID_;
    currentTaskID_ = -1;
    setNextTask(id);
}

THUMB void args::RandomTaskManager::wakeup()
{
    currentTaskID_ = sleepTaskID_;
    sleepTaskID_ = -1;
    currentTask_ = parts_[currentTaskID_];
}

THUMB args::SequentialTaskManager::SequentialTaskManager()
{
    flag_.clear();
}

THUMB args::SequentialTaskManager::~SequentialTaskManager()
{
}

THUMB void args::SequentialTaskManager::initialize()
{
    clear();
    flag_.flag_ |= 1;
    initialize_user();
}

THUMB void args::SequentialTaskManager::terminate()
{
    terminate_user();
    flag_.flag_ &= ~1;
}

THUMB bool args::SequentialTaskManager::execute()
{
    flag_.flag_ &= ~4;
    if (!flag_.check(1)) {
        initialize();
    }
    if (!flag_.check(2)) {
        if (pExecTask_[currentId_] != NULL) {
            if (!pExecTask_[currentId_]->exec()) {
                currentId_++;
                flag_.flag_ |= 4;
                if (pExecTask_[currentId_] == NULL) {
                    interruptResister(currentId_);
                }
                interruptTaskEnd();
                if (pExecTask_[currentId_] == NULL) {
                    flag_.flag_ |= 2;
                }
            }
        } else {
            flag_.flag_ |= 2;
        }
    }
    if (flag_.check(2)) {
        terminate();
        return false;
    }
    return true;
}

THUMB void args::SequentialTaskManager::clear()
{
    flag_.clear();
    currentId_ = 0;
    for (int i = 0; i < 32; i++) {
        pExecTask_[i] = NULL;
    }
}

THUMB void args::SequentialTaskManager::forword()
{
    for (;;) {
        if (pExecTask_[currentId_] == NULL) {
            return;
        }
        currentId_++;
    }
}

THUMB void args::SequentialTaskManager::rewind()
{
    flag_.flag_ &= ~4;
    currentId_ = 0;
    for (int i = 0; i < 32; i++) {
        pExecTask_[i] = NULL;
    }
}

THUMB void args::SequentialTaskManager::resister(int index, BaseTask* execTask)
{
    pExecTask_[index] = execTask;
}

THUMB void args::SequentialTaskManager::resisterInsert(BaseTask* execTask)
{
    for (int i = 30; i >= currentId_; i--) {
        pExecTask_[i + 1] = pExecTask_[i];
    }
    pExecTask_[currentId_] = execTask;
}

THUMB void args::SequentialTaskManager::interruptResister(int index)
{
}

THUMB void args::SequentialTaskManager::interruptTaskEnd()
{
}

// DQ VI: global task manager (only constructed/destroyed here)
THUMB args::RandomTaskManager g_RandomTaskManager;
