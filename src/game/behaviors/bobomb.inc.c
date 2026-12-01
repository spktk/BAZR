// bobomb.inc.c

#include "src/game/object_list_processor.h"
#include "src/game/obj_behaviors_2.h"

static struct ObjectHitbox sBobombHitbox = {
    /* interactType:      */ INTERACT_GRABBABLE,
    /* downOffset:        */ 0,
    /* damageOrCoinValue: */ 0,
    /* health:            */ 0,
    /* numLootCoins:      */ 0,
    /* radius:            */ 65,
    /* height:            */ 113,
    /* hurtboxRadius:     */ 0,
    /* hurtboxHeight:     */ 0,
};


void bhv_bobomb_init(void) {
    o->oGravity = 2.5f;
    o->oFriction = 0.8f;
    o->oBuoyancy = 1.3f;
    o->oInteractionSubtype = INT_SUBTYPE_KICKABLE;
}

void bobomb_spawn_coin(void) {
    if (!(GET_BPARAM3(o->oBehParams) & RESPAWN_INFO_TYPE_NORMAL)) {
        obj_spawn_yellow_coins(o, 1);
        SET_FULL_BPARAM3(o->oBehParams, RESPAWN_INFO_TYPE_NORMAL);
        set_object_respawn_info_bits(o, RESPAWN_INFO_TYPE_NORMAL);
    }
}

void bobomb_act_explode(void) {
    if (o->oTimer < 5) {
        cur_obj_scale(1.0f + ((f32) o->oTimer / 5.0f));
    } else {
        struct Object *explosion = try_to_spawn_object(0, 1.f, o, MODEL_EXPLOSION, bhvExplosion);
        if(explosion != NULL) {
            explosion->oGraphYOffset += 100.0f;
        }
        

        

        if(o->oBehParams2ndByte != 2) {
            create_respawner(MODEL_BLACK_BOBOMB, bhvBobomb, 3000);
            bobomb_spawn_coin();
        }

        o->activeFlags = ACTIVE_FLAG_DEACTIVATED;
    }
}

void bobomb_check_interactions(void) {
    obj_set_hitbox(o, &sBobombHitbox);

    if (o->oInteractStatus & INT_STATUS_INTERACTED) {
        if (o->oInteractStatus & INT_STATUS_MARIO_KNOCKBACK_DMG) {
            o->oMoveAngleYaw = gMarioObject->header.gfx.angle[1];
            o->oForwardVel = 25.0f;
            o->oVelY = 30.0f;
            o->oAction = BOBOMB_ACT_LAUNCHED;
        }

        // if (o->oInteractStatus & INT_STATUS_LICKED) {
        //     o->oMoveAngleYaw = gMarioObject->header.gfx.angle[1];
        //     o->oForwardVel = 25.0f;
        //     o->oVelY = 30.0f;
        //     o->oAction = BOBOMB_ACT_LAUNCHED;
        // }

        u32 attackType = o->oInteractStatus & INT_STATUS_ATTACK_MASK;
        if ((attackType - 1) == 9) {
            // o->oHealth = -1; //instant death
            //TODO: broken
            cur_obj_play_sound_2(SOUND_GENERAL_COIN_SPURT);
            // obj_die_if_health_non_positive();
            bounce_off_object(gMarioState, o, 30.0f);
            o->oMoveAngleYaw = gMarioObject->header.gfx.angle[1];
            o->oForwardVel = 30.0f;
            o->oVelY = 5.0f;
            o->oAction = BOBOMB_ACT_LAUNCHED;
        }

        else if (o->oInteractStatus & INT_STATUS_TOUCHED_BOB_OMB) {
            o->oAction = BOBOMB_ACT_EXPLODE;
        }

        o->oInteractStatus = INT_STATUS_NONE;
    }

    if (obj_attack_collided_from_other_object(o)) {
        o->oAction = BOBOMB_ACT_EXPLODE;
    }
}

void bobomb_act_patrol(void) {
    o->oForwardVel = 5.0f;

    s16 collisionFlags = object_step();
    if (obj_return_home_if_safe(o, o->oHomeX, o->oHomeY, o->oHomeZ, 400)
     && obj_check_if_facing_toward_angle(o->oMoveAngleYaw, o->oAngleToMario, 0x2000)) {
        o->oBobombFuseLit = TRUE;
        o->oAction = BOBOMB_ACT_CHASE_MARIO;
    }

    obj_check_floor_death(collisionFlags, sObjFloor);
}

