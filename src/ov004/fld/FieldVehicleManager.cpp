#include "ov004/fld/FieldVehicleManager.hpp"
#include "main/global/Global.hpp"
#include "main/status/StoryStatus.hpp"

#pragma thumb on

fld::FieldVehicleManager* fld::FieldVehicleManager::getSingleton()
{
    static FieldVehicleManager vehicleManager;
    return &vehicleManager;
}

void fld::FieldVehicleManager::initialize()
{
    count_ = 0;
    switch (g_Global.getFieldType()) {
    case 0:
        setup(3);
        setup(4);
        setup(6);
        setup(7);
        break;
    case 1:
        setup(2);
        setup(6);
        setup(7);
        setup(8);
        break;
    case 3:
        setup(7);
        break;
    case 2:
        setup(5);
        break;
    }
}

void fld::FieldVehicleManager::terminate()
{
    for (int i = 0; i < count_; i++) {
        vehicles_[i]->cleanup();
    }
}

void fld::FieldVehicleManager::execute()
{
    for (int i = 0; i < count_; i++) {
        vehicles_[i]->execute();
    }
}

void fld::FieldVehicleBase::execute()
{
}

void fld::FieldVehicleManager::drawStage()
{
    for (int i = 0; i < count_; i++) {
        if (vehicles_[i]->rideVehicle_ == 0) {
            vehicles_[i]->draw();
        }
    }
}

void fld::FieldVehicleManager::drawPlayer()
{
    for (int i = 0; i < count_; i++) {
        if (vehicles_[i]->rideVehicle_ != 0) {
            vehicles_[i]->draw();
        }
    }
}

void fld::FieldVehicleManager::setup(int type)
{
    FieldVehicleBase* vehicle;
    switch (type) {
    case 2:
        vehicle = &ship_;
        break;
    case 3:
        vehicle = &island_;
        break;
    case 4:
        vehicle = &bed_;
        break;
    case 5:
        vehicle = &bubble_;
        break;
    case 6:
        vehicle = &carpet_;
        break;
    case 7:
        vehicle = &pegasus_;
        break;
    case 8:
        vehicle = &liner_;
        break;
    }
    if (vehicle->enable_ == 0) {
        vehicles_[count_] = vehicle;
        vehicles_[count_]->setup();
        count_++;
    }
    if (status::g_Story.isKeyFlag(type) == false) {
        vehicle->setDisplay(0);
    }
}
