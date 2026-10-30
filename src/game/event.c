#include "event.h"
#include "card_system.h"
extern u8 vivianMenuType;
extern Bool8 NPCMenu;
Bool8 canMarioSleep = TRUE;
s32 gMarioCurrAnim;
Bool8 bExit = FALSE;
u8 bExiting = FALSE;

//cam variables
u8 gEventCamPos;
Vec3f gEventCamPosVec = {0, 0, 0};
Vec3f gCurrEventCamPosVec = {0, 0, 0};
u8 gEventCamFocus;
Vec3f gEventCamFocusVec = {0, 0, 0};
Vec3f gCurrEventCamFocusVec = {0, 0, 0};
Bool8 shouldCamFollowMario = TRUE;
float custFov = 45.0f;
float currCustFov = 45.0f;
Bool8 fovLerp;

//dl variables
ColorRGBA displayListEnv[MAX_DISPLAYLISTS] = {255,255,255,255};
ColorRGBA currDisplayListEnv[MAX_DISPLAYLISTS] = {255,255,255,255};
Bool8 lerpComplete[MAX_DISPLAYLISTS];
u8 gDLState[MAX_DISPLAYLISTS];
Bool8 displayListEnvLerp[MAX_DISPLAYLISTS];
Vec2f currDisplayPos[MAX_DISPLAYLISTS];
Vec2f displayPos[MAX_DISPLAYLISTS];
Bool8 displayPosLerp[MAX_DISPLAYLISTS];

Bool8 renderHud = TRUE;

//lerp variables
float camPosLerpRate = 8;
float camFocusLerpRate = 8;
float fovLerpRate = 1;
float dlPosLerpRate[MAX_DISPLAYLISTS];
u8 dlEnvLerpRate[MAX_DISPLAYLISTS];
u8 textEnvLerpRate[MAX_DIALOGS];

//dialog variables
Vec2f textPos[MAX_DIALOGS];
u8 gTextState[MAX_DIALOGS];
Bool8 gDialogActive[MAX_DIALOGS];
Bool8 textSkippable[MAX_DIALOGS];
s32 gCurrDialogID[MAX_DIALOGS];
Bool8 stopWriting = FALSE;
EventDialogState gDialogState[MAX_DIALOGS];
u8 mainDialogDisplay[MAX_DIALOG_LENGTH];
u8 mainCopyDialog[MAX_DIALOG_LENGTH];
u8 responseDialogDisplay[MAX_RESPONSES][MAX_RESPONSE_LENGTH];
u8 responseCopyDialog[MAX_RESPONSES][MAX_RESPONSE_LENGTH];
u8* dialogDisplay[MAX_DIALOGS];
u8* copyDialog[MAX_DIALOGS];
u8 gCurrSpeakerName;

u8 dialogIndex[MAX_DIALOGS];
u8 dialogDelay[MAX_DIALOGS];
ColorRGBA currTextEnv[MAX_DIALOGS];
ColorRGBA textEnv[MAX_DIALOGS];
Bool8 textEnvLerp[MAX_DIALOGS];
Bool8 textLerpComplete[MAX_DIALOGS];
u32 gCurrSpeaker;



//response variables
u8 gResponseState;
u8 responseSect[4];
u8 responseOffset[4];
u8 currSelection;
s16 arrowPosX;
s16 arrowPosY;
u8 arrowAlpha;
u8 responseTimer;

//screen shake
s16 shakeType;

//object variables
struct Object *eventObjects[MAX_OBJECTS];

//event variables
EventType gCurrEventNum = EVENT_NONE;
EventType queuedEvent = EVENT_NONE;
Bool8 gEventHappening = FALSE;
u8 gEventState;

Gfx* currentDisplaylists[MAX_DISPLAYLISTS] = { NULL };

//add your new event to this array
EventCommand* event_list[EVENT_MAX] = {
    [EVENT_NONE] = NULL,
    [EVENT_TOAD_INTERACTION] = event_toad_interaction,
    [EVENT_TEST_GOOMBA] = event_test_goomba,
    [EVENT_LUIGI] = event_luigi,
    [EVENT_VIVIAN] = event_vivian,
    [EVENT_WITCH_DIALOG] = event_witch_dialog,
    [EVENT_MONTY] = event_monty,
    [EVENT_TOAD_INTRO] = event_toad_intro,
    [EVENT_LUIGI_RUN_NOT_STARTED] = event_luigi_run_not_started,
    [EVENT_RESETTI_1] = event_resetti_first_time,
    [EVENT_RESETTI_2] = event_resetti_second_time,
    [EVENT_RESETTI_3] = event_resetti_third_time,
    // Add other events here
};

EventCommand workingCommands[MAX_COMMANDS];
int currentCommandIndex = 0;

void init_event(EventType event) {
    gEventHappening = TRUE;
    gCurrEventNum = event;

    // Clear the working array
    memset(workingCommands, 0, sizeof(workingCommands)); // Clear the array
    currentCommandIndex = 0; // Reset command index

    // Initialize the working array
    EventCommand* sourceCommands = event_list[event];
    for (int i = 0; i < MAX_COMMANDS && sourceCommands[i].command != NULL; i++) {
        workingCommands[i] = sourceCommands[i];
    }
}




void run_event() {
    //print_text_fmt_int(80, 180, "State %d", gEventState);

    if (!gEventHappening || gCurrEventNum == EVENT_NONE) {
        currentCommandIndex = 0; // Reset command index

        // Check for queued event
        if (queuedEvent != EVENT_NONE) {
            // Initialize the queued event
            init_event(queuedEvent);
            gCurrEventNum = queuedEvent;
            queuedEvent = EVENT_NONE;  // Clear the queued event
        }
        return;
    }

    EventCommand* currentCommand = &workingCommands[currentCommandIndex];

    if (currentCommand->command != NULL) {
        // Debugging text for command status
        //print_text_fmt_int(20, 120, "current command: %d", currentCommandIndex);

        currentCommand->status = currentCommand->command(currentCommand->args);

        if (currentCommand->status == COMMAND_COMPLETE) {
            //print_text(20, 140, "command complete, moving to next");
            currentCommandIndex++;
        }
    }

    // Check if the event should end
    if (gEventState == 255) {
        // Reset for next run and end event
        //print_text(20, 160, "ending event, resetting index");
        currentCommandIndex = 0;
        
        gEventState = 0;

        // Check for queued event
        if (queuedEvent != EVENT_NONE) {
            // Initialize the queued event
            init_event(queuedEvent);
            gCurrEventNum = queuedEvent;
            queuedEvent = EVENT_NONE;  // Clear the queued event
        } else {
            gEventHappening = FALSE;
            gCurrEventNum = EVENT_NONE;
        }
    }

    // Handle continuous events
    run_event_continuous();
}

void run_event_continuous() {
    switch (gEventCamPos){
        case CAM_MODE_SET:
            set_cam_pos();
            break;
        case CAM_MODE_INIT_LERP:
            gCurrEventCamPosVec[0] = gLakituState.pos[0];
            gCurrEventCamPosVec[1] = gLakituState.pos[1];
            gCurrEventCamPosVec[2] = gLakituState.pos[2];
            gEventCamPos = CAM_MODE_LERP;
            break;
        case CAM_MODE_LERP:
            lerp_cam_pos();
            set_cam_pos();
            break;
    }
    switch (gEventCamFocus){
        case CAM_MODE_SET:
            set_cam_focus();
            break;
        case CAM_MODE_INIT_LERP:
            gCurrEventCamFocusVec[0] = gLakituState.focus[0];
            gCurrEventCamFocusVec[1] = gLakituState.focus[1];
            gCurrEventCamFocusVec[2] = gLakituState.focus[2];
            gEventCamFocus = CAM_MODE_LERP;
            break;
        case CAM_MODE_LERP:
            lerp_cam_focus();
            set_cam_focus();
            break;
    }
    for (int i = 0; i < MAX_DIALOGS; ++i) {
        if (gCurrDialogID[i] != NULL) { // Add a check here
            switch (gDialogState[i]) {
                case EVENT_DIALOG_INIT: 
                    dialog_init(i);
                    break;
                case EVENT_DIALOG_EXTEND: 
                    dialog_extend(i);
                    break;
                case EVENT_DIALOG_EXTEND_INSTANT: 
                    dialog_extend_instant(i);
                    break;
                case EVENT_DIALOG_INSTANT: 
                    dialog_instant(i);
                    break;
                case EVENT_DIALOG_READ:
                    dialog_read(i);
                    break;
                case EVENT_DIALOG_COMPLETE:
                    break; 
            }
        }
    }

    for (int i = 0; i < MAX_DISPLAYLISTS; ++i) {
        if (currentDisplaylists[i] != NULL) {
            render_displaylist(i);
        }
        if (displayPosLerp[i] == TRUE){
            handle_dl_pos_lerp(i);
        }
        if (displayListEnvLerp[i] == TRUE){
            handle_dl_env_lerp(i);
        }
    }

    
    for (int i = 0; i < MAX_DIALOGS; ++i) {
        if (gCurrDialogID[i] != NULL) { // And here
            render_dialog(i);
        }
        if (textEnvLerp[i] == TRUE){
            handle_text_env_lerp(i);
        }
    }
    if (gMarioCurrAnim != NULL){
        set_mario_animation(gMarioState, gMarioCurrAnim);   
    }
    if (shakeType != NULL){
        set_camera_shake_from_point(shakeType, gCamera->pos[0],gCamera->pos[1],gCamera->pos[2]);
    }
    if (currCustFov != 45.0f){
        sFOVState.fov = currCustFov;
    }
    if (fovLerp){
        handle_fov_lerp();
    }

    if (gResponseState == TRUE) {
        handle_dialog_options();
    }
    /* if (bExit){
        if (bExiting == TRUE) {
            // First section - initialize fade out
            if (displayListEnv[0][3] != 0) {
                for (int i = 0; i < MAX_DISPLAYLISTS; i++) {
                    displayListEnv[i][3] = 0;
                    dlEnvLerpRate[i] = 24;
                    displayListEnvLerp[i] = TRUE;
                }
                for (int j = 0; j < MAX_DIALOGS; j++) {
                    gDialogActive[j] = FALSE;
                    gDialogState[j] = EVENT_DIALOG_COMPLETE;
                    textEnv[j][0] = 255;
                    textEnv[j][1] = 255;
                    textEnv[j][2] = 255;
                    textEnv[j][3] = 0;
                    textEnvLerpRate[j] = 24;
                    textEnvLerp[j] = TRUE;
                }
                gResponseState = TRUE;
                responseTimer = 0;
                currSelection = 0;
                arrowAlpha = 0;
            }
            
            // Second section - cleanup after fade
            if (currDisplayListEnv[0][3] == 0) {
                gEventState = 255;
                gResponseState = FALSE;
                gMarioState->controller = &gControllers[0];
                set_mario_action(gMarioState, ACT_IDLE, 0);
                gEventCamPos = CAM_MODE_NONE;
                gEventCamFocus = CAM_MODE_NONE;
                bExit = FALSE;
                bExiting = FALSE;
                for (int i = 0; i < MAX_DIALOGS; ++i) {
                    gDialogState[i] = EVENT_DIALOG_NONE;
                    dialogIndex[i] = 0;
                    memset(copyDialog[i], DIALOG_CHAR_TERMINATOR, sizeof(copyDialog[i]));
                    memset(dialogDisplay[i], DIALOG_CHAR_TERMINATOR, sizeof(dialogDisplay[i]));
                }
                currentCommandIndex = 0;
            }
        }
    } */
}