void bobomb_act_chase_mario(void) {
    s16 animFrame = ++o->header.gfx.animInfo.animFrame;

    o->oForwardVel = 20.0f;
    s16 collisionFlags = object_step();

    if (animFrame == 5 || animFrame == 16) {
        cur_obj_play_sound_2(SOUND_OBJ_BOBOMB_WALK);
    }

    obj_turn_toward_object(o, gMarioObject, O_MOVE_ANGLE_YAW_INDEX, 0x800);
    obj_check_floor_death(collisionFlags, sObjFloor);
}

void bobomb_act_launched(void) {
    s16 collisionFlags = object_step();

    // Rain bombs that land in water just fizzle out. Exploding underwater spawns 40 bubble
    // objects, which with Bomb Rain quickly exhausts the object pool and hangs the game.
    if (o->oBehParams2ndByte == 2 && (collisionFlags & OBJ_COL_FLAG_UNDERWATER)) {
        if (gPrevFrameObjectCount < (OBJECT_POOL_CAPACITY - 30)) {
            spawn_object(o, MODEL_SMALL_WATER_SPLASH, bhvObjectWaterSplash);
        }
        o->activeFlags = ACTIVE_FLAG_DEACTIVATED;
        return;
    }

    if ((collisionFlags & (OBJ_COL_FLAG_GROUNDED | OBJ_COL_FLAG_UNDERWATER))) {
        o->oAction = BOBOMB_ACT_EXPLODE;
        if (sObjFloor->object != NULL) {
            if(obj_has_behavior(sObjFloor->object, bhvWhompKingBoss) || obj_has_behavior(sObjFloor->object, bhvSmallWhomp)) {
                sObjFloor->object->oWhompHurtByBomb = TRUE;
            }
            
        }
    }
}

void generic_bobomb_free_loop(void) {
    switch (o->oAction) {
        case BOBOMB_ACT_PATROL:
            bobomb_act_patrol();
            break;

        case BOBOMB_ACT_LAUNCHED:
            bobomb_act_launched();
            break;

        case BOBOMB_ACT_CHASE_MARIO:
            bobomb_act_chase_mario();
            break;

        case BOBOMB_ACT_EXPLODE:
            bobomb_act_explode();
            break;

        case OBJ_ACT_LAVA_DEATH:
            if (obj_lava_death()) {
                if (o->oBehParams2ndByte != 2){
                    create_respawner(MODEL_BLACK_BOBOMB, bhvBobomb, 3000);
                }
            }
            break;

        case OBJ_ACT_DEATH_PLANE_DEATH:
            o->activeFlags = ACTIVE_FLAG_DEACTIVATED;
            if (o->oBehParams2ndByte != 2){
                create_respawner(MODEL_BLACK_BOBOMB, bhvBobomb, 3000);
            }
            break;
    }

    bobomb_check_interactions();

    if (o->oBobombFuseTimer > 150) {
        o->oAction = 3;
    }
}

void stationary_bobomb_free_loop(void) {
    switch (o->oAction) {
        case BOBOMB_ACT_LAUNCHED:
            bobomb_act_launched();
            break;

        case BOBOMB_ACT_EXPLODE:
            bobomb_act_explode();
            break;

        case OBJ_ACT_LAVA_DEATH:
            if (obj_lava_death()) {
                create_respawner(MODEL_BLACK_BOBOMB, bhvBobomb, 3000);
            }
            break;

        case OBJ_ACT_DEATH_PLANE_DEATH:
            o->activeFlags = ACTIVE_FLAG_DEACTIVATED;
            create_respawner(MODEL_BLACK_BOBOMB, bhvBobomb, 3000);
            break;
    }

    bobomb_check_interactions();

    if (o->oBobombFuseTimer > 150) {
        o->oAction = 3;
    }
}

void bobomb_free_loop(void) {
    if (o->oBehParams2ndByte == BOBOMB_BP_STYPE_GENERIC) {
        generic_bobomb_free_loop();
    } else {
        stationary_bobomb_free_loop();
    }
}

