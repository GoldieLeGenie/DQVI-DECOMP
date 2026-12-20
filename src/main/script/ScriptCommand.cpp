#include "main/script/ScriptCommand.hpp"
#include "main/script/ScriptBaseCommand.hpp"
#include "main/script/CmdPlayScreenEffect.hpp"
#include "main/script/CmdSetMermaidCharacter.hpp"
#include "main/script/ScriptCommandCommon.hpp"
#include "main/script/ScriptBattleCommand.hpp"
#include "main/script/ScriptMessageCommand.hpp"
#include "main/script/ScriptSoundCommand.hpp"
#include "ov001/script/ScriptCharaCommand.hpp"
#include "ov001/script/ScriptCommandTown.hpp"
#include "ov001/script/ScriptContestCommand.hpp"
#include "ov001/script/ScriptEffectCommandTown.hpp"
#include "ov001/script/ScriptMapCommand.hpp"
#include "ov001/script/ScriptMessageCommandTown.hpp"
#include "ov001/script/ScriptSurechigaiCommand.hpp"
#include "ov001/script/ScriptPlayerCommandTown.hpp"
#include "ov004/script/ScriptCharacterCommandField.hpp"
#include "ov004/script/ScriptCommandField.hpp"
#include "ov004/script/CmdFieldEffect.hpp"

// DQ VI: the command table of the script engine. Commands that are not decompiled yet keep their address names.

bool cmdGetFlag(void* param);
bool cmdSetFlag(void* param);
bool cmdSetup(void* param);
bool cmdPlayerLock(void* param);
bool cmdSetCharacterPosition(void* param);
bool cmdSetTimezone(void* param);
bool cmd_set_wait_counter(void* param);
bool isWaitCounter();
bool waitOperation();
bool cmd_set_chapter(void* param);
bool cmd_is_load_init(void* param);
bool cmd_save_last_party();
bool cmd_set_random2(void* param);
bool cmd_set_day_count(void* param);
bool cmd_set_forward_counter(void* param);
bool isDayCount(void* param);
bool cmd_check_event_magic(void* param);
bool cmdExecRuraLink();
bool cmd_check_event_item2(void* param);
bool cmdCheckUseEventItem(void* param);
bool cmd_start_opening(void* param);
bool cmd_the_end();
bool cmd_check_the_end();
bool cmd_check_endroll();
bool cmdSetRulaLook(void* param);
bool cmd_set_basha_go_into(void* param);
bool cmdSetShopList(void* param);
bool cmd_set_lura_message(void* param);
bool cmdSetMagicMove(void* param);
bool cmdChangeShopChapter(void* param);
bool cmdIsTimezone(void* param);
bool cmdGetBattleTransition(void* param);
bool cmdBattleSystemLock(void* param);
bool cmdBattlePartyAdd(void* param);
bool cmdBattlePartyReorder(void* param);
bool cmdBattleEnd(void* param);
bool cmdIsBattleUseItem(void* param);
bool cmdBattleEffect(void* param);
bool cmdSetBattleNpcMonsterIndex(void* param);
bool cmdSetBattleMonsterIndex(void* param);
bool cmdSetBattleMonsterAnimationIndex(void* param);
bool cmdSetBattleMonsterLoopAnimationIndex(void* param);
bool cmdSetDisableEscape(void* param);
bool cmdSetEventMessage(void* param);
bool cmdIsBossDeath(void* param);
bool cmdBattleChangeBgm(void* param);
bool cmdSetBattleHistory(void* param);
bool cmdChangeBattleMonster(void* param);
bool cmdBattleWin();
bool cmd_is_character_direction(void* param);
bool cmdCharcter3DRotate(void* param);
bool cmd_set_sleep_near(void* param);
bool cmd_chara_alpha(void* param);
bool cmdSetItem(void* param);
bool cmdSetGold(void* param);
bool cmdSetCoin(void* param);
bool cmdCheckMoney(void* param);
bool cmd_check_player_item(void* param);
bool cmd_is_procure_item(void* param);
bool cmd_is_party_item(void* param);
bool cmd_is_not_party_item(void* param);
bool cmdIsPutinMonsterJisan(void* param);
bool cmdIsPlayerItem(void* param);
bool cmdIsNotPlayerItem(void* param);
bool cmdSetSackItem(void* param);
bool cmdPlayerItemIntoFukuro(void* param);
bool cmd_is_party_top(void* param);
bool cmd_is_not_party_top(void* param);
bool cmd_set_player_hp_mp(void* param);
bool cmd_set_player_magic(void* param);
bool cmd_set_player_equip(void* param);
bool cmdSetPlayerParam(void* param);
bool cmdSetPlayerCondition(void* param);
bool cmd_is_party_head_count(void* param);
bool cmd_is_not_party_head_count(void* param);
bool cmdSetPlayerAzuke(void* param);
bool cmdCheckPlayerHpMp(void* param);
bool cmdSetPartyTotalRecovery(void* param);
bool cmdIsPartyMember(void* param);
bool cmdIsPlayerStatusDead(void* param);
bool cmdIsPlayerName(void* param);
bool cmd_set_player_recovery(void* param);
bool cmd_is_open_door(void* param);
bool cmdSetOverviewPosition(void* param);
bool cmdSetOverviewChurchPosition(void* param);
bool cmd_map_change_timezone(void* param);
bool cmd_camera_clip_distance(void* param);
bool cmd_camera_near(void* param);
bool cmd_map_camera_default_angle(void* param);
bool cmd_set_camera_limit(void* param);
bool cmd_map_black();
bool cmd_map_animation(void* param);
bool cmd_map_effect_sepia();
bool cmdSetFadeDisable();
bool cmd_floor_change(void* param);
bool cmd_floor_exit(void* param);
bool cmd_set_map_link_on_off(void* param);
bool cmd_change_map_link(void* param);
bool cmd_set_town_to_field_link(void* param);
bool cmn_set_field_to_town_link(void* param);
bool cmd_map_link_field_direct(void* param);
bool cmd_field_erase_symbol(void* param);
bool cmd_is_doorway(void* param);
bool cmd_floor_change_ending(void* param);
bool cmdSetPartyDirectionByPlayerNo(void* param);
bool cmd_is_player_direction(void* param);
bool cmd_field_trriger(void* param);
bool cmd_isMonster(void* param);
bool cmd_check_inn_count(void* param);
bool cmdCheckAllPlayerCount();
bool cmdSetPlayerPosAtMapObj(void* param);
bool cmdSetReturnChurch(void* param);
bool cmd_set_party_call_carriage();
bool cmdIsPartyOrder2(void* param);
bool cmdIsPartyOrder(void* param);
bool cmd_is_party_all(void* param);
bool cmd_is_not_party_all(void* param);
bool cmd_set_party_reserve_order();
bool cmdSetHeadChara(void* param);
bool cmdCoercionSort(void* param);
bool cmdReturnInCarriage(void* param);
bool cmdSortPartyKind(void* param);
bool cmdCharacterSetPartyJoin(void* param);
bool cmdCharacterSetPartyQuit(void* param);
bool cmdPartyJoin(void* param);
bool cmd_set_player_in_carriage(void* param);
bool cmdSetPartyJoinCarriage();
bool cmdSetPartyQuitToAzuke(void* param);
bool cmd_set_player_ride_on(void* param);
bool cmdSetVehicle(void* param);
bool cmd_party_display(void* param);
bool cmd_party_redisplay();
bool cmdChangePlayerDraw(void* param);
bool cmd_set_player_shadow_field(void* param);
bool cmd_set_player_shadow_town(void* param);
bool cmd_party_copy_character(void* param);
bool cmdCheckEquipment(void* param);
bool cmdSetOpenMenuFlag(void* param);
bool cmdSubGoldInn(void* param);
bool cmdChangeDirectionToSecondpc();
bool cmdChangeTranslucencePc(void* param);
bool cmdPlayerDemolition(void* param);
bool cmdCheckInnGold(void* param);
bool cmdCheckItemUser(void* param);
bool cmdSetPlayerParamLineNumber(void* param);
bool cmdIsUseEventItem(void* param);
bool cmdCheckJobLevel(void* param);
bool cmdSetBattleSlime(void* param);
bool cmdSetGetOn(void* param);
bool cmd_maplink_field_vehicle();
bool cmdIsPlayerLevel(void* param);
bool cmd_set_field_to_field_link(void* param);
bool cmdSetInactiveStatus(void* param);
bool cmdSavePartyArray(void* param);
bool cmdSetPartyKindCure(void* param);
bool cmdIsNewChampPc(void* param);
bool cmdMapPointEnable(void* param);