void handle_dialog_options(void){
    //print_text_fmt_int(80,80,"selected %d", currSelection);
    int baseSpeed = 50;
    for (int i = 1; i < 5; i++) {
        if (currSelection == i) {
            int rateR = baseSpeed * abs(currTextEnv[i][0] - 0xff) / 255;
            int rateG = baseSpeed * abs(currTextEnv[i][1] - 0xd6) / 255;
            int rateB = baseSpeed * abs(currTextEnv[i][2] - 0x3a) / 255;
            if (rateR < 1) rateR = 1;
            if (rateG < 1) rateG = 1;
            if (rateB < 1) rateB = 1;
            currTextEnv[i][0] = approach_s16_symmetric(currTextEnv[i][0], 0xff, rateR); //ffd63a
            currTextEnv[i][1] = approach_s16_symmetric(currTextEnv[i][1], 0xd6, rateG);
            currTextEnv[i][2] = approach_s16_symmetric(currTextEnv[i][2], 0x3a, rateB);
            arrowAlpha = approach_s16_symmetric(arrowAlpha, 255, 20);

            switch (currSelection) {
                case 1:
                    textPos[1][0] = approach_s32_symmetric(textPos[i][0], R13_X+10, 3);
                    textPos[2][0] = R24_X;
                    textPos[3][0] = R13_X;
                    textPos[4][0] = R24_X;
                    break;
                case 2:
                    textPos[1][0] = R13_X;
                    textPos[2][0] = approach_s32_symmetric(textPos[i][0], R24_X+10, 3);
                    textPos[3][0] = R13_X;
                    textPos[4][0] = R24_X;
                    break;
                case 3:
                    textPos[1][0] = R13_X;
                    textPos[2][0] = R24_X;
                    textPos[3][0] = approach_s32_symmetric(textPos[i][0], R13_X+10, 3);
                    textPos[4][0] = R24_X;
                    break;
                case 4:
                    textPos[1][0] = R13_X;
                    textPos[2][0] = R24_X;
                    textPos[3][0] = R13_X;
                    textPos[4][0] = approach_s32_symmetric(textPos[i][0], R24_X+10, 3);
                    break;
            }
        } else {
            currTextEnv[i][0] = currTextEnv[0][0];
            currTextEnv[i][1] = currTextEnv[0][1];
            currTextEnv[i][2] = currTextEnv[0][2];
        }
        switch (currSelection) {
            case 1:
                arrowPosX = R13_X + 2;
                arrowPosY = R12_Y + 2;
                if (responseTimer == 0){
                    if (responseSect[1] != NULL){
                        if (gPlayer1Controller->stickX > 10.0f){
                            currSelection = 2;
                            arrowAlpha = 0;
                            responseTimer = 5;
                            play_sound(SOUND_MENU_CHANGE_SELECT, gGlobalSoundSource);
                        }
                    }
                    if (responseSect[2] != NULL){
                        if (gPlayer1Controller->stickY < -10.0f){
                            currSelection = 3;
                            arrowAlpha = 0;
                            responseTimer = 5;
                            play_sound(SOUND_MENU_CHANGE_SELECT, gGlobalSoundSource);
                        }
                    }
                }
                break;
            case 2:
                arrowPosX = R24_X + 2;
                arrowPosY = R12_Y + 2;
                if (responseTimer == 0){
                    if (responseSect[1] != NULL){
                        if (gPlayer1Controller->stickX < -10.0f){
                            currSelection = 1;
                            arrowAlpha = 0;
                            responseTimer = 5;
                            play_sound(SOUND_MENU_CHANGE_SELECT, gGlobalSoundSource);
                        }
                    }
                    if (responseSect[3] != NULL){
                        if (gPlayer1Controller->stickY < -10.0f){
                            currSelection = 4;
                            arrowAlpha = 0;
                            responseTimer = 5;
                            play_sound(SOUND_MENU_CHANGE_SELECT, gGlobalSoundSource);
                        }
                    }
                }
                break;
            case 3: 
                arrowPosX = R13_X + 2;
                arrowPosY = R34_Y + 2;
                if (responseTimer == 0){
                    if (responseSect[3] != NULL){
                        if (gPlayer1Controller->stickX > 10.0f){
                            currSelection = 4;
                            arrowAlpha = 0;
                            responseTimer = 5;
                            play_sound(SOUND_MENU_CHANGE_SELECT, gGlobalSoundSource);
                        }
                    }
                    if (responseSect[1] != NULL){
                        if (gPlayer1Controller->stickY > 10.0f){
                            currSelection = 1;
                            arrowAlpha = 0;
                            responseTimer = 5;
                            play_sound(SOUND_MENU_CHANGE_SELECT, gGlobalSoundSource);
                        }
                    }
                }
                break;
            case 4:
                arrowPosX = R24_X + 2;
                arrowPosY = R34_Y + 2;
                if (responseSect[1] != NULL){
                    if (responseSect[2] != NULL){
                        if (gPlayer1Controller->stickX < -10.0f){
                            currSelection = 3;
                            arrowAlpha = 0;
                            responseTimer = 5;
                            play_sound(SOUND_MENU_CHANGE_SELECT, gGlobalSoundSource);
                        }
                    }
                    if (responseSect[1] != NULL){
                        if (gPlayer1Controller->stickY > 10.0f){
                            currSelection = 2;
                            arrowAlpha = 0;
                            responseTimer = 5;
                            play_sound(SOUND_MENU_CHANGE_SELECT, gGlobalSoundSource);
                        }
                    }
                }
        }
    }
    if (responseTimer > 0){
        responseTimer--;
    }
    create_dl_translation_matrix(MENU_MTX_NOPUSH, arrowPosX, arrowPosY, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, .75f, .75f, 1);
    gDPSetEnvColor(gDisplayListHead++, 0xff, 0xd6, 0x3a, arrowAlpha); //ffd63a
    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
    if (gPlayer1Controller->buttonPressed & A_BUTTON){
        execute_jump(JUMP_SECTION, responseOffset[currSelection - 1], responseSect[currSelection - 1]);
        gResponseState = FALSE;
        currSelection = 0;
    } else if (gPlayer1Controller->buttonPressed & B_BUTTON) {
        // Find last non-null response
        u8 lastOption = 4;
        while (lastOption > 0 && responseSect[lastOption - 1] == NULL) {
            lastOption--;
        }
        if (lastOption > 0) {
            execute_jump(JUMP_SECTION, responseOffset[lastOption - 1], responseSect[lastOption - 1]);
            gResponseState = FALSE;
            currSelection = 0;
        }
    }
}

u16 dialog_strlen(const u8 *str) {
    u16 length = 0;
    while (str[length] != DIALOG_CHAR_TERMINATOR) {
        length++;
    }
    return length;
}


void lerp_cam_pos(){
    gCurrEventCamPosVec[0] = approach_f32_symmetric(gCurrEventCamPosVec[0], gEventCamPosVec[0], camPosLerpRate);
    gCurrEventCamPosVec[1] = approach_f32_symmetric(gCurrEventCamPosVec[1], gEventCamPosVec[1], camPosLerpRate);
    gCurrEventCamPosVec[2] = approach_f32_symmetric(gCurrEventCamPosVec[2], gEventCamPosVec[2], camPosLerpRate);
    if ((gCurrEventCamPosVec[0] == gEventCamPosVec[0]) &&
        (gCurrEventCamPosVec[1] == gEventCamPosVec[1]) &&
        (gCurrEventCamPosVec[2] == gEventCamPosVec[2])) { // Only set this once
            gEventCamPos = CAM_MODE_SET;
        }
        
}