void bobomb_held_loop(void) {
    o->header.gfx.node.flags |= GRAPH_RENDER_INVISIBLE;
    cur_obj_init_animation(BOBOMB_ANIM_HELD);
    cur_obj_set_pos_relative(gMarioObject, 0.0f, 60.0f, 100.0f);

    o->oBobombFuseLit = TRUE;
    if (o->oBobombFuseTimer > 150) {
        //! Although the Bob-omb's action is set to explode when the fuse timer expires,
        //  bobomb_act_explode() will not execute until the bob-omb's held state changes.
        //  This allows the Bob-omb to be regrabbed indefinitely.
        gMarioObject->oInteractStatus |= INT_STATUS_MARIO_DROP_OBJECT;
        o->oAction = BOBOMB_ACT_EXPLODE;
    }
}

void bobomb_dropped_loop(void) {
    cur_obj_get_dropped();

    o->header.gfx.node.flags &= ~GRAPH_RENDER_INVISIBLE;
    cur_obj_init_animation(BOBOMB_ANIM_WALKING);

    o->oHeldState = HELD_FREE;
    o->oAction = BOBOMB_ACT_PATROL;
}

void bobomb_thrown_loop(void) {
    cur_obj_enable_rendering();

    o->header.gfx.node.flags &= ~GRAPH_RENDER_INVISIBLE;
    o->oHeldState = HELD_FREE;
    o->oFlags &= ~OBJ_FLAG_SET_FACE_YAW_TO_MOVE_YAW;
    o->oForwardVel = 25.0f;
    o->oVelY = 20.0f;
    o->oAction = BOBOMB_ACT_LAUNCHED;
}

void curr_obj_random_blink(s32 *blinkTimer) {
    if (*blinkTimer == 0) {
        if ((s16)(random_float() * 100.0f) == 0) {
            o->oAnimState = 1;
            *blinkTimer = 1;
        }
    } else {
        (*blinkTimer)++;

        if (*blinkTimer > 5) {
            o->oAnimState = 0;
        }

        if (*blinkTimer > 10) {
            o->oAnimState = 1;
        }

        if (*blinkTimer > 15) {
            o->oAnimState = 0;
            *blinkTimer = 0;
        }
    }
}

void bhv_bobomb_loop(void) {
    s8 dustPeriodMinus1;

    // Rain bombs are disposable: if Mario leaves them behind they'd freeze here forever
    // (the loop below doesn't run out of range), leaking object slots. Delete them instead.
    if (o->oBehParams2ndByte == 2 && o->oHeldState == HELD_FREE
        && !is_point_within_radius_of_mario(o->oPosX, o->oPosY, o->oPosZ, 4000)) {
        o->activeFlags = ACTIVE_FLAG_DEACTIVATED;
        return;
    }

    if (is_point_within_radius_of_mario(o->oPosX, o->oPosY, o->oPosZ, 4000)) {
        switch (o->oHeldState) {
            case HELD_FREE:
                bobomb_free_loop();
                break;

            case HELD_HELD:
                bobomb_held_loop();
                break;

            case HELD_THROWN:
                bobomb_thrown_loop();
                break;

            case HELD_DROPPED:
                bobomb_dropped_loop();
                break;
        }

        curr_obj_random_blink(&o->oBobombBlinkTimer);

        if (o->oBobombFuseLit) {
            if (o->oBobombFuseTimer > 120) {
                dustPeriodMinus1 = 1;
            } else {
                dustPeriodMinus1 = 7;
            }

            // oBobombFuseTimer % 2 or oBobombFuseTimer % 8

            if (gPrevFrameObjectCount < (OBJECT_POOL_CAPACITY - 30)) {
                if (!(dustPeriodMinus1 & o->oBobombFuseTimer)) {
                    spawn_object(o, MODEL_SMOKE, bhvBobombFuseSmoke); //give some leeway and don't spawn smoke if the object pool is getting close to full
                }
            }


            if (o->oBehParams2ndByte != 2){
                cur_obj_play_sound_1(SOUND_AIR_BOBOMB_LIT_FUSE);
            }
            
            o->oBobombFuseTimer++;
        }
    }
}

void bhv_bobomb_fuse_smoke_init(void) {
    o->oPosX += (s32)(random_float() * 80.0f) - 40;
    o->oPosY += (s32)(random_float() * 80.0f) + 60;
    o->oPosZ += (s32)(random_float() * 80.0f) - 40;
    cur_obj_scale(1.2f);
}

