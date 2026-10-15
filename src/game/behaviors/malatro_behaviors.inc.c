#include "src/game/event.h"

#include "levels/hubworld/header.h"
#include "src/game/card_system.h"

Bool8 luigiWaved;
Bool8 shopRerolled;
extern Bool8 NPCMenu;

void bhv_casino_luigi_loop(void) {

    // timer logic for blinking. uses cases 0-2.
    s32 timer = (o->oNumLootCoins++ % 60);
    if (timer < 54) {
        o->oAnimState = 0; //open
    }
    else if (timer < 57) {
        o->oAnimState = 1; //closed
    }
    if (!gEventHappening && !NPCMenu){
        s16 relativeAngle = mario_obj_angle_to_object(gMarioState, o) - gMarioState->faceAngle[1];


        if (abss(relativeAngle) <= DEGREES(45)) {
            if (o->oDistanceToMario < 300.0f) {
                if (gPlayer1Controller->buttonPressed & (A_BUTTON | B_BUTTON)) {
                    gMarioState->usedObj = gCurrentObject;
                    set_mario_action(gMarioState, ACT_READING_NPC_DIALOG, MARIO_DIALOG_LOOK_SLIGHT_UP);
                    if(gRunActive) {
                        init_event(EVENT_LUIGI);
                    }
                    else {
                        init_event(EVENT_LUIGI_RUN_NOT_STARTED);
                    }
                    
                }
            }
        }
    }
    //print_text_fmt_int(20, 20, "Luigi %d", o->oAction);
    switch (o->oAction){
        case 0:
            cur_obj_init_animation(0);
            if (o->oInteractStatus & INT_STATUS_INTERACTED){
                o->oInteractStatus = 0;
                o->oAction = 1;
            }
            if (o->oDistanceToMario < 800.0f){
                if (luigiWaved == FALSE){
                        o->oAction = 3;
                    }
            } else {
                luigiWaved = FALSE;
            }
            break;
        case 1:
            o->oAction = 2;
            o->oTimer = 0;
            break;
        case 2:
        
            break;
        case 3:
            if (cur_obj_check_if_at_animation_end()){
                cur_obj_init_animation(2);//waving
                luigiWaved = TRUE;
                o->oAction = 4;
            }
            break;
        case 4:
            if (cur_obj_check_if_at_animation_end()){
                o->oAction = 0;
            }
            break;
        case 5: //cutscene
            if (cur_obj_check_if_at_animation_end()){
                cur_obj_init_animation(3);//start talking
                o->oAction = 6;
            }
            break;
        case 6:
            if (cur_obj_check_if_at_animation_end()){
                cur_obj_init_animation(1);//talking
            }
            break;
        case 7: //ending shop interaction
            if (cur_obj_check_if_at_animation_end()){
                cur_obj_init_animation(4);//back to idle
                o->oAction = 8;
            }
            break;
        case 8:
            if (cur_obj_check_if_at_animation_end()){
                o->oAction = 0;
            }
            break;
        
        //nothing yet
    }
}

/*
if the hubworld is reimported, put this at the end of the spline.inc.c file.

const Trajectory *const hubworld_trajectory_toad[] = {
    hubworld_area_1_spline_ToadTrajectory0, hubworld_area_1_spline_ToadTrajectory1,
    hubworld_area_1_spline_ToadTrajectory2, hubworld_area_1_spline_ToadTrajectory3,
};

*/


/**
 * Continue to follow our path around the beach area.
 */
void bhv_toad_act_follow_path(void) {
    // Retrieve current waypoint.
    struct Waypoint **pathBase = segmented_to_virtual(&hubworld_trajectory_toad);
    struct Waypoint *waypoint = segmented_to_virtual(*(pathBase + o->oMipsStartWaypointIndex));

    // Set start waypoint and follow the path from there.
    o->oPathedStartWaypoint = waypoint;
    s32 followStatus = cur_obj_follow_path();



    // If we are at the end of the path, do idle animation and wait for Mario.
    if (followStatus == PATH_REACHED_END) {
        o->oMipsStartWaypointIndex = random_u16() % 4; //pick a random path to follow now
    }
    else {
        // Update velocity and angle and do movement.
        o->oForwardVel = o->oMipsForwardVelocity;
        o->oMoveAngleYaw = approach_s16_symmetric(o->oMoveAngleYaw, o->oPathedTargetYaw, 0x400);
        // o->oMoveAngleYaw = o->oPathedTargetYaw;
        object_step();
    }

    
    // Play sounds during walk animation.
    
}

void bhv_casino_toad_init(void) {
    o->oMipsForwardVelocity = 6.0f;
    o->oGravity = 15.0f;
    o->oFriction = 0.89f;
    o->oBuoyancy = 1.2f;
    o->oMipsStartWaypointIndex = random_u16() % 4; //pick a random path to follow now
    if (!(save_file_get_flags() & SAVE_FLAG_HEARD_TOAD_INTRO)) {
        gMarioState->controller = &gControllers[5]; //this is a bad way to remove control from the player I think
    }
}

extern u8 skipYapping;

void bhv_casino_toad_loop(void){
    if (!gEventHappening && !NPCMenu){
        s16 relativeAngle = mario_obj_angle_to_object(gMarioState, o) - gMarioState->faceAngle[1];


        if (abss(relativeAngle) <= DEGREES(45)) {
            if (o->oDistanceToMario < 300.0f) {
                if (gPlayer1Controller->buttonPressed & (A_BUTTON | B_BUTTON)) {
                    gMarioState->usedObj = gCurrentObject;
                    set_mario_action(gMarioState, ACT_READING_NPC_DIALOG, MARIO_DIALOG_LOOK_DOWN);
                    init_event(EVENT_TOAD_INTERACTION);
                }
            }
        }
    }
    if ((!(save_file_get_flags() & SAVE_FLAG_HEARD_TOAD_INTRO)) && !skipYapping){
        if (o->oTimer == 2){
            renderHud = FALSE;
            o->oPosX = 547;
            o->oPosY = 100;
            o->oPosZ = 739;
            gMarioState->usedObj = gCurrentObject;
            set_mario_action(gMarioState, ACT_READING_NPC_DIALOG, MARIO_DIALOG_LOOK_DOWN);
            gMarioState->faceAngle[1] = mario_obj_angle_to_object(gMarioState, o);
            init_event(EVENT_TOAD_INTRO);
            choose_starter_deck(STARTER_MARIO);
            save_file_set_flags(SAVE_FLAG_HEARD_TOAD_INTRO);
        }
    }
    else if(skipYapping) {
        save_file_set_flags(SAVE_FLAG_HEARD_TOAD_INTRO); //skip yapping cheat means you won't hear toad again
    }

    //stop following path and look at mario
    if (o->oDistanceToMario < 350.0f){
        if (o->oAction > 1){
            o->oAction = 1;
            cur_obj_init_animation(3);
            
        }
    } else if (o->oAction < 2){
            o->oMoveAngleYaw = approach_s16_symmetric(o->oMoveAngleYaw, o->oPathedTargetYaw, 0x800);
            if (cur_obj_check_if_at_animation_end() && o->oMoveAngleYaw == o->oPathedTargetYaw) {
                cur_obj_init_animation_with_accel_and_sound(2, (o->oForwardVel * 6)); //start walking
                o->oAction = 2; //return to walking around if mario leaves range
            }
        }
    switch (o->oAction){
        case 0: /*Idle Action*/
            cur_obj_init_animation(1); //idle
            cur_obj_rotate_yaw_toward(o->oAngleToMario, 0x400);
            break;
        case 1: /*decelerate to watch mario*/
            if (o->oForwardVel > 0){
                o->oForwardVel--;
            } else {
                o->oForwardVel = 0;
            }
            if (cur_obj_check_if_at_animation_end() && o->oForwardVel == 0){
                cur_obj_init_animation(1); //returning to idle
                o->oAction = 0;
            }
            break;
            // end of idles
        case 2:
            bhv_toad_act_follow_path();
            cur_obj_unused_play_footstep_sound(2,15, SOUND_ACTION_TERRAIN_STEP);
            break;
    }

}