void lerp_cam_focus(){
    gCurrEventCamFocusVec[0] = approach_f32_symmetric(gCurrEventCamFocusVec[0], gEventCamFocusVec[0], camFocusLerpRate);
    gCurrEventCamFocusVec[1] = approach_f32_symmetric(gCurrEventCamFocusVec[1], gEventCamFocusVec[1], camFocusLerpRate);
    gCurrEventCamFocusVec[2] = approach_f32_symmetric(gCurrEventCamFocusVec[2], gEventCamFocusVec[2], camFocusLerpRate);
    if ((gCurrEventCamFocusVec[0] == gEventCamFocusVec[0]) &&
        (gCurrEventCamFocusVec[1] == gEventCamFocusVec[1]) &&
        (gCurrEventCamFocusVec[2] == gEventCamFocusVec[2])) { // Only set this once
            gEventCamFocus = CAM_MODE_SET;
        }
        
}

void set_cam_pos(){
    gLakituState.curPos[0] = gCurrEventCamPosVec[0];
    gLakituState.goalPos[0] = gCurrEventCamPosVec[0];
    gLakituState.curPos[1] = gCurrEventCamPosVec[1];
    gLakituState.goalPos[1] = gCurrEventCamPosVec[1];
    gLakituState.curPos[2] = gCurrEventCamPosVec[2];
    gLakituState.goalPos[2] = gCurrEventCamPosVec[2];
}

void set_cam_focus(){
    gLakituState.curFocus[0] = gCurrEventCamFocusVec[0];
    gLakituState.goalFocus[0] = gCurrEventCamFocusVec[0];
    gLakituState.curFocus[1] = gCurrEventCamFocusVec[1];
    gLakituState.goalFocus[1] = gCurrEventCamFocusVec[1];
    gLakituState.curFocus[2] = gCurrEventCamFocusVec[2];
    gLakituState.goalFocus[2] = gCurrEventCamFocusVec[2];
}

void dialog_init(int slot){
    s32 dialog_id = gCurrDialogID[slot];
    u8 **dialogTable = segmented_to_virtual(seg2_dialog_table);
    struct DialogEntry *srcDialog = segmented_to_virtual(dialogTable[dialog_id]);
    
    u8 *dialogStr = segmented_to_virtual(srcDialog->str);
    u16 length = dialog_strlen((const char *)dialogStr) + 1; // Include null terminator

    if (length <= MAX_DIALOG_LENGTH) {
        memcpy(copyDialog[slot], dialogStr, length * sizeof(u8));
    }

    dialogIndex[slot] = 0;
    gDialogState[slot] = EVENT_DIALOG_READ;
    gDialogActive[slot] = TRUE;
}

void dialog_extend(int slot) {
    s32 dialog_id = gCurrDialogID[slot];
    u8 **dialogTable = segmented_to_virtual(seg2_dialog_table);
    struct DialogEntry *srcDialog = segmented_to_virtual(dialogTable[dialog_id]);
    u8 *appendStr = segmented_to_virtual(srcDialog->str);

    // Find current display position
    u16 displayPos = 0;
    while (dialogDisplay[slot][displayPos] != DIALOG_CHAR_TERMINATOR && displayPos < MAX_DIALOG_LENGTH) {
        displayPos++;
    }

    // Find end of current dialog
    u16 endIndex = 0;
    while (copyDialog[slot][endIndex] != DIALOG_CHAR_TERMINATOR && endIndex < MAX_DIALOG_LENGTH) {
        endIndex++;
    }

    // Append new text
    u16 appendLength = dialog_strlen((const char *)appendStr) + 1;
    if (endIndex + appendLength <= MAX_DIALOG_LENGTH) {
        memcpy(&copyDialog[slot][endIndex], appendStr, appendLength * sizeof(u8));
    }

    // Continue from current display position
    gDialogState[slot] = EVENT_DIALOG_READ;
    dialogIndex[slot] = displayPos;
}

void dialog_extend_instant(int slot){
    s32 dialog_id = gCurrDialogID[slot];
    u8 **dialogTable = segmented_to_virtual(seg2_dialog_table);
    struct DialogEntry *srcDialog = segmented_to_virtual(dialogTable[dialog_id]);
    u8 *appendStr = segmented_to_virtual(srcDialog->str); // Assuming your DialogEntry structure has a field for appendStr

    // Find the end of the current dialog
    u16 endIndex = 0;
    while (dialogDisplay[slot][endIndex] != DIALOG_CHAR_TERMINATOR && endIndex < MAX_DIALOG_LENGTH) {
        endIndex++;
    }

    // Check if there's enough space to append
    u16 appendLength = dialog_strlen((const char *)appendStr) + 1; // Include null terminator
    if (endIndex + appendLength <= MAX_DIALOG_LENGTH) {
        // Copy the entire appended string
        memcpy(&dialogDisplay[slot][endIndex], appendStr, appendLength * sizeof(u8));
    }

    // Reset the dialog state to continue reading
    gDialogState[slot] = EVENT_DIALOG_READ;
}

void dialog_instant(int slot){
    s32 dialog_id = gCurrDialogID[slot];
    u8 **dialogTable = segmented_to_virtual(seg2_dialog_table);
    struct DialogEntry *srcDialog = segmented_to_virtual(dialogTable[dialog_id]);

    u8 *dialogStr = segmented_to_virtual(srcDialog->str);
    u16 length = dialog_strlen((const char *)dialogStr); // Get the correct length

    if (length + 1 <= MAX_DIALOG_LENGTH) {
        memcpy(dialogDisplay[slot], dialogStr, length * sizeof(u8));
        dialogDisplay[slot][length] = DIALOG_CHAR_TERMINATOR; // Ensure null terminator
        memcpy(copyDialog[slot], dialogStr, length * sizeof(u8));
        copyDialog[slot][length] = DIALOG_CHAR_TERMINATOR; // Ensure null terminator
    }

    dialogIndex[slot] = length; // Set dialogIndex to the end
    gDialogActive[slot] = TRUE;
    gDialogState[slot] = EVENT_DIALOG_COMPLETE; // Transition to read state for continuous display
}

void dialog_read(int slot){
    currTextEnv[slot][3] = 255;
    if (gPlayer1Controller->buttonPressed & (A_BUTTON | B_BUTTON) && textSkippable[slot] == TRUE) {
        stopWriting = TRUE;
        // Copy the entire remaining string to the buffer safely
        u16 remainingLength = dialog_strlen((const char *)(&copyDialog[slot][dialogIndex[slot]])) + 1;
        if (dialogIndex[slot] + remainingLength <= MAX_DIALOG_LENGTH) {
            memcpy(&dialogDisplay[slot][dialogIndex[slot]], &copyDialog[slot][dialogIndex[slot]], remainingLength * sizeof(u8));
        }
        gDialogState[slot] = EVENT_DIALOG_COMPLETE; // If you want to transition after the copy
    } else {
        // Regular type-on text display
        u16 dialogAdvance;
        for (dialogAdvance = 0; dialogAdvance < 1; dialogAdvance++) {
            if (copyDialog[slot][dialogIndex[slot]] != DIALOG_CHAR_TERMINATOR) {
                if (dialogDelay[slot] == 0) {
                    // Check for color code
                    if (copyDialog[slot][dialogIndex[slot]] == '@' && dialogIndex[slot] + 9 < MAX_DIALOG_LENGTH) {
                        // Copy the entire color code sequence
                        for (int i = 0; i < 9; i++) {
                            dialogDisplay[slot][dialogIndex[slot]] = copyDialog[slot][dialogIndex[slot]];
                            dialogIndex[slot]++;
                        }
                    } else {
                        dialogDisplay[slot][dialogIndex[slot]] = copyDialog[slot][dialogIndex[slot]];
                        dialogDisplay[slot][dialogIndex[slot] + 1] = DIALOG_CHAR_TERMINATOR;

                        switch (copyDialog[slot][dialogIndex[slot]]) {
                            case DIALOG_CHAR_NEWLINE:
                                dialogDelay[slot] = 7;
                                break;
                            case DIALOG_CHAR_SPACE:
                                break; // No delay for space
                            case 0x3F: // period, exclamation, question, comma
                                dialogDelay[slot] = 5;
                                break;
                            case 0xF2: // period, exclamation, question, comma
                                dialogDelay[slot] = 5;
                                break;
                            case 0xF4: // period, exclamation, question, comma
                                dialogDelay[slot] = 5;
                                break;
                            case 0x6F: // period, exclamation, question, comma
                                dialogDelay[slot] = 5;
                                break;
                            case 0xE6: // period, exclamation, question, comma
                                dialogDelay[slot] = 5;
                                break;
                            default:
                                if (gCurrSpeaker != NULL){
                                    play_sound(gCurrSpeaker, gGlobalSoundSource);
                                } else {
                                    play_sound(SOUND_ACTION_BONK, gGlobalSoundSource);
                                }
                                dialogDelay[slot] = 1;
                                break;
                        }
                        dialogIndex[slot]++;
                    }
                } else {
                    dialogDelay[slot]--;
                }
            } else {
                gDialogState[slot] = EVENT_DIALOG_COMPLETE;
            }
        }
    }
}