void bhv_bobomb_buddy_init(void) {
    o->oGravity = 2.5f;
    o->oFriction = 0.8f;
    o->oBuoyancy = 1.3f;
    o->oInteractionSubtype = INT_SUBTYPE_NPC;

    if(GET_BPARAM1(o->oBehParams) == 0x0A) {
        //big boy
        cur_obj_scale(3.0f);
        o->hitboxRadius = 150;
    }

    //don't give more cards if the card has been collected
    if(save_file_get_course_card_collected()) {
        o->oBobombBuddyCannonStatus = 4; //you've already collected the card even
    }
}

//SOUND_OBJ_KING_BOBOMB_POUNDING1_HIGHPRIO

void bobomb_buddy_act_idle(void) {
    s16 animFrame = o->header.gfx.animInfo.animFrame;

    // vec3f_copy(&o->oBobombBuddyPosCopyVec, &o->oPosVec);

    object_step();

    if (animFrame == 5 || animFrame == 16) {
        if(GET_BPARAM1(o->oBehParams) == 0x0A) {
            //big boy
            cur_obj_play_sound_2(SOUND_OBJ_KING_BOBOMB_POUNDING1_HIGHPRIO); //big steps
        }
        else {
            cur_obj_play_sound_2(SOUND_OBJ_BOBOMB_WALK);
        }
        
    }

    if (o->oDistanceToMario < 1000.0f) {
        o->oMoveAngleYaw = approach_s16_symmetric(o->oMoveAngleYaw, o->oAngleToMario, 0x140);
    }

    if (o->oInteractStatus == INT_STATUS_INTERACTED) {
        o->oAction = BOBOMB_BUDDY_ACT_TURN_TO_TALK;
    }
}

/**
 * Function for the Bob-omb Buddy cannon guy.
 * dialogFirstText is the first dialogID called when Bob-omb Buddy
 * starts to talk to Mario to prepare the cannon(s) for him.
 * Then the camera goes to the nearest cannon, to play the "prepare cannon" cutscene
 * dialogSecondText is called after Bob-omb Buddy has the cannon(s) ready and
 * then tells Mario that is "Ready for blastoff".
 */
void bobomb_buddy_cannon_dialog(s16 dialogFirstText, s16 dialogSecondText) {
    struct Object *cannonClosed;
    s16 buddyText, cutscene;

    switch (o->oBobombBuddyCannonStatus) {
        case BOBOMB_BUDDY_CANNON_UNOPENED:
            buddyText = cutscene_object_with_dialog(CUTSCENE_DIALOG, o, dialogFirstText);
            if (buddyText != DIALOG_RESPONSE_NONE) {
                
                cannonClosed = cur_obj_nearest_object_with_behavior(bhvCannonClosed);
                if (cannonClosed != NULL) {
                    cannonClosed->oAction = 3; //try and open it
                    o->oBobombBuddyCannonStatus = BOBOMB_BUDDY_CANNON_OPENING;
                } else {
                    o->oBobombBuddyCannonStatus = BOBOMB_BUDDY_CANNON_STOP_TALKING;
                }
            }
            break;

        case BOBOMB_BUDDY_CANNON_OPENING:
            cannonClosed = cur_obj_nearest_object_with_behavior(bhvCannonClosed);
            cutscene = cutscene_object(CUTSCENE_PREPARE_CANNON, cannonClosed);
            if (cutscene == -1) {
                o->oBobombBuddyCannonStatus = BOBOMB_BUDDY_CANNON_OPENED;
            }
            break;

        case BOBOMB_BUDDY_CANNON_OPENED:
            buddyText = cutscene_object_with_dialog(CUTSCENE_DIALOG, o, dialogSecondText);
            if (buddyText != DIALOG_RESPONSE_NONE) {
                o->oBobombBuddyCannonStatus = BOBOMB_BUDDY_CANNON_STOP_TALKING;
            }
            break;

        case BOBOMB_BUDDY_CANNON_STOP_TALKING:
            set_mario_npc_dialog(MARIO_DIALOG_STOP);

            o->activeFlags &= ~ACTIVE_FLAG_INITIATED_TIME_STOP;
            o->oBobombBuddyHasTalkedToMario = BOBOMB_BUDDY_HAS_TALKED;
            o->oInteractStatus = INT_STATUS_NONE;
            o->oAction = BOBOMB_BUDDY_ACT_IDLE;
            

                //don't give more cards if the card has been collected
            if(save_file_get_course_card_collected()) {
                o->oBobombBuddyCannonStatus = 4; //you've already collected the card even
            }
            else {
                o->oBobombBuddyCannonStatus = BOBOMB_BUDDY_CANNON_OPENED;
            }
            break;
        
        case 4:
            //if you've gotten the card already
            buddyText = cutscene_object_with_dialog(CUTSCENE_DIALOG, o, DIALOG_002);
            if (buddyText != DIALOG_RESPONSE_NONE) {
                o->oBobombBuddyCannonStatus = BOBOMB_BUDDY_CANNON_STOP_TALKING;
            }
            break;
    }
}

