#pragma thumb on
#include "ov002/curling/CurlingPhase.hpp"
#include "ov002/curling/CurlingShoot.hpp"

namespace curling {

CurlingPhaseShoot::CurlingPhaseShoot()
{
}

CurlingPhaseShoot::~CurlingPhaseShoot()
{
}

void CurlingPhaseShoot::execute(CurlingEntityCollection* collection)
{
    collection->move();
    CurlingShoot::getSingleton()->execute();
}

int CurlingPhaseShoot::isEnd(CurlingEntity* entity)
{
    if (dss::Fix32(data_ov002_02139458.speed_) != dss::Fix32(0L) != false) {
        return true;
    }
    return false;
}

}
