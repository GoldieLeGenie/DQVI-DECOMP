#include "ov004/fld/FieldCharacterManager.hpp"
#include "main/leveldata/CharaData.hpp"
#include "main/leveldata/LevelDataUtility.hpp"

#pragma thumb on

inline dq6::level::CharaData* dq6::level::CharaData::getRecord(int index)
{
    return (CharaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

fld::FieldCharacterManager::FieldCharacterManager()
{
}

fld::FieldCharacterManager* fld::FieldCharacterManager::getSingleton()
{
    static FieldCharacterManager fieldCharacterManager;
    return &fieldCharacterManager;
}

fld::FieldCharacterManager::~FieldCharacterManager()
{
}

void fld::FieldCharacterManager::initialize()
{
    storage_.initialize();
}

void fld::FieldCharacterManager::terminate()
{
    for (int i = 0; i < 4; i++) {
        if (character_[i] != 0) {
            cleanup(i);
        }
    }
    storage_.terminate();
}

void fld::FieldCharacterManager::execute()
{
    for (int i = 0; i < 4; i++) {
        if (character_[i] != 0) {
            character_[i]->execute();
        }
    }
}

int fld::FieldCharacterManager::setup(FIELD_CHARACTER& chara)
{
    int ctrl = -1;
    int dataIndex = dq6::level::g_LevelDataUtility.getCharaParamIndex(chara.charaIndex);
    for (int i = 0; i < 4; i++) {
        if (character_[i] == 0) {
            character_[i] = storage_.getContainer((char)((dq6::level::CharaData::getRecord(dataIndex)->voiceFlag & 0x18) >> 3));
            character_[i]->dataIndex_ = dataIndex;
            character_[i]->setup(chara);
            character_[i]->containerType_ = (char)((dq6::level::CharaData::getRecord(dataIndex)->voiceFlag & 0x18) >> 3);
            character_[i]->chara_.ctrlNo = i;
            ctrl = i;
            break;
        }
    }
    count_++;
    return ctrl;
}

void fld::FieldCharacterManager::draw()
{
    for (int i = 0; i < 4; i++) {
        if (character_[i] != 0) {
            character_[i]->draw();
        }
    }
}

void fld::FieldCharacterManager::cleanup(int ctrl)
{
    count_--;
    storage_.restoreContainer(character_[ctrl]->containerType_);
    character_[ctrl]->cleanup();
    character_[ctrl]->chara_.enable = 0;
    character_[ctrl] = 0;
}

void fld::FieldCharacterManager::setPosition(int ctrl, dss::Fix32Vector3& pos)
{
    character_[ctrl]->setPosition(pos);
}

dss::Fix32Vector3& fld::FieldCharacterManager::getPosition(int ctrl)
{
    return character_[ctrl]->chara_.position;
}

void fld::FieldCharacterManager::setDir(int ctrl, int dir)
{
    character_[ctrl]->setDir(dir);
}

void fld::FieldCharacterManager::setSimpleMove(int ctrl, dss::Fix32Vector3& pos, int frame)
{
    character_[ctrl]->setSimpleMove(pos, frame);
}

int fld::FieldCharacterManager::isSimpleMoveEnd(int ctrl)
{
    return character_[ctrl]->isSimpleMoveEnd();
}

fld::FieldCharacterStorage::FieldCharacterStorage()
{
}

fld::FieldCharacterStorage::~FieldCharacterStorage()
{
}

void fld::FieldCharacterStorage::initialize()
{
    count_ = 0;
}

void fld::FieldCharacterStorage::terminate()
{
}

fld::FieldCharacterBase* fld::FieldCharacterStorage::getContainer(int type)
{
    if (type == TYPE_DRAW) {
        count_++;
        for (int i = 0; i < 4; i++) {
            if (draw_[i].chara_.enable == 0) {
                return &draw_[i];
            }
        }
    }
    return 0;
}

void fld::FieldCharacterStorage::restoreContainer(int type)
{
    if (type == TYPE_DRAW) {
        count_--;
    }
}