void bobomb_buddy_act_talk(void) {
    s32 lookActArg = MARIO_DIALOG_LOOK_FRONT;
    if(GET_BPARAM1(o->oBehParams) == 0x0A) {
        lookActArg = MARIO_DIALOG_LOOK_UP; //look up at the big buddy
    }
    if (set_mario_npc_dialog(lookActArg) == MARIO_DIALOG_STATUS_SPEAK) {
        o->activeFlags |= ACTIVE_FLAG_INITIATED_TIME_STOP;

        switch (o->oBobombBuddyRole) {
            case BOBOMB_BUDDY_ROLE_ADVICE:
                if (cutscene_object_with_dialog(CUTSCENE_DIALOG, o, o->oBehParams2ndByte)
                    != BOBOMB_BUDDY_BP_STYPE_GENERIC) {
                    set_mario_npc_dialog(MARIO_DIALOG_STOP);

                    o->activeFlags &= ~ACTIVE_FLAG_INITIATED_TIME_STOP;
                    o->oBobombBuddyHasTalkedToMario = BOBOMB_BUDDY_HAS_TALKED;
                    o->oInteractStatus = INT_STATUS_NONE;
                    o->oAction = BOBOMB_BUDDY_ACT_IDLE;
                }
                break;

            case BOBOMB_BUDDY_ROLE_CANNON:
                if(GET_BPARAM1(o->oBehParams) == 0x0A) {
                    bobomb_buddy_cannon_dialog(DIALOG_066, DIALOG_067); //big bob-omb buddy
                }
                else if (save_file_get_flags() & SAVE_FLAG_TALKED_TO_CARDBOB) {
                    bobomb_buddy_cannon_dialog(DIALOG_047, DIALOG_106);
                } else {
                    bobomb_buddy_cannon_dialog(DIALOG_004, DIALOG_105); //first time
                    save_file_set_flags(SAVE_FLAG_TALKED_TO_CARDBOB);
                }
                break;
        }
    }
}

void bobomb_buddy_act_turn_to_talk(void) {
    s16 animFrame = o->header.gfx.animInfo.animFrame;

    if (animFrame == 5 || animFrame == 16) {
        cur_obj_play_sound_2(SOUND_OBJ_BOBOMB_WALK);
    }

    o->oMoveAngleYaw = approach_s16_symmetric(o->oMoveAngleYaw, o->oAngleToMario, 0x1000);

    if ((s16) o->oMoveAngleYaw == (s16) o->oAngleToMario) {
        o->oAction = BOBOMB_BUDDY_ACT_TALK;
    }

    cur_obj_play_sound_2(SOUND_ACTION_READ_SIGN);
}

void bobomb_buddy_actions(void) {
    switch (o->oAction) {
        case BOBOMB_BUDDY_ACT_IDLE:
            bobomb_buddy_act_idle();
            break;

        case BOBOMB_BUDDY_ACT_TURN_TO_TALK:
            bobomb_buddy_act_turn_to_talk();
            break;

        case BOBOMB_BUDDY_ACT_TALK:
            bobomb_buddy_act_talk();
            break;
    }

    set_object_visibility(o, 3000);
}

void bhv_bobomb_buddy_loop(void) {
    bobomb_buddy_actions();

    curr_obj_random_blink(&o->oBobombBuddyBlinkTimer);

    o->oInteractStatus = INT_STATUS_NONE;
}