u8 gWitchTalkedTo = FALSE; 
u16 gWitchInterestingCardDialog = 0;


//returns the dialog id of an interesting card, if found. otherwise, 0.
u16 witch_find_interesting_card(void){
    u32 saveFlag = 0b11111111111111111111111111111111;
    u32 currCardFlags = 0;//save_file_get_card_explain_flags();
    u16 dialogID = 0;

    for (u8 i = 0; i < DECK_MAX; i++)
    {
        if(MasterDeck[i].card_type == TYPE_ACTIVE) {
            switch (MasterDeck[i].enum_id)
            {
            case ACTIVE_CARD_WEAK_JUMP:
                saveFlag = CARD_EXPLAIN_FLAG_WEAK_JUMP;
                dialogID = DIALOG_213;
                break;
            
            case ACTIVE_CARD_GALAXY_SPIN:
                saveFlag = CARD_EXPLAIN_FLAG_GALAXY_SPIN;
                dialogID = DIALOG_214;
                break;
            
            case ACTIVE_CARD_AIR_JUMP:
                saveFlag = CARD_EXPLAIN_FLAG_AIR_JUMP;
                dialogID = DIALOG_215;
                break;
            
            case ACTIVE_CARD_GROUND_POUND_CROUCH:
                saveFlag = CARD_EXPLAIN_FLAG_CROUCH;
                dialogID = DIALOG_216;
                break;
            
            case ACTIVE_CARD_WARP_FORWARD:
                saveFlag = CARD_EXPLAIN_FLAG_WARP_FORWARD;
                dialogID = DIALOG_217;
                break;
            
            case ACTIVE_CARD_BLJ:
                saveFlag = CARD_EXPLAIN_FLAG_BLJ;
                dialogID = DIALOG_218;
                break;
            
            case ACTIVE_CARD_UPDRAFT_WIND:
                saveFlag = CARD_EXPLAIN_FLAG_UPDRAFT;
                dialogID = DIALOG_219;
                break;
            
            case ACTIVE_CARD_REAL_CARD:
                saveFlag = CARD_EXPLAIN_FLAG_REAL_CARD;
                dialogID = DIALOG_220;
                break;
            
            case ACTIVE_CARD_EXODIA_1:
            case ACTIVE_CARD_EXODIA_2:
            case ACTIVE_CARD_EXODIA_3:
            case ACTIVE_CARD_EXODIA_4:
                saveFlag = CARD_EXPLAIN_FLAG_EXODIA;
                dialogID = DIALOG_221;
                break;
            
            case ACTIVE_CARD_STUCK_IN_GROUND:
                saveFlag = CARD_EXPLAIN_FLAG_STUCK_GROUND;
                dialogID = DIALOG_222;
                break;
            
            case ACTIVE_CARD_LAUNCH_TOWARD_STAR:
                saveFlag = CARD_EXPLAIN_FLAG_LAUNCH_TO_STAR;
                dialogID = DIALOG_223;
                break;
            
            case ACTIVE_CARD_MYSTERY_CARD:
                saveFlag = CARD_EXPLAIN_FLAG_MYSTERY;
                dialogID = DIALOG_224;
                break;
            
            case ACTIVE_CARD_BALLOON:
                saveFlag = CARD_EXPLAIN_FLAG_BALLOON;
                dialogID = DIALOG_225;
                break;
            
            case ACTIVE_CARD_SHELL_SPAWN:
                saveFlag = CARD_EXPLAIN_FLAG_SHELL_SPAWN;
                dialogID = DIALOG_274;
                break;
            
            case ACTIVE_CARD_TRIP:
                saveFlag = CARD_EXPLAIN_FLAG_TRIP;
                dialogID = DIALOG_275;
                break;
            
            case ACTIVE_CARD_BUTTON_LOCK:
                saveFlag = CARD_EXPLAIN_FLAG_BUTTON_LOCK;
                dialogID = DIALOG_276;
                break;

            case ACTIVE_CARD_METAL_CAP:
                saveFlag = CARD_EXPLAIN_FLAG_METAL_CAP;
                dialogID = DIALOG_277;
                break;
            
            case ACTIVE_CARD_VANISH_CAP:
                saveFlag = CARD_EXPLAIN_FLAG_VANISH_CAP;
                dialogID = DIALOG_278;
                break;
            
            case ACTIVE_CARD_RESTORE_DURABILITY:
                saveFlag = CARD_EXPLAIN_FLAG_RESTORE_DURABILITY;
                dialogID = DIALOG_280;
                break;
            
            }
        }
        else if (MasterDeck[i].card_type == TYPE_PASSIVE) {
            switch (MasterDeck[i].enum_id)
            {
            case PASSIVE_WALLKICK:
                saveFlag = CARD_EXPLAIN_FLAG_WALLKICK;
                dialogID = DIALOG_226;
                break;
            
            case PASSIVE_EXODIA_5:
                saveFlag = CARD_EXPLAIN_FLAG_EXODIA;
                dialogID = DIALOG_221;
                break;
            
            case PASSIVE_RNG_MANIP:
                saveFlag = CARD_EXPLAIN_FLAG_RNG_MANIP;
                dialogID = DIALOG_227;
                break;
            
            case PASSIVE_GREEN_DEMON:
                saveFlag = CARD_EXPLAIN_FLAG_GREEN_DEMON;
                dialogID = DIALOG_228;
                break;
            
            case PASSIVE_XBOX:
                saveFlag = CARD_EXPLAIN_FLAG_XBOX;
                dialogID = DIALOG_229;
                break;
            
            case PASSIVE_WALKIES:
                saveFlag = CARD_EXPLAIN_FLAG_WALKIES;
                dialogID = DIALOG_230;
                break;
            
            case PASSIVE_REVERSE_CONTROLS:
                saveFlag = CARD_EXPLAIN_FLAG_REVERSE_CONTROLS;
                dialogID = DIALOG_231;
                break;
            
            case PASSIVE_STAR_MAGNET:
                saveFlag = CARD_EXPLAIN_FLAG_STAR_MAGNET;
                dialogID = DIALOG_232;
                break;
            
            case PASSIVE_DS_DPAD:
                saveFlag = CARD_EXPLAIN_FLAG_DS_DPAD;
                dialogID = DIALOG_233;
                break;
            
            case PASSIVE_BUTTERY:
                saveFlag = CARD_EXPLAIN_FLAG_BUTTERY;
                dialogID = DIALOG_279;
                break;
            
            case PASSIVE_HOVERBOOTS:
                saveFlag = CARD_EXPLAIN_FLAG_HOVERBOOTS;
                dialogID = DIALOG_282;
                break;

            }
        }
        else if (MasterDeck[i].card_type == TYPE_SPECIAL) {
            switch (MasterDeck[i].enum_id)
            {
            case SPECIAL_UNO_SHUFFLE:
                saveFlag = CARD_EXPLAIN_FLAG_SHUFFLER;
                dialogID = DIALOG_234;
                break;
            
            case SPECIAL_CRASH_SCREEN:
                saveFlag = CARD_EXPLAIN_FLAG_CRASH_SCREEN;
                dialogID = DIALOG_281;
                break;
            
            case SPECIAL_PIZZA_TIME:
                saveFlag = CARD_EXPLAIN_FLAG_PIZZA_TIME;
                dialogID = DIALOG_283;
                break;
            }
        }

        //the problem is something to do with the save flags...
        if(currCardFlags & saveFlag) {
            //nope
        }
        else if(dialogID != 0) {
            //flag not set, this is an interesting card not yet explained
            // save_file_set_card_explain_flags(saveFlag); //mark this card as having been explained
            return dialogID;
        }
    }
    return 0;
}

u8 gWitchMenuActive;

