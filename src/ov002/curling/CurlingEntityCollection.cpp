#pragma thumb on
#include "ov002/curling/CurlingEntityCollection.hpp"

namespace curling {

CurlingEntity::CurlingEntity()
{
}

CurlingEntity::~CurlingEntity()
{
}

void CurlingEntity::initialize()
{
    move_ = 0;
    reaction_ = 0;
    draw_ = 0;
    active_ = 0;
}

void CurlingEntity::move()
{
    if (active_ && move_) {
        move_->exec(data_);
    }
}

void CurlingEntity::reaction()
{
    if (active_ && reaction_) {
        reaction_->exec(data_);
    }
}

void CurlingEntity::draw()
{
    if (active_ && draw_) {
        draw_->exec(data_);
    }
}

void CurlingEntity::cleanup()
{
    if (move_) {
        move_->cleanup();
    }
    if (reaction_) {
        reaction_->cleanup();
    }
    if (draw_) {
        draw_->cleanup();
    }
    if (data_) {
        data_->cleanup();
    }
}

CurlingEntityCollection::CurlingEntityCollection()
{
}

CurlingEntityCollection::~CurlingEntityCollection()
{
}

void CurlingEntityCollection::initialize()
{
    count_ = 0;
    for (int i = 0; i < ENTITY_MAX; i++) {
        entities_[i].initialize();
    }
}

void CurlingEntityCollection::terminate()
{
    for (int i = 0; i < count_; i++) {
        entities_[i].cleanup();
    }
}

void CurlingEntityCollection::move()
{
    for (int i = 0; i < count_; i++) {
        entities_[i].move();
    }
}

void CurlingEntityCollection::initCollInfo()
{
    for (int i = 0; i < count_; i++) {
        entities_[i].data_->hitEntity_ = -1;
    }
}

void CurlingEntityCollection::reaction()
{
    for (int i = 0; i < count_; i++) {
        entities_[i].reaction();
    }
}

void CurlingEntityCollection::draw()
{
    for (int i = 0; i < count_; i++) {
        entities_[i].draw();
    }
}

CurlingEntity* CurlingEntityCollection::createEntity()
{
    CurlingEntity* entity = &entities_[count_];
    count_++;
    return entity;
}

}
