#ifndef EVENT_H
#define EVENT_H

#include "sm64.h"
#include "area.h"
#include "audio/data.h"
#include "audio/external.h"
#include "behavior_actions.h"
#include "behavior_data.h"
#include "camera.h"
#include "engine/graph_node.h"
#include "engine/math_util.h"
#include "engine/surface_collision.h"
#include "game_init.h"
#include "interaction.h"
#include "level_table.h"
#include "level_update.h"
#include "main.h"
#include "mario.h"
#include "mario_actions_airborne.h"
#include "mario_actions_automatic.h"
#include "mario_actions_moving.h"
#include "mario_actions_object.h"
#include "mario_actions_stationary.h"
#include "mario_actions_submerged.h"
#include "mario_misc.h"
#include "mario_step.h"
#include "memory.h"
#include "object_fields.h"
#include "object_helpers.h"
#include "object_list_processor.h"
#include "print.h"
#include "save_file.h"
#include "sound_init.h"
#include "rumble_init.h"
#include "segment2.h"
#include "segment7.h"
#include "dialog_ids.h"
#include "course_table.h"
#include "eu_translation.h"
#include "gfx_dimensions.h"
#include "seq_ids.h"
#include "src/audio/load.h"
#include "types.h"
#include "spawn_object.h"
#include "ingame_menu.h"
#include "actors/ttyd/header.h"
extern u16 gWitchInterestingCardDialog;
extern ALIGNED8 u8 active_card_face_textures[];
extern ALIGNED8 u8 passive_card_face_textures[];
extern Bool8 gRunActive;

//how many stars for the win condition (should be 16)
#define STARS_TO_WIN 16

#define MAX_COMMANDS 255
#define MAX_DIALOGS 6
#define MAX_DIALOG_LENGTH 255
#define MAX_RESPONSES 5
#define MAX_RESPONSE_LENGTH 30
//#define PUNCTUATION_MASK 0x3F || 0xF2 || 0xF4 || 0x6F || 0xE6
#define MAX_DISPLAYLISTS 4
#define MAX_OBJECTS 5

#define TEXTBOX_X 5
#define TEXTBOX_Y 55
#define R13_X 5
#define R12_Y 23
#define R24_X 160
#define R34_Y 7
#define LUIGI_X 46
#define VIVIAN_X 44
#define TOAD_X 48
#define MONTY_MOLE_X 32
#define NAMEPLATE_Y 82
//#define RESPONSE_2_POS 160, 23
//#define RESPONSE_3_POS 5, 7
//#define RESPONSE_4_POS 160, 7

// there's like a million enums set up for ease of use
//add your new event to this enum
typedef enum {
    EVENT_NONE,
    EVENT_TEST_GOOMBA,
    EVENT_LUIGI,
    EVENT_LUIGI_RUN_NOT_STARTED,
    EVENT_VIVIAN,
    EVENT_TOAD_INTERACTION,
    EVENT_WITCH_DIALOG,
    EVENT_MONTY,
    EVENT_TOAD_INTRO,
    EVENT_RESETTI_1,
    EVENT_RESETTI_2,
    EVENT_RESETTI_3,
    // Add other events here
    EVENT_MAX
} EventType;

extern struct CameraFOVStatus sFOVState;
extern Bool8 shouldCamFollowMario;
extern Vec3f gCurrEventCamPosVec;
extern Vec3f gCurrEventCamFocusVec;
extern Bool8 renderHud;

typedef enum { 
    COMMAND_COMPLETE, 
    COMMAND_IN_PROGRESS
} CommandStatus;

typedef enum {
    EVENT_DIALOG_NONE,
    EVENT_DIALOG_INIT,
    EVENT_DIALOG_READ,
    EVENT_DIALOG_EXTEND,
    EVENT_DIALOG_EXTEND_INSTANT,
    EVENT_DIALOG_INSTANT,
    EVENT_DIALOG_COMPLETE,
    EVENT_DIALOG_SKIPPED
} EventDialogState;

typedef enum {
    TEXTBOX_FADE_INIT,
    TEXTBOX_FADE_IN,
    TEXTBOX_OPAQUE,
    TEXTBOX_FADE_OUT,
    TEXTBOX_NONE
} TextboxState;

typedef CommandStatus (*EventFunction)(void *args);

typedef struct { 
    CommandStatus (*command)(void*); 
    void* args; 
    CommandStatus status; 
} EventCommand;

typedef struct {
    int slot;
    Gfx* displayList;
} DisplayListArgs;

typedef struct {
    int slot;
    ColorRGBA displayEnv;
} DisplayEnvArgs;

typedef struct {
    int slot;
    Vec2f pos;
} DLPosArg;

typedef struct {
    u8* texture;
    u8* segment;
    u8 frame;
    u16 TMEM;
} DMArg;