void bhv_casino_witch_init(void){
    u32 saveFlags = save_file_get_flags();
    gWitchTalkedTo = (saveFlags & SAVE_FLAG_TALKED_TO_WITCH) ? TRUE : FALSE;

    //1 if not talked to before, 0 if talked to before
    gWitchInterestingCardDialog = gWitchTalkedTo ? 0 : 1;
}

extern Texture *cardFaceTextures[];
extern u8 deckFaceIndices[];
extern u8 deckSize;
extern s8 gDialogLineNum;
extern s8 gDialogRowNum;
extern u8 gDeckOffset;
extern s8 gDialogActiveOrPassive;


void bhv_casino_witch_loop(void){
    s16 relativeAngle;
    u8 *texture_location_in_ram;


    //enable card menu
    if(o->oSubAction == 1) {
        
        gWitchMenuActive = TRUE;

        gDialogLineNum = 1; //start with a card selected
        gDeckOffset = 0;
        gDialogRowNum = 1;
        gDialogTextAlpha = 255;
        gDialogActiveOrPassive = 1; //reset this
        
        if(gRunActive) {
            deckSize = copy_subset_to_shuffle_deck(0); //all, active, passive, special

            //load new card faces
            for (u8 i = 0; i < 6; i++)
            {
                texture_location_in_ram = segmented_to_virtual(cardFaceTextures[deckFaceIndices[i]]); //update the texture of the leftmost cardface 
                switch (ShuffleDeck[0+i].card_type)
                {
                    case TYPE_ACTIVE:
                        dma_read(texture_location_in_ram, ((ShuffleDeck[0+i].enum_id)*(11520))+active_card_face_textures, ((ShuffleDeck[0+i].enum_id)*(11520))+active_card_face_textures+(11520));
                        break;
                    
                    case TYPE_PASSIVE:
                        dma_read(texture_location_in_ram, ((ShuffleDeck[0+i].enum_id)*(11520))+passive_card_face_textures, ((ShuffleDeck[0+i].enum_id)*(11520))+passive_card_face_textures+(11520));
                        break;
                    
                    case TYPE_SPECIAL:
                        dma_read(texture_location_in_ram, ((ShuffleDeck[0+i].enum_id)*(11520))+special_card_face_textures, ((ShuffleDeck[0+i].enum_id)*(11520))+special_card_face_textures+(11520));
                        break;
                }
            }
        }

        o->oSubAction = 0;
    }

    //disable card menu
    if(o->oSubAction == 2) {
        gWitchMenuActive = FALSE;
        gDialogActiveOrPassive = 1;
        o->oSubAction = 0;
        gWitchInterestingCardDialog = 0;
    }

    //check if any cards
    if(o->oSubAction == 3) {
        gWitchInterestingCardDialog = gRunActive; //nonzero if a run is active, therefore you must have at least one card

        o->oSubAction = 0;
    }


    switch (o->oAction)
    {
    case 0:
        //default idle state
        if(o->oTimer == 0) {
            cur_obj_init_animation(0);//idle loop
        }
        if (!gEventHappening) {
            relativeAngle = mario_obj_angle_to_object(gMarioState, o) - gMarioState->faceAngle[1];

            if (abs(relativeAngle) <= DEGREES(45)) {
                if (o->oDistanceToMario < 300.0f) {
                    if (gPlayer1Controller->buttonPressed & (A_BUTTON | B_BUTTON)) {
                        gMarioState->usedObj = gCurrentObject;
                        set_mario_action(gMarioState, ACT_READING_NPC_DIALOG, MARIO_DIALOG_LOOK_SLIGHT_UP);
                        init_event(EVENT_WITCH_DIALOG);
                    }
                }
            }
        }
        break;
    case 1:
        //transition to talking
        if(cur_obj_check_if_at_animation_end()) {
            cur_obj_init_animation(1);//start talking
            o->oAction = 2; //action to talking loop
        }
        break;
    case 2:
        //talking loop
        if(cur_obj_check_if_at_animation_end()) {
            cur_obj_init_animation(3);//talking loop
        }

        //in case she's chatting with MIPS
        if (!gEventHappening) {
            relativeAngle = mario_obj_angle_to_object(gMarioState, o) - gMarioState->faceAngle[1];

            if (abs(relativeAngle) <= DEGREES(45)) {
                if (o->oDistanceToMario < 300.0f) {
                    if (gPlayer1Controller->buttonPressed & (A_BUTTON | B_BUTTON)) {
                        gMarioState->usedObj = gCurrentObject;
                        set_mario_action(gMarioState, ACT_READING_NPC_DIALOG, MARIO_DIALOG_LOOK_SLIGHT_UP);
                        init_event(EVENT_WITCH_DIALOG);
                    }
                }
            }
        }
        break;
    case 3:
        //transition from talking to idle
        if(cur_obj_check_if_at_animation_end()) {
            cur_obj_init_animation(2);//end talking
            save_file_set_flags(SAVE_FLAG_TALKED_TO_WITCH);
            gWitchTalkedTo = TRUE;
            gWitchInterestingCardDialog = 0;
            o->oAction++;
        }
        break;
    case 4:
        if(cur_obj_check_if_at_animation_end()) {
            o->oAction = 0; //action to idle loop
        }
        break;
    default:
        break;
    }

    // timer logic for blinking. uses cases 0-2.
    s32 timer = (o->oTimer % 50);
    if (timer < 43) {
        o->oAnimState = 0; //open
    } else if (timer < 45) {
        o->oAnimState = 1; //half
    } else if (timer < 47) {
        o->oAnimState = 2; //closed
    } else {
        o->oAnimState = 1; //half
    }
}

extern u8 gCurrPaintingWarp;
//init function for the textprinter. sets its oAnimState based on its bparam1
void bhv_textprint_init(void) {
    o->oAnimState = GET_BPARAM1(o->oBehParams);

    if(o->oAnimState != 0 && gCurrPaintingWarp == LEVEL_BITDW) {
        obj_mark_for_deletion(o); //no acts or rerolls in bowser gauntlet
    }
}

void bhv_vivian_loop(void){
    if (!gEventHappening && !NPCMenu){
        s16 relativeAngle = mario_obj_angle_to_object(gMarioState, o) - gMarioState->faceAngle[1];


        if (abs(relativeAngle) <= DEGREES(45)) {
            if (o->oDistanceToMario < 300.0f) {
                if (gPlayer1Controller->buttonPressed & (A_BUTTON | B_BUTTON)) {
                    gMarioState->usedObj = gCurrentObject;
                    set_mario_action(gMarioState, ACT_READING_NPC_DIALOG, MARIO_DIALOG_LOOK_FRONT);
                    init_event(EVENT_VIVIAN);
                }
            }
        }
    }
}

static struct ObjectHitbox sCardPickupHitbox = {
    /* interactType:      */ INTERACT_WATER_RING,
    /* downOffset:        */ 40,
    /* damageOrCoinValue: */ 0,
    /* health:            */ 0,
    /* numLootCoins:      */ 0,
    /* radius:            */ 20,
    /* height:            */ 50,
    /* hurtboxRadius:     */ 0,
    /* hurtboxHeight:     */ 0,
};

// deck of card pickups
Card CardPickupDeck[14] = {
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
};

extern u8 gInWorldCardID;
extern u8 remaining_deck_size;

extern u8 gCurrPaintingID; //this is the level index we're in