void render_displaylist(int slot) {
    //print_text(20, 50, "render_displaylist called");
    //print_text_fmt_int(20,200, "op %d", currDisplayListEnv[slot][3]);
    create_dl_ortho_matrix();
    create_dl_translation_matrix(G_MTX_PUSH, currDisplayPos[slot][0], currDisplayPos[slot][1], 0);
    gDPSetEnvColor(gDisplayListHead++, currDisplayListEnv[slot][0], currDisplayListEnv[slot][1], currDisplayListEnv[slot][2], currDisplayListEnv[slot][3]);
    //gDPSetRenderMode(gDisplayListHead++,G_RM_XLU_SURF, G_RM_XLU_SURF2);

    gSPDisplayList(gDisplayListHead++, currentDisplaylists[slot]);    
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    
}


void render_dialog(int slot){
    create_dl_translation_matrix(G_MTX_PUSH, textPos[slot][0], textPos[slot][1], 0);
    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, currTextEnv[slot][0], currTextEnv[slot][1], currTextEnv[slot][2], currTextEnv[slot][3]);
    print_generic_string(0, 0, dialogDisplay[slot]);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
}

void handle_dl_pos_lerp(slot){
    currDisplayPos[slot][0] = approach_f32_symmetric(currDisplayPos[slot][0], displayPos[slot][0], dlPosLerpRate[slot]);
    currDisplayPos[slot][1] = approach_f32_symmetric(currDisplayPos[slot][1], displayPos[slot][1], dlPosLerpRate[slot]);
        if ((currDisplayPos[slot][0] == displayPos[slot][0]) &&
            (currDisplayPos[slot][1] == displayPos[slot][1])) { // Only set this once
            displayPosLerp[slot] = FALSE;
            ////print_text(20, 90, "Lerp complete"); // Only shows when lerp is completed       
        }
}

void handle_dl_env_lerp(slot){
        currDisplayListEnv[slot][0] = approach_s32_symmetric(currDisplayListEnv[slot][0], displayListEnv[slot][0], dlEnvLerpRate[slot]);
        currDisplayListEnv[slot][1] = approach_s32_symmetric(currDisplayListEnv[slot][1], displayListEnv[slot][1], dlEnvLerpRate[slot]);
        currDisplayListEnv[slot][2] = approach_s32_symmetric(currDisplayListEnv[slot][2], displayListEnv[slot][2], dlEnvLerpRate[slot]);
        currDisplayListEnv[slot][3] = approach_s32_symmetric(currDisplayListEnv[slot][3], displayListEnv[slot][3], dlEnvLerpRate[slot]);
        if ((currDisplayListEnv[slot][0] == displayListEnv[slot][0]) &&
            (currDisplayListEnv[slot][1] == displayListEnv[slot][1]) &&
            (currDisplayListEnv[slot][2] == displayListEnv[slot][2]) &&
            (currDisplayListEnv[slot][3] == displayListEnv[slot][3])) {
            displayListEnvLerp[slot] = FALSE;
            ////print_text(20, 90, "Lerp complete"); // Only shows when lerp is completed   
        }
}

void handle_text_env_lerp(slot){
    currTextEnv[slot][0] = approach_s32_symmetric(currTextEnv[slot][0], textEnv[slot][0], textEnvLerpRate[slot]);
    currTextEnv[slot][1] = approach_s32_symmetric(currTextEnv[slot][1], textEnv[slot][1], textEnvLerpRate[slot]);
    currTextEnv[slot][2] = approach_s32_symmetric(currTextEnv[slot][2], textEnv[slot][2], textEnvLerpRate[slot]);
    currTextEnv[slot][3] = approach_s32_symmetric(currTextEnv[slot][3], textEnv[slot][3], textEnvLerpRate[slot]);
    if ((currTextEnv[slot][0] == textEnv[slot][0]) &&
        (currTextEnv[slot][1] == textEnv[slot][1]) &&
        (currTextEnv[slot][2] == textEnv[slot][2]) &&
        (currTextEnv[slot][3] == textEnv[slot][3])) {
            textEnvLerp[slot] = FALSE;
           // //print_text(20, 90, "Lerp complete"); // Only shows when lerp is completed
    }
}

void handle_fov_lerp(void){
    currCustFov = approach_f32_symmetric(currCustFov, custFov, fovLerpRate);
}

// camera commands
CommandStatus event_set_cam_pos_goal(void *args){
    //print_text(20, 120, "event_set_cam_pos called");
    Vec3f* pos = (Vec3f*) args;
    gEventCamPosVec[0] = (*pos)[0];
    gEventCamPosVec[1] = (*pos)[1];
    gEventCamPosVec[2] = (*pos)[2];
    return COMMAND_COMPLETE;
}

CommandStatus event_set_cam_focus_goal(void *args){
    //print_text(20, 140, "event_set_cam_focus called"); // Debugging text
    Vec3f* focus = (Vec3f*) args;
    gEventCamFocusVec[0] = (*focus)[0];
    gEventCamFocusVec[1] = (*focus)[1];
    gEventCamFocusVec[2] = (*focus)[2];
    return COMMAND_COMPLETE;
}

CommandStatus event_move_to_cam_pos(void *args){
    u8 type = *(u8*) args;
    switch (type){
        case CAM_MODE_LERP:
            gEventCamPos = CAM_MODE_INIT_LERP;
            break;
        case CAM_MODE_SET:
            gEventCamPos = CAM_MODE_SET;
            gCurrEventCamPosVec[0] = gEventCamPosVec[0];
            gCurrEventCamPosVec[1] = gEventCamPosVec[1];
            gCurrEventCamPosVec[2] = gEventCamPosVec[2];
            break;
        default:
            gEventCamPos = CAM_MODE_NONE;
            break;
    }
    return COMMAND_COMPLETE;
}

CommandStatus event_move_to_cam_focus(void *args){
    u8 type = *(u8*) args;
    switch (type){
        case CAM_MODE_LERP:
            gEventCamFocus = CAM_MODE_INIT_LERP;
            break;
        case CAM_MODE_SET:
            gEventCamFocus = CAM_MODE_SET;
            gCurrEventCamFocusVec[0] = gEventCamFocusVec[0];
            gCurrEventCamFocusVec[1] = gEventCamFocusVec[1];
            gCurrEventCamFocusVec[2] = gEventCamFocusVec[2];
            break;
        default:
            gEventCamFocus = CAM_MODE_NONE;
            break;
    }
    return COMMAND_COMPLETE;
}

CommandStatus event_move_cam(void *args){
    u8 type = *(u8*) args;
    switch (type){
        case CAM_MODE_LERP:
            gEventCamPos = CAM_MODE_INIT_LERP;
            gEventCamFocus = CAM_MODE_INIT_LERP;
            break;
        case CAM_MODE_SET:
            gEventCamPos = CAM_MODE_SET;
            gEventCamFocus = CAM_MODE_SET;
            gCurrEventCamPosVec[0] = gEventCamPosVec[0];
            gCurrEventCamPosVec[1] = gEventCamPosVec[1];
            gCurrEventCamPosVec[2] = gEventCamPosVec[2];
            gCurrEventCamFocusVec[0] = gEventCamFocusVec[0];
            gCurrEventCamFocusVec[1] = gEventCamFocusVec[1];
            gCurrEventCamFocusVec[2] = gEventCamFocusVec[2];
            break;
    }
    return COMMAND_COMPLETE;
}

CommandStatus event_reset_cam_pos(void *args){
    gEventCamPos = CAM_MODE_NONE;
    return COMMAND_COMPLETE;
}

CommandStatus event_reset_cam_focus(void *args){
    gEventCamFocus = CAM_MODE_NONE;
    return COMMAND_COMPLETE;
}

CommandStatus event_set_cam_mode(void *args){
    int mode = *(int*)args;
    gLakituState.mode = mode;
    return COMMAND_COMPLETE;
}

CommandStatus event_reset_camera(void *args){
    gLakituState.mode = CAMERA_MODE_8_DIRECTIONS;
    fovLerp = FALSE;
    custFov = 45.0f;
    gEventCamPos = CAM_MODE_NONE;
    gEventCamFocus = CAM_MODE_NONE;
    return COMMAND_COMPLETE;
}

CommandStatus event_set_fov(void *args){
    currCustFov = *(float*)args;
    return COMMAND_COMPLETE;
}

CommandStatus event_lerp_fov(void *args){
    currCustFov = sFOVState.fov;
    custFov = *(float*)args;
    fovLerp = TRUE;
    return COMMAND_COMPLETE;
}

CommandStatus event_wait_fov_lerp(void *args){
    if (!fovLerp){
        return COMMAND_COMPLETE;
    } else {
        return COMMAND_IN_PROGRESS;
    }
}

CommandStatus event_should_cam_follow_mario(void *args){
    shouldCamFollowMario = *(Bool8*)args;
    gCurrEventCamFocusVec[0] = gLakituState.focus[0];
    gCurrEventCamFocusVec[1] = gLakituState.focus[1];
    gCurrEventCamFocusVec[2] = gLakituState.focus[2];
    gCurrEventCamPosVec[0] = gLakituState.pos[0];
    gCurrEventCamPosVec[1] = gLakituState.pos[1];
    gCurrEventCamPosVec[2] = gLakituState.pos[2];
    return COMMAND_COMPLETE;
}