typedef struct {
    int slot;
    ModelID32 model;
    BehaviorScript *behavior;
    s16 posX;
    s16 posY;
    s16 posZ;
    s16 yaw;
} ObjArgs;

typedef struct {
    int slot;
    BehaviorScript *behavior;
    int behParam;
    int behValue;
} BehArgs;

typedef struct {
    int slot;
    int value;
} ObjActions;

typedef struct {
    int slot;
    float value;
} LerpRateArgs;

typedef struct {
    int slot;
    Bool8 skippable;
} TextSkipArgs;

typedef enum {
    JUMP_FORWARD,
    JUMP_BACKWARD,
    JUMP_ABS,
    JUMP_SECTION
} JumpCommandType;

typedef struct {
    JumpCommandType commandType;
    int value;
} JumpArgs;

typedef struct {
    int section;
    int offset; // Offset within the segment
} SectionArgs;


typedef enum {
    CAM_MODE_NONE,
    CAM_MODE_SET,
    CAM_MODE_INIT_LERP,
    CAM_MODE_LERP,
    // Add other camera modes here
} CamMode;

typedef struct {
    int slot;
    f32 radius; // Radius for the circular path
    f32 offsetY; // Height offset
} CamOptions;


typedef enum {
    TEXT_UNINITIALIZED,
    TEXT_FADE_INIT,
    TEXT_FADE_IN,
    TEXT_OPAQUE,
    TEXT_FADE_OUT,
    TEXT_NONE
} TextState;

typedef enum {
    DL_UNINITIALIZED,
    DL_FADE_INIT,
    DL_FADE_IN,
    DL_OPAQUE,
    DL_FADE_OUT,
    DL_NONE
} DLState;

typedef struct {
    int slot;
    s32 dialogID;
} DialogArgs;

typedef struct {
    int segment;
    int offset;
} DialogOption;

struct LerpRates {
    float displayPos;
    u8 displayEnv;
    float textPos;
    u8 textEnv;
    float cameraLerp;
};

typedef enum {
    GREATER_THAN,
    GREATER_THAN_OR_EQUAL,
    EQUAL,
    NOT_EQUAL,
    LESS_THAN,
    LESS_THAN_OR_EQUAL
} ArgType;

typedef enum {
    NO_ELSE,
    ELSE
} CanElse;

typedef struct {
    Bool8 isConst;
    uint8_t* val1;
    union {
        int* var;
        int constVal;
    } val2;
    ArgType argType;
    int jumpSect;
    int jumpIndex;
    CanElse canElse;
    int jumpSect2;
    int jumpIndex2;
} IfElseArgs;

typedef struct {
    uint8_t* var;
    int val;
} SetVarArgs;



enum {
    SLOT_0,
    SLOT_1,
    SLOT_2,
    SLOT_3,
    SLOT_4,
    SLOT_5,
    SLOT_6,
    SLOT_7,
    SLOT_8,
    SLOT_9,
};

enum {
    FRAME_0,
    FRAME_1,
    FRAME_2,
    FRAME_3,
    FRAME_4,
    FRAME_5,
    FRAME_6,
    FRAME_7,
    FRAME_8,
    FRAME_9,
};

enum {
    SECTION_0,
    SECTION_1,
    SECTION_2,
    SECTION_3,
    SECTION_4,
    SECTION_5,
    SECTION_6,
    SECTION_7,
    SECTION_8,
    SECTION_9,
    SECTION_10,
    SECTION_11,
    SECTION_12,
    SECTION_13,
    SECTION_14,
    SECTION_15,
};

enum {
    RESPONSE_NONE,
    RESPONSE_READ,
    RESPONSE_INSTANT,
    RESPONSE_RESPONDED
};

enum {
    BPARAM_NULL,
    BPARAM_1,
    BPARAM_2,
    BPARAM_3,
    BPARAM_4
};

enum {
    SPEAKER_NONE,
    SPEAKER_LUIGI,
    SPEAKER_VIVIAN,
    SPEAKER_MONTY_MOLE,
    SPEAKER_TOAD,
    SPEAKER_QUESTION,
};


extern Bool8 gEventHappening;
extern EventType gCurrEventNum;
extern EventType queuedEvent;
extern u8 gEventState;
extern u8 gEventCamPos;
extern Vec3f gEventCamPosVec;
extern u8 gEventCamFocus;
extern Vec3f gEventCamFocusVec;
extern u8 eventTextAlpha;
void crash_game(void);

void init_cutscene(EventType event);
void run_event();

