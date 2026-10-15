

#include "src/game/card_system.h"
// the yoshi tongue that can grab from afar and do other things too


void yoshi_tongue_check_interactions(void) {
    struct Object *otherObject;
    const BehaviorScript *script;
    f32 dx, dz;
    s16 angle;
    f32 radius, otherRadius, relativeRadius;

    if(o->oYoshiTongueGrabbedObj != NULL) {
        return; //if we already grabbed something, no more grabbing
    }

    if (o->numCollidedObjs != 0) {
        s32 i;
        for (i = 0; i < o->numCollidedObjs; i++) {
            otherObject = o->collidedObjs[i];
            script = virtual_to_segmented(SEGMENT_BEHAVIOR_DATA, otherObject->behavior);

            if (otherObject == gMarioObject) continue; //skip interacting with mario
            

            if((otherObject->oInteractType & INTERACT_GRABBABLE) && !(otherObject->oInteractionSubtype & INT_SUBTYPE_NOT_GRABBABLE)) {
                //this is grabbable
                o->oYoshiTongueGrabbedObj = otherObject;
                o->oYoshiTongueHitFrame = o->oTimer;
                otherObject->oInteractStatus |= INT_STATUS_LICKED; //set this interaction so the object knows it was licked
                
            }
            else if(otherObject->oInteractType & INTERACT_POLE) {
                //licked a pole
                play_sound(SOUND_OBJ_GOOMBA_WALK, &gGlobalSoundSource); //got a hit
                
                
                o->oYoshiTongueHitFrame = o->oTimer; //hit a pole, so stick here
                o->oYoshiTongueHitWall = TRUE; //hit a wall with the ray and the tongue is long enough to have hit it
                o->oYoshiTongueGrabbedObj = otherObject;

                //skip to the retracting part of the animation
                if(o->oTimer < 11) {
                    o->oTimer = 11;
                }

            }
            else if(otherObject->oInteractType & INTERACT_COIN) {
                //this is a coin so collect it and keep going
                gMarioState->numCoins += otherObject->oDamageOrCoinValue;
                gMarioState->healCounter += 4 * otherObject->oDamageOrCoinValue;

                if(check_for_passive(PASSIVE_2X_COINS)) {
                    gMarioState->numCoins += otherObject->oDamageOrCoinValue; //double coins
                }

                otherObject->oInteractStatus = INT_STATUS_INTERACTED;

                gMarioState->particleFlags |= PARTICLE_MAKER_SPAM;
                continue;

            }
            else if(script == bhvKoopa) {
                if(obj_has_model(otherObject, MODEL_KOOPA_WITH_SHELL)) {
                    obj_set_model(otherObject, MODEL_KOOPA_WITHOUT_SHELL); //make the koopa naked if it has a shell
                    otherObject->oInteractStatus |= INT_STATUS_LICKED;
                    
                    if((otherObject->oKoopaMovementType != KOOPA_BP_KOOPA_THE_QUICK_BOB) && (otherObject->oKoopaMovementType != KOOPA_BP_KOOPA_THE_QUICK_THI)) {
                        //set the koopa to run around with no shell if it's not Koopa the Quick
                        otherObject->oKoopaMovementType = KOOPA_BP_UNSHELLED;
                    }
                    else {
                        o->oYoshiTongueSpecialGrabbed = TRUE; //so the shell can be big
                    }

                    //spawn a shell off the licked koopa
                    otherObject = spawn_object(o, MODEL_KOOPA_SHELL, bhvKoopaShell);

                    if(o->oYoshiTongueSpecialGrabbed) {
                        obj_scale(otherObject, 1.5f); //make the shell big if it came from koopa the quick
                    }
    
                    o->oYoshiTongueGrabbedObj = otherObject;
                    o->oYoshiTongueHitFrame = o->oTimer;
                    otherObject->oInteractStatus |= INT_STATUS_LICKED; //set this interaction so the object knows it was licked
                }
            }
            else if(script == bhvKoopaShell) {
                o->oYoshiTongueGrabbedObj = otherObject;
                o->oYoshiTongueHitFrame = o->oTimer;
                otherObject->oInteractStatus |= INT_STATUS_LICKED; //set this interaction so the object knows it was licked
            }
            else if(otherObject->oInteractType & INTERACT_STAR_OR_KEY) {
                //grab stars and keys
                o->oYoshiTongueGrabbedObj = otherObject;
                o->oYoshiTongueHitFrame = o->oTimer;
                otherObject->oInteractStatus |= INT_STATUS_LICKED; //set this interaction so the object knows it was licked
            }

            //if this object is grabbable, grab it and stop trying to grab more

            
        }
    }

}

#define YOSHI_TONGUE_ANIM_LENGTH 22
#define YOSHI_TONGUE_HEIGHT 80.0f

