#include "ov000/btl/BattleActorSound.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/util/PartUtility.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline status::CharacterStatus* status::UseActionParam::getActorCharacterStatus() { return actorCharacterStatus_; }
inline status::CharacterStatus* status::UseActionParam::getTargetCharacterStatus(int index) { return targetCharacterStatus_[index]; }
inline int status::UseActionParam::getActionIndex() { return actionIndex_; }
inline char dq6::level::ActionParam::getYaiba() { return byte_48 & 0x1; }

THUMB void btl::BattleActorSound::playActionStartSound(status::UseActionParam& useActionParam)
{
    if (useActionParam.actorCharacterStatus_->haveStatusInfo_.isActionDisable()) {
        return;
    }
    if ((utl::PartUtility::isTownPart() || utl::PartUtility::isFieldPart()) && useActionParam.actorCharacterStatus_->haveStatusInfo_.isMagicDisable()) {
        return;
    }
    if (useActionParam.unknown650_ == 0) {
        return;
    }
    switch (useActionParam.actionIndex_) {
    case 0x84:
    case 0x86:
    case 0xDD:
    case 0x104:
    case 0x1B9:
        if (useActionParam.actorCharacterStatus_->haveStatusInfo_.isActionAnimationDisable()) {
            return;
        }
        break;
    }
    switch (dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->startSE) {
    case 0:
        break;
    case 2:
        if (useActionParam.actorCharacterStatus_->characterType_ == MONSTER) {
            SoundManager::playSe(0x191, 0);
        } else if (!useActionParam.actorCharacterStatus_->haveStatusInfo_.isNoExecMessage()) {
            SoundManager::playSe(0x190, 0);
        }
        break;
    case 1:
        SoundManager::playSe(0x132, 0);
        break;
    default:
        if (useActionParam.actorCharacterStatus_->characterType_ == MONSTER) {
            if (useActionParam.actionIndex_ == 0x49 || useActionParam.actionIndex_ == 0x4A) {
                break;
            }
            if (dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->effectEnemy == 0) {
                SoundManager::playSe(dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->startSE, 0);
            }
        } else {
            if (dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->effectFriend == 0) {
                SoundManager::playSe(dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->startSE, 0);
            }
        }
        break;
    }
}