void run_event_continuous();
void handle_framebuffer();
void handle_framebuffer_lerp();
//camera command declarations
CommandStatus event_set_cam_pos_goal(void *args);
CommandStatus event_set_cam_focus_goal(void *args);
CommandStatus event_move_to_cam_pos(void *args);
CommandStatus event_move_to_cam_focus(void *args);
CommandStatus event_reset_cam_pos(void *args);
CommandStatus event_reset_cam_focus(void *args);
CommandStatus event_set_cam_mode(void *args);
CommandStatus event_reset_camera(void *args);
CommandStatus event_set_fov(void *args);
CommandStatus event_lerp_fov(void *args);
CommandStatus event_wait_fov_lerp(void *args);
CommandStatus event_should_cam_follow_mario(void *args);
CommandStatus event_shake_screen(void *args);
CommandStatus event_stop_screen_shake(void *args);
CommandStatus event_set_cam_pos_lerp_rate(void *args);
CommandStatus event_wait_cam_pos_lerp(void *args);
CommandStatus event_set_cam_focus_lerp_rate(void *args);
CommandStatus event_wait_cam_focus_lerp(void *args);
CommandStatus event_set_cam_fov_lerp_rate(void *args);
CommandStatus event_move_cam(void *args);

//generic command declarations
CommandStatus event_wait(void *args);
CommandStatus event_set_state(void *args);
CommandStatus event_press_button(void *args);
CommandStatus event_jump(void *args);
CommandStatus event_init(void *args);
CommandStatus event_start_section(void *args);
CommandStatus event_jump_section(void *args);
CommandStatus event_timestop(void *args);
CommandStatus event_timestart(void *args);
CommandStatus event_stop(void *args);
CommandStatus event_if_else(void *args);
CommandStatus event_set_value(void *args);
CommandStatus event_queue_event(void *args);
CommandStatus event_witch_read_fun_fact(void *args);
CommandStatus event_witch_check_card_dialog(void *args);
CommandStatus event_check_card_limit(void *args);

//player command declarations
CommandStatus event_player_input(void *args);
CommandStatus event_set_player_pos(void *args);
CommandStatus event_add_player_pos(void *args);
CommandStatus event_set_player_action(void *args);
CommandStatus event_set_player_animation(void *args);

//dialog command declarations
CommandStatus event_read_dialog(void *args);
CommandStatus event_extend_dialog(void *args);
CommandStatus event_instant_extend_dialog(void *args);
CommandStatus event_instant_dialog(void *args);
CommandStatus event_dialog_speaker(void *args);
CommandStatus event_dialog_speaker_name(void *args);
CommandStatus event_clear_dialog(void *args);
CommandStatus event_clear_all_dialogs(void *args);
CommandStatus event_can_skip_text(void *args);
CommandStatus event_wait_dialog(void *args);
CommandStatus event_set_text_env(void *args);
CommandStatus event_set_text_pos(void *args);
CommandStatus event_lerp_text_env(void *args);
CommandStatus event_lerp_all_text_env(void *args);
CommandStatus event_set_text_env_lerp_rate(void *args);
CommandStatus event_respondable_dialog(void *args);
CommandStatus event_wait_respondable_dialog(void *args);
CommandStatus event_wait_text_lerp(void *args);

//sound command declarations
CommandStatus event_play_sound(void *args);
CommandStatus event_set_music(void *args);
CommandStatus event_stop_music(void *args);
CommandStatus event_fade_out_music(void *args);

//displaylist command declarations
CommandStatus event_render_dl(void *args);
CommandStatus event_set_dl_env(void *args);
CommandStatus event_lerp_dl_env(void *args);
CommandStatus event_set_dl_env_lerp_rate(void *args);
CommandStatus event_set_dl_pos_lerp_rate(void *args);
CommandStatus event_wait_dl_env_lerp(void *args);
CommandStatus event_stop_rendering_dl(void *args);
CommandStatus event_clear_all_dl(void *args);
CommandStatus event_dma_set(void *args);
CommandStatus event_set_dl_pos(void *args);
CommandStatus event_lerp_dl_pos(void *args);
CommandStatus event_wait_dl_pos_lerp(void *args);
CommandStatus event_render_hud(void *args);
CommandStatus event_set_all_env_lerps(void *args);

//object command declarations
CommandStatus event_spawn_obj_abs(void *args);
CommandStatus event_set_obj_yaw(void *args);
CommandStatus event_mark_obj_for_deletion(void *args);
CommandStatus event_find_obj_with_bhv_and_param(void *args);
CommandStatus event_set_obj_bparam(void *args);
CommandStatus event_clear_obj_slot(void *args);
CommandStatus event_set_obj_action(void *args);
CommandStatus event_set_obj_subaction(void *args);
CommandStatus event_set_obj_pos(void *args);
CommandStatus event_add_obj_pos(void *args);
CommandStatus event_set_obj_anim(void *args);
CommandStatus event_set_obj_model(void *args);
CommandStatus event_replace_obj(void *args);
CommandStatus event_cam_pos_to_obj(void *args);
CommandStatus event_cam_focus_to_obj(void *args);

