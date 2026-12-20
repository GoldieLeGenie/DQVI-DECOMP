#pragma ipa file
#include "ov000/btl/BattleTransformManager.hpp"

#pragma thumb on

btl::BattleTransformManager::BattleTransformManager()
{
}

btl::BattleTransformManager::~BattleTransformManager()
{
}

btl::BattleTransformManager* btl::BattleTransformManager::getSingleton()
{
    static BattleTransformManager m_singleton;
    return &m_singleton;
}

void btl::BattleTransformManager::initialize()
{
}

void btl::BattleTransformManager::terminate()
{
    animation_.cleanup();
}

void btl::BattleTransformManager::execute()
{
    if (animation_.enable_) {
        animation_.execute();
        if (animation_.isEnd()) {
            animation_.cleanup();
        }
    }
}

void btl::BattleTransformManager::draw()
{
    if (animation_.enable_) {
        animation_.draw();
    }
}

void btl::BattleTransformManager::start(int a, int b, int c, int d)
{
    animation_.setup(a, b, c, d);
}

int btl::BattleTransformManager::isEnd()
{
    if (animation_.enable_) {
        return animation_.isEnd();
    }
    return true;
}