//the card should initialize before mario's been dealt his cards, and as such its randomization should still work regardless of RNG manip (unless it's laminated, I guess)
void bhv_card_pickup_init(void) {
    u8 *texture_location_in_ram;

    //face towards mario (and therefore the camera) when first spawning
    o->oMoveAngleYaw = o->oAngleToMario;
    o->oFaceAngleYaw = o->oAngleToMario;

    if(CardPickupDeck[0].card_type == TYPE_EMPTY) {
        //this is the first card pickup, generate all the pickups required.
        for (u8 i = 0; i < 14; i++)
        {
            CardPickupDeck[i] = generate_card(TYPE_ACTIVE, 20, 100, FALSE);
        }
        save_file_save_deck(3);
    }

    Card cardPickup = CardPickupDeck[gCurrPaintingID];

    //if this card has already been collected, despawn right away. otherwise, initialize the card.
    if(save_file_get_course_card_collected()) {
        
        o->activeFlags = ACTIVE_FLAG_DEACTIVATED;
    }
    else {
        obj_set_hitbox(o, &sCardPickupHitbox);
        
        
        o->oCardPickupUses = cardPickup.min_uses;
        o->oCardPickupID = cardPickup.enum_id;
        o->oCardPickupPrice = cardPickup.base_price;

        gInWorldCardID = o->oCardPickupID;

        o->oAngleVelYaw = 0x400;
        o->oDrawingDistance = 20000.0f;

        o->oAnimState = 6; //uses card face 6
        texture_location_in_ram = segmented_to_virtual(card_static_CardFace_6_rgba16);
        dma_read(texture_location_in_ram, ((cardPickup.enum_id)*(11520))+active_card_face_textures, ((cardPickup.enum_id)*(11520))+active_card_face_textures+(11520));
    }
}

void bhv_card_pickup_loop(void) {
    //idk add a random active card
    u8 deckSize = 0;
    switch (o->oAction)
    {
        case 0:
            if(o->oInteractStatus == INT_STATUS_INTERACTED) {
                //mario grabbed it, give him the card this is
                deckSize = find_deck_size(MasterDeck, DECK_MAX);
                if(deckSize < DECK_MAX) {
                    save_file_set_course_card_collected(); //this card for this level has been collected. never spawn it again this run.
                    add_to_deck(MasterDeck, (Card){TYPE_ACTIVE, o->oCardPickupID, o->oCardPickupUses, o->oCardPickupUses, Active_Cards[o->oCardPickupID].card_flags, o->oCardPickupPrice}, DECK_MAX);
    
                    o->oAngleVelYaw = (s32)(200.0f * gMarioState->forwardVel) + 1000;
                    o->oAction++;
                }
                else {
                    //too many cards! can't collect this!
                    o->oAngleVelYaw = (s32)(200.0f * gMarioState->forwardVel) + 1000;
                    o->oAction = 4; //go into inert state
                }
                
                
            }
            o->oFaceAngleYaw += o->oAngleVelYaw;
            break;
        case 1:

            if ((o->oAngleVelYaw -= 50) < 800) {
                o->oAngleVelYaw = 800;
            }
            o->oFaceAngleYaw += o->oAngleVelYaw;

            //shrink away
            if(o->oTimer < 30) {
                cur_obj_scale(4.0f - ((f32) o->oTimer / 7.5f)); //divided by 30 frames, times 4
            }
            else {
                o->oAction++;
                //poof away once shunken
            }
            

            break;
        case 2:
            //add the card to the end of the player deck, too. 
            add_to_deck(PlayerDeck, (Card){TYPE_ACTIVE, o->oCardPickupID, o->oCardPickupUses, o->oCardPickupUses, Active_Cards[o->oCardPickupID].card_flags, o->oCardPickupPrice}, DECK_MAX);
            
            remaining_deck_size = find_deck_size(PlayerDeck, DECK_MAX); // Update remaining cards after adding the card
            //if the hand has a depleted card in it, bump it back to empty to prompt this new card to be drawn
            if(PlayerHand[0].card_type == TYPE_DEPLETED) {
                PlayerHand[0].card_type = TYPE_EMPTY;
            }
            else if(PlayerHand[1].card_type == TYPE_DEPLETED) {
                PlayerHand[1].card_type = TYPE_EMPTY;
            }
            else if(PlayerHand[2].card_type == TYPE_DEPLETED) {
                PlayerHand[2].card_type = TYPE_EMPTY;
            }
            else if(PlayerHand[3].card_type == TYPE_DEPLETED) {
                PlayerHand[3].card_type = TYPE_EMPTY;
            }

            spawn_object(o, MODEL_NONE, bhvStarKeyCollectionPuffSpawner);
            o->activeFlags = ACTIVE_FLAG_DEACTIVATED;
            break;
        case 3:
            //spawning in from a cannon hole
            o->oFaceAngleYaw += o->oAngleVelYaw;
            if(o->oTimer < 30) {
                o->oVelY = 8.0f;
                o->oPosY += o->oVelY;
                cur_obj_scale(((f32) o->oTimer / 7.5f)); //divided by 30 frames, times 4
            }
            else {
                o->oVelY = 0;
                // o->oDrawingDistance = 4000.0f;
                o->oAction = 0;
                
            }
            break;
        case 4:
            //if you're full, the card goes into this state
            if ((o->oAngleVelYaw -= 50) < 800) {
                o->oAngleVelYaw = 800;
            }
            o->oFaceAngleYaw += o->oAngleVelYaw;
            break;
    }

}

//the little card that drifts away as you're rescued from the water or void
void bhv_card_dropped_loop(void) {
    u8 *texture_location_in_ram;
    if(o->oTimer == 0) {
        //init random scale and vel
        // obj_scale(o, (random_float() * 0.5f) + 1.0f);
        o->oMoveAngleYaw = random_u16();
        o->oForwardVel = random_float() * 5.0f + 5.0f;
        o->oVelY = random_float() * 15.0f;
        o->oFaceAnglePitch = random_u16();
        o->oFaceAngleRoll = random_u16();
        o->oFaceAngleYaw = random_u16();

        texture_location_in_ram = segmented_to_virtual(card_static_CardFace_7_rgba16);
        dma_read(texture_location_in_ram, ((o->oDroppedCardID)*(11520))+active_card_face_textures, ((o->oDroppedCardID)*(11520))+active_card_face_textures+(11520));
    }
    
    cur_obj_update_floor_height();

    if (o->oTimer == 0) {
        o->oAngleVelPitch = (random_float() - 0.5f) * 0x1000;
        o->oAngleVelRoll = (random_float() - 0.5f) * 0x1000;
        o->oTreeSnowOrLeafSidewardVel = 4;
        o->oTreeSnowOrLeafSidewardAngleVel = random_float() * 0x400 + 0x600;
    }

    if (
        o->oPosY < o->oFloorHeight || o->oFloorHeight < FLOOR_LOWER_LIMIT || o->oTimer > 50 || gPrevFrameObjectCount > OBJECT_POOL_CAPACITY - 28
    ) {
        obj_mark_for_deletion(o);
    }
    o->oFaceAnglePitch += o->oAngleVelPitch;
    o->oFaceAngleRoll += o->oAngleVelRoll;
    o->oVelY += 3.0f;

    if (o->oVelY > 8.0f) {
        o->oVelY = 8.0f;
    }

    if (o->oForwardVel > 0.0f) {
        o->oForwardVel -= 0.3f;
    } else {
        o->oForwardVel = 0.0f;
    }

    o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], 0.0f, 0.05f); //shrink away
    o->header.gfx.scale[1] = o->header.gfx.scale[0];
    o->header.gfx.scale[2] = o->header.gfx.scale[0];

    o->oPosX += sins(o->oMoveAngleYaw) * sins(o->oTreeSnowOrLeafSidewardAngle) * o->oTreeSnowOrLeafSidewardVel;
    o->oPosZ += coss(o->oMoveAngleYaw) * sins(o->oTreeSnowOrLeafSidewardAngle) * o->oTreeSnowOrLeafSidewardVel;
    o->oTreeSnowOrLeafSidewardAngle += o->oTreeSnowOrLeafSidewardAngleVel;
    o->oPosY += o->oVelY;
}


Card montyMoleCards[6] = {
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
    (Card){TYPE_EMPTY, 0, 0, 0, 0, 0},
}; //monty has five cards and one to mark the end of his deck

u8 montyDeckShuffled = FALSE;