CommandStatus event_shake_screen(void *args){
    shakeType = *(s16*) args;
    return COMMAND_COMPLETE;
}

CommandStatus event_stop_screen_shake(void *args){
    shakeType = NULL;
    return COMMAND_COMPLETE;
}

CommandStatus event_set_cam_pos_lerp_rate(void *args){
    float Lerp = *(float*) args;
    camPosLerpRate = Lerp;
    return COMMAND_COMPLETE;
}

CommandStatus event_wait_cam_pos_lerp(void *args) {
    if (gEventCamPos == CAM_MODE_SET) {
        return COMMAND_COMPLETE;
    } else {
        return COMMAND_IN_PROGRESS;
    }
}

CommandStatus event_set_cam_focus_lerp_rate(void *args){
    camFocusLerpRate = *(float*) args;
    return COMMAND_COMPLETE;
}

CommandStatus event_wait_cam_focus_lerp(void *args) {
     if (gEventCamFocus == CAM_MODE_SET) {
        return COMMAND_COMPLETE;
    } else {
        return COMMAND_IN_PROGRESS;
    }
}

CommandStatus event_set_cam_fov_lerp_rate(void *args){
    fovLerpRate = *(float*) args;
    return COMMAND_COMPLETE;
}

//generic commands
CommandStatus event_wait(void *args){
    //print_text(20, 160, "event_wait called"); // Debugging text
    int frames = *(int*)args;
    static int frameCount = 0;
    if (frameCount < frames) {
        frameCount++;
        return COMMAND_IN_PROGRESS;
    } else {
        frameCount = 0;
        return COMMAND_COMPLETE;
    }
}

CommandStatus event_set_state(void *args) {
    gEventState = *(int*)args;
    return COMMAND_COMPLETE;
}

CommandStatus event_press_button(void *args){
    int button = *(int *)args;
    if (gPlayer1Controller->buttonPressed & button) {
        return COMMAND_COMPLETE;
    } else {
        return COMMAND_IN_PROGRESS;
    }
}

//waits for one of monty's cards to be selected, then continues the event.
CommandStatus event_monty_wait(void *args){
    ObjActions* behObj = (ObjActions*) args;
    if (eventObjects[behObj->slot] == NULL){
        return COMMAND_COMPLETE; //return the command if there's no monty mole for some reason
    }
    if (eventObjects[behObj->slot]->oMontyMoleGameState == 3) {
        return COMMAND_COMPLETE;
    } else {
        return COMMAND_IN_PROGRESS; //wait until the gamestate progresses to 3
    }
}


int find_section_start(int sectionID) {
    for (int i = 0; i < MAX_COMMANDS; i++) {
        if (workingCommands[i].command == event_start_section) {
            int* startSectionID = (int*)workingCommands[i].args;
            if (*startSectionID == sectionID) {
                return i;
            }
        }
    }
    return FALSE;
}
void execute_jump(int type, int value, int sectionID) {
    int newIndex = currentCommandIndex;
    int sectionStart;

    switch (type) {
        case JUMP_FORWARD:
            newIndex += value;
            break;
        case JUMP_BACKWARD:
            newIndex -= value;
            break;
        case JUMP_ABS:
            newIndex = value - 1;
            break;
        case JUMP_SECTION:
            // Locate the start of the section by ID
            sectionStart = find_section_start(sectionID);
            if (sectionStart != -1) {
                newIndex = sectionStart + value;
            }
            break;
    }

    // Adjust command statuses if moving backward
    if (newIndex < currentCommandIndex) {
        for (int i = newIndex; i < currentCommandIndex; i++) {
            if (workingCommands[i].status == COMMAND_COMPLETE) {
                workingCommands[i].status = COMMAND_IN_PROGRESS;
            }
        }
    }

    currentCommandIndex = newIndex;
}

CommandStatus event_jump(void *args){
    JumpArgs* jumpArgs = (JumpArgs*) args;
    execute_jump(jumpArgs->commandType,jumpArgs->value, 0);
    return COMMAND_COMPLETE;
}

CommandStatus event_init(void *args){
    for (int i = 0; i < MAX_DISPLAYLISTS; i++) {
        dlPosLerpRate[i] = 8;  
        dlEnvLerpRate[i] = 8;  
    }
    for (int j = 0; j < MAX_DIALOGS; j++) {
        textEnvLerpRate[j] = 8;  
    }
    // Allocate memory for each slot based on its needs
    dialogDisplay[0] = mainDialogDisplay;
    copyDialog[0] = mainCopyDialog;
    for (int i = 1; i < MAX_DIALOGS; i++) {
        dialogDisplay[i] = responseDialogDisplay[i - 1];
        copyDialog[i] = responseCopyDialog[i - 1];
    }

    
    return COMMAND_COMPLETE;
}

CommandStatus event_start_section(void *args) {
    return COMMAND_COMPLETE;
}

CommandStatus event_jump_section(void *args) {
    SectionArgs* sectArgs = (SectionArgs*)args;
    execute_jump(JUMP_SECTION, sectArgs->offset, sectArgs->section);
    return COMMAND_COMPLETE;
}

CommandStatus event_timestop(void *args){
    enable_time_stop_including_mario();
    return COMMAND_COMPLETE;
}

CommandStatus event_timestart(void *args){
    disable_time_stop_including_mario();
    return COMMAND_COMPLETE;
}

CommandStatus event_stop(void *args){
    for (int i = 0; i < MAX_DISPLAYLISTS; ++i) {
        currentDisplaylists[i] = NULL;
    }
    for (int j = 0; j < MAX_DIALOGS; ++j) {
        gDialogState[j] = EVENT_DIALOG_NONE;
        dialogIndex[j] = 0;
        memset(copyDialog[j], DIALOG_CHAR_TERMINATOR, sizeof(copyDialog[j]));
        memset(dialogDisplay[j], DIALOG_CHAR_TERMINATOR, sizeof(dialogDisplay[j]));
    }
    for (int l = 0; l < MAX_OBJECTS; l++){
        eventObjects[l] = NULL;
    }
    disable_time_stop_including_mario();
    //gMarioState->controller = &gControllers[0];
    gEventState = 255;
    return COMMAND_COMPLETE;
}

CommandStatus event_if_else(void *args) {
    IfElseArgs* ifElseArgs = (IfElseArgs*) args;
    int value1 = *(uint8_t *)(ifElseArgs->val1);
    int value2 = ifElseArgs->isConst ? ifElseArgs->val2.constVal : *(ifElseArgs->val2.var);
    Bool8 conditionMet = FALSE;

    // Evaluate the condition based on argType
    switch (ifElseArgs->argType) {
        case GREATER_THAN:
            conditionMet = (value1 > value2);
            break;
        case GREATER_THAN_OR_EQUAL:
            conditionMet = (value1 >= value2);
            break;
        case EQUAL:
            conditionMet = (value1 == value2);
            break;
        case NOT_EQUAL:
            conditionMet = (value1 != value2);
            break;
        case LESS_THAN:
            conditionMet = (value1 < value2);
            break;
        case LESS_THAN_OR_EQUAL:
            conditionMet = (value1 <= value2);
            break;
    }

    // Execute the appropriate jump based on whether the condition was met
    if (conditionMet) {
        execute_jump(JUMP_SECTION, ifElseArgs->jumpIndex, ifElseArgs->jumpSect);
    } else if (ifElseArgs->canElse == ELSE) {
        execute_jump(JUMP_SECTION, ifElseArgs->jumpIndex2, ifElseArgs->jumpSect2);
    }

    return COMMAND_COMPLETE;
}

CommandStatus event_set_value(void *args) {
    SetVarArgs* Vargs = (SetVarArgs *)args;

    if (Vargs == NULL || Vargs->var == NULL) {
        //print_text(20,20,"Error: Null pointer detected in event_set_value!\n");
        return COMMAND_IN_PROGRESS;  // Early return to avoid dereferencing a null pointer
    }
    *(uint8_t *)(Vargs->var) = Vargs->val;  // Dereference the pointer and set the value
    //set_mario_action(gMarioState, ACT_PLAYER_BOWSER_IDLE, 0);
    ////print_text_fmt_int(20,40,"gp1c %d", gPlayer1Character);
    return COMMAND_COMPLETE;
}

CommandStatus event_queue_event(void *args){
    EventType event = *(EventType*) args;
    queuedEvent = event;
    return COMMAND_COMPLETE;
}

CommandStatus event_witch_read_fun_fact(void *args) {
    gCurrDialogID[SLOT_0] = gWitchInterestingCardDialog;
    gDialogState[SLOT_0] = EVENT_DIALOG_INIT;
    return COMMAND_COMPLETE;
}

CommandStatus event_witch_check_card_dialog(void *args) {
    // No need for args - we directly access the global variable
        if (gWitchInterestingCardDialog != 0) {
            execute_jump(JUMP_FORWARD, 1, 0); // Skip next command if dialog is nonzero
            return COMMAND_COMPLETE;
        } else {
            return COMMAND_COMPLETE;
        }
}


CommandStatus event_check_card_limit(void *args) {
    // No need for args - we directly access the global variable
    u8 size = find_deck_size(MasterDeck, DECK_MAX);

    if (size >= DECK_MAX) {
        return COMMAND_COMPLETE;
    } else {
        execute_jump(JUMP_FORWARD, 1, 0); //Skip next command if deck is smaller than max
        return COMMAND_COMPLETE;
    }
}


