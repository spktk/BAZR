
/**
 * This file contains the initialization and behavior for red coins.
 * Behavior controls audio and the orange number spawned, as well as interacting with
 * the course's red coin star.
 */

/**
 * Red coin's hitbox details.
 */
static struct ObjectHitbox sRedCoinHitbox = {
    /* interactType:      */ INTERACT_COIN,
    /* downOffset:        */ 0,
    /* damageOrCoinValue: */ 2,
    /* health:            */ 0,
    /* numLootCoins:      */ 0,
    /* radius:            */ 100,
    /* height:            */ 64,
    /* hurtboxRadius:     */ 0,
    /* hurtboxHeight:     */ 0,
};

extern struct ObjectHitbox sYellowCoinHitbox;

/**
 * Red coin initialization function. Sets the coin's hitbox and parent object.
 */
void bhv_red_coin_init(void) {

    u32 starFlags;

    // Set the red coins to have a parent of the closest red coin star.
    struct Object *hiddenRedCoinStar = cur_obj_nearest_object_with_behavior(bhvHiddenRedCoinStar);
    if (hiddenRedCoinStar != NULL) {
        o->parentObj = hiddenRedCoinStar;
        o->oBehParams = o->parentObj->oBehParams;
    } else if ((hiddenRedCoinStar = cur_obj_nearest_object_with_behavior(bhvBowserCourseRedCoinStar)) != NULL) {
        o->parentObj = hiddenRedCoinStar;
        o->oBehParams = o->parentObj->oBehParams;
    } 

    starFlags = save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gCurrCourseNum));
    if(starFlags & (1 << (GET_BPARAM1(o->oBehParams)))) {
        //if the red coins' parent object's bparams mean it was collected, then leave its parent and become a yellow coin
        o->parentObj = NULL;
        cur_obj_set_behavior(bhvYellowCoin);
        obj_set_hitbox(o, &sYellowCoinHitbox);
        cur_obj_update_floor_height();

        if (absf(o->oPosY - o->oFloorHeight) > 250.0f) {
            cur_obj_set_model(MODEL_YELLOW_COIN_NO_SHADOW);
        }
        else {
            cur_obj_set_model(MODEL_YELLOW_COIN);
        }
    }

    obj_set_hitbox(o, &sRedCoinHitbox);
}

/**
 * Main behavior for red coins. Primarily controls coin collection noise and spawning
 * the orange number counter.
 */
void bhv_red_coin_loop(void) {
    u32 starFlags;
    
    if(o->oTimer == 1) {
        starFlags = save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gCurrCourseNum));
        if(starFlags & (1 << (GET_BPARAM1(o->oBehParams)))) {
            //if the red coins' parent object's bparams mean it was collected, then leave its parent and become a yellow coin
            o->parentObj = NULL;
            cur_obj_set_behavior(bhvYellowCoin);
            obj_set_hitbox(o, &sYellowCoinHitbox);
            cur_obj_update_floor_height();

            if (absf(o->oPosY - o->oFloorHeight) > 250.0f) {
                cur_obj_set_model(MODEL_YELLOW_COIN_NO_SHADOW);
            }
            else {
                cur_obj_set_model(MODEL_YELLOW_COIN);
            }
        }
    }

    if(!(o->oIsGreenDemon) && check_for_passive(PASSIVE_COIN_MAGNET)) {
        o->oAngleToMario = obj_angle_to_object(o, gMarioObject);
        o->oDistanceToMario = dist_between_objects(o, gMarioObject);

        o->oMoveAngleYaw = o->oAngleToMario;
        if(o->oDistanceToMario < 1000.0f) {
            o->oForwardVel = 42.0f;
            o->oVelY = -(o->oPosY - gMarioState->pos[1]) / 30.0f;
            obj_move_xyz_using_fvel_and_yaw(o);
        }
    }
    // If Mario interacted with the object...
    if (o->oInteractStatus & INT_STATUS_INTERACTED) {
        // ...and there is a red coin star in the level...
        if (o->parentObj != NULL) {
            // ...increment the star's counter.
            o->parentObj->oHiddenStarTriggerCounter++;

            // Spawn the orange number counter, as long as it isn't the last coin.
            if (o->parentObj->oHiddenStarTriggerCounter != o->parentObj->oHiddenStarTriggerTotal) {
                // Cap visible count to 99
                if (o->parentObj->oHiddenStarTriggerCounter > 99) {
                    spawn_orange_number(9, 28, 0, 0);
                    spawn_orange_number(9, -28, 0, 0);
                }
                else if (o->parentObj->oHiddenStarTriggerCounter >= 10) {
                    spawn_orange_number(o->parentObj->oHiddenStarTriggerCounter % 10, 28, 0, 0);
                    spawn_orange_number(o->parentObj->oHiddenStarTriggerCounter / 10, -28, 0, 0);
                }
                else {
                    spawn_orange_number(o->parentObj->oHiddenStarTriggerCounter, 0, 0, 0);
                }
            }

#ifdef JP_RED_COIN_SOUND
            // For JP version, play an identical sound for all coins.
            create_sound_spawner(SOUND_GENERAL_RED_COIN);
#else
            if (o->parentObj->oHiddenStarTriggerTotal - o->parentObj->oHiddenStarTriggerCounter > 7) {
                // Play the first red coin sound until it gets to the final 8
                play_sound(SOUND_MENU_COLLECT_RED_COIN, gGlobalSoundSource);
            }
            else {
                // On all versions but the JP version, each coin collected plays a higher noise.
                play_sound(SOUND_MENU_COLLECT_RED_COIN
                        + (((u8) 7 - (o->parentObj->oHiddenStarTriggerTotal - o->parentObj->oHiddenStarTriggerCounter)) << 16),
                        gGlobalSoundSource);
            }
#endif
        }

        coin_collected();
        // Despawn the coin.
        o->oInteractStatus = INT_STATUS_NONE;
    }
}