void bhv_casino_monty_loop(void){
    struct Object *obj;
    u8 *texture_location_in_ram;
    s32 opacityDist;

    if (!gEventHappening && !NPCMenu){
        s16 relativeAngle = mario_obj_angle_to_object(gMarioState, o) - gMarioState->faceAngle[1];


        if (abss(relativeAngle) <= DEGREES(45)) {
            if (o->oDistanceToMario < 300.0f) {
                if (gPlayer1Controller->buttonPressed & (A_BUTTON | B_BUTTON)) {
                    gMarioState->usedObj = o;
                    set_mario_action(gMarioState, ACT_READING_NPC_DIALOG, MARIO_DIALOG_LOOK_SLIGHT_UP);
                    init_event(EVENT_MONTY);
                }
            }
        }
    }

    if(gEventHappening && (gCurrEventNum >= EVENT_RESETTI_1 && gCurrEventNum <= EVENT_RESETTI_3)) {
        o->oPosY = o->oHomeY - 200; //hide underground during resetti event
    }
    else {
        o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY, 0.3f);
    }

    //subaction stuff to get signals from the event and control his cards
    if(o->oSubAction == 1) {

        if(montyMoleCards[0].card_type == TYPE_EMPTY) {
            //if the first card in monty's "deck" is empty, that means he should generate a new set of cards. otherwise, keep the ones he's already got.

            //generate five cards in monty's deck
            montyMoleCards[0] = generate_card(TYPE_RANDOM, -15, 20, FALSE); //total stinker
            montyMoleCards[1] = generate_card(TYPE_ACTIVE, 0, 30, FALSE); //potentially ok active card
            montyMoleCards[2] = generate_card(TYPE_RANDOM, 30, 100, FALSE); //random card type, probably pretty ok
            montyMoleCards[3] = generate_card(TYPE_PASSIVE, -30, 40, FALSE); //passive that ranges from potentially real bad to pretty good
            montyMoleCards[4] = generate_card(TYPE_RANDOM, 0, 999, FALSE); //literally could be anything positive
            montyMoleCards[5] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0}; //empty card to finish off the list

            save_file_save_deck(2); //save monty's deck.
        }

        //load correct card back texture
        texture_location_in_ram = segmented_to_virtual(card_static_MarioDeck_rgba16);
        dma_read(texture_location_in_ram, ((gLoadedCostume)*(11520))+deck_face_textures, ((gLoadedCostume)*(11520))+deck_face_textures+(11520));
        
        //spawn the cards
        for (u8 i = 0; i < 5; i++) {
            obj = spawn_object(o, MODEL_CARD, bhvMontyCard);
            obj->oMontyCardIndex = i;
        }

        o->oSubAction = 0;
        o->oMontyMoleGameState = 0;
    }
    else if(o->oSubAction == 2) {
        o->oSubAction = 0;
    }
    else if(o->oSubAction == 3) {
        //signal to the cards to begin the game
        shuffle(montyMoleCards, FALSE); //shuffle up monty's cards since the game is starting
        o->oMontyMoleGameState = 1;
        o->oSubAction = 0;
    }
    else if(o->oSubAction == 4) {
        //signal to the cards to put themselves away, no game this time.
        o->oMontyMoleGameState = 2;
        o->oSubAction = 0;
    }


    //action switch for making mario fade out close to the camera
    switch (o->oAction)
    {

        case 1:
            //wait before fading mario
            if(o->oTimer == 30) {
                o->oAction++;
            }
            break;

        case 2:
            //fade mario out when the camera gets close
            gMarioState->flags |= MARIO_TELEPORTING;
            
            opacityDist = ((-gMarioState->marioObj->header.gfx.cameraToObject[2] - 128.0f) * (256.0f / 512.0f));
            gMarioState->fadeWarpOpacity = CLAMP(opacityDist, 0x00, 0xFF);

            if(gMarioState->fadeWarpOpacity == 0) {
                o->oAction++; //fully invisible, move on to next state
            } 
            break;
        
        case 3:
            //mario is invisible for the dialog
            gMarioState->flags |= MARIO_TELEPORTING;
            break;
        

        case 4:
            //let's see mario again
            gMarioState->flags |= MARIO_TELEPORTING;

            opacityDist = ((-gMarioState->marioObj->header.gfx.cameraToObject[2] - 128.0f) * (256.0f / 512.0f));
            gMarioState->fadeWarpOpacity = CLAMP(opacityDist, 0x00, 0xFF);

            if(gMarioState->fadeWarpOpacity == 255) {
                o->oAction++; //fully visible, move on to next state
            } 

            if (o->oTimer == 0) {
                //reset the face texture of the passive card after using it
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_4_rgba16);
                dma_read(texture_location_in_ram, ((PASSIVE_NONE)*(11520))+passive_card_face_textures, ((PASSIVE_NONE)*(11520))+passive_card_face_textures+(11520));
            }
            break;
        
        case 5:
            gMarioState->flags &= ~MARIO_TELEPORTING; //not invisible anymore
            break;
    }
    
}

//initialize a monty card, picking which card it should be, and setting up its card face and details
void bhv_monty_card_init(void) {
    u8 *texture_location_in_ram;
    Card montyCard;

    montyCard = montyMoleCards[o->oMontyCardIndex];

    switch (o->oMontyCardIndex)
    {
    case 0:
        texture_location_in_ram = segmented_to_virtual(card_static_CardFace_0_rgba16);
        //bottom left
        o->oHomeX = 3294.75f;
        o->oHomeZ = -1431.96f;

        break;
    
    case 1:
        texture_location_in_ram = segmented_to_virtual(card_static_CardFace_1_rgba16);
        //top left
        o->oHomeX = 3333.50f;
        o->oHomeZ = -1455.48f;

        break;
    
    case 2:
        texture_location_in_ram = segmented_to_virtual(card_static_CardFace_2_rgba16);
        //bottom middle
        o->oHomeX = 3327.28f;
        o->oHomeZ = -1404.26f;
        break;
    
    case 3:
        texture_location_in_ram = segmented_to_virtual(card_static_CardFace_3_rgba16);
        //top right
        o->oHomeX = 3376.86f;
        o->oHomeZ = -1418.54f;
        break;

    case 4:
        texture_location_in_ram = segmented_to_virtual(card_static_CardFace_4_rgba16);
        //bottom right
        o->oHomeX = 3359.80f;
        o->oHomeZ = -1376.55f;
        break;

    }

    o->oHomeY = 671.0f; //height of the boxtop. cards should go no lower than this


    o->oPosY = o->oHomeY + 5;
    
    o->oFaceAnglePitch = DEGREES(90); //lying down flat on the table
    o->oFaceAngleYaw = DEGREES(-40.4276f + 180.0f); //monty's box face angle
    

    o->oMontyCardType = montyCard.card_type;
    o->oMontyCardUses = montyCard.min_uses;
    o->oMontyCardEnumID = montyCard.enum_id;

    o->oAnimState = o->oMontyCardIndex; //uses card face based on animstate

    switch (o->oMontyCardType)
    {
    case TYPE_ACTIVE:
        dma_read(texture_location_in_ram, ((montyCard.enum_id)*(11520))+active_card_face_textures, ((montyCard.enum_id)*(11520))+active_card_face_textures+(11520));
        break;
    
    case TYPE_PASSIVE:
        dma_read(texture_location_in_ram, ((montyCard.enum_id)*(11520))+passive_card_face_textures, ((montyCard.enum_id)*(11520))+passive_card_face_textures+(11520));
        break;
    
    case TYPE_SPECIAL:
        dma_read(texture_location_in_ram, ((montyCard.enum_id)*(11520))+special_card_face_textures, ((montyCard.enum_id)*(11520))+special_card_face_textures+(11520));
        break;

    default:
        cur_obj_play_sound_2(SOUND_MM2_AWW); //what???
        break;
    }
    
}


s8 gMontyLineNum = 1;

u16 montyTotalTimer = 0;