//custom
CommandStatus event_switch_npc_menu_dialog(void *args);
CommandStatus event_npc_menu(void *args);
CommandStatus event_vivian_card_check(void *args);
CommandStatus event_check_coin_count(void *args);
CommandStatus event_can_b_exit(void *args);
CommandStatus event_reroll_luigi_shop(void *args);
CommandStatus event_monty_wait(void *args);

//camera macros
#define EVENT_SET_CAM_POS_GOAL(posX, posY, posZ) { event_set_cam_pos_goal, &(Vec3f){ posX, posY, posZ }, COMMAND_IN_PROGRESS }
#define EVENT_SET_CAM_FOCUS_GOAL(focX, focY, focZ) { event_set_cam_focus_goal, &(Vec3f){ focX, focY, focZ }, COMMAND_IN_PROGRESS }
#define EVENT_MOVE_TO_CAM_POS(type) { event_move_to_cam_pos, &(u8){ type }, COMMAND_IN_PROGRESS }
#define EVENT_MOVE_TO_CAM_FOCUS(type) { event_move_to_cam_focus, &(u8){ type }, COMMAND_IN_PROGRESS }
#define EVENT_RESET_CAM_POS() { event_reset_cam_pos, NULL, COMMAND_IN_PROGRESS }
#define EVENT_RESET_CAM_FOCUS() { event_reset_cam_focus, NULL, COMMAND_IN_PROGRESS }
#define EVENT_SET_CAM_MODE(mode) { event_set_cam_mode, &(int){ mode }, COMMAND_IN_PROGRESS }
#define EVENT_RESET_CAMERA() { event_reset_camera, NULL, COMMAND_IN_PROGRESS }
#define EVENT_SET_FOV(fov) { event_set_fov, &(float){fov}, COMMAND_IN_PROGRESS }
#define EVENT_LERP_FOV(fov) { event_lerp_fov , &(float){fov}, COMMAND_IN_PROGRESS }
#define EVENT_WAIT_FOV_LERP(fov) { event_wait_fov_lerp , NULL, COMMAND_IN_PROGRESS }
#define EVENT_SHOULD_CAM_FOLLOW_MARIO(bool) { event_should_cam_follow_mario, &(Bool8){ bool }, COMMAND_IN_PROGRESS }
#define EVENT_SCREEN_SHAKE(shake){ event_shake_screen, &(s16){ shake }, COMMAND_IN_PROGRESS }
#define EVENT_STOP_SCREEN_SHAKE() { event_stop_screen_shake, NULL, COMMAND_IN_PROGRESS }
#define EVENT_SET_CAM_POS_LERP_RATE(rate) { event_set_cam_pos_lerp_rate, &(float){rate}, COMMAND_IN_PROGRESS }
#define EVENT_WAIT_CAM_POS_LERP() { event_wait_cam_pos_lerp, NULL, COMMAND_IN_PROGRESS }
#define EVENT_SET_CAM_FOCUS_LERP_RATE(rate) { event_set_cam_focus_lerp_rate, &(float){rate}, COMMAND_IN_PROGRESS }
#define EVENT_WAIT_CAM_FOCUS_LERP() { event_wait_cam_focus_lerp, NULL, COMMAND_IN_PROGRESS }
#define EVENT_SET_CAM_FOV_LERP_RATE(rate) { event_set_cam_fov_lerp_rate, &(float){ rate }, COMMAND_IN_PROGRESS }
#define EVENT_MOVE_CAM(type) { event_move_cam, &(u8){ type }, COMMAND_IN_PROGRESS }


//generic macros
#define EVENT_WAIT(frames) { event_wait, &(int){frames}, COMMAND_IN_PROGRESS }
#define EVENT_SET_STATE(state) { event_set_state, &(int){state}, COMMAND_IN_PROGRESS }
#define EVENT_PRESS_BUTTON(button) { event_press_button, &(int){button}, COMMAND_IN_PROGRESS }
#define EVENT_JUMP(commandType, value) { event_jump, &(JumpArgs){ commandType, value }, COMMAND_IN_PROGRESS }
#define EVENT_INIT() { event_init, NULL, COMMAND_IN_PROGRESS }
#define EVENT_DECLARE_SECTION(section) {event_start_section, &(int){section}, COMMAND_IN_PROGRESS}
#define EVENT_JUMP_SECTION(section, offset) {event_jump_section, &(SectionArgs){section, offset}, COMMAND_IN_PROGRESS}
#define EVENT_TIMESTOP() { event_timestop, NULL, COMMAND_IN_PROGRESS }
#define EVENT_TIMESTART() { event_timestart, NULL, COMMAND_IN_PROGRESS }
#define EVENT_STOP() { event_stop, NULL, COMMAND_IN_PROGRESS }
#define EVENT_END() { event_set_state, &(int){255}, COMMAND_IN_PROGRESS }, { NULL, NULL, COMMAND_COMPLETE }
#define EVENT_IF_ELSE(val1_ptr, argType, constVal, jumpSect, jumpIndex, canElse, jumpSect2, jumpIndex2) \
    { event_if_else, &(IfElseArgs){TRUE, &val1_ptr, (int)constVal, argType, jumpSect, jumpIndex, canElse, jumpSect2, jumpIndex2}, COMMAND_IN_PROGRESS }

#define EVENT_ELSE_IF_2VARS(val1_ptr, argType, val2_ptr, jumpSect, jumpIndex, canElse, jumpSect2, jumpIndex2) \
    { event_if_else, &(IfElseArgs){FALSE, &val1_ptr, &val2_ptr, argType, jumpSect, jumpIndex, canElse, jumpSect2, jumpIndex2}, COMMAND_IN_PROGRESS }
#define EVENT_SET_VALUE(var, val) {event_set_value, &(SetVarArgs){&(var), (val)}, COMMAND_IN_PROGRESS}
#define EVENT_QUEUE_EVENT(qvent) { event_queue_event, &(EventType){qvent},  COMMAND_COMPLETE}
#define EVENT_WITCH_READ_FUN_FACT() { event_witch_read_fun_fact, NULL , COMMAND_IN_PROGRESS }
#define EVENT_WITCH_CHECK_CARD_DIALOG { event_witch_check_card_dialog, NULL, COMMAND_COMPLETE }

#define EVENT_CHECK_CARD_LIMIT { event_check_card_limit, NULL, COMMAND_COMPLETE }


//player macros
#define EVENT_PLAYER_INPUT(inControl) { event_player_input, &(Bool8){ inControl }, COMMAND_IN_PROGRESS }
#define EVENT_SET_PLAYER_POS(posX, posY, posZ) { event_set_player_pos, &(Vec3f){ posX, posY, posZ }, COMMAND_IN_PROGRESS }
#define EVENT_ADD_PLAYER_POS(posX, posY, posZ) { event_add_player_pos, &(Vec3f){ posX, posY, posZ }, COMMAND_IN_PROGRESS }
#define EVENT_SET_PLAYER_ACTION(action) { event_set_player_action, &(u32){ action }, COMMAND_IN_PROGRESS }
#define EVENT_SET_PLAYER_ANIMATION(anim) { event_set_player_animation, &(s32){ anim }, COMMAND_IN_PROGRESS }

//dialog macros
#define EVENT_READ_DIALOG(slot, dialogID) { event_read_dialog, &(DialogArgs){ slot, dialogID }, COMMAND_IN_PROGRESS }//  event_instant_dialog
#define EVENT_EXTEND_DIALOG(slot, dialogID) { event_extend_dialog, &(DialogArgs){ slot, dialogID }, COMMAND_IN_PROGRESS }
#define EVENT_INSTANT_EXTEND_DIALOG(slot, dialogID) { event_instant_extend_dialog, &(DialogArgs){ slot, dialogID }, COMMAND_IN_PROGRESS }
#define EVENT_INSTANT_DIALOG(slot, dialogID) { event_instant_dialog, &(DialogArgs){ slot, dialogID }, COMMAND_IN_PROGRESS }
#define EVENT_DIALOG_SPEAKER(speakerID) { event_dialog_speaker, &(int){ speakerID }, COMMAND_IN_PROGRESS }
#define EVENT_DIALOG_SPEAKER_NAME(name) { event_dialog_speaker_name, &(u8){ name }, COMMAND_IN_PROGRESS }
#define EVENT_CLEAR_DIALOG(slot) { event_clear_dialog,  &(int){ slot }, COMMAND_IN_PROGRESS } 
#define EVENT_CLEAR_ALL_DIALOGS() { event_clear_all_dialogs,  NULL, COMMAND_IN_PROGRESS }
#define EVENT_CAN_SKIP_TEXT(slot, skippable) { event_can_skip_text, &(TextSkipArgs){ slot, skippable }, COMMAND_IN_PROGRESS }
#define EVENT_WAIT_DIALOG(slot) { event_wait_dialog, &(int){ slot }, COMMAND_IN_PROGRESS }
#define EVENT_SET_TEXT_ENV(slot, R, G, B, A) { event_set_text_env, &(DisplayEnvArgs){slot, R, G, B, A}, COMMAND_IN_PROGRESS }
#define EVENT_SET_TEXT_POS(slot, X, Y) { event_set_text_pos, &(DLPosArg){ slot, X, Y }, COMMAND_IN_PROGRESS }
#define EVENT_LERP_TEXT_ENV(slot, R, G, B, A) { event_lerp_text_env, &(DisplayEnvArgs){ slot, R, G, B, A }, COMMAND_IN_PROGRESS }
#define EVENT_LERP_ALL_TEXT_ENV(R, G, B, A) { event_lerp_all_text_env, &(DisplayEnvArgs){ NULL, R, G, B, A }, COMMAND_IN_PROGRESS }
#define EVENT_SET_TEXT_ENV_LERP_RATE(slot, rate) { event_set_text_env_lerp_rate, &(LerpRateArgs){slot, rate}, COMMAND_IN_PROGRESS }
#define EVENT_RESPONDABLE_DIALOG(s1, o1, s2, o2, s3, o3, s4, o4) \
    { event_respondable_dialog, (DialogOption[]){{s1, o1}, {s2, o2}, {s3, o3}, {s4, o4}} }
#define EVENT_WAIT_RESPONDABLE_DIALOG() { event_wait_respondable_dialog, NULL, COMMAND_IN_PROGRESS }

#define EVENT_WAIT_TEXT_LERP(slot) { event_wait_text_lerp, &(int){ slot }, COMMAND_IN_PROGRESS }

//sound macros
#define EVENT_PLAY_SOUND(soundID) { event_play_sound, &(int){ soundID }, COMMAND_IN_PROGRESS }
#define EVENT_SET_MUSIC(seqID) { event_set_music, &(int){ seqID }, COMMAND_IN_PROGRESS }
#define EVENT_STOP_MUSIC() { event_stop_music, NULL, COMMAND_IN_PROGRESS }
#define EVENT_FADE_OUT_MUSIC(timer) { event_fade_out_music, &(u16){ timer }, COMMAND_IN_PROGRESS }

//displaylist macros
#define EVENT_RENDER_DL(slot, dl) { event_render_dl, &(DisplayListArgs){ slot, &(dl) }, COMMAND_IN_PROGRESS }
#define EVENT_SET_DL_ENV(slot, R, G, B, A) { event_set_dl_env, &(DisplayEnvArgs){ slot, R, G, B, A }, COMMAND_IN_PROGRESS }
#define EVENT_LERP_DL_ENV(slot, R, G, B, A) { event_lerp_dl_env, &(DisplayEnvArgs){ slot, R, G, B, A }, COMMAND_IN_PROGRESS }
#define EVENT_SET_DL_ENV_LERP_RATE(slot, rate) { event_set_dl_env_lerp_rate, &(LerpRateArgs){ slot, rate }, COMMAND_IN_PROGRESS }
#define EVENT_SET_DL_POS_LERP_RATE(slot, rate) { event_set_dl_pos_lerp_rate, &(LerpRateArgs){ slot, rate }, COMMAND_IN_PROGRESS }
#define EVENT_WAIT_DL_ENV_LERP(slot) { event_wait_dl_env_lerp, &(int){slot}, COMMAND_IN_PROGRESS }
#define EVENT_STOP_RENDERING_DL(slot) { event_stop_rendering_dl, &(int){slot}, COMMAND_IN_PROGRESS }
#define EVENT_CLEAR_ALL_DL() { event_clear_all_dl, NULL, COMMAND_IN_PROGRESS }
#define EVENT_DMA_SET(texture, segment, frame, TMEM) { event_dma_set, &(DMArg){&texture, &segment, frame, TMEM}, COMMAND_IN_PROGRESS }
#define EVENT_SET_DL_POS(slot, X, Y) { event_set_dl_pos, &(DLPosArg){ slot, X, Y }, COMMAND_COMPLETE }
#define EVENT_LERP_DL_POS(slot, X, Y) { event_lerp_dl_pos, &(DLPosArg){ slot, X, Y }, COMMAND_IN_PROGRESS }
#define EVENT_WAIT_DL_POS_LERP(slot) { event_wait_dl_pos_lerp, &(int){slot}, COMMAND_IN_PROGRESS }
#define EVENT_RENDER_HUD(bool) { event_render_hud, &(Bool8){bool}, COMMAND_IN_PROGRESS }
#define EVENT_SET_ALL_ENV_LERPS(rate) { event_set_all_env_lerps, &(int){rate}, COMMAND_IN_PROGRESS }

//object macros
#define EVENT_SPAWN_OBJ_ABS(slot, model, behavior, posX, posY, posZ, yaw) { event_spawn_obj_abs, &(ObjArgs){slot, model, behavior, posX, posY, posZ, yaw}, COMMAND_IN_PROGRESS }
#define EVENT_SET_OBJ_YAW(slot, value) { event_set_obj_yaw, &(ObjActions){slot, value}, COMMAND_IN_PROGRESS }
#define EVENT_MARK_OBJ_FOR_DELETION(slot) { event_mark_obj_for_deletion, &(int){slot}, COMMAND_IN_PROGRESS }
#define EVENT_FIND_OBJ_WITH_BHV_AND_PARAM(slot, bhv, param, value) { event_find_obj_with_bhv_and_param, &(BehArgs){slot, bhv, param, value}, COMMAND_IN_PROGRESS }
#define EVENT_SET_OBJ_BPARAM(slot, param, value) { event_set_obj_bparam, &(BehArgs){slot, NULL, param, value}, COMMAND_IN_PROGRESS }
#define EVENT_CLEAR_OBJ_SLOT(slot) { event_clear_obj_slot, &(int){slot}, COMMAND_IN_PROGRESS }
#define EVENT_SET_OBJ_ACTION(slot, value) { event_set_obj_action, &(ObjActions){slot, value}, COMMAND_IN_PROGRESS }
#define EVENT_SET_OBJ_SUBACTION(slot, value) { event_set_obj_subaction, &(ObjActions){slot, value}, COMMAND_IN_PROGRESS }
#define EVENT_SET_OBJ_POS(slot, x, y, z) { event_set_obj_pos, &(ObjArgs){slot, NULL, NULL, x, y, z, NULL}, COMMAND_IN_PROGRESS }
#define EVENT_ADD_OBJ_POS(slot, x, y, z) { event_add_obj_pos, &(ObjArgs){slot, NULL, NULL, x, y, z, NULL}, COMMAND_IN_PROGRESS }
#define EVENT_SET_OBJ_ANIM(slot, anim) { event_set_obj_anim, &(ObjActions){slot,anim}, COMMAND_IN_PROGRESS }
#define EVENT_SET_OBJ_MODEL(slot, modelID) { event_set_obj_model, &(ObjActions){slot, modelID}, COMMAND_IN_PROGRESS }
#define EVENT_REPLACE_OBJ(slot, model, behavior) { event_replace_obj, &(ObjArgs){slot, model, behavior, NULL, NULL, NULL, NULL}, COMMAND_IN_PROGRESS }
#define EVENT_CAM_POS_TO_OBJ(slot, x, y) { event_cam_pos_to_obj, &(CamOptions){slot, x, y}, COMMAND_IN_PROGRESS }
#define EVENT_CAM_FOCUS_TO_OBJ(slot) { event_cam_focus_to_obj, &(int){slot}, COMMAND_IN_PROGRESS }

//framebuffer macros
#define EVENT_SET_FB_EFFECT(R, G, B, A, type) { event_set_fb_effect, &(FBEffects){R, G, B, A, type}, COMMAND_IN_PROGRESS }
#define EVENT_LERP_FB_EFFECT(R, G, B, A, type) { event_lerp_fb_effect, &(FBEffects){R, G, B, A, type}, COMMAND_IN_PROGRESS }
#define EVENT_WAIT_FB_LERP() { event_wait_fb_lerp, NULL, COMMAND_IN_PROGRESS }

//custom
#define EVENT_SWITCH_NPC_MENU_DIALOG(id1, id2) { event_switch_npc_menu_dialog, &(DialogArgs){ id1, id2 }, COMMAND_IN_PROGRESS }
#define EVENT_NPC_MENU(bool) { event_npc_menu, &(Bool8){ bool }, COMMAND_IN_PROGRESS }
#define EVENT_VIVIAN_CARD_CHECK(type) { event_vivian_card_check, &(u8){ type }, COMMAND_COMPLETE }
#define EVENT_CHECK_COIN_COUNT(coins) { event_check_coin_count, &(u16){ coins }, COMMAND_COMPLETE }
#define EVENT_CAN_B_EXIT( bool ) { event_can_b_exit, &(Bool8){ bool }, COMMAND_COMPLETE }
#define EVENT_REROLL_LUIGI_SHOP() { event_reroll_luigi_shop, NULL, COMMAND_COMPLETE }
#define EVENT_MONTY_WAIT(slot) { event_monty_wait, &(int){slot}, COMMAND_IN_PROGRESS }

//very specific macros
#define EVENT_MACRO_SPEAKER_LUIGI \
    EVENT_SET_TEXT_POS(SLOT_5, LUIGI_X, NAMEPLATE_Y), \
    EVENT_INSTANT_DIALOG(SLOT_5, DIALOG_171)

#define EVENT_MACRO_SPEAKER_VIVIAN \
    EVENT_SET_TEXT_POS(SLOT_5, VIVIAN_X, NAMEPLATE_Y), \
    EVENT_INSTANT_DIALOG(SLOT_5, DIALOG_172)

#define EVENT_MACRO_SPEAKER_MONTY_MOLE \
    EVENT_SET_TEXT_POS(SLOT_5, MONTY_MOLE_X, NAMEPLATE_Y), \
    EVENT_INSTANT_DIALOG(SLOT_5, DIALOG_173)

#define EVENT_MACRO_SPEAKER_TOAD \
    EVENT_SET_TEXT_POS(SLOT_5, TOAD_X, NAMEPLATE_Y), \
    EVENT_INSTANT_DIALOG(SLOT_5, DIALOG_174)

#define EVENT_MACRO_SPEAKER_WITCH \
    EVENT_SET_TEXT_POS(SLOT_5, MONTY_MOLE_X, NAMEPLATE_Y), \
    EVENT_INSTANT_DIALOG(SLOT_5, DIALOG_206)

#define EVENT_MACRO_MAIN_DIALOG(d, textskip) \
    EVENT_SET_TEXT_POS(SLOT_0, TEXTBOX_X, TEXTBOX_Y), \
    EVENT_CLEAR_DIALOG(SLOT_0), \
    EVENT_CAN_SKIP_TEXT(SLOT_0, textskip), \
    EVENT_READ_DIALOG(SLOT_0, d), \
    EVENT_WAIT_DIALOG(SLOT_0), \

#define EVENT_MACRO_2_QUESTIONS(d1, d2) \
    EVENT_CLEAR_DIALOG(SLOT_1), \
    EVENT_SET_TEXT_POS(SLOT_1, R13_X, R12_Y), \
    EVENT_SET_TEXT_ENV(SLOT_1, 255, 255, 255, 255), \
    EVENT_INSTANT_DIALOG(SLOT_1, d1), \
    EVENT_CLEAR_DIALOG(SLOT_2), \
    EVENT_SET_TEXT_POS(SLOT_2, R24_X, R12_Y), \
    EVENT_SET_TEXT_ENV(SLOT_2, 255, 255, 255, 255), \
    EVENT_INSTANT_DIALOG(SLOT_2, d2)

#define EVENT_MACRO_3_QUESTIONS(d1, d2, d3) \
    EVENT_CLEAR_DIALOG(SLOT_1), \
    EVENT_SET_TEXT_POS(SLOT_1, R13_X, R12_Y), \
    EVENT_SET_TEXT_ENV(SLOT_1, 255, 255, 255, 255), \
    EVENT_INSTANT_DIALOG(SLOT_1, d1), \
    EVENT_CLEAR_DIALOG(SLOT_2), \
    EVENT_SET_TEXT_POS(SLOT_2, R24_X, R12_Y), \
    EVENT_SET_TEXT_ENV(SLOT_2, 255, 255, 255, 255), \
    EVENT_INSTANT_DIALOG(SLOT_2, d2), \
    EVENT_CLEAR_DIALOG(SLOT_3), \
    EVENT_SET_TEXT_POS(SLOT_3, R13_X, R34_Y), \
    EVENT_SET_TEXT_ENV(SLOT_3, 255, 255, 255, 255), \
    EVENT_INSTANT_DIALOG(SLOT_3, d3)

#define EVENT_MACRO_4_QUESTIONS(d1, d2, d3, d4) \
    EVENT_CLEAR_DIALOG(SLOT_1), \
    EVENT_SET_TEXT_POS(SLOT_1, R13_X, R12_Y), \
    EVENT_SET_TEXT_ENV(SLOT_1, 255, 255, 255, 255), \
    EVENT_INSTANT_DIALOG(SLOT_1, d1), \
    EVENT_CLEAR_DIALOG(SLOT_2), \
    EVENT_SET_TEXT_POS(SLOT_2, R24_X, R12_Y), \
    EVENT_SET_TEXT_ENV(SLOT_2, 255, 255, 255, 255), \
    EVENT_INSTANT_DIALOG(SLOT_2, d2), \
    EVENT_CLEAR_DIALOG(SLOT_3), \
    EVENT_SET_TEXT_POS(SLOT_3, R13_X, R34_Y), \
    EVENT_SET_TEXT_ENV(SLOT_3, 255, 255, 255, 255), \
    EVENT_INSTANT_DIALOG(SLOT_3, d3), \
    EVENT_CLEAR_DIALOG(SLOT_4), \
    EVENT_SET_TEXT_POS(SLOT_4, R24_X, R34_Y), \
    EVENT_SET_TEXT_ENV(SLOT_4, 255, 255, 255, 255), \
    EVENT_INSTANT_DIALOG(SLOT_4, d4)


//extern your new event here
extern EventCommand event_test_goomba[];
extern EventCommand event_luigi[];
extern EventCommand event_luigi_run_not_started[];
//extern EventCommand event_luigi_ending[];
extern EventCommand event_vivian[];
extern EventCommand event_toad_interaction[];
extern EventCommand event_toad_intro[];

extern EventCommand event_witch_dialog[];

extern EventCommand event_monty[];

extern EventCommand event_resetti_first_time[];
extern EventCommand event_resetti_second_time[];
extern EventCommand event_resetti_third_time[];

extern EventCommand* event_list[EVENT_MAX];

extern u8 gWitchTalkedTo;

#endif // EVENT_H
