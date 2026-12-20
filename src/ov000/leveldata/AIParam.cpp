#include "ov000/leveldata/AIParam.hpp"
#include "main/leveldata/LevelData.hpp"
#include "main/leveldata/LevelDataUtility.hpp"

#pragma thumb on

const char* dq6::level::AIParam::filename_ = "data/leveldata/dq6ds_ai.dat";

inline dq6::level::AIParam* dq6::level::AIParam::getRecord(int index)
{
    return (AIParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int ExcelBinaryData::getRecordCount() { return record_; }
inline unsigned int dq6::level::AIParam::getArraySize() { return binary_.getRecordCount(); }

// DQ VI: index of the AI record of an id (0 when there is none)
int dq6::level::LevelDataUtility::getAIParamIndex(int id)
{
    for (int i = 0; i < AIParam::getArraySize(); i++) {
        if (id == AIParam::getRecord(i)->id) {
            return i;
        }
    }
    return 0;
}


void* dq6::level::AIParam::addr_;
dss::File::LoadSwitch dq6::level::AIParam::loadSwitch_;
ExcelBinaryData dq6::level::AIParam::binary_;
char dq6::level::AIParam::container_[0xb70];

void dq6::level::AIParam::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(0xe);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = container_;
    binary_.setup(sizeof(container_));
    getRecord(0);
}

void dq6::level::AIParam::cleanup()
{
}