//player commands

CommandStatus event_player_input(void *args){
    Bool8 inControl = *(Bool8*)args;
    if (inControl){
        gMarioState->controller = &gControllers[0];
        return COMMAND_COMPLETE;
    } else {
        gMarioState->controller = &gControllers[5];
        return COMMAND_COMPLETE;
    }
}

CommandStatus event_set_player_pos(void *args){
    Vec3f* pos = (Vec3f*) args;
    gMarioState->pos[0] = (*pos)[0];
    gMarioState->pos[1] = (*pos)[1];
    gMarioState->pos[2] = (*pos)[2];
    return COMMAND_COMPLETE;
}

CommandStatus event_add_player_pos(void *args){
    Vec3f* pos = (Vec3f*) args;
    gMarioState->pos[0] += (*pos)[0];
    gMarioState->pos[1] += (*pos)[1];
    gMarioState->pos[2] += (*pos)[2];
    return COMMAND_COMPLETE;
}

CommandStatus event_set_player_action(void *args){
    u32 action = *(u32*) args;
    set_mario_action(gMarioState, action, 0);
    return COMMAND_COMPLETE;
}

CommandStatus event_set_player_animation(void *args){
    set_mario_animation(gMarioState, *(s32*) args);
    return COMMAND_COMPLETE;
}

//dialog commands
CommandStatus event_read_dialog(void *args){
    DialogArgs* dialog = (DialogArgs*) args;
    gCurrDialogID[dialog->slot] = dialog->dialogID;
    gDialogState[dialog->slot] = EVENT_DIALOG_INIT;
    return COMMAND_COMPLETE;
}

CommandStatus event_extend_dialog(void *args){
    DialogArgs* dialog = (DialogArgs*) args;
    gCurrDialogID[dialog->slot] = dialog->dialogID;
    gDialogState[dialog->slot] = EVENT_DIALOG_EXTEND;
    return COMMAND_COMPLETE;
}

CommandStatus event_instant_extend_dialog(void *args){
    DialogArgs* dialog = (DialogArgs*) args;
    gCurrDialogID[dialog->slot] = dialog->dialogID;
    gDialogState[dialog->slot] = EVENT_DIALOG_EXTEND_INSTANT;
    return COMMAND_COMPLETE;
}

CommandStatus event_instant_dialog(void *args){
    DialogArgs* dialog = (DialogArgs*) args;
    gCurrDialogID[dialog->slot] = dialog->dialogID;
    gDialogState[dialog->slot] = EVENT_DIALOG_INSTANT;
    return COMMAND_COMPLETE;
}

CommandStatus event_dialog_speaker(void *args){
    gCurrSpeaker = *(int*)args;
    return COMMAND_COMPLETE;
}

CommandStatus event_dialog_speaker_name(void *args){
    gCurrSpeakerName = *(int*)args;
    return COMMAND_COMPLETE;
}

CommandStatus event_clear_dialog(void *args){
    int slot = *(int*) args;
    textPos[slot][0] = 5;
    textPos[slot][1] = 55;
    gDialogState[slot] = EVENT_DIALOG_NONE;
    dialogIndex[slot] = 0;
    memset(copyDialog[slot], DIALOG_CHAR_TERMINATOR, sizeof(copyDialog[slot]));
    memset(dialogDisplay[slot], DIALOG_CHAR_TERMINATOR, sizeof(dialogDisplay[slot]));
    return COMMAND_COMPLETE;
}

CommandStatus event_clear_all_dialogs(void *args){
    for (int i = 0; i < MAX_DIALOGS -1; ++i) {
        gDialogState[i] = EVENT_DIALOG_NONE;
        dialogIndex[i] = 0;
        memset(copyDialog[i], DIALOG_CHAR_TERMINATOR, sizeof(copyDialog[i]));
        memset(dialogDisplay[i], DIALOG_CHAR_TERMINATOR, sizeof(dialogDisplay[i]));
    }
    return COMMAND_COMPLETE;
}

CommandStatus event_can_skip_text(void *args){
    TextSkipArgs* arg = (TextSkipArgs*) args;
    textSkippable[arg->slot] = arg->skippable;
    return COMMAND_COMPLETE;
}

CommandStatus event_wait_dialog(void *args){
    int slot = *(int*) args;
    if (gDialogState[slot] == EVENT_DIALOG_COMPLETE){
        return COMMAND_COMPLETE;
    } else {
        return COMMAND_IN_PROGRESS;
    }
}

CommandStatus event_set_text_env(void *args){
    DisplayEnvArgs* arg = (DisplayEnvArgs*) args;
    currTextEnv[arg->slot][0] = arg->displayEnv[0];
    currTextEnv[arg->slot][1] = arg->displayEnv[1];
    currTextEnv[arg->slot][2] = arg->displayEnv[2];
    currTextEnv[arg->slot][3] = arg->displayEnv[3];
    return COMMAND_COMPLETE;
}

CommandStatus event_set_text_pos(void *args){
    DLPosArg* posArgs = (DLPosArg*) args;
    textPos[posArgs->slot][0] = posArgs->pos[0];
    textPos[posArgs->slot][1] = posArgs->pos[1];
    return COMMAND_COMPLETE;
}

CommandStatus event_respondable_dialog(void *args){
    DialogOption* options = (DialogOption*) args;
    for (int i = 0; i < 4; i++) {  // Assuming exactly 4 options
            responseSect[i] = options[i].segment;
            responseOffset[i] = options[i].offset;
        // Process each dialog option as needed
    }
    gResponseState = TRUE;
    currSelection = 1;
    return COMMAND_COMPLETE;
}

CommandStatus event_wait_respondable_dialog(void *args){
    if (gResponseState == TRUE){
        return COMMAND_IN_PROGRESS;
    } else {
        return COMMAND_COMPLETE;
    }
}


CommandStatus event_lerp_text_env(void *args) {
    DisplayEnvArgs* envArgs = (DisplayEnvArgs*) args;
    textEnvLerp[envArgs->slot] = TRUE;
    textEnv[envArgs->slot][0] = envArgs->displayEnv[0];
    textEnv[envArgs->slot][1] = envArgs->displayEnv[1];
    textEnv[envArgs->slot][2] = envArgs->displayEnv[2];
    textEnv[envArgs->slot][3] = envArgs->displayEnv[3];
    return COMMAND_COMPLETE;
}

CommandStatus event_lerp_all_text_env(void *args) {
    DisplayEnvArgs* envArgs = (DisplayEnvArgs*) args;
    for (u8 i = 0; i < 6; i++){
        textEnvLerp[i] = TRUE;
        textEnv[i][0] = envArgs->displayEnv[0];
        textEnv[i][1] = envArgs->displayEnv[1];
        textEnv[i][2] = envArgs->displayEnv[2];
        textEnv[i][3] = envArgs->displayEnv[3];
    }
    return COMMAND_COMPLETE;
}

CommandStatus event_set_text_env_lerp_rate(void *args){
    LerpRateArgs* Lerp = (LerpRateArgs*) args;
    textEnvLerpRate[Lerp->slot] = (u8) Lerp->value;
    return COMMAND_COMPLETE;
}

CommandStatus event_wait_text_lerp(void *args){
    int slot = *(int*) args;
    if (textEnvLerp[slot] == FALSE){
        return COMMAND_COMPLETE;
    } else {
        return COMMAND_IN_PROGRESS;
    }
}

//sound commands
CommandStatus event_play_sound(void *args){
    int eventSound = *(int*)args;
    play_sound(eventSound, gGlobalSoundSource);
    return COMMAND_COMPLETE;
}

CommandStatus event_set_music(void *args){
    int seq = *(int*)args;
    play_music(SEQ_PLAYER_LEVEL, SEQUENCE_ARGS(4, seq), 0);
    return COMMAND_COMPLETE;
}

CommandStatus event_stop_music(void *args){
    s16 currMusic = get_current_background_music();
    stop_background_music(SEQUENCE_ARGS(4,currMusic));
}

CommandStatus event_fade_out_music(void *args){
    s16 currSeq = get_current_background_music();
    u16 timer = *(u16*)args;
    struct SequencePlayer *seqPlayer = &gSequencePlayers[SEQ_PLAYER_LEVEL];
    fadeout_background_music(currSeq, timer);
    return COMMAND_COMPLETE;
}

//displaylist commands
CommandStatus event_render_dl(void *args) {
    DisplayListArgs* dlArgs = (DisplayListArgs*) args;
    if (dlArgs->slot >= 0 && dlArgs->slot < MAX_DISPLAYLISTS) {
        currentDisplaylists[dlArgs->slot] = dlArgs->displayList;
        //print_text(20, 90, "dl rendered");
        return COMMAND_COMPLETE;
    }
}

CommandStatus event_set_dl_env(void *args) {
    DisplayEnvArgs* envArgs = (DisplayEnvArgs*) args;
    currDisplayListEnv[envArgs->slot][0] = envArgs->displayEnv[0];
    currDisplayListEnv[envArgs->slot][1] = envArgs->displayEnv[1];
    currDisplayListEnv[envArgs->slot][2] = envArgs->displayEnv[2];
    currDisplayListEnv[envArgs->slot][3] = envArgs->displayEnv[3];
    displayListEnv[envArgs->slot][0] = envArgs->displayEnv[0];
    displayListEnv[envArgs->slot][1] = envArgs->displayEnv[1];
    displayListEnv[envArgs->slot][2] = envArgs->displayEnv[2];
    displayListEnv[envArgs->slot][3] = envArgs->displayEnv[3];
    gDLState[envArgs->slot] = DL_UNINITIALIZED;
    return COMMAND_COMPLETE;
}

