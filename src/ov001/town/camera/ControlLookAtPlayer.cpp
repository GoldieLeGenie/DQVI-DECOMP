#pragma thumb on
#include "ov001/town/camera/ControlLookAtPlayer.hpp"
#include "main/cmn/CommonPartyInfo.hpp"

void twn::ControlLookAtPlayer::setup(int no)
{
    no_ = no;
    lock_ = 0;
}

void twn::ControlLookAtPlayer::execute(dss::DualCamera* camera)
{
    if (lock_ != 1) {
        camera->m_camera0.setTarget(cmn::g_cmnPartyInfo.position_);
    }
}

void twn::ControlLookAtPlayer::cleanup()
{
    no_ = -1;
}
