#include "main/leveldata/JobCommentMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::JobCommentMessage::filename_ = "data/leveldata/dq6ds_job_comment_message.dat";
ExcelBinaryData dq6::level::JobCommentMessage::binary_;
void* dq6::level::JobCommentMessage::addr_;
dss::File::LoadSwitch dq6::level::JobCommentMessage::loadSwitch_;
char dq6::level::JobCommentMessage::dataRegion[64];

THUMB void dq6::level::JobCommentMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(140);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::JobCommentMessage::cleanup()
{
}