//monty cards, they do a little animation once the game starts, then wait to flip over.
//there's five of these cards, and they use card face slots 0 through 4
void bhv_monty_card_loop(void) {
    Vec3f targetPos;
    u8 *texture_location_in_ram;
    Card montyCard;

    //just to count how long this whole animation takes
    if(o->oMontyCardIndex == 4 && (o->oAction > 1)) {
        montyTotalTimer++;
    }
    
    // if(o->oMontyCardIndex == 4) {
    //     print_text_fmt_int(10, 100, "time %d", montyTotalTimer);
    // }

    

    switch (o->oAction)
    {
    case 0:
        /* wait to be dealt out */
        o->oPosY = o->oHomeY + 15.0f;

        gMontyLineNum = 0; //set this back to 0

        if((o->oMontyCardIndex * 10) == o->oTimer) {
            cur_obj_play_sound_2(SOUND_MENU_CARD_2); //deal sound
            o->oAction++; //deal each card with a 20 frame delay
        }
        break;
    
    case 1:
        /* deal towards the five display positions and wait for the game to either start ot for monty to put his cards away */
        if(o->oTimer < 80) {
            o->oPosX = approach_f32_asymptotic(o->oPosX, o->oHomeX, 0.1f);
            o->oPosZ = approach_f32_asymptotic(o->oPosZ, o->oHomeZ, 0.1f);
            o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY + 2, 0.3f);
        }
        else if(o->oTimer == 80) {
            o->oPosX = o->oHomeX;
            o->oPosZ = o->oHomeZ;
            cur_obj_play_sound_2(SOUND_MENU_CARD_1); //flip sound
        }
        else if (o->oTimer > 80) {
            if(o->parentObj->oMontyMoleGameState == 1) {
                //game is starting
                o->oAction++;
            }
            else if((o->parentObj->oMontyMoleGameState == 2)) {
                //no game today, pack it up.
                o->oAction = 11;
            }
            
        }
        break;
    
    case 2:
        /* Flips the cards face-down */
        if(o->oTimer < 5) {
            o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY + 15, 0.25f);
        }
        else {
            o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY + 2, 0.25f);
        }
        cur_obj_init_animation(0); //flip it
        if(o->oTimer > 10) {
            o->oPosY = o->oHomeY + 5;
            
            //update the card to what it now is

            montyCard = montyMoleCards[o->oMontyCardIndex];
            //yeah I know it's a nested switch case
            switch (o->oMontyCardIndex)
            {
            case 0:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_0_rgba16);
                break;
            
            case 1:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_1_rgba16);
                break;
            
            case 2:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_2_rgba16);
                break;
            
            case 3:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_3_rgba16);
                break;

            case 4:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_4_rgba16);
                break;

            default:
                cur_obj_play_sound_2(SOUND_MM2_PIGFART); //what???
                break;
            }

            switch (montyCard.card_type)
            {
            case TYPE_ACTIVE:
                dma_read(texture_location_in_ram, ((montyCard.enum_id)*(11520))+active_card_face_textures, ((montyCard.enum_id)*(11520))+active_card_face_textures+(11520));
                break;
            
            case TYPE_PASSIVE:
                dma_read(texture_location_in_ram, ((montyCard.enum_id)*(11520))+passive_card_face_textures, ((montyCard.enum_id)*(11520))+passive_card_face_textures+(11520));
                break;
            
            case TYPE_SPECIAL:
                dma_read(texture_location_in_ram, ((montyCard.enum_id)*(11520))+special_card_face_textures, ((montyCard.enum_id)*(11520))+special_card_face_textures+(11520));
                break;

            default:
                cur_obj_play_sound_2(SOUND_MM2_AWW); //what???
                break;
            }

            o->oAction++;
        }        
        break;
    
    case 3:
        /* Wait to sync up the card delays */
        if(((4 - o->oMontyCardIndex) * 10) == o->oTimer) {
            o->oAction++; //sync back up with the rest of the cards delays
        }

        //gather up in a deck in the center

        o->oPosX = approach_f32_asymptotic(o->oPosX, 3341.23f, 0.1f);
        o->oPosZ = approach_f32_asymptotic(o->oPosZ, -1420.63f, 0.1f);

        o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY + 20 + (3 * o->oMontyCardIndex), 0.1f);

        if(o->oTimer > 25) {
            o->oAction++;
        }

        break;
    
    case 4:
        /* fly around in a couple of circles */
        targetPos[0] = sins((DEGREES(72) * o->oMontyCardIndex) + (gGlobalTimer * 0xA00)) * 30 + (3341.23f);
        targetPos[1] = o->oHomeY + 20; //for now
        targetPos[2] = coss((DEGREES(72) * o->oMontyCardIndex) + (gGlobalTimer * 0xA00)) * 33 + (-1420.63f); //slightly oblong

        o->oPosX = approach_f32_asymptotic(o->oPosX, targetPos[0], 0.25f);
        o->oPosY = approach_f32_asymptotic(o->oPosY, targetPos[1], 0.25f);
        o->oPosZ = approach_f32_asymptotic(o->oPosZ, targetPos[2], 0.25f);
        
        o->oFaceAnglePitch = approach_s16_asymptotic(o->oFaceAnglePitch, DEGREES(75), 0x1E); //lean into the motion a little


        //after enough spinning, gather up again
        if(o->oTimer > 80) {
            o->oAction++;
        }
        break;
    
    case 5:
        /* stack back into a deck */
        o->oFaceAnglePitch = approach_s16_asymptotic(o->oFaceAnglePitch, DEGREES(90), 0x1E); //lying down flat on the table

        o->oPosX = approach_f32_asymptotic(o->oPosX, 3341.23f, 0.1f);
        o->oPosZ = approach_f32_asymptotic(o->oPosZ, -1420.63f, 0.1f);

        o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY + 2 + (2 * o->oMontyCardIndex), 0.1f);

        

        if((o->oMontyCardIndex * 10) + 30 == o->oTimer) {
            cur_obj_play_sound_2(SOUND_MENU_CARD_2); //deal sound
            o->oAction++; //deal each card with a 20 frame delay
        }
        break;

    case 6:
        /* return towards the five display positions, but still face down */
        o->oPosX = approach_f32_asymptotic(o->oPosX, o->oHomeX, 0.1f);
        o->oPosZ = approach_f32_asymptotic(o->oPosZ, o->oHomeZ, 0.1f);

        o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY + 2, 0.1f);

        if(o->oTimer > 30) {
            o->oAction++;
        }
        break;
    
    case 7:
        //now the cards are ready to select
        //the last card handles the scrolling, since it's gonna be last to get in position
        if(o->oMontyCardIndex == 4) {
            handle_menu_scrolling(MENU_SCROLL_HORIZONTAL, &gMontyLineNum, 0, 4, SOUND_MENU_CARD_1);
        }

        if(gMontyLineNum == o->oMontyCardIndex && montyTotalTimer > 219) {
            //this is the selected card, so rise up and embiggen
            o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], 0.85f, 0.5f);
            o->header.gfx.scale[2] = o->header.gfx.scale[0];
            o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY + 5, 0.5f);
            o->oFaceAnglePitch = approach_s16_asymptotic(o->oFaceAnglePitch, DEGREES(75), 0x05); //lean into the motion a little

            if (gPlayer1Controller->buttonPressed & (A_BUTTON | B_BUTTON) && montyTotalTimer > 239) {
                //this card has been picked.
                cur_obj_play_sound_2(SOUND_MENU_CARD_2); //deal sound
                o->oAction = 8;
            }
        }
        else {
            if ((gPlayer1Controller->buttonPressed & (A_BUTTON | B_BUTTON) && montyTotalTimer > 239) || (o->parentObj->oMontyMoleGameState == 3)) {
                //a different card has been picked.
                o->oAction = 10;
            }

            o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], 0.75f, 0.25f);
            o->header.gfx.scale[2] = o->header.gfx.scale[0];
            o->oFaceAnglePitch = approach_s16_asymptotic(o->oFaceAnglePitch, DEGREES(90), 0x05); //lying down flat on the table
            o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY + 2, 0.25f);
        }
        break;

    case 8:
        //this card was picked
        add_to_deck(MasterDeck, montyMoleCards[gMontyLineNum], DECK_MAX);
        o->parentObj->oMontyMoleGameState = 3; //a card was picked, tell these other layabouts to pack it up.
        o->oAction++;
        break;
    
    case 9:
        /* flip face up to show what you won */

        //head to the center of the table
        o->oPosX = approach_f32_asymptotic(o->oPosX, 3341.23f, 0.1f);
        o->oPosZ = approach_f32_asymptotic(o->oPosZ, -1420.63f, 0.1f);

        if(o->oTimer < 5) {
            o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY + 15, 0.25f);
        }
        else {
            o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY + 5, 0.25f);
        }
        
        cur_obj_reverse_animation(); //flip it back up
        cur_obj_reverse_animation(); //flip it back up
        


        if(o->oTimer > 30) {
            o->oPosY = o->oHomeY + 5;
            o->oAction++;
        }    

        break;

    case 10:
        /* cards scale down and delete themselves, from playing the game */
        o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], 0.0f, 0.25f);
        o->header.gfx.scale[1] = o->header.gfx.scale[0];
        o->header.gfx.scale[2] = o->header.gfx.scale[0];

        if(o->header.gfx.scale[0] <= 0.1f) {
            montyMoleCards[o->oMontyCardIndex] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0}; //empty out the card slot in monty's deck as the game ends.
            save_file_save_deck(2); //save monty's (now empty) deck
            o->activeFlags = ACTIVE_FLAG_DEACTIVATED; //bye bye
        }
        break;

    case 11:
        /* cards gather in the center, shrink down and delete themselves, from dialog ending without playing */
        o->oPosX = approach_f32_asymptotic(o->oPosX, 3341.23f, 0.25f);
        o->oPosZ = approach_f32_asymptotic(o->oPosZ, -1420.63f, 0.25f);

        o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY + 20 + (1 * o->oMontyCardIndex), 0.25f);


        if(o->oTimer > 25) {
            o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], 0.0f, 0.25f);
            o->header.gfx.scale[1] = o->header.gfx.scale[0];
            o->header.gfx.scale[2] = o->header.gfx.scale[0];
        }

        if(o->header.gfx.scale[0] <= 0.1f) {
            o->activeFlags = ACTIVE_FLAG_DEACTIVATED; //bye bye
        }
        break;

    }

}