CommandStatus event_lerp_dl_env(void *args) {
    DisplayEnvArgs* envArgs = (DisplayEnvArgs*) args;
    //print_text(20, 60, "event_lerp_dl_env called");

    displayListEnvLerp[envArgs->slot] = TRUE;
    displayListEnv[envArgs->slot][0] = envArgs->displayEnv[0];
    displayListEnv[envArgs->slot][1] = envArgs->displayEnv[1];
    displayListEnv[envArgs->slot][2] = envArgs->displayEnv[2];
    displayListEnv[envArgs->slot][3] = envArgs->displayEnv[3];
    gDLState[envArgs->slot] = DL_UNINITIALIZED;

    return COMMAND_COMPLETE;
}

CommandStatus event_set_dl_env_lerp_rate(void *args){
    LerpRateArgs* Lerp = (LerpRateArgs*) args;
    dlEnvLerpRate[Lerp->slot] = (u8) Lerp->value;
    return COMMAND_COMPLETE;
}

CommandStatus event_set_dl_pos_lerp_rate(void *args){
    LerpRateArgs* Lerp = (LerpRateArgs*) args;
    dlPosLerpRate[Lerp->slot] = Lerp->value;
    return COMMAND_COMPLETE;
}

CommandStatus event_wait_dl_env_lerp(void *args){
    int slot = *(int*) args;
    if (displayListEnvLerp[slot] == FALSE){
        return COMMAND_COMPLETE;
    } else {
        return COMMAND_IN_PROGRESS;
    }
}

CommandStatus event_stop_rendering_dl(void *args){
    int slot = *(int*) args;
    currDisplayListEnv[slot][0] = 255;
    currDisplayListEnv[slot][1] = 255;
    currDisplayListEnv[slot][2] = 255;
    currDisplayListEnv[slot][3] = 255;
    currentDisplaylists[slot] = NULL;
    return COMMAND_COMPLETE;
}

CommandStatus event_clear_all_dl(void *args) {
    for (int i = 0; i < MAX_DISPLAYLISTS; ++i) {
        currentDisplaylists[i] = NULL;
    }
    //print_text(20, 90, "All display lists cleared");
    return COMMAND_COMPLETE;
}

CommandStatus event_dma_set(void *args){
    DMArg* DMArgs = (DMArg*) args;
    u8 *texture_location_in_ram = segmented_to_virtual(DMArgs->texture);
    dma_read(texture_location_in_ram,(DMArgs->frame*DMArgs->TMEM)+DMArgs->segment,(DMArgs->frame*DMArgs->TMEM)+DMArgs->segment+DMArgs->TMEM);
    return COMMAND_COMPLETE;
}

CommandStatus event_set_dl_pos(void *args){
    DLPosArg* posArg = (DLPosArg*) args;
    currDisplayPos[posArg->slot][0] = posArg->pos[0];
    currDisplayPos[posArg->slot][1] = posArg->pos[1];
    return COMMAND_COMPLETE;
}

CommandStatus event_lerp_dl_pos(void *args){
    DLPosArg* posArg = (DLPosArg*) args;
    displayPos[posArg->slot][0] = posArg->pos[0];
    displayPos[posArg->slot][1] = posArg->pos[1];
    displayPosLerp[posArg->slot] = TRUE;
    return COMMAND_COMPLETE;
}

CommandStatus event_wait_dl_pos_lerp(void *args){
    int slot = *(int*) args;
    if (displayPosLerp[slot] == FALSE){
        return COMMAND_COMPLETE;
    } else {
        return COMMAND_IN_PROGRESS;
    }
}

CommandStatus event_render_hud(void *args){
    renderHud = *(Bool8*) args;
    return COMMAND_COMPLETE;
}

CommandStatus event_set_all_env_lerps(void *args){
    int rate = *(int*) args;
    for (int i = 0; i < MAX_DISPLAYLISTS; i++){
        dlEnvLerpRate[i] = rate;
    }
    for (int j = 0; j < MAX_DIALOGS; j++){
        textEnvLerpRate[j] = rate;
    }
    return COMMAND_COMPLETE;
}

//object commands
CommandStatus event_spawn_obj_abs(void *args){
    ObjArgs* envObj =  (ObjArgs*) args;
    eventObjects[envObj->slot] = spawn_object_abs_with_rot(o, 0, envObj->model, envObj->behavior,envObj->posX, envObj->posY, envObj->posZ, 0, envObj->yaw, 0);
    return COMMAND_COMPLETE;
}

CommandStatus event_set_obj_yaw(void *args){
    ObjActions* actObj =  (ObjActions*) args;
    if (eventObjects[actObj->slot] == NULL){
        return COMMAND_COMPLETE;
    }
    eventObjects[actObj->slot]->oFaceAngleYaw = actObj->value;
    eventObjects[actObj->slot]->oMoveAngleYaw = actObj->value;
    return COMMAND_COMPLETE;
}

CommandStatus event_set_obj_action(void *args){
    ObjActions* behObj =  (ObjActions*) args;
    if (eventObjects[behObj->slot] == NULL){
        return COMMAND_COMPLETE;
    }
    eventObjects[behObj->slot]->oAction = behObj->value;
    return COMMAND_COMPLETE;
}

CommandStatus event_set_obj_subaction(void *args){
    ObjActions* behObj =  (ObjActions*) args;
    if (eventObjects[behObj->slot] == NULL){
        return COMMAND_COMPLETE;
    }
    eventObjects[behObj->slot]->oSubAction = behObj->value;
    return COMMAND_COMPLETE;
}

CommandStatus event_mark_obj_for_deletion(void *args){
    int slot = *(int*) args;
    if (eventObjects[slot] == NULL){
        return COMMAND_COMPLETE;
    }
    mark_obj_for_deletion(eventObjects[slot]);
    return COMMAND_COMPLETE;
}

CommandStatus event_find_obj_with_bhv_and_param(void *args){
    BehArgs* behObj =  (BehArgs*) args;
    eventObjects[behObj->slot] = find_object_with_behaviors_bparam(behObj->behavior, behObj->behParam, behObj->behValue);
    return COMMAND_COMPLETE;
}

CommandStatus event_set_obj_bparam(void *args){
    BehArgs* behObj =  (BehArgs*) args;
    if (eventObjects[behObj->slot] == NULL){
        return COMMAND_COMPLETE;
    }
    struct Object* obj = eventObjects[behObj->slot];
    SET_BPARAM(obj->oBehParams , behObj->behValue, behObj->behParam, 1);
    obj->oBehParams2ndByte = GET_BPARAM2(obj->oBehParams);
    return COMMAND_COMPLETE;
}

CommandStatus event_clear_obj_slot(void *args){
    int slot = *(int*) args;
    eventObjects[slot] = NULL;
    return COMMAND_COMPLETE;
}

CommandStatus event_set_obj_pos(void *args){
    ObjArgs* objPos = (ObjArgs*) args;
    if (eventObjects[objPos->slot] == NULL){
        return COMMAND_COMPLETE;
    }
    struct Object* obj = eventObjects[objPos->slot];
    obj->oPosX = objPos->posX;
    obj->oPosY = objPos->posY;
    obj->oPosZ = objPos->posZ;
    return COMMAND_COMPLETE;
}

CommandStatus event_add_obj_pos(void *args){
    ObjArgs* objPos = (ObjArgs*) args;
    if (eventObjects[objPos->slot] == NULL){
        return COMMAND_COMPLETE;
    }
    struct Object* obj = eventObjects[objPos->slot];
    obj->oPosX += objPos->posX;
    obj->oPosY += objPos->posY;
    obj->oPosZ += objPos->posZ;
    return COMMAND_COMPLETE;
}

CommandStatus event_set_obj_anim(void *args){
    ObjActions* objAction = (ObjActions*) args;
    if (eventObjects[objAction->slot] == NULL){
        return COMMAND_COMPLETE;
    }
    obj_init_animation(eventObjects[objAction->slot], objAction->value);
    return COMMAND_COMPLETE;
}

CommandStatus event_set_obj_model(void *args){
    ObjActions* objAction = (ObjActions*) args;
    if (eventObjects[objAction->slot] == NULL){
        return COMMAND_COMPLETE;
    }
    obj_set_model(eventObjects[objAction->slot], (u16)objAction->value);
    return COMMAND_COMPLETE;
}

CommandStatus event_replace_obj(void *args){
    ObjArgs* envObj =  (ObjArgs*) args;
    if (eventObjects[envObj->slot] == NULL){
        return COMMAND_COMPLETE;
    } else {
    struct Object* obj = eventObjects[envObj->slot];
    s16 posX = obj->oPosX;
    s16 posY = obj->oPosY;
    s16 posZ = obj->oPosZ;
    s16 yaw = obj->oFaceAngleYaw;
    mark_obj_for_deletion(obj);
    eventObjects[envObj->slot] = NULL;
    eventObjects[envObj->slot] = spawn_object_abs_with_rot(o, 0, envObj->model, envObj->behavior, posX, posY, posZ, 0, yaw, 0);
    return COMMAND_COMPLETE;
    }
}