THUMB void btl::BattleActorSound::playActionResultSound(status::UseActionParam& useActionParam, int currentTarget)
{
    status::CharacterStatus* actor = useActionParam.getActorCharacterStatus();
    status::CharacterStatus* target = useActionParam.targetCharacterStatus_[currentTarget];
    int actionIndex = useActionParam.getActionIndex();
    if (actor->haveStatusInfo_.isActionDisable() && actionIndex != 0x215 && actionIndex != 0x20b) {
        return;
    }
    if (useActionParam.unknown650_ == 0) {
        return;
    }
    switch (dq6::level::ActionParam::getRecord(actionIndex)->typeID) {
    case 1: {
        if (target->haveStatusInfo_.isImmidiateDeath()) {
            SoundManager::playSe(0x192, 0);
            return;
        }
        bool flag = false;
        if ((useActionParam.actionIndex_ == 0x17 || useActionParam.actionIndex_ == 0x1f0) && target->haveStatusInfo_.effectValue_ == 0 && useActionParam.targetResult_[currentTarget]) {
            flag = true;
        }
        if (actor->haveStatusInfo_.isActionDestroy()) {
            SoundManager::playSe(0x13c, 0);
            return;
        }
        if (actor->haveStatusInfo_.isParadhinImmidiateDeath()) {
            SoundManager::playSe(0x197, 0);
            return;
        }
        if (target->haveStatusInfo_.effectValue_ > 0 || flag) {
            if (useActionParam.unknown650_ != 0) {
                if (actor->haveStatusInfo_.isMahokantaDeath()) {
                    break;
                }
                if (target->characterType_ == PLAYER) {
                    SoundManager::playSe(0x193, 0);
                } else {
                    SoundManager::playSe(0x192, 0);
                }
                return;
            }
        } else if (dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->getYaiba()) {
            if (actor->characterType_ == MONSTER) {
                if (!useActionParam.targetResult_[currentTarget]) {
                    SoundManager::playSe(0x194, 0);
                }
            } else {
                if (!useActionParam.targetResult_[currentTarget]) {
                    SoundManager::playSe(0x195, 0);
                }
            }
            break;
        }
        if (target->haveStatusInfo_.isTargetJouk()) {
            if (actor->characterType_ == MONSTER) {
                SoundManager::playSe(0x194, 0);
            } else {
                SoundManager::playSe(0x195, 0);
            }
        }
        return;
    }
    default:
        switch (useActionParam.actionIndex_) {
        case 0x3b:
        case 0x3c:
        case 0x125:
        case 0x129:
        case 0x12a:
        case 0x12b:
        case 0x1c0:
            if (!useActionParam.targetResult_[currentTarget]) {
                return;
            }
            break;
        case 0x1f2:
        case 0x1f4:
            if (target->characterType_ == MONSTER) {
                return;
            }
            break;
        case 0x1ab:
            if (target->characterType_ == PLAYER && useActionParam.getTargetCharacterStatus(currentTarget)->haveStatusInfo_.isMegazaruRebirth()) {
                SoundManager::playSe(0x229, 0);
            }
            return;
        case 0x1aa:
            if (actor->characterType_ == MONSTER) {
                return;
            }
            if (actor->characterType_ == PLAYER) {
                if (useActionParam.getTargetCharacterStatus(currentTarget)->haveStatusInfo_.isMegazaruRebirth()) {
                    SoundManager::playSe(0x229, 0);
                } else {
                    SoundManager::playSe(0x1f5, 0);
                }
            }
            return;
        case 0x3a:
        case 0x58:
        case 0x1f1:
            if (actor->characterType_ == PLAYER) {
                if (useActionParam.getTargetCharacterStatus(currentTarget)->haveStatusInfo_.isMegazaruRebirth()) {
                    SoundManager::playSe(0x229, 0);
                } else {
                    SoundManager::playSe(0x1f5, 0);
                }
            }
            return;
        case 0x19f:
            if (target->characterType_ == MONSTER) {
                SoundManager::playSe(0x198, 0);
            }
            return;
        case 0x27:
        case 0x3f:
            if (currentTarget != 0) {
                return;
            }
            break;
        case 0x207:
            SoundManager::playSe(dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->actionSE, 0);
            return;
        case 0xb3:
            return;
        }
        dq6::level::ActionParam* record = dq6::level::ActionParam::getRecord(useActionParam.actionIndex_);
        if (record->typeID == 2 || record->typeID == 4) {
            if (target->characterType_ == MONSTER) {
                if (record->monsterSuccess != record->monsterFailed && !useActionParam.targetResult_[currentTarget]) {
                    return;
                }
            } else {
                if (record->playerSuccess != record->playerFailed && !useActionParam.targetResult_[currentTarget]) {
                    return;
                }
            }
        }
        if (target->haveStatusInfo_.isTargetJouk()) {
            if (actor->characterType_ == MONSTER) {
                SoundManager::playSe(0x194, 0);
            } else {
                SoundManager::playSe(0x195, 0);
            }
            return;
        }
        if ((dq6::level::ActionParam::getRecord(actionIndex)->typeID == 0x37 || dq6::level::ActionParam::getRecord(actionIndex)->typeID == 0x38) && !useActionParam.targetResult_[currentTarget]) {
            return;
        }
        if (actor->characterType_ == PLAYER) {
            if (dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->effectFriend == 0) {
                int se = dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->actionSE;
                if ((utl::PartUtility::isTownPart() || utl::PartUtility::isFieldPart()) && !useActionParam.targetResult_[currentTarget]) {
                    return;
                }
                if (se) {
                    SoundManager::playSe(se, 0);
                }
            }
        } else {
            if (useActionParam.actionIndex_ == 0x4b) {
                return;
            }
            if (dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->effectEnemy == 0) {
                int se = dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->actionSE;
                if (se) {
                    SoundManager::playSe(se, 0);
                }
            }
        }
    }
}

THUMB void btl::BattleActorSound::playCriticalSound(status::UseActionParam& useActionParam)
{
    if (useActionParam.getActorCharacterStatus()->haveStatusInfo_.isActionDisable()) {
        return;
    }
    status::CharacterStatus* actor = useActionParam.getActorCharacterStatus();
    if (actor == NULL) {
        return;
    }
    if (actor->haveStatusInfo_.isSoundKaishin()) {
        SoundManager::playSe(0x197, 0);
    } else if (actor->haveStatusInfo_.isSoundTsukon()) {
        if (useActionParam.getActorCharacterStatus()->characterType_ == PLAYER) {
            SoundManager::playSe(0x197, 0);
        } else {
            SoundManager::playSe(0x196, 0);
        }
    }
}