//spawn_object_abs_with_rot(gMarioState->marioObj, 0, MODEL_VELVET_ROPE, bhvVelvetRope, 650, 100, -650, 0, 0, 0);

//only exist if there's not a run active

void bhv_velvet_rope_loop(void) {
    struct Object *obj;
    switch (o->oAction)
    {
        case 0:
            if(gRunActive) {
                o->oPosY = -500; //if there's a run active, hide under the map
            }
            else {
                o->oPosY = 100; //otherwise, block the painting
            }
            break;
        
        case 1:
            //this action gets set by the ending results screen as it resets the run
            if(o->oTimer > 60) {
                //if a run ends in victory, wait 32 frames for the screen to fade out, then get into position
                o->oPosY = 100;
                o->oAction = 0;

                    save_file_set_painting_id(random_u16() % NUM_LEVELS);
                    
                    obj = cur_obj_nearest_object_with_behavior(bhvRerollButton);

                    if(obj != NULL) {
                        obj->oAction = 4; //force the button to do a painting reroll
                    }
            }
            break;
    }
}

static struct SpawnParticlesInfo sResettiRiseFromGroundParticles = {
    /* behParam:        */ 0,
    /* count:           */ 10,
    /* model:           */ MODEL_SAND_DUST,
    /* offsetY:         */ 0,
    /* forwardVelBase:  */ 4,
    /* forwardVelRange: */ 8,
    /* velYBase:        */ 30,
    /* velYRange:       */ 15,
    /* gravity:         */ -4,
    /* dragStrength:    */ 0,
    /* sizeBase:        */ 15.0f,
    /* sizeRange:       */ 7.0f,
};


void bhv_casino_resetti_init(void) {
    u8 resetCount = save_file_check_reset();
    if((resetCount != 0) && (!skipYapping)) {
        //uh oh. reset detected. get his ass.
        o->oAction = 1;
        if(resetCount > 3) {
            resetCount = 3; //only three events
        }

        gMarioState->usedObj = gCurrentObject;
        set_mario_action(gMarioState, ACT_READING_NPC_DIALOG, MARIO_DIALOG_LOOK_FRONT);
        gMarioState->faceAngle[1] = mario_obj_angle_to_object(gMarioState, o);
        init_event(EVENT_RESETTI_1 + resetCount - 1); //start the appropriate resetti event
    }
}

//mr resetti
void bhv_casino_resetti_loop(void) {
    switch (o->oAction)
    {
    case 0:
        //if no reset detected, bye bye
        obj_mark_for_deletion(o);
        break;
    
    case 1:
        //player reset while in a level. guards. kill them.
        if(o->oTimer == 15) {
            cur_obj_play_sound_2(SOUND_OBJ2_MONTY_MOLE_APPEAR);
            cur_obj_spawn_particles(&sResettiRiseFromGroundParticles);
        }
        
        if(cur_obj_check_if_at_animation_end()) {
            //popped out of the ground

            cur_obj_init_animation(1);
            o->oAction++;
        }
        break;
    
    case 2:
        //idle while talking
        break;
    
    case 3:
        //returning to the earth from whence he came
        if(o->oTimer == 0) {
            cur_obj_init_animation(2);
        }
        else if(o->oTimer == 10) {
            cur_obj_play_sound_2(SOUND_OBJ_BOO_BOUNCE_TOP);
            cur_obj_spawn_particles(&sResettiRiseFromGroundParticles);
        }
        else if(cur_obj_check_if_at_animation_end()) {
            //he's gone. for now.
            save_file_do_save(0); //do a save
            play_music(SEQ_PLAYER_LEVEL, SEQUENCE_ARGS(4, SEQ_LUIGI_CASINO), 15); //fade normal music back in
            obj_mark_for_deletion(o);
        }
        break;
    }
}

static struct SpawnParticlesInfo sToadSplashParticles = {
    /* behParam:        */ 0,
    /* count:           */ 5,
    /* model:           */ MODEL_BUBBLE,
    /* offsetY:         */ 20,
    /* forwardVelBase:  */ 20,
    /* forwardVelRange: */ 60,
    /* velYBase:        */ 10,
    /* velYRange:       */ 10,
    /* gravity:         */ -2,
    /* dragStrength:    */ 0,
    /* sizeBase:        */ 35.0f,
    /* sizeRange:       */ 10.0f,
};

s32 obj_turn_toward_object_y_offset(struct Object *obj, struct Object *target, s16 angleIndex, s16 turnAmount, f32 yOffset) {
    Vec3f d;
    s16 targetAngle = 0x0;
    s16 startAngle;

    switch (angleIndex) {
        case O_MOVE_ANGLE_PITCH_INDEX:
        case O_FACE_ANGLE_PITCH_INDEX:
            d[0] = target->oPosX - obj->oPosX;
            d[1] = -(target->oPosY + yOffset) + obj->oPosY;
            d[2] = target->oPosZ - obj->oPosZ;

            targetAngle = atan2s(sqrtf(sqr(d[0]) + sqr(d[2])), d[1]);
            break;

        case O_MOVE_ANGLE_YAW_INDEX:
        case O_FACE_ANGLE_YAW_INDEX:
            d[0] = target->oPosX - obj->oPosX;
            d[2] = target->oPosZ - obj->oPosZ;

            targetAngle = atan2s(d[2], d[0]);
            break;
    }

    startAngle = o->rawData.asU32[angleIndex];
    o->rawData.asU32[angleIndex] = approach_s16_symmetric(startAngle, targetAngle, turnAmount);
    return targetAngle;
}

s8 sPiranhaPlantNPCBiteSoundFrames[] = { 12, 28, 50, 64, -1 };

//behaviors for the generic NPCs that spawn in the hub. they may have an object bank requirement
void bhv_casino_generic_npc_init() {
    if(o->oAnimations != NULL) {
        //start on a random animation frame
        o->header.gfx.animInfo.animFrame = random_u16() % (o->header.gfx.animInfo.curAnim->loopEnd - 1);
    }
    o->oCasinoNPCHomeYaw = o->oMoveAngleYaw; //save home yaw
}

void bhv_casino_generic_npc_loop() {
    s32 lookActArg = o->oCasinoNPCMarioLook;
    s16 animFrame = 0;
    struct Object *obj;
    
    if(o->oAnimations != NULL) {
        animFrame = o->header.gfx.animInfo.animFrame;
    }
    

    //play step sounds if they have one
    if (o->oCasinoNPCStepSound != 0 && (animFrame == (s16)o->oCasinoNPCStepFrame1 || animFrame == (s16)o->oCasinoNPCStepFrame2)) {
        cur_obj_play_sound_2(o->oCasinoNPCStepSound);
        if((o->oCasinoNPCStepSound == SOUND_OBJ_DIVING_INTO_WATER) && (o->oAction != 2)) {
            struct Object *splashObj = spawn_object(o, MODEL_WATER_SPLASH, bhvWaterSplash); //don't spawn more splashes while talking
            if (splashObj != NULL) {
                obj_scale(splashObj, 0.75f);
            }
        }
    }

    if(o->oOpacity != 128) {
        cur_obj_push_mario_away_from_cylinder(o->hitboxRadius, o->hitboxHeight); //keep mario out of that radius (unless you're a ghost)
    }
    

    //little water waves around toad's feet when he's in the water
    if(o->oCasinoNPCStepSound == SOUND_OBJ_DIVING_INTO_WATER && (animFrame >= 12 && animFrame <= 16)) {
        spawn_object(o, MODEL_WAVE_TRAIL, bhvObjectWaveTrail);
    }
    else if (o->oCasinoNPCStepSound == SOUND_OBJ2_PIRANHA_PLANT_BITE && (animFrame == 50 || animFrame == 64)) {
        cur_obj_play_sound_2(SOUND_OBJ2_PIRANHA_PLANT_BITE); //extra sound frames
    }
    else if(o->oCasinoNPCStepSound == SOUND_OBJ_MIPS_RABBIT) {
        obj = cur_obj_nearest_object_with_behavior(bhvCasinoWitch);
        if(obj != NULL) {
            if ((obj->oDistanceToMario < 400.0f && obj->oDistanceToMario > 300.0f)) {
                if(obj->oAction == 2) {
                    obj->oAction = 3; //if mario got close enough to the witch, end the conversation with mips
                }
            }
            else if (o->oMoveAngleYaw == o->oCasinoNPCHomeYaw) {
                if(obj->oAction == 0) {
                    obj->oAction = 1; //if mips is facing the witch, "talk" with her
                }
            }
            else if (o->oAction != 0) {
                if(obj->oAction == 2) {
                    obj->oAction = 3; //if mario is talking with mips, end the conversation with the witch
                    obj->activeFlags |= ACTIVE_FLAG_INITIATED_TIME_STOP; //make sure she still animates while talking with mips
                }
            }

        }
    }

    
    //SOUND_ACTION_SPIN
    

    switch (o->oAction)
    {
        case 0:
            /* waiting for mario */
            if (o->oDistanceToMario < o->oCasinoNPCLookDist) {
                
                if(o->oBehParams == DIALOG_322) {
                    //mr i
                    obj_turn_toward_object(o, gMarioObject, O_MOVE_ANGLE_YAW_INDEX,   0x800);
                    obj_turn_toward_object_y_offset(o, gMarioObject, O_MOVE_ANGLE_PITCH_INDEX, 0x400, gMarioState->marioObj->hitboxHeight - 60); //look at his face
                }
                else {
                    o->oMoveAngleYaw = approach_s16_symmetric(o->oMoveAngleYaw, o->oAngleToMario, 0x240);
                }
            }
            else {
                o->oMoveAngleYaw = approach_s16_symmetric(o->oMoveAngleYaw, o->oCasinoNPCHomeYaw, 0x140); //turn back the way they were facing before
            }

            if (cur_obj_can_mario_activate_textbox(o->hitboxRadius + 100.0f, gMarioState->pos[1], 0) && (gPlayer1Controller->buttonPressed & (A_BUTTON | B_BUTTON)) && (!gEventHappening && !NPCMenu)) {
                gMarioState->usedObj = o;
                gMarioState->action = ACT_WAITING_FOR_DIALOG; //reserve mario and don't let anyone else have him
                o->oAction = 1;
            }
            break;
        
        case 1:
            /* turning to face mario */
            if(o->oTimer == 0) {
                cur_obj_play_sound_2(SOUND_ACTION_READ_SIGN);
            }

            o->oMoveAngleYaw = approach_s16_symmetric(o->oMoveAngleYaw, o->oAngleToMario, 0x1000);

            if ((s16) o->oMoveAngleYaw == (s16) o->oAngleToMario) {
                o->oAction = 2; //talk to mario once facing him
            }

            
            
            break;

        case 2:
            /* talking to mario */
            if (set_mario_npc_dialog(lookActArg) == MARIO_DIALOG_STATUS_SPEAK) {
                o->activeFlags |= ACTIVE_FLAG_INITIATED_TIME_STOP;

                if (cutscene_object_with_dialog(CUTSCENE_DIALOG, o, o->oBehParams) != 0) {
                    set_mario_npc_dialog(MARIO_DIALOG_STOP);

                    o->activeFlags &= ~ACTIVE_FLAG_INITIATED_TIME_STOP;

                    o->oInteractStatus = INT_STATUS_NONE;
                    o->oAction = 0;
                }
            }
            if(o->oCasinoNPCStepSound == SOUND_GENERAL_WING_FLAP) {
                //make peach wave 3 times faster
                o->header.gfx.animInfo.animFrame += 4;
                o->header.gfx.animInfo.animFrame %= o->header.gfx.animInfo.curAnim->loopEnd;
                if(o->oTimer == 0) {
                    cur_obj_play_sound_2(SOUND_AIR_PEACH_TWINKLE);
                }
            }
            break;
    }
}



//Goomboss Battle Fort Objects

void bhv_gbk_moving_log_loop(void) {
    //log that go up and down in sine wave with offset from bparams
    o->oPosY = o->oHomeY + (sins((o->oTimer + (o->oBehParams2ndByte * 30)) * 0x200) * 150.0f);
}

void bhv_gbk_moving_tile_platform_loop(void) {
    //tile that go side to side
    f32 speed;
    if(o->oAction == 0) {
        speed = 10.0f;
    }
    else if(o->oAction == 1) {
        speed = -10.0f;
    }
    switch (o->oBehParams2ndByte)
    {
    case 0:
        /* moves +x */
        o->oPosX += speed;

        if(o->oPosX - o->oHomeX >= 777.8f) {
            o->oAction = 1;
        }
        else if(o->oPosX < o->oHomeX) {
            o->oAction = 0;
        }
        break;
    
    case 1:
            /* moves -x */
            o->oPosX -= speed;

            if(o->oPosX - o->oHomeX <= -777.8f) {
                o->oAction = 1;
            }
            else if(o->oPosX > o->oHomeX) {
                o->oAction = 0;
            }
        break;

    case 2:
        /* moves +x but a little less*/
        o->oPosX += speed;

        if(o->oPosX - o->oHomeX >= 700.0f) {
            o->oAction = 1;
        }
        else if(o->oPosX < o->oHomeX) {
            o->oAction = 0;
        }
        break;
    
    case 3:
        /* moves -x  but a ltitle less*/
        o->oPosX -= speed;

        if(o->oPosX - o->oHomeX <= -700.0f) {
            o->oAction = 1;
        }
        else if(o->oPosX > o->oHomeX) {
            o->oAction = 0;
        }
        break;

    default:
        break;
    }
    
}