void bhv_yoshi_tongue_init(void){
    o->oPosX = gMarioState->pos[0];
    o->oPosY = gMarioState->pos[1] + YOSHI_TONGUE_HEIGHT; //offset YOSHI_TONGUE_HEIGHT units up
    o->oPosZ = gMarioState->pos[2];
    o->oFaceAngleYaw = gMarioState->faceAngle[1]; //copy mario's yaw when he stick his toing out
    o->oYoshiTongueGrabbedObj = NULL;
    o->oYoshiTongueHitWall = FALSE;
    o->oYoshiTongueHitFrame = YOSHI_TONGUE_ANIM_LENGTH; //init to YOSHI_TONGUE_ANIM_LENGTH, length of animation
    spawn_object(o, MODEL_YOSHI_TONGUE_MIDDLE, bhvYoshiTongueMiddle);
}


void bhv_yoshi_tongue_loop(void){
    //22 frame animation
    f32 tongueLength;
    f32 cappedTongueLength;

    if(o->oYoshiTongueHitFrame != YOSHI_TONGUE_ANIM_LENGTH) {
        //something has been hit, so tongue length should be capped
        tongueLength = 500.0f * sinf((o->oTimer * M_PI)/YOSHI_TONGUE_ANIM_LENGTH);
        cappedTongueLength = 500.0f * sinf((o->oYoshiTongueHitFrame * M_PI)/YOSHI_TONGUE_ANIM_LENGTH) + tongueLength / 10.0f;

        if(tongueLength > cappedTongueLength) {
            tongueLength = cappedTongueLength;
        }
    }
    else {
        //nothing's been hit
        tongueLength = 500.0f * sinf((o->oTimer * M_PI)/YOSHI_TONGUE_ANIM_LENGTH);
    }
    

    //main loop (wrapped in a missiontimerrunning check so it doesn't interrupt star dances)
    if((o->oTimer < YOSHI_TONGUE_ANIM_LENGTH) && gMissionTimerRunning) {

        //move the tongue
        if(o->oTimer < 11) {
            //extend
            o->oPosX = gMarioState->pos[0] + (sins(gMarioState->faceAngle[1]) * tongueLength);
            o->oPosY = gMarioState->pos[1] + YOSHI_TONGUE_HEIGHT; //offset YOSHI_TONGUE_HEIGHT units up
            o->oPosZ = gMarioState->pos[2] + (coss(gMarioState->faceAngle[1]) * tongueLength);
        }
        else {
            //retract
            if(o->oYoshiTongueHitWall) {
                //pull mario towards the wall
                approach_f32_asymptotic_bool(&gMarioState->pos[0], o->oPosX, 0.25f);
                approach_f32_asymptotic_bool(&gMarioState->pos[1], o->oPosY - YOSHI_TONGUE_HEIGHT, 0.25f);
                approach_f32_asymptotic_bool(&gMarioState->pos[2], o->oPosZ, 0.25f);
                

                play_sound(SOUND_AIR_LAKITU_FLY, &gGlobalSoundSource); //pulling mario in sound
            }
            else {
                o->oPosX = gMarioState->pos[0] + (sins(gMarioState->faceAngle[1]) * tongueLength);
                o->oPosY = gMarioState->pos[1] + YOSHI_TONGUE_HEIGHT; //offset YOSHI_TONGUE_HEIGHT units up
                o->oPosZ = gMarioState->pos[2] + (coss(gMarioState->faceAngle[1]) * tongueLength);
            }
        }

        // o->oYoshiTongueDistance = tongueLength;

        //raycast wall collision check
        struct Surface *surf = NULL;
    
        Vec3f hitpos;
        Vec3f marioFacePos;
        Vec3f dir;

        f32 dist = 0;

        vec3_copy_y_off(marioFacePos, &gMarioState->pos[0], YOSHI_TONGUE_HEIGHT);
    
        //if the tongue hasn't hit a wall yet, keep doing raycasts until we get one
        if(!(o->oYoshiTongueHitWall)) {
            // The ray starts at mario's face
            

            //vector from mario's face to the tongue end
            vec3f_diff(dir, &o->oPosX, &marioFacePos[0]); //vector direction

        
            dist = find_surface_on_ray(marioFacePos, dir, &surf, hitpos, RAYCAST_FIND_WALL);
            
            //if a wall got hit, it's in hitpos[0]

            if(surf != NULL) {
                play_sound(SOUND_OBJ_GOOMBA_WALK, &gGlobalSoundSource); //got a raycast hit
                //we hit something with the ray
                
                o->oYoshiTongueHitFrame = o->oTimer; //hit a wall, so stick here
                o->oYoshiTongueHitWall = TRUE; //hit a wall with the ray and the tongue is long enough to have hit it

                //skip to the retracting part of the animation
                if(o->oTimer < 11) {
                    o->oTimer = 11;
                }

                set_mario_action(gMarioState, ACT_YOSHI_TONGUE_RETRACT, 0); //retract the tongue pulled towards the wall action

                //attach tongue to intersection point
                o->oPosX = hitpos[0];
                o->oPosY = hitpos[1];
                o->oPosZ = hitpos[2];
            }
        }

        //don't try and grab an object if you already got a wall
        if(o->oYoshiTongueHitWall == FALSE) {
            yoshi_tongue_check_interactions();
        }
        
        
        //calculate the distance between mario's face and the tongue, for accurate scaling on the middle part
        vec3_diff(hitpos, &o->oPosVec, &marioFacePos[0]);
        o->oYoshiTongueDistance = vec3_mag(hitpos);
        

        //only pull the grabbed object in if you aren't retracting into a wall (so you don't try and pull in a pole)
        if((o->oYoshiTongueGrabbedObj != NULL) && (o->oYoshiTongueHitWall == FALSE)) {
            o->oYoshiTongueGrabbedObj->oPosX = o->oPosX;
            o->oYoshiTongueGrabbedObj->oPosY = o->oPosY - 50.0f; //keep the object's y pos the same
            o->oYoshiTongueGrabbedObj->oPosZ = o->oPosZ;
            o->oYoshiTongueGrabbedObj->oInteractStatus |= INT_STATUS_LICKED;
            o->oYoshiTongueGrabbedObj->oFaceAngleYaw = gMarioState->faceAngle[1]; //face away from mario as you're being pulled in
        }
    }
    else if (gMissionTimerRunning) {
        //remove self
        
        if(o->oYoshiTongueHitWall) {
            if(o->oYoshiTongueGrabbedObj != NULL) {
                gMarioState->interactObj = o->oYoshiTongueGrabbedObj;
                gMarioState->usedObj = o->oYoshiTongueGrabbedObj;
                gMarioState->vel[1] = 0.0f;
                gMarioState->forwardVel = 0.0f;
                gMarioState->angleVel[1] = 0x1000;
                reset_mario_pitch(gMarioState);
                set_mario_action(gMarioState, ACT_GRAB_POLE_FAST, 0); //set mario to the pole grab state if there's an object grabbed (it should be a pole here)
            }
            else {
                gMarioState->faceAngle[1] += 0x8000;
                set_mario_action(gMarioState, ACT_WALL_CLING, 0); //set mario to the wall cling state otherwise, since he just grabbed a wall
            }
            
            
        }
        else if(o->oYoshiTongueGrabbedObj != NULL) {
            if(o->oYoshiTongueGrabbedObj->behavior == segmented_to_virtual(bhvKoopaShell)) {
                //if a koopa shell was grabbed, ride it
                mario_stop_riding_object(gMarioState);
                o->oYoshiTongueGrabbedObj->oFaceAngleYaw = gMarioState->faceAngle[1];
                o->oYoshiTongueGrabbedObj->oPosX = gMarioState->pos[0];
                o->oYoshiTongueGrabbedObj->oPosY = gMarioState->pos[1];
                o->oYoshiTongueGrabbedObj->oPosZ = gMarioState->pos[2];

                o->oYoshiTongueGrabbedObj->oAction = KOOPA_SHELL_ACT_MARIO_RIDING;

                if(o->oYoshiTongueSpecialGrabbed) {
                    vec3_same(o->oYoshiTongueGrabbedObj->header.gfx.scale, 1.5f);//big shell from koopa the quick  
                }
                else {
                    vec3_same(o->oYoshiTongueGrabbedObj->header.gfx.scale, 1.0f);
                }
                

                gMarioState->riddenObj = o->oYoshiTongueGrabbedObj;
                set_mario_action(gMarioState, ACT_RIDING_SHELL_GROUND, 0);
            }
            else if(o->oYoshiTongueGrabbedObj->behavior == segmented_to_virtual(bhvStar)) {
                //grabbed a star, just leave it there, to be collected.
            }
            else {
                //set the object as held by mario if it's grabbable
                gMarioState->heldObj = o->oYoshiTongueGrabbedObj;
                obj_set_held_state(gMarioState->heldObj, bhvCarrySomethingHeld);
                set_mario_action(gMarioState, (gMarioState->action & ACT_FLAG_AIR) ? ACT_HOLD_JUMP : ACT_PICKING_UP, 1); //set mario to have grabbed the object
            }
            
            
        }
        
        
        obj_mark_for_deletion(o);
    }
}


void bhv_yoshi_tongue_middle_loop(void) {
    o->header.gfx.scale[2] = o->parentObj->oYoshiTongueDistance / 520.0f;
    

    o->oPosX = gMarioState->pos[0];
    o->oPosY = gMarioState->pos[1] + YOSHI_TONGUE_HEIGHT;
    o->oPosZ = gMarioState->pos[2];

    obj_turn_toward_object(o, o->parentObj, O_MOVE_ANGLE_YAW_INDEX,   0xF00);
    obj_turn_toward_object(o, o->parentObj, O_MOVE_ANGLE_PITCH_INDEX, 0xF00);

    if (o->parentObj->activeFlags == ACTIVE_FLAG_DEACTIVATED) {
        obj_mark_for_deletion(o);
    }
}