CommandStatus event_cam_pos_to_obj(void *args) {
    CamOptions* camOptions = (CamOptions*) args;
    int slot = camOptions->slot;

    if (eventObjects[slot] == NULL) {
        return COMMAND_COMPLETE;
    }

    struct Object* obj = eventObjects[slot];

    // Vector from the object to the current camera position (in the XZ plane)
    f32 dx = gCamera->pos[0] - obj->oPosX;
    f32 dz = gCamera->pos[2] - obj->oPosZ;

    // Calculate the distance from the object to the current camera position in the XZ plane
    f32 dist = sqrtf(dx * dx + dz * dz);

    f32 targetX, targetZ;

    if (dist > 0.0001f) { // Avoid division by zero or near-zero values
        // Normalize the vector and scale by the desired radius
        targetX = obj->oPosX + (dx / dist) * camOptions->radius;
        targetZ = obj->oPosZ + (dz / dist) * camOptions->radius;
    } else {
        // If the camera is very close to the object, just place it directly at an arbitrary angle
        // You might want to handle this differently based on your game logic
        targetX = obj->oPosX + camOptions->radius;
        targetZ = obj->oPosZ;
    }

    gEventCamPosVec[0] = targetX;
    gEventCamPosVec[1] = obj->oPosY + camOptions->offsetY;
    gEventCamPosVec[2] = targetZ;

    return COMMAND_COMPLETE;
}


CommandStatus event_cam_focus_to_obj(void *args){
    int slot = *(int*) args;
    if (eventObjects[slot] == NULL){
        return COMMAND_COMPLETE;
    }
    struct Object* obj = eventObjects[slot];
    gEventCamFocusVec[0] = obj->oPosX;
    gEventCamFocusVec[1] = obj->oPosY;
    gEventCamFocusVec[2] = obj->oPosZ;
    return COMMAND_COMPLETE;
}

//custom event commands
CommandStatus event_switch_npc_menu_dialog(void *args){
    DialogArgs* dialog = (DialogArgs*) args;
    if (NPCMenu == 0) {
        gCurrDialogID[0] = dialog->slot;
    } else {
        gCurrDialogID[0] = dialog->dialogID;
    }
    gDialogState[0] = EVENT_DIALOG_INIT;
    return COMMAND_COMPLETE;
}

CommandStatus event_npc_menu(void *args){
    NPCMenu = *(Bool8*) args;
    return COMMAND_COMPLETE;
}
extern u8 activeCount;
CommandStatus event_vivian_card_check(void *args){
    u8 type = *(u8*) args;
    u8 vivianIndex;
    u16 size;
    memset(ShuffleDeck, 0, sizeof(ShuffleDeck));
    switch (type){
        case TYPE_ACTIVE:
            vivianMenuType = TYPE_ACTIVE;
            size = find_deck_size(MasterDeck, DECK_MAX);
            vivianIndex = 0;
            for (u8 i = 0; i < size; i++) {
                if (MasterDeck[i].card_type == TYPE_ACTIVE) {
                    if (MasterDeck[i].max_uses < Active_Cards[MasterDeck[i].enum_id].max_uses) {
                        ShuffleDeck[vivianIndex] = MasterDeck[i];
                        ShuffleDeck[vivianIndex].base_price = ((abs(Active_Cards[MasterDeck[i].enum_id].base_price) / (Active_Cards[MasterDeck[i].enum_id].max_uses)) + 5);
                        ShuffleDeck[vivianIndex].min_uses = i;
                        vivianIndex++;
                    }
                }
            }
            if (vivianIndex > 0) {
                return COMMAND_COMPLETE;
            } else {
                gCurrDialogID[0] = DIALOG_263; // sorry mario you don't have any cards to enhance
                gDialogState[0] = EVENT_DIALOG_INIT;
                execute_jump(JUMP_SECTION, 27, 0);
            }
            return COMMAND_COMPLETE;
        break;
    case TYPE_PASSIVE:
        vivianMenuType = TYPE_PASSIVE;
        // Check if any permanent passive slots are filled.
            if (gPermaPassives[0] != 0 && gPermaPassives[1] != 0 && gPermaPassives[2] != 0) {
                // Reverse event with "too many laminated cards" dialog.
                gCurrDialogID[0] = DIALOG_264;
                gDialogState[0] = EVENT_DIALOG_INIT;
                execute_jump(JUMP_SECTION, 27, 0);
                return COMMAND_COMPLETE;
            }

        size = find_deck_size(MasterDeck, DECK_MAX);
        vivianIndex = 0;

        for (u8 i = 0; i < size; i++) {
            if (MasterDeck[i].card_type == TYPE_PASSIVE && MasterDeck[i].enum_id != PASSIVE_NONE && MasterDeck[i].enum_id != PASSIVE_EXODIA_5 && MasterDeck[i].max_uses > 0) {  // Assuming max_uses means remaining uses
                ShuffleDeck[vivianIndex] = MasterDeck[i];
                ShuffleDeck[vivianIndex].min_uses = i;
                ShuffleDeck[vivianIndex].base_price = 100;
                vivianIndex++;
            }
        }

        if (vivianIndex == 0) {
            // Reverse event with "no passive cards" dialog.
            gCurrDialogID[0] = DIALOG_265;
            gDialogState[0] = EVENT_DIALOG_INIT;
            execute_jump(JUMP_SECTION, 27, 0);
            return COMMAND_COMPLETE;
        }

        return COMMAND_COMPLETE;
    case TYPE_SPECIAL: //actually contains all cards, used for destroying
        vivianMenuType = TYPE_SPECIAL;
        vivianIndex = 0;
        activeCount = 0;
        Bool8 permanentSkipped = FALSE;
        size = find_deck_size(MasterDeck, DECK_MAX);
        for (u8 i = 0; i < size; i++){
            if ((gLoadedCostume == STARTER_ABC) && (MasterDeck[i].enum_id == ACTIVE_CARD_BUTTON_LOCK) && (MasterDeck[i].card_type == TYPE_ACTIVE)) {
                // If we have a permanent copy to skip and it's still available.
                if (!permanentSkipped) {
                    permanentSkipped = TRUE;
                    continue;  // Skip the permanent copy.
                }
            }
            if ((gLoadedCostume == STARTER_PIZZA) && (MasterDeck[i].enum_id == SPECIAL_PIZZA_TIME) && (MasterDeck[i].card_type == TYPE_SPECIAL)) {
                // If we have a permanent copy to skip and it's still available.
                if (!permanentSkipped) {
                    permanentSkipped = TRUE;
                    continue;  // Skip the permanent copy.
                }
            }
            if ((gLoadedCostume == STARTER_WARIO) && (MasterDeck[i].enum_id == SPECIAL_PIZZA_TIME) && (MasterDeck[i].card_type == TYPE_SPECIAL)) {
                // If we have a permanent copy to skip and it's still available.
                if (!permanentSkipped) {
                    permanentSkipped = TRUE;
                    continue;  // Skip the permanent copy.
                }
            }
            if ((gLoadedCostume == STARTER_IRON) && (MasterDeck[i].enum_id == SPECIAL_1_HEALTH) && (MasterDeck[i].card_type == TYPE_SPECIAL)) {
                // If we have a permanent copy to skip and it's still available.
                if (!permanentSkipped) {
                    permanentSkipped = TRUE;
                    continue;  // Skip the permanent copy.
                }
            }
            ShuffleDeck[vivianIndex] = MasterDeck[i];
            ShuffleDeck[vivianIndex].min_uses = i;
            ShuffleDeck[vivianIndex].base_price = MAX((abs(ShuffleDeck[vivianIndex].base_price) + 10), 50);
            if (MasterDeck[i].card_type == TYPE_ACTIVE){
                activeCount++;
            }
            vivianIndex++;
        }
        if (activeCount <= 1){
            gCurrDialogID[0] = DIALOG_266;
            gDialogState[0] = EVENT_DIALOG_INIT;
            execute_jump(JUMP_SECTION, 27, 0);
            return COMMAND_COMPLETE;
        }
        return COMMAND_COMPLETE;
        break;
    
    }
    //if all else fails just return
    return COMMAND_COMPLETE;
}

CommandStatus event_check_run_in_progress(void *args){
    if (gRunActive){
        
    }
}

CommandStatus event_check_coin_count(void *args){
    u16 coins = *(u16*) args;
    if (gTotalCoins >= coins){
        gTotalCoins -= coins;
        gMarioState->numCoins = 0; //make sure the coins count down
        gTotalSpentCoins += coins;
        save_file_update_total_coins();
        execute_jump(JUMP_FORWARD, 1, 0);
        // play_sound(SOUND_GENERAL_COIN, &gGlobalSoundSource);
        return COMMAND_COMPLETE;
    } else {
        //execute_jump(JUMP_FORWARD, 1, 0);
        return COMMAND_COMPLETE;
    }
}

CommandStatus event_can_b_exit(void *args){
    bExit = *(Bool8*) args;
    return COMMAND_COMPLETE;
}

CommandStatus event_reroll_luigi_shop(void *args){
    if (gTotalCoins >= 20){
        populate_luigi_shop();
        gTotalCoins -= 20;
        gMarioState->numCoins = 0; //make sure the coins count down
        save_file_update_total_coins();
        return COMMAND_COMPLETE;
    } else {
        gCurrDialogID[0] = DIALOG_336;
        gDialogState[0] = EVENT_DIALOG_INIT;
        execute_jump(JUMP_SECTION, 27, 0);
        return COMMAND_COMPLETE;
    }
}