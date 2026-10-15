// racing_penguin.inc.c

struct RacingPenguinData {
    s16 text;
    f32 radius;
    f32 height;
};

static struct RacingPenguinData sRacingPenguinData[] = {
    { DIALOG_055, 200.0f, 200.0f }, //ccm
    { DIALOG_164, 200.0f, 200.0f }, //sl
};

void bhv_racing_penguin_init(void) {
    if (gCurrLevelNum != LEVEL_CCM) {
        o->oBehParams2ndByte = 1;
    }

    u8 starFlags;
    starFlags = save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gCurrCourseNum));
    if(starFlags & (1 << (GET_BPARAM1(o->oBehParams)))) {
        //despawn the racing penguin if you got the penguin star already
        o->activeFlags = ACTIVE_FLAG_DEACTIVATED;
    }
}



static void racing_penguin_act_wait_for_mario(void) {
    if (o->oTimer > o->oRacingPenguinInitTextCooldown && o->oPosY - gMarioObject->oPosY <= 0.0f && cur_obj_can_mario_activate_textbox_2(400.0f, 400.0f)) {
        o->oAction = RACING_PENGUIN_ACT_SHOW_INIT_TEXT;
    }
}

static void racing_penguin_act_show_init_text(void) {
    s32 response = obj_update_race_proposition_dialog(sRacingPenguinData[o->oBehParams2ndByte].text);

    if (response == DIALOG_RESPONSE_YES) {
        struct Object *child;

        child = cur_obj_nearest_object_with_behavior(bhvPenguinRaceFinishLine);
        child->parentObj = o;

        child = cur_obj_nearest_object_with_behavior(bhvPenguinRaceShortcutCheck);
        child->parentObj = o;


        if(o->oBehParams2ndByte == 1) {
            o->oPathedStartWaypoint = o->oPathedPrevWaypoint = segmented_to_virtual(sl_area2_area_1_spline_PenguinPath); //snowman's land (DDD for now)
        }
        else {
            o->oPathedStartWaypoint = o->oPathedPrevWaypoint = segmented_to_virtual(ccm_seg7_trajectory_penguin_race);//ccm
        }

        o->oPathedPrevWaypointFlags = 0;

        o->oAction = RACING_PENGUIN_ACT_PREPARE_FOR_RACE;
        o->oVelY = 60.0f;
    } else if (response == DIALOG_RESPONSE_NO) {
        o->oAction = RACING_PENGUIN_ACT_WAIT_FOR_MARIO;
        o->oRacingPenguinInitTextCooldown = 60;
    }
}

static void racing_penguin_act_prepare_for_race(void) {
    if (obj_begin_race(TRUE)) {
        o->oAction = RACING_PENGUIN_ACT_RACE;
        o->oForwardVel = 20.0f;
        play_music(SEQ_PLAYER_LEVEL, SEQUENCE_ARGS(4, SEQ_LEVEL_SLIDE), 0); //start the music
    }

    cur_obj_rotate_yaw_toward(0x4000, 2500);
}

static void racing_penguin_act_race(void) {
    if (cur_obj_follow_path() == PATH_REACHED_END) {
        o->oRacingPenguinReachedBottom = TRUE;
        o->oAction = RACING_PENGUIN_ACT_FINISH_RACE;
    } else {
        f32 targetSpeed = o->oPosY - gMarioObject->oPosY;
        f32 minSpeed = 70.0f;

        cur_obj_play_sound_1(SOUND_AIR_ROUGH_SLIDE);

        if (targetSpeed < 100.0f || (o->oPathedPrevWaypointFlags & WAYPOINT_MASK_00FF) >= 35) {
            if ((o->oPathedPrevWaypointFlags & WAYPOINT_MASK_00FF) >= 35) {
                minSpeed = 60.0f;
            }
            //slow down after waypoint 35?
            approach_f32_ptr(&o->oRacingPenguinWeightedNewTargetSpeed, -500.0f, 100.0f);
        } else {
            approach_f32_ptr(&o->oRacingPenguinWeightedNewTargetSpeed, 1000.0f, 30.0f);
        }

        targetSpeed = 0.1f * (o->oRacingPenguinWeightedNewTargetSpeed + targetSpeed);
        if(o->oBehParams2ndByte == 1) {
            //sl
            clamp_f32(&targetSpeed, minSpeed, 150.0f); //penguin can go a little faster on his home turf
            minSpeed += 10.0f;
        }
        else {
            //ccm
            clamp_f32(&targetSpeed, minSpeed, 150.0f);
        }
        
        obj_forward_vel_approach(targetSpeed, 0.4f);

        cur_obj_init_animation_with_sound(1);
        cur_obj_rotate_yaw_toward(o->oPathedTargetYaw, (s32)(15.0f * o->oForwardVel));

        if (cur_obj_check_if_at_animation_end() && (o->oMoveFlags & OBJ_MOVE_MASK_ON_GROUND)) {
            spawn_object_relative_with_scale(0, 0, -100, 0, 4.0f, o, MODEL_SMOKE, bhvWhitePuffSmoke2);
        }
    }

    //if mario spends more than 2 seconds in an air action, he's a dirty cheater who must be cutting out a large chunk of track
    if (mario_is_in_air_action()) {
        if (o->oTimer > 60 && o->oRacingPenguinMarioCheated != 2) {
            o->oRacingPenguinMarioCheated = 1;
        }
    } else {
        o->oTimer = 0;
    }

    if(o->oFloorType == SURFACE_DEATH_PLANE) {
        //penguin fell off the course... get him back on track right away!

        // o->oAction = 6;
        o->oFaceAngleYaw =  o->oPathedTargetYaw;
        o->oPosY -= o->oVelY; //undo any falling you'd do
        o->oForwardVel *= 0.9f; //slow down there bub you're too fast
        
        // print_text_fmt_int(20,120, "vel %d", (u32)o->oForwardVel);
        // print_text_fmt_int(20,140, "wpt %d", (o->oPathedPrevWaypointFlags & WAYPOINT_MASK_00FF));
    }

    //if you fall off the course
    if(gMarioState->action == ACT_BEING_REMOVED_FROM_VOID) {
        o->oRacingPenguinMarioCheated = 2;
        o->oRacingPenguinMarioWon = TRUE;
        // o->oForwardVel = 50.0f; //slow down there bucko
        // o->oRacingPenguinReachedBottom = TRUE;
        // o->oAction = RACING_PENGUIN_ACT_FINISH_RACE;

        if(o->oBehParams2ndByte == 1) {
            //sl
            gMarioState->lastSafePos[0] = -3744;
            gMarioState->lastSafePos[1] = -4306;
            gMarioState->lastSafePos[2] = 6633;

            //move the penguin to the end of the race to check on mario
            // o->oMoveAngleYaw = DEGREES(-75);
            // o->oFaceAngleYaw = DEGREES(-75);
            // o->oPosX = -2001;
            // o->oPosY = -4300;
            // o->oPosZ = 6455;
        }
        else {
            //ccm
            gMarioState->lastSafePos[0] = -6183;
            gMarioState->lastSafePos[1] = -5836;
            gMarioState->lastSafePos[2] = -6974;

            //move the penguin to the end of the race to check on mario
            // o->oMoveAngleYaw = DEGREES(180);
            // o->oFaceAngleYaw = DEGREES(180);
            // o->oPosX = -6500;
            // o->oPosY = -5830;
            // o->oPosZ = -6426;
        }
    }
}

static void racing_penguin_act_finish_race(void) {
    if (o->oForwardVel != 0.0f) {
        if (o->oTimer > 5 && (o->oMoveFlags & OBJ_MOVE_HIT_WALL)) {
            cur_obj_play_sound_2(SOUND_OBJ_POUNDING_LOUD);
            set_camera_shake_from_point(SHAKE_POS_SMALL, o->oPosX, o->oPosY, o->oPosZ);
            o->oForwardVel = 0.0f;
        }
    } else if (cur_obj_init_anim_and_check_if_end(2)) {
        o->oAction = RACING_PENGUIN_ACT_SHOW_FINAL_TEXT;
    }
}

static void racing_penguin_act_show_final_text(void) {
    u16 rotateToYaw = 0;
    if(o->oBehParams2ndByte == 1) {
        rotateToYaw = DEGREES(180); //face the other way in the SL course
    }
    if (o->oRacingPenguinFinalTextbox == 0) {
        if (cur_obj_rotate_yaw_toward(rotateToYaw, 200)) {
            cur_obj_init_animation_with_sound(3);
            o->oForwardVel = 0.0f;

            if (cur_obj_can_mario_activate_textbox_2(400.0f, 400.0f)) {
                stop_background_music(SEQUENCE_ARGS(4, SEQ_LEVEL_SLIDE)); //stop the race music
                if (o->oRacingPenguinMarioWon) {
                    if (o->oRacingPenguinMarioCheated == 1) {
                        o->oRacingPenguinFinalTextbox = DIALOG_132; //you're disqualified for cheating
                        o->oRacingPenguinMarioWon = FALSE;
                    } else if (o->oRacingPenguinMarioCheated == 2) {
                        o->oRacingPenguinFinalTextbox = DIALOG_133; //you wiped out pretty hard there, you ok?
                        o->oRacingPenguinMarioWon = FALSE;
                    } else {
                        o->oRacingPenguinFinalTextbox = DIALOG_056; //You brrrr-oke my record!
                    }
                } else {
                    o->oRacingPenguinFinalTextbox = DIALOG_037; //haha! I win you lose!
                }
            }
        } else {
            cur_obj_init_animation_with_sound(PENGUIN_ANIM_WALK);

            play_penguin_walking_sound(PENGUIN_SOUND_WALK_BIG);

            o->oForwardVel = 4.0f;
        }
    } else if (o->oRacingPenguinFinalTextbox > 0) {
        s32 textResult;
        if ((textResult = cur_obj_update_dialog_with_cutscene(MARIO_DIALOG_LOOK_UP, 
            DIALOG_FLAG_TURN_TO_MARIO, CUTSCENE_DIALOG, o->oRacingPenguinFinalTextbox))) {
            o->oRacingPenguinFinalTextbox = -1;
            o->oTimer = 0;
        }
    } else if (o->oRacingPenguinMarioWon) {
        if(o->oBehParams2ndByte == 1) {
            cur_obj_spawn_star_at_y_offset(-4104.0f, -4106.0f, 6444.0f, 200.0f); //sl
        }
        else {
            cur_obj_spawn_star_at_y_offset(-7339.0f, -5700.0f, -6774.0f, 200.0f); //ccm
        }
        
        o->oRacingPenguinMarioWon = FALSE;
    }
}

void bhv_racing_penguin_update(void) {
    cur_obj_update_floor_and_walls();

    switch (o->oAction) {
        case RACING_PENGUIN_ACT_WAIT_FOR_MARIO:
            racing_penguin_act_wait_for_mario();
            break;
        case RACING_PENGUIN_ACT_SHOW_INIT_TEXT:
            racing_penguin_act_show_init_text();
            break;
        case RACING_PENGUIN_ACT_PREPARE_FOR_RACE:
            racing_penguin_act_prepare_for_race();
            break;
        case RACING_PENGUIN_ACT_RACE:
            racing_penguin_act_race();
            break;
        case RACING_PENGUIN_ACT_FINISH_RACE:
            racing_penguin_act_finish_race();
            break;
        case RACING_PENGUIN_ACT_SHOW_FINAL_TEXT:
            racing_penguin_act_show_final_text();
            break;
        case 0x06:
            //penguin fell off

            //debug text
            print_text_fmt_int(20,120, "vel %d", (u32)o->oForwardVel);
            print_text_fmt_int(20,140, "wpt %d", (o->oPathedPrevWaypointFlags & WAYPOINT_MASK_00FF));
            break;
    }

    cur_obj_move_standard(78);
    cur_obj_align_gfx_with_floor();
    cur_obj_push_mario_away_from_cylinder(sRacingPenguinData[o->oBehParams2ndByte].radius,
                                          sRacingPenguinData[o->oBehParams2ndByte].height);
}

//if the penguin reached the bottom or mario crossed the finish line... and the penguin hasn't reached the bottom?
void bhv_penguin_race_finish_line_update(void) {
    if(o->parentObj->oBehParams2ndByte == 1) {
        //sl
        if((gMarioState->floor != NULL) && (gMarioState->floor->type == SURFACE_TIMER_END) && !o->parentObj->oRacingPenguinReachedBottom && !o->parentObj->oRacingPenguinMarioWon) {
            //also declare mario winning if he goes over the finish line
            o->parentObj->oRacingPenguinMarioWon = TRUE;
            play_race_fanfare();
        }
        
    }
    else {
        //ccm
        if ((o->parentObj->oRacingPenguinReachedBottom || (o->oDistanceToMario < 1000.0f && gMarioObject->oPosZ - o->oPosZ < 0.0f)) && !o->parentObj->oRacingPenguinReachedBottom && !o->parentObj->oRacingPenguinMarioWon) {
            o->parentObj->oRacingPenguinMarioWon = TRUE;
            play_race_fanfare();
        }
    }
    
}

void bhv_penguin_race_shortcut_check_update(void) {
    if (o->oDistanceToMario < 500.0f) {
        o->parentObj->oRacingPenguinMarioCheated = 1;
    }
}