// the command objects of the units that are not decompiled yet
struct ExternScriptCommand : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

extern ExternScriptCommand g_GameWait,
    gCmd_key_wait_typeB,
    gCmdMiniGame,
    gCmd_set_camera_target_chara_frame,
    g_CmdRiseupPlayerEquip,
    gCmdGetItemWithMessage,
    gCmdFieldmapCameraGaze,
    gCmdFieldmapCameraPosition,
    gCmdSetEventCamera,
    gCmdPlayEventCameraEnd,
    gCmdPlayEventCameraFrame;

bool cmdCameraActionSet(void* param);
bool cmdSetEventEffectCamera();
bool cmdIsMapEventCameraRun(void* param);
bool cmdMapEventCameraRun(void* param);
bool cmdBattleCameraAnimeForTown(void* param);

extern "C" {
}

inline int CommandParameter::getCommandIndex()
{
    return command_;
}

inline bool CommandParameter::isTypeB()
{
    return flag_ & FLAG_TYPE_B;
}

inline void CommandParameter::setTerminated()
{
    flag_ |= FLAG_TERMINATED;
}

inline bool CommandParameter::isTerminated()
{
    return flag_ & FLAG_TERMINATED;
}

inline char* CommandParameter::getParam()
{
    return param_;
}

THUMB bool CommandFunction(void* cmdParam)
{
    bool ret = true;
    CommandParameter* param = (CommandParameter*)cmdParam;
    switch (param->getCommandIndex()) {
    case 0:
        checkCommandType(param);
        break;
    case 1:
        checkCommandType(param);
        break;
    case 2:
        checkCommandType(param);
        break;
    case 3:
        if (checkCommandType(param)) {
            ret = cmdGetFlag(param->getParam());
        }
        break;
    case 4:
        if (checkCommandType(param)) {
            ret = cmdSetFlag(param->getParam());
        }
        break;
    case 5:
        if (checkCommandType(param)) {
            ret = cmdSetup(param->getParam());
        }
        break;
    case 6:
        if (checkCommandType(param)) {
            ret = cmdPlayerLock(param->getParam());
        }
        break;
    case 18:
        if (checkCommandType(param)) {
            ret = cmd_is_talked_at_shop(param->getParam());
        }
        break;
    case 19:
        if (checkCommandType(param)) {
            ret = Cmd_chara_start_action(param->getParam());
        }
        break;
    case 23:
        if (checkCommandType(param)) {
            ret = cmd_character_swing_round(param->getParam());
        }
        break;
    case 24:
        if (checkCommandType(param)) {
            ret = cmdSetCharacterPosition(param->getParam());
        }
        break;
    case 25:
        if (checkCommandType(param)) {
            ret = cmdSetCharacterDirection(param->getParam());
        }
        break;
    case 27:
        if (checkCommandType(param)) {
            ret = cmdSetCharacterAction(param->getParam());
        }
        break;
    case 28:
        if (checkCommandType(param)) {
            ret = cmdCharacterMoveRoam(param->getParam());
        }
        break;
    case 29:
        if (checkCommandType(param)) {
            ret = cmd_character_set_coll_stage(param->getParam());
        }
        break;
    case 30:
        if (checkCommandType(param)) {
            ret = cmdSetTimezone(param->getParam());
        }
        break;
    case 31:
        if (checkCommandType(param)) {
            ret = cmd_set_wait_counter(param->getParam());
        }
        break;
    case 32:
        if (checkCommandType(param)) {
            ret = isWaitCounter();
        }
        break;
    case 33:
        if (checkCommandType(param)) {
            ret = waitOperation();
        }
        break;
    case 35:
        if (checkCommandType(param)) {
            ret = cmd_set_chapter(param->getParam());
        }
        break;
    case 36:
        if (checkCommandType(param)) {
            ret = cmd_is_load_init(param->getParam());
        }
        break;
    case 37:
        if (checkCommandType(param)) {
            ret = cmd_save_last_party();
        }
        break;
    case 38:
        if (checkCommandType(param)) {
            ret = cmd_set_random2(param->getParam());
        }
        break;
    case 39:
        if (checkCommandType(param)) {
            ret = cmd_set_day_count(param->getParam());
        }
        break;
    case 40:
        if (checkCommandType(param)) {
            ret = cmd_set_forward_counter(param->getParam());
        }
        break;
    case 41:
        if (checkCommandType(param)) {
            ret = isDayCount(param->getParam());
        }
        break;
    case 42:
        if (checkCommandType(param)) {
            ret = cmd_check_event_magic(param->getParam());
        }
        break;
    case 43:
        if (checkCommandType(param)) {
            ret = cmdExecRuraLink();
        }
        break;
    case 44:
        if (checkCommandType(param)) {
            ret = cmd_check_event_item2(param->getParam());
        }
        break;
    case 45:
        if (checkCommandType(param)) {
            ret = cmdCheckUseEventItem(param->getParam());
        }
        break;
    case 46:
        if (checkCommandType(param)) {
            ret = cmd_start_opening(param->getParam());
        }
        break;
    case 47:
        if (checkCommandType(param)) {
            ret = cmd_the_end();
        }
        break;
    case 48:
        if (checkCommandType(param)) {
            ret = cmd_check_the_end();
        }
        break;
    case 49:
        if (checkCommandType(param)) {
            ret = cmd_check_endroll();
        }
        break;
    case 50:
        if (checkCommandType(param)) {
            ret = cmd_not_use_load_message();
        }
        break;
    case 52:
        if (checkCommandType(param)) {
            ret = cmd_set_message_sound(param->getParam());
        }
        break;
    case 59:
        if (checkCommandType(param)) {
            ret = cmd_set_macro_actor();
        }
        break;
    case 60:
        if (checkCommandType(param)) {
            ret = cmd_set_macro_target();
        }
        break;
    case 61:
        if (checkCommandType(param)) {
            ret = cmd_set_macro_target_index(param->getParam());
        }
        break;
    case 62:
        if (checkCommandType(param)) {
            ret = cmd_set_macro_i_name(param->getParam());
        }
        break;
    case 63:
        if (checkCommandType(param)) {
            ret = cmdSetMacroMName(param->getParam());
        }
        break;
    case 64:
        if (checkCommandType(param)) {
            ret = cmdSetMacroSpell(param->getParam());
        }
        break;
    case 65:
        if (checkCommandType(param)) {
            ret = cmdSetMacroTargetWithDeath(param->getParam());
        }
        break;
    case 68:
        if (checkCommandType(param)) {
            ret = cmd_set_se(param->getParam());
        }
        break;
    case 69:
        if (checkCommandType(param)) {
            ret = cmd_cut_se(param->getParam());
        }
        break;
    case 70:
        if (checkCommandType(param)) {
            ret = cmd_set_music(param->getParam());
        }
        break;
    case 71:
        if (checkCommandType(param)) {
            ret = cmd_music_pause(param->getParam());
        }
        break;
    case 73:
        if (checkCommandType(param)) {
            ret = cmd_not_play_normal_sound();
        }
        break;
    case 75:
        if (checkCommandType(param)) {
            ret = cmd_play_music_now_map();
        }
        break;
    case 77:
        if (checkCommandType(param)) {
            ret = cmd_set_sound_in_setup(param->getParam());
        }
        break;
    case 78:
        if (checkCommandType(param)) {
            ret = cmdSetSe2(param->getParam());
        }
        break;
    case 79:
        if (checkCommandType(param)) {
            ret = cmdCutSe2(param->getParam());
        }
        break;
    case 83:
        if (checkCommandType(param)) {
            ret = cmdStartSurechigaiPart();
        }
        break;
    case 85:
        if (checkCommandType(param)) {
            ret = cmdRedrawSurechigaiTaishi();
        }
        break;
    case 86:
        if (checkCommandType(param)) {
            ret = cmdSetRulaLook(param->getParam());
        }
        break;
    case 87:
        if (checkCommandType(param)) {
            ret = cmd_set_basha_go_into(param->getParam());
        }
        break;
    case 88:
        if (checkCommandType(param)) {
            ret = cmdSetShopList(param->getParam());
        }
        break;
    case 89:
        if (checkCommandType(param)) {
            ret = cmd_set_lura_message(param->getParam());
        }
        break;
    case 90:
        if (checkCommandType(param)) {
            ret = cmdSetMagicMove(param->getParam());
        }
        break;
    case 91:
        if (checkCommandType(param)) {
            ret = cmdChangeShopChapter(param->getParam());
        }
        break;
    case 92:
        if (checkCommandType(param)) {
            ret = cmd_delete_furniture_item(param->getParam());
        }
        break;
    case 93:
        if (checkCommandType(param)) {
            ret = cmdIsTimezone(param->getParam());
        }
        break;
    case 94:
        if (checkCommandType(param)) {
            ret = cmd_set_encount_disable(param->getParam());
        }
        break;
    case 95:
        if (checkCommandType(param)) {
            ret = cmd_set_encount_stage_disable(param->getParam());
        }
        break;
    case 96:
        if (checkCommandType(param)) {
            ret = cmdEncount(param->getParam());
        }
        break;
    case 97:
        if (checkCommandType(param)) {
            ret = cmd_encount_set_flag(param->getParam());
        }
        break;
    case 98:
        if (checkCommandType(param)) {
            ret = cmd_battle_end_flag_set(param->getParam());
        }
        break;
    case 99:
        if (checkCommandType(param)) {
            ret = cmd_disable_demolition();
        }
        break;
    case 100:
        if (checkCommandType(param)) {
            ret = cmd_is_battle_turn(param->getParam());
        }
        break;
    case 101:
        if (checkCommandType(param)) {
            ret = cmdGetBattleTransition(param->getParam());
        }
        break;
    case 102:
        if (checkCommandType(param)) {
            ret = cmdBattleSystemLock(param->getParam());
        }
        break;
    case 103:
        if (checkCommandType(param)) {
            ret = cmdBattlePartyAdd(param->getParam());
        }
        break;
    case 104:
        if (checkCommandType(param)) {
            ret = cmdBattlePartyReorder(param->getParam());
        }
        break;
    case 105:
        if (checkCommandType(param)) {
            ret = cmdBattleEnd(param->getParam());
        }
        break;
    case 106:
        if (checkCommandType(param)) {
            ret = cmdIsBattleUseItem(param->getParam());
        }
        break;
    case 107:
        if (checkCommandType(param)) {
            ret = cmdBattleEffect(param->getParam());
        }
        break;
    case 108:
        if (checkCommandType(param)) {
            ret = cmdSetBattleNpcMonsterIndex(param->getParam());
        }
        break;
    case 109:
        if (checkCommandType(param)) {
            ret = cmdSetBattleMonsterIndex(param->getParam());
        }
        break;
    case 112:
        if (checkCommandType(param)) {
            ret = cmdSetBattleMonsterAnimationIndex(param->getParam());
        }
        break;
    case 113:
        if (checkCommandType(param)) {
            ret = cmdSetBattleMonsterLoopAnimationIndex(param->getParam());
        }
        break;
    case 114:
        if (checkCommandType(param)) {
            ret = cmdSetDisableEscape(param->getParam());
        }
        break;
    case 115:
        if (checkCommandType(param)) {
            ret = cmd_is_character_front(param->getParam());
        }
        break;
    case 116:
        if (checkCommandType(param)) {
            ret = cmd_is_trigger2_character(param->getParam());
        }
        break;
    case 117:
        if (checkCommandType(param)) {
            ret = cmd_is_trigger_distance(param->getParam());
        }
        break;
    case 118:
        if (checkCommandType(param)) {
            ret = cmd_chara_voice(param->getParam());
        }
        break;
    case 119:
        if (checkCommandType(param)) {
            ret = cmd_is_character_direction(param->getParam());
        }
        break;
    case 128:
        if (checkCommandType(param)) {
            ret = cmdCharcter3DRotate(param->getParam());
        }
        break;
    case 129:
        if (checkCommandType(param)) {
            ret = cmd_set_chara_coll(param->getParam());
        }
        break;
    case 132:
        if (checkCommandType(param)) {
            ret = cmdCharacterActionDisplay(param->getParam());
        }
        break;
    case 133:
        if (checkCommandType(param)) {
            ret = cmdSetCharacterCollision(param->getParam());
        }
        break;
    case 134:
        if (checkCommandType(param)) {
            ret = cmd_set_sleep_near(param->getParam());
        }
        break;
    case 135:
        if (checkCommandType(param)) {
            ret = cmd_character_move_random(param->getParam());
        }
        break;
    case 136:
        if (checkCommandType(param)) {
            ret = cmd_character_move_passive();
        }
        break;
    case 138:
        if (checkCommandType(param)) {
            ret = cmd_set_chara_motion2(param->getParam());
        }
        break;
    case 139:
        if (checkCommandType(param)) {
            ret = cmdSetCharaPosToMapObj(param->getParam());
        }
        break;
    case 140:
        if (checkCommandType(param)) {
            ret = cmd_set_chara_synchro(param->getParam());
        }
        break;
    case 141:
        if (checkCommandType(param)) {
            ret = cmd_set_chara_mortion_lock(param->getParam());
        }
        break;
    case 143:
        if (checkCommandType(param)) {
            ret = cmd_chara_alpha(param->getParam());
        }
        break;
    case 145:
        if (checkCommandType(param)) {
            ret = cmd_character_pose_change(param->getParam());
        }
        break;
    case 147:
        if (checkCommandType(param)) {
            ret = cmd_copy_party_chara(param->getParam());
        }
        break;
    case 149:
        if (checkCommandType(param)) {
            ret = cmdSetCharacterScale(param->getParam());
        }
        break;
    case 150:
        if (checkCommandType(param)) {
            ret = cmdSetItem(param->getParam());
        }
        break;
    case 151:
        if (checkCommandType(param)) {
            ret = cmdSetGold(param->getParam());
        }
        break;
    case 152:
        if (checkCommandType(param)) {
            ret = cmdSetCoin(param->getParam());
        }
        break;
    case 153:
        if (checkCommandType(param)) {
            ret = cmdCheckMoney(param->getParam());
        }
        break;
    case 154:
        if (checkCommandType(param)) {
            ret = cmd_check_player_item(param->getParam());
        }
        break;
    case 155:
        if (checkCommandType(param)) {
            ret = cmd_is_procure_item(param->getParam());
        }
        break;
    case 156:
        if (checkCommandType(param)) {
            ret = cmd_is_party_item(param->getParam());
        }
        break;
    case 157:
        if (checkCommandType(param)) {
            ret = cmd_is_not_party_item(param->getParam());
        }
        break;
    case 158:
        if (checkCommandType(param)) {
            ret = cmdIsPutinMonsterJisan(param->getParam());
        }
        break;
    case 159:
        if (checkCommandType(param)) {
            ret = cmdIsPlayerItem(param->getParam());
        }
        break;
    case 160:
        if (checkCommandType(param)) {
            ret = cmdIsNotPlayerItem(param->getParam());
        }
        break;
    case 161:
        if (checkCommandType(param)) {
            ret = cmdSetSackItem(param->getParam());
        }
        break;
    case 162:
        if (checkCommandType(param)) {
            ret = cmdPlayerItemIntoFukuro(param->getParam());
        }
        break;
    case 163:
        if (checkCommandType(param)) {
            ret = cmd_check_smallmedal();
        }
        break;
    case 164:
        if (checkCommandType(param)) {
            ret = cmd_is_party_top(param->getParam());
        }
        break;
    case 165:
        if (checkCommandType(param)) {
            ret = cmd_is_not_party_top(param->getParam());
        }
        break;
    case 166:
        if (checkCommandType(param)) {
            ret = cmd_set_player_hp_mp(param->getParam());
        }
        break;
    case 167:
        if (checkCommandType(param)) {
            ret = cmd_set_player_magic(param->getParam());
        }
        break;
    case 168:
        if (checkCommandType(param)) {
            ret = cmd_set_player_equip(param->getParam());
        }
        break;
    case 169:
        if (checkCommandType(param)) {
            ret = cmdSetPlayerParam(param->getParam());
        }
        break;
    case 170:
        if (checkCommandType(param)) {
            ret = cmdSetPlayerCondition(param->getParam());
        }
        break;
    case 171:
        if (checkCommandType(param)) {
            ret = cmd_is_party_head_count(param->getParam());
        }
        break;
    case 172:
        if (checkCommandType(param)) {
            ret = cmd_is_not_party_head_count(param->getParam());
        }
        break;
    case 173:
        if (checkCommandType(param)) {
            ret = cmdSetPlayerAzuke(param->getParam());
        }
        break;
    case 174:
        if (checkCommandType(param)) {
            ret = cmdCheckPlayerHpMp(param->getParam());
        }
        break;
    case 175:
        if (checkCommandType(param)) {
            ret = cmdSetPartyTotalRecovery(param->getParam());
        }
        break;
    case 176:
        if (checkCommandType(param)) {
            ret = cmdIsPartyMember(param->getParam());
        }
        break;
    case 177:
        if (checkCommandType(param)) {
            ret = cmdIsPlayerStatusDead(param->getParam());
        }
        break;
    case 178:
        if (checkCommandType(param)) {
            ret = cmdIsPlayerName(param->getParam());
        }
        break;
    case 179:
        if (checkCommandType(param)) {
            ret = cmd_set_player_recovery(param->getParam());
        }
        break;
    case 180:
        if (checkCommandType(param)) {
            ret = cmdMapAnimationA(param->getParam());
        }
        break;
    case 182:
        if (checkCommandType(param)) {
            ret = cmdFurnitureFadeout(param->getParam());
        }
        break;
    case 183:
        if (checkCommandType(param)) {
            ret = cmdSetMapCollision(param->getParam());
        }
        break;
    case 186:
        if (checkCommandType(param)) {
            ret = cmdFurnitureMoveRequest(param->getParam());
        }
        break;
    case 187:
        if (checkCommandType(param)) {
            ret = cmdSetFurniturePosition(param->getParam());
        }
        break;
    case 188:
        if (checkCommandType(param)) {
            ret = cmdSetFloorMapObject(param->getParam());
        }
        break;
    case 189:
        if (checkCommandType(param)) {
            ret = cmdIsMapTreasure(param->getParam());
        }
        break;
    case 193:
        if (checkCommandType(param)) {
            ret = cmd_set_furniture_gaze(param->getParam());
        }
        break;
    case 194:
        if (checkCommandType(param)) {
            ret = cmdFurnitureCollMove(param->getParam());
        }
        break;
    case 195:
        if (checkCommandType(param)) {
            ret = cmdDelScriptMapObject(param->getParam());
        }
        break;
    case 198:
        if (checkCommandType(param)) {
            ret = cmd_setup_gimmick_move(param->getParam());
        }
        break;
    case 199:
        if (checkCommandType(param)) {
            ret = cmdSetEventDoor(param->getParam());
        }
        break;
    case 201:
        if (checkCommandType(param)) {
            ret = cmd_is_open_door(param->getParam());
        }
        break;
    case 202:
        if (checkCommandType(param)) {
            ret = cmdSetRockRelocation(param->getParam());
        }
        break;
    case 203:
        if (checkCommandType(param)) {
            ret = cmdSetRockSave(param->getParam());
        }
        break;
    case 204:
        if (checkCommandType(param)) {
            ret = cmd_set_door_close();
        }
        break;
    case 205:
        if (checkCommandType(param)) {
            ret = cmdCheckHitMapUid(param->getParam());
        }
        break;
    case 206:
        if (checkCommandType(param)) {
            ret = cmdSearchMapObj2(param->getParam());
        }
        break;
    case 209:
        if (checkCommandType(param)) {
            ret = cmdSetGlobalMapPosition(param->getParam());
        }
        break;
    case 210:
        if (checkCommandType(param)) {
            ret = cmdCheckSurface(param->getParam());
        }
        break;
    case 211:
        if (checkCommandType(param)) {
            ret = cmdSetSurfaceOnOff(param->getParam());
        }
        break;
    case 212:
        if (checkCommandType(param)) {
            ret = cmdSetOverviewPosition(param->getParam());
        }
        break;
    case 213:
        if (checkCommandType(param)) {
            ret = cmdSetOverviewChurchPosition(param->getParam());
        }
        break;
    case 214:
        if (checkCommandType(param)) {
            ret = cmd_map_change_timezone(param->getParam());
        }
        break;
    case 215:
        if (checkCommandType(param)) {
            ret = cmdChangeField(param->getParam());
        }
        break;
    case 217:
        if (checkCommandType(param)) {
            ret = cmd_map_shake(param->getParam());
        }
        break;
    case 222:
        if (checkCommandType(param)) {
            ret = cmn_camera_lock_pov(param->getParam());
        }
        break;
    case 224:
        if (checkCommandType(param)) {
            ret = cmd_camera_lock_target_player(param->getParam());
        }
        break;
    case 228:
        if (checkCommandType(param)) {
            ret = cmd_camera_clip_distance(param->getParam());
        }
        break;
    case 229:
        if (checkCommandType(param)) {
            ret = cmd_camera_near(param->getParam());
        }
        break;
    case 230:
        if (checkCommandType(param)) {
            ret = cmd_map_camera_default_angle(param->getParam());
        }
        break;
    case 231:
        if (checkCommandType(param)) {
            ret = cmd_set_camera_limit(param->getParam());
        }
        break;
    case 233:
        if (checkCommandType(param)) {
            ret = cmdCameraActionSet(param->getParam());
        }
        break;
    case 238:
        if (checkCommandType(param)) {
            ret = cmd_map_black();
        }
        break;
    case 239:
        if (checkCommandType(param)) {
            ret = cmd_map_animation(param->getParam());
        }
        break;
    case 243:
        if (checkCommandType(param)) {
            ret = cmd_effect_blur(param->getParam());
        }
        break;
    case 244:
        if (checkCommandType(param)) {
            ret = cmd_map_effect_sepia();
        }
        break;
    case 246:
        if (checkCommandType(param)) {
            ret = cmd_set_particle_draw(param->getParam());
        }
        break;
    case 247:
        if (checkCommandType(param)) {
            ret = cmd_set_particle_max(param->getParam());
        }
        break;
    case 248:
        if (checkCommandType(param)) {
            ret = cmdEffectModel(param->getParam());
        }
        break;
    case 250:
        if (checkCommandType(param)) {
            ret = cmdSetFadeDisable();
        }
        break;
    case 252:
        if (checkCommandType(param)) {
            ret = cmd_floor_change(param->getParam());
        }
        break;
    case 253:
        if (checkCommandType(param)) {
            ret = cmd_floor_exit(param->getParam());
        }
        break;
    case 254:
        if (checkCommandType(param)) {
            ret = cmd_set_map_link_on_off(param->getParam());
        }
        break;
    case 255:
        if (checkCommandType(param)) {
            ret = cmd_change_map_link(param->getParam());
        }
        break;
    case 256:
        if (checkCommandType(param)) {
            ret = cmd_set_town_to_field_link(param->getParam());
        }
        break;
    case 257:
        if (checkCommandType(param)) {
            ret = cmn_set_field_to_town_link(param->getParam());
        }
        break;
    case 258:
        if (checkCommandType(param)) {
            ret = cmd_map_link_field_direct(param->getParam());
        }
        break;
    case 259:
        if (checkCommandType(param)) {
            ret = cmd_field_erase_symbol(param->getParam());
        }
        break;
    case 260:
        if (checkCommandType(param)) {
            ret = cmd_is_doorway(param->getParam());
        }
        break;
    case 261:
        if (checkCommandType(param)) {
            ret = cmd_floor_change_ending(param->getParam());
        }
        break;
    case 264:
        if (checkCommandType(param)) {
            ret = cmdSetPlayerPosition(param->getParam());
        }
        break;
    case 267:
        if (checkCommandType(param)) {
            ret = cmdSetFieldPlayerPos(param->getParam());
        }
        break;
    case 270:
        if (checkCommandType(param)) {
            ret = cmdSetPlayerDirection(param->getParam());
        }
        break;
    case 272:
        if (checkCommandType(param)) {
            ret = cmdPlayerActionWriggle(param->getParam());
        }
        break;
    case 277:
        if (checkCommandType(param)) {
            ret = cmdSetPartyKeep(param->getParam());
        }
        break;
    case 279:
        if (checkCommandType(param)) {
            ret = cmdSetPartyDirectionByPlayerNo(param->getParam());
        }
        break;
    case 280:
        if (checkCommandType(param)) {
            ret = cmdFieldPartyMove2Formation(param->getParam());
        }
        break;
    case 281:
        if (checkCommandType(param)) {
            ret = cmd_is_player_direction(param->getParam());
        }
        break;
    case 282:
        if (checkCommandType(param)) {
            ret = cmd_field_trriger(param->getParam());
        }
        break;
    case 283:
        if (checkCommandType(param)) {
            ret = cmdIsTrigger2(param->getParam());
        }
        break;
    case 284:
        if (checkCommandType(param)) {
            ret = cmd_is_trigger3(param->getParam());
        }
        break;
    case 285:
        if (checkCommandType(param)) {
            ret = cmd_isMonster(param->getParam());
        }
        break;
    case 286:
        if (checkCommandType(param)) {
            ret = cmd_check_inn_count(param->getParam());
        }
        break;
    case 287:
        if (checkCommandType(param)) {
            ret = cmdCheckAllPlayerCount();
        }
        break;
    case 288:
        if (checkCommandType(param)) {
            ret = cmd_player_set_coll(param->getParam());
        }
        break;
    case 290:
        if (checkCommandType(param)) {
            ret = cmdSetCollPlayerToChara(param->getParam());
        }
        break;
    case 291:
        if (checkCommandType(param)) {
            ret = cmdSetPlayerPosAtMapObj(param->getParam());
        }
        break;
    case 292:
        if (checkCommandType(param)) {
            ret = cmdSetReturnChurch(param->getParam());
        }
        break;
    case 293:
        if (checkCommandType(param)) {
            ret = cmd_set_party_call_carriage();
        }
        break;
    case 294:
        if (checkCommandType(param)) {
            ret = cmdIsPartyOrder2(param->getParam());
        }
        break;
    case 295:
        if (checkCommandType(param)) {
            ret = cmdIsPartyOrder(param->getParam());
        }
        break;
    case 296:
        if (checkCommandType(param)) {
            ret = cmd_is_party_all(param->getParam());
        }
        break;
    case 297:
        if (checkCommandType(param)) {
            ret = cmd_is_not_party_all(param->getParam());
        }
        break;
    case 299:
        if (checkCommandType(param)) {
            ret = cmd_set_party_reserve_order();
        }
        break;
    case 300:
        if (checkCommandType(param)) {
            ret = cmdSetHeadChara(param->getParam());
        }
        break;
    case 301:
        if (checkCommandType(param)) {
            ret = cmdCoercionSort(param->getParam());
        }
        break;
    case 302:
        if (checkCommandType(param)) {
            ret = cmdReturnInCarriage(param->getParam());
        }
        break;
    case 303:
        if (checkCommandType(param)) {
            ret = cmdSortPartyKind(param->getParam());
        }
        break;
    case 304:
        if (checkCommandType(param)) {
            ret = cmdCharacterSetPartyJoin(param->getParam());
        }
        break;
    case 305:
        if (checkCommandType(param)) {
            ret = cmdCharacterSetPartyQuit(param->getParam());
        }
        break;
    case 306:
        if (checkCommandType(param)) {
            ret = cmdPartyJoin(param->getParam());
        }
        break;
    case 307:
        if (checkCommandType(param)) {
            ret = cmdCharacterPartyQuit(param->getParam());
        }
        break;
    case 308:
        if (checkCommandType(param)) {
            ret = cmd_set_player_in_carriage(param->getParam());
        }
        break;
    case 309:
        if (checkCommandType(param)) {
            ret = cmdSetPartyJoinCarriage();
        }
        break;
    case 310:
        if (checkCommandType(param)) {
            ret = cmdSetPartyQuitToAzuke(param->getParam());
        }
        break;
    case 311:
        if (checkCommandType(param)) {
            ret = cmd_set_player_ride_on(param->getParam());
        }
        break;
    case 313:
        if (checkCommandType(param)) {
            ret = cmdSetVehicle(param->getParam());
        }
        break;
    case 314:
        if (checkCommandType(param)) {
            ret = cmdSetShipInfo(param->getParam());
        }
        break;
    case 315:
        if (checkCommandType(param)) {
            ret = cmdSetIkadaArea();
        }
        break;
    case 317:
        if (checkCommandType(param)) {
            ret = cmd_party_display(param->getParam());
        }
        break;
    case 318:
        if (checkCommandType(param)) {
            ret = cmd_party_redisplay();
        }
        break;
    case 319:
        if (checkCommandType(param)) {
            ret = cmdChangePlayerDraw(param->getParam());
        }
        break;
    case 320:
        if (checkCommandType(param)) {
            ret = cmd_set_player_shadow_field(param->getParam());
        }
        break;
    case 321:
        if (checkCommandType(param)) {
            ret = cmd_set_player_shadow_town(param->getParam());
        }
        break;
    case 322:
        if (checkCommandType(param)) {
            ret = cmd_party_copy_character(param->getParam());
        }
        break;
    case 323:
        if (checkCommandType(param)) {
            ret = cmdCheckEquipment(param->getParam());
        }
        break;
    case 324:
        if (checkCommandType(param)) {
            ret = cmdSetOpenMenuFlag(param->getParam());
        }
        break;
    case 326:
        if (checkCommandType(param)) {
            ret = cmdSubGoldInn(param->getParam());
        }
        break;
    case 327:
        if (checkCommandType(param)) {
            ret = cmdChangeDirectionToSecondpc();
        }
        break;
    case 328:
        if (checkCommandType(param)) {
            ret = cmdChangeTranslucencePc(param->getParam());
        }
        break;
    case 330:
        if (checkCommandType(param)) {
            ret = cmdPlayerDemolition(param->getParam());
        }
        break;
    case 331:
        if (checkCommandType(param)) {
            ret = cmdCheckInnGold(param->getParam());
        }
        break;
    case 332:
        if (checkCommandType(param)) {
            ret = cmdCheckItemUser(param->getParam());
        }
        break;
    case 338:
        if (checkCommandType(param)) {
            ret = cmdSetFieldCharacterPosition(param->getParam());
        }
        break;
    case 340:
        if (checkCommandType(param)) {
            ret = cmdSetMirrorCharacter(param->getParam());
        }
        break;
    case 341:
        if (checkCommandType(param)) {
            ret = cmdIsInMirror(param->getParam());
        }
        break;
    case 342:
        if (checkCommandType(param)) {
            ret = cmdSetMacroMedalPrize();
        }
        break;
    case 343:
        if (checkCommandType(param)) {
            ret = cmdBtlReturnProcess(param->getParam());
        }
        break;
    case 344:
        if (checkCommandType(param)) {
            ret = cmdSetCharacterFrame(param->getParam());
        }
        break;
    case 345:
        if (checkCommandType(param)) {
            ret = cmdMoveUpdownCharacter(param->getParam());
        }
        break;
    case 346:
        if (checkCommandType(param)) {
            ret = cmdRotationCharacter(param->getParam());
        }
        break;
    case 351:
        if (checkCommandType(param)) {
            ret = cmdSetPlayerParamLineNumber(param->getParam());
        }
        break;
    case 354:
        if (checkCommandType(param)) {
            ret = cmdStopUpdownCharacter(param->getParam());
        }
        break;
    case 358:
        if (checkCommandType(param)) {
            ret = cmdCharacterBoxtest(param->getParam());
        }
        break;
    case 359:
        if (checkCommandType(param)) {
            ret = cmdSetMacroFare();
        }
        break;
    case 360:
        if (checkCommandType(param)) {
            ret = cmdIsUseEventItem(param->getParam());
        }
        break;
    case 361:
        if (checkCommandType(param)) {
            ret = cmdAddMirrorCharacter(param->getParam());
        }
        break;
    case 363:
        if (checkCommandType(param)) {
            ret = cmdSetCharacterNearDisplay(param->getParam());
        }
        break;
    case 364:
        if (checkCommandType(param)) {
            ret = cmdSetCharacterHueInit(param->getParam());
        }
        break;
    case 365:
        if (checkCommandType(param)) {
            ret = cmdSetupContestCharacter(param->getParam());
        }
        break;
    case 366:
        if (checkCommandType(param)) {
            ret = cmdChangeContestCharacter(param->getParam());
        }
        break;
    case 368:
        if (checkCommandType(param)) {
            ret = cmdCheckWinner(param->getParam());
        }
        break;
    case 369:
        if (checkCommandType(param)) {
            ret = cmdSetupAdjudicator();
        }
        break;
    case 371:
        if (checkCommandType(param)) {
            ret = cmdSetupOtherContest();
        }
        break;
    case 372:
        if (checkCommandType(param)) {
            ret = cmdGetContestPrize();
        }
        break;
    case 373:
        if (checkCommandType(param)) {
            ret = cmdSetMacroContestRank();
        }
        break;
    case 374:
        if (checkCommandType(param)) {
            ret = cmdSetMacroLimitation();
        }
        break;
    case 375:
        if (checkCommandType(param)) {
            ret = cmdSetMacroCPoints();
        }
        break;
    case 376:
        if (checkCommandType(param)) {
            ret = cmdSetMacroNumberOfWinner();
        }
        break;
    case 377:
        if (checkCommandType(param)) {
            ret = cmdSetMacroWinner();
        }
        break;
    case 378:
        if (checkCommandType(param)) {
            ret = cmdSetMacroJudge();
        }
        break;
    case 379:
        if (checkCommandType(param)) {
            ret = cmdSetMacroOtherContest();
        }
        break;
    case 380:
        if (checkCommandType(param)) {
            ret = cmdSetMacroContestIName();
        }
        break;
    case 382:
        if (checkCommandType(param)) {
            ret = cmdCheckJobLevel(param->getParam());
        }
        break;
    case 383:
        if (checkCommandType(param)) {
            ret = cmdSetBtlMap(param->getParam());
        }
        break;
    case 384:
        if (checkCommandType(param)) {
            ret = cmdSetMacroEntryRank();
        }
        break;
    case 385:
        if (checkCommandType(param)) {
            ret = cmdSetMacroChallenger();
        }
        break;
    case 386:
        if (checkCommandType(param)) {
            ret = cmdSetMacroXWins();
        }
        break;
    case 387:
        if (checkCommandType(param)) {
            ret = cmdSetMacroNextBattle();
        }
        break;
    case 388:
        if (checkCommandType(param)) {
            ret = cmdBattleSlimeArena();
        }
        break;
    case 390:
        if (checkCommandType(param)) {
            ret = cmdSetBattleSlime(param->getParam());
        }
        break;
    case 391:
        if (checkCommandType(param)) {
            ret = cmdCopyStandbyPartyForArena(param->getParam());
        }
        break;
    case 392:
        if (checkCommandType(param)) {
            ret = cmdSetGetOn(param->getParam());
        }
        break;
    case 393:
        if (checkCommandType(param)) {
            ret = cmdPartyCheckWall();
        }
        break;
    case 396:
        if (checkCommandType(param)) {
            ret = cmdSetEventEffectCamera();
        }
        break;
    case 397:
        if (checkCommandType(param)) {
            ret = cmdEffectFadeByPlayerIndex(param->getParam());
        }
        break;
    case 398:
        if (checkCommandType(param)) {
            ret = cmdEffectFadeByPartyIndex(param->getParam());
        }
        break;
    case 399:
        if (checkCommandType(param)) {
            ret = cmdEffectFadeByCharacter(param->getParam());
        }
        break;
    case 400:
        if (checkCommandType(param)) {
            ret = cmdSetFieldCollision(param->getParam());
        }
        break;
    case 401:
        if (checkCommandType(param)) {
            ret = cmdAvoidLinks(param->getParam());
        }
        break;
    case 405:
        if (checkCommandType(param)) {
            ret = cmd_maplink_field_vehicle();
        }
        break;
    case 406:
        if (checkCommandType(param)) {
            ret = cmdIsMapEventCameraRun(param->getParam());
        }
        break;
    case 407:
        if (checkCommandType(param)) {
            ret = cmdMapEventCameraRun(param->getParam());
        }
        break;
    case 408:
        if (checkCommandType(param)) {
            ret = cmdIsMapAnimationEnd(param->getParam());
        }
        break;
    case 409:
        if (checkCommandType(param)) {
            ret = cmdSetPartyFrame(param->getParam());
        }
        break;
    case 410:
        if (checkCommandType(param)) {
            ret = cmdIsTilePuzzle();
        }
        break;
    case 411:
        if (checkCommandType(param)) {
            ret = cmdSetupGimmick(param->getParam());
        }
        break;
    case 413:
        if (checkCommandType(param)) {
            ret = cmdCheckDreamCount(param->getParam());
        }
        break;
    case 414:
        if (checkCommandType(param)) {
            ret = cmdCheckMapchangeType(param->getParam());
        }
        break;
    case 415:
        if (checkCommandType(param)) {
            ret = cmdReturnSurechigaiMenu();
        }
        break;
    case 416:
        if (checkCommandType(param)) {
            ret = cmdOpenDreamBook();
        }
        break;
    case 417:
        if (checkCommandType(param)) {
            ret = cmdSetSurechigaiCharacter();
        }
        break;
    case 420:
        if (checkCommandType(param)) {
            ret = cmdSetDreamCamera(param->getParam());
        }
        break;
    case 421:
        if (checkCommandType(param)) {
            ret = cmdDreamPlaceLink();
        }
        break;
    case 422:
        if (checkCommandType(param)) {
            ret = cmdBattleCameraAnimeForTown(param->getParam());
        }
        break;
    case 423:
        if (checkCommandType(param)) {
            ret = cmdFadeNullify(param->getParam());
        }
        break;
    case 424:
        if (checkCommandType(param)) {
            ret = cmdSetMacroDreamStageX(param->getParam());
        }
        break;
    case 425:
        if (checkCommandType(param)) {
            ret = cmdChangePlayerDrawSelf(param->getParam());
        }
        break;
    case 427:
        if (checkCommandType(param)) {
            ret = cmdBookingMacroPanther(param->getParam());
        }
        break;
    case 428:
        if (checkCommandType(param)) {
            ret = cmdDecisionMacroPanther();
        }
        break;
    case 429:
        if (checkCommandType(param)) {
            ret = cmdSetMacroPanther();
        }
        break;
    case 431:
        if (checkCommandType(param)) {
            ret = cmdSetMacroGInnBill(param->getParam());
        }
        break;
    case 432:
        if (checkCommandType(param)) {
            ret = cmdIsPlayerLevel(param->getParam());
        }
        break;
    case 433:
        if (checkCommandType(param)) {
            ret = cmd_set_field_to_field_link(param->getParam());
        }
        break;
    case 434:
        if (checkCommandType(param)) {
            ret = cmdSetMacroKeywords1(param->getParam());
        }
        break;
    case 435:
        if (checkCommandType(param)) {
            ret = cmdSetMacroKeywords2(param->getParam());
        }
        break;
    case 436:
        if (checkCommandType(param)) {
            ret = cmdSetMacroKeywords3(param->getParam());
        }
        break;
    case 437:
        if (checkCommandType(param)) {
            ret = cmdSetMapobjPosToPc(param->getParam());
        }
        break;
    case 439:
        if (checkCommandType(param)) {
            ret = cmdIsNewChamp();
        }
        break;
    case 440:
        if (checkCommandType(param)) {
            ret = cmdSetEventMessage(param->getParam());
        }
        break;
    case 441:
        if (checkCommandType(param)) {
            ret = cmdSetInactiveStatus(param->getParam());
        }
        break;
    case 443:
        if (checkCommandType(param)) {
            ret = cmdSavePartyArray(param->getParam());
        }
        break;
    case 444:
        if (checkCommandType(param)) {
            ret = cmdEventDisplayMask(param->getParam());
        }
        break;
    case 445:
        if (checkCommandType(param)) {
            ret = cmdIsBossDeath(param->getParam());
        }
        break;
    case 446:
        if (checkCommandType(param)) {
            ret = cmdChangeRandomJudgeCg();
        }
        break;
    case 448:
        if (checkCommandType(param)) {
            ret = cmdSetBgmMode(param->getParam());
        }
        break;
    case 449:
        if (checkCommandType(param)) {
            ret = cmdSetMapBlendColorInstant(param->getParam());
        }
        break;
    case 450:
        if (checkCommandType(param)) {
            ret = cmdIsCharacterFrontView(param->getParam());
        }
        break;
    case 451:
        if (checkCommandType(param)) {
            ret = cmdIsOthersContest(param->getParam());
        }
        break;
    case 452:
        if (checkCommandType(param)) {
            ret = cmdBattleChangeBgm(param->getParam());
        }
        break;
    case 453:
        if (checkCommandType(param)) {
            ret = cmdSetBattleHistory(param->getParam());
        }
        break;
    case 454:
        if (checkCommandType(param)) {
            ret = cmdChangeBattleMonster(param->getParam());
        }
        break;
    case 455:
        if (checkCommandType(param)) {
            ret = cmdSetShopListFlag(param->getParam());
        }
        break;
    case 456:
        if (checkCommandType(param)) {
            ret = cmdBattleWin();
        }
        break;
    case 457:
        if (checkCommandType(param)) {
            ret = cmdSetPartyKindCure(param->getParam());
        }
        break;
    case 458:
        if (checkCommandType(param)) {
            ret = cmdCheckComeback();
        }
        break;
    case 459:
        if (checkCommandType(param)) {
            ret = cmdIsNewChampPc(param->getParam());
        }
        break;
    case 460:
        if (checkCommandType(param)) {
            ret = cmdMapPointEnable(param->getParam());
        }
        break;
    case 462:
        if (checkCommandType(param)) {
            ret = cmdSetMacroCumlativeTotal();
        }
        break;
    case 464:
        if (checkCommandType(param)) {
            ret = cmdSetMacroRemainder();
        }
        break;
    case 465:
        if (checkCommandType(param)) {
            ret = cmdSetMacroOldDenominator();
        }
        break;
    case 466:
        if (checkCommandType(param)) {
            ret = cmdSetMacroOldNumerator();
        }
        break;
    case 7:
        ret = g_GameWait.exec(param);
        break;
    case 8:
        ret = gCmdMessage.exec(param);
        break;
    case 9:
        ret = gCmdMessage2.exec(param);
        break;
    case 10:
        ret = gCmdSpeakToPlayer.exec(param);
        break;
    case 11:
        ret = gCmdSpeakToPlayer2.exec(param);
        break;
    case 12:
        ret = gCmdMessageWaitClosing.exec(param);
        break;
    case 13:
        ret = gCmdMessage2WaitClosing.exec(param);
        break;
    case 14:
        ret = gCmdSpeakToPlayerWaitClosing.exec(param);
        break;
    case 15:
        ret = gCmdSpeakToPlayer2WaitClosing.exec(param);
        break;
    case 16:
        ret = g_MenuShop.exec(param);
        break;
    case 17:
        ret = g_MenuYesNo.exec(param);
        break;
    case 20:
        ret = g_CharacterWait.exec(param);
        break;
    case 21:
        ret = g_CharacterMoveTo.exec(param);
        break;
    case 22:
        ret = g_CharacterMove2To.exec(param);
        break;
    case 26:
        ret = gCharaRot.exec(param);
        break;
    case 34:
        ret = gCmd_key_wait_typeB.exec(param);
        break;
    case 51:
        ret = gSpeak_to_player_self_closing.exec(param);
        break;
    case 53:
        ret = g_MessageWithSound.exec(param);
        break;
    case 54:
        ret = gMessage1SelfClosing.exec(param);
        break;
    case 55:
        ret = gShakeMessage.exec(param);
        break;
    case 56:
        ret = gDelayMessage.exec(param);
        break;
    case 57:
        ret = g_NarrationMessage.exec(param);
        break;
    case 58:
        ret = g_NarrationMessage2.exec(param);
        break;
    case 66:
        ret = gCmdMiniGame.exec(param);
        break;
    case 67:
        ret = gSpecialMenu.exec(param);
        break;
    case 72:
        ret = gMusic_volume.exec(param);
        break;
    case 74:
        ret = gPlayMusic.exec(param);
        break;
    case 76:
        ret = g_BgmFade.exec(param);
        break;
    case 80:
        ret = gSurechigaiRoot.exec(param);
        break;
    case 81:
        ret = gMakeTaishi.exec(param);
        break;
    case 82:
        ret = gSurechigaiTaishiMessage.exec(param);
        break;
    case 84:
        ret = gSurechigaiTaishiInfo.exec(param);
        break;
    case 110:
        ret = g_BattleMessage.exec(param);
        break;
    case 111:
        ret = g_BattleMessage2.exec(param);
        break;
    case 120:
        ret = g_CharacterMoveToParty.exec(param);
        break;
    case 121:
        ret = g_CharacterMove2ToParty.exec(param);
        break;
    case 122:
        ret = g_CharacterMoveToPlayer.exec(param);
        break;
    case 123:
        ret = g_CharacterMove2ToPlayer.exec(param);
        break;
    case 124:
        ret = gCmd_chara_move_line_to_player.exec(param);
        break;
    case 125:
        ret = gCmd_chara_line_move.exec(param);
        break;
    case 126:
        ret = gCmd_chara_line_move2.exec(param);
        break;
    case 127:
        ret = g_CharacterActionGaze.exec(param);
        break;
    case 130:
        ret = g_CharacterTremble.exec(param);
        break;
    case 131:
        ret = gCharacterActionMiniJump.exec(param);
        break;
    case 137:
        ret = gCharacterActionNormalJump.exec(param);
        break;
    case 142:
        ret = gFadeinCharacter.exec(param);
        break;
    case 144:
        ret = g_CharacterRiseup.exec(param);
        break;
    case 146:
        ret = gCmd_character_rgb_anim2.exec(param);
        break;
    case 148:
        ret = g_CharacterHueChange.exec(param);
        break;
    case 181:
        ret = g_MapAnimationB.exec(param);
        break;
    case 184:
        ret = g_FurnitureMove.exec(param);
        break;
    case 185:
        ret = g_FurnitureMove2.exec(param);
        break;
    case 190:
        ret = g_FurnitureRotate.exec(param);
        break;
    case 191:
        ret = g_FurnitureGroupMove.exec(param);
        break;
    case 192:
        ret = g_FurnitureGroupRotate.exec(param);
        break;
    case 196:
        ret = g_CofferProcess.exec(param);
        break;
    case 197:
        ret = g_MapObjGimmickMove.exec(param);
        break;
    case 200:
        ret = gCmd_door_action.exec(param);
        break;
    case 207:
        ret = g_GlobalMapOpen.exec(param);
        break;
    case 208:
        ret = g_GlobalMapClose.exec(param);
        break;
    case 216:
        ret = gCmd_set_camera_target_chara_frame.exec(param);
        break;
    case 218:
        ret = gMapCameraPosition.exec(param);
        break;
    case 219:
        ret = gMapCameraAngle.exec(param);
        break;
    case 220:
        ret = gMapCameraGaze.exec(param);
        break;
    case 221:
        ret = gCameraChangeDistance.exec(param);
        break;
    case 223:
        ret = gCameraMoveToPlayer.exec(param);
        break;
    case 225:
        ret = gCameraResetDistance.exec(param);
        break;
    case 226:
        ret = gCmd_set_camera_angle_abs.exec(param);
        break;
    case 227:
        ret = gMapEventCamera.exec(param);
        break;
    case 232:
        ret = gCameraMovePov.exec(param);
        break;
    case 234:
        ret = g_MapBlendColor.exec(param);
        break;
    case 235:
        ret = gMapBackGroundColor.exec(param);
        break;
    case 236:
        ret = g_MapFlash.exec(param);
        break;
    case 237:
        ret = gRiseup_move.exec(param);
        break;
    case 240:
        ret = g_LocationEffect.exec(param);
        break;
    case 241:
        ret = g_LocationEffectMove.exec(param);
        break;
    case 242:
        ret = g_LocationEffectFade.exec(param);
        break;
    case 245:
        ret = gCmdFadein.exec(param);
        break;
    case 249:
        ret = g_CmdRiseupPlayerEquip.exec(param);
        break;
    case 251:
        ret = g_CmdSetSpotLight.exec(param);
        break;
    case 262:
        ret = g_PlayerMoveTo.exec(param);
        break;
    case 263:
        ret = g_PlayerMove2To.exec(param);
        break;
    case 265:
        ret = gCmd_player_line_move.exec(param);
        break;
    case 266:
        ret = gCmd_player_line_move2.exec(param);
        break;
    case 268:
        ret = gCmdFieldPlayerMoveTo.exec(param);
        break;
    case 269:
        ret = gCmdFieldMoveLine.exec(param);
        break;
    case 271:
        ret = gPlayerRot.exec(param);
        break;
    case 273:
        ret = g_PlayerMoveJump.exec(param);
        break;
    case 274:
        ret = g_PlayerMove2Jump.exec(param);
        break;
    case 275:
        ret = g_PartyMove2Formation.exec(param);
        break;
    case 276:
        ret = g_PartyMoveOverlap.exec(param);
        break;
    case 278:
        ret = g_PartyJumpByPlayerNo.exec(param);
        break;
    case 289:
        ret = g_PlayerWait.exec(param);
        break;
    case 298:
        ret = g_PartyOrder.exec(param);
        break;
    case 312:
        ret = g_PlayerActionGetOnOff.exec(param);
        break;
    case 316:
        ret = gPlayerEffectMark.exec(param);
        break;
    case 325:
        ret = gCmdGetItemWithMessage.exec(param);
        break;
    case 329:
        ret = g_CmdEffectLoop.exec(param);
        break;
    case 333:
        ret = gCmdFieldmapCameraGaze.exec(param);
        break;
    case 334:
        ret = gCmdFieldmapCameraPosition.exec(param);
        break;
    case 335:
        ret = gCmdFieldCharaMoveParty.exec(param);
        break;
    case 336:
        ret = gCmdFieldCharacterMoveTo.exec(param);
        break;
    case 337:
        ret = gCmdFieldCharacterMove2To.exec(param);
        break;
    case 339:
        ret = gCmdContestMenu.exec(param);
        break;
    case 347:
        ret = gCmdSsaSynchroWait.exec(param);
        break;
    case 348:
        ret = gCmdSetMermaidCharacter.exec(param);
        break;
    case 349:
        ret = gCmdMoveVehicleFieldFrame.exec(param);
        break;
    case 350:
        ret = gCmdMoveVehicleFieldSpeed.exec(param);
        break;
    case 352:
        ret = gCmdSetEventCamera.exec(param);
        break;
    case 353:
        ret = gCmdSsaSynchroNull.exec(param);
        break;
    case 355:
        ret = gCmdSetEffectCharacter.exec(param);
        break;
    case 356:
        ret = gCmdSetEffectLine.exec(param);
        break;
    case 357:
        ret = gCmdSsaAs2d.exec(param);
        break;
    case 362:
        ret = gCmdSelectMenu.exec(param);
        break;
    case 367:
        ret = gCmdContestCharacterMessage.exec(param);
        break;
    case 370:
        ret = gCmdAdjudicatorMessage.exec(param);
        break;
    case 381:
        ret = gRandomMessage2.exec(param);
        break;
    case 389:
        ret = gCmdBasicMenu.exec(param);
        break;
    case 394:
        ret = gCmdFieldSymbolAnim.exec(param);
        break;
    case 395:
        ret = gCmdPlayScreenEffect.exec(param);
        break;
    case 402:
        ret = gCmdEffectFadeLoop.exec(param);
        break;
    case 403:
        ret = gCmdPlayEventCameraEnd.exec(param);
        break;
    case 404:
        ret = gCmdPlayEventCameraFrame.exec(param);
        break;
    case 412:
        ret = gCmdMakeDream.exec(param);
        break;
    case 418:
        ret = gCmdSurechigaiFirstMessage.exec(param);
        break;
    case 419:
        ret = gCmdSurechigaiSecondMessage.exec(param);
        break;
    case 426:
        ret = g_BattleTransform.exec(param);
        break;
    case 430:
        ret = g_BattleMonsterAction.exec(param);
        break;
    case 438:
        ret = g_CmdPlayEffectPegasus.exec(param);
        break;
    case 442:
        ret = g_CmdEffectWaitField.exec(param);
        break;
    case 447:
        ret = gCmdRandomJudgeMessage.exec(param);
        break;
    case 461:
        ret = gCmdMessageDreamAdmission.exec(param);
        break;
    case 463:
        ret = gCmdMessageNewDreamJudge.exec(param);
        break;
    default:
        checkCommandType(param);
        break;
    }
    return ret;
}

THUMB bool checkCommandType(CommandParameter* param)
{
    if (param->isTypeB()) {
        if (param->isTerminated()) {
            return false;
        }
        param->setTerminated();
    }
    return true;
}
