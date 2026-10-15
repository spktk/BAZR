#include <PR/ultratypes.h>

#include "sm64.h"
#include "mario_actions_moving.h"
#include "mario_actions_object.h"
#include "mario_actions_airborne.h"
#include "mario.h"
#include "audio/external.h"
#include "engine/math_util.h"
#include "engine/surface_collision.h"
#include "mario_step.h"
#include "area.h"
#include "interaction.h"
#include "memory.h"
#include "behavior_data.h"
#include "rumble_init.h"

#include "config.h"

#include "card_system.h"

struct LandingAction {
    s16 numFrames;
    s16 doubleJumpTimer;
    u32 verySteepAction;
    u32 endAction;
    u32 aPressedAction;
    u32 offFloorAction;
    u32 slideAction;
};

/*                                               numFrames, doubleJumpTimer,   verySteepAction,                   endAction,    aPressedAction,    offFloorAction,            slideAction, */
struct LandingAction         sJumpLandAction = {         4,               5,      ACT_FREEFALL,          ACT_JUMP_LAND_STOP,   ACT_DOUBLE_JUMP,      ACT_FREEFALL,      ACT_BEGIN_SLIDING, };
struct LandingAction     sFreefallLandAction = {         4,               5,      ACT_FREEFALL,      ACT_FREEFALL_LAND_STOP,   ACT_DOUBLE_JUMP,      ACT_FREEFALL,      ACT_BEGIN_SLIDING, };
struct LandingAction     sSideFlipLandAction = {         4,               5,      ACT_FREEFALL,     ACT_SIDE_FLIP_LAND_STOP,   ACT_DOUBLE_JUMP,      ACT_FREEFALL,      ACT_BEGIN_SLIDING, };
struct LandingAction     sHoldJumpLandAction = {         4,               5, ACT_HOLD_FREEFALL,     ACT_HOLD_JUMP_LAND_STOP,     ACT_HOLD_JUMP, ACT_HOLD_FREEFALL, ACT_HOLD_BEGIN_SLIDING, };
struct LandingAction sHoldFreefallLandAction = {         4,               5, ACT_HOLD_FREEFALL, ACT_HOLD_FREEFALL_LAND_STOP,     ACT_HOLD_JUMP, ACT_HOLD_FREEFALL, ACT_HOLD_BEGIN_SLIDING, };
struct LandingAction     sLongJumpLandAction = {         6,               5,      ACT_FREEFALL,     ACT_LONG_JUMP_LAND_STOP,     ACT_LONG_JUMP,      ACT_FREEFALL,      ACT_BEGIN_SLIDING, };
struct LandingAction   sDoubleJumpLandAction = {         4,               5,      ACT_FREEFALL,   ACT_DOUBLE_JUMP_LAND_STOP,          ACT_JUMP,      ACT_FREEFALL,      ACT_BEGIN_SLIDING, };
struct LandingAction   sTripleJumpLandAction = {         4,               0,      ACT_FREEFALL,   ACT_TRIPLE_JUMP_LAND_STOP, ACT_UNINITIALIZED,      ACT_FREEFALL,      ACT_BEGIN_SLIDING, };
struct LandingAction     sBackflipLandAction = {         4,               0,      ACT_FREEFALL,      ACT_BACKFLIP_LAND_STOP,      ACT_BACKFLIP,      ACT_FREEFALL,      ACT_BEGIN_SLIDING, };
struct LandingAction     sJumpWeakLandAction = {         4,               5,      ACT_FREEFALL,          ACT_JUMP_LAND_STOP,   ACT_DOUBLE_JUMP,      ACT_FREEFALL,      ACT_BEGIN_SLIDING, };

Mat4 sFloorAlignMatrix[2];

s16 tilt_body_running(struct MarioState *m) {
    s16 pitch = find_floor_slope(m, 0);
    pitch = pitch * m->forwardVel / 40.0f;
    return -pitch;
}

void play_step_sound(struct MarioState *m, s16 frame1, s16 frame2) {
    if (is_anim_past_frame(m, frame1) || is_anim_past_frame(m, frame2)) {
        if (m->flags & MARIO_SUBMERGED) {
            //play_metal_water_walking_sound
            play_sound(SOUND_ACTION_METAL_STEP_WATER, m->marioObj->header.gfx.cameraToObject);
            m->particleFlags |= PARTICLE_DUST;
        } else if ((m->flags & MARIO_METAL_CAP) || gLoadedCostume == STARTER_GOLD || gLoadedCostume == STARTER_FALLOUT) {
            if (m->marioObj->header.gfx.animInfo.animID == MARIO_ANIM_TIPTOE) {
                play_sound_and_spawn_particles(m, SOUND_ACTION_METAL_STEP_TIPTOE, 0);
            } else {
                play_sound_and_spawn_particles(m, SOUND_ACTION_METAL_STEP, 0);
            }
        } else if (m->quicksandDepth > 50.0f) {
            play_sound(SOUND_ACTION_QUICKSAND_STEP, m->marioObj->header.gfx.cameraToObject);
        } else if (m->marioObj->header.gfx.animInfo.animID == MARIO_ANIM_TIPTOE || check_for_passive(PASSIVE_HOVERBOOTS)) {
            play_sound_and_spawn_particles(m, SOUND_ACTION_TERRAIN_STEP_TIPTOE, 0);
        } else {
            play_sound_and_spawn_particles(m, SOUND_ACTION_TERRAIN_STEP, 0);
        }
    }
}

void align_with_floor(struct MarioState *m) {
    struct Surface *floor = m->floor;
    if ((floor != NULL) && (m->pos[1] < (m->floorHeight + 80.0f))) {
        m->pos[1] = m->floorHeight;
        
        if (absf(m->forwardVel) > FAST_FLOOR_ALIGN) {
            Vec3f floorNormal;
            surface_normal_to_vec3f(floorNormal, floor);
            mtxf_align_terrain_normal(sFloorAlignMatrix[m->playerID], floorNormal, m->pos, m->faceAngle[1]);
        } else {
            mtxf_align_terrain_triangle(sFloorAlignMatrix[m->playerID], m->pos, m->faceAngle[1], 40.0f);
        }

        m->marioObj->header.gfx.throwMatrix = &sFloorAlignMatrix[m->playerID];
    }
}

s32 begin_walking_action(struct MarioState *m, f32 forwardVel, u32 action, u32 actionArg) {
    m->faceAngle[1] = m->intendedYaw;
    mario_set_forward_vel(m, forwardVel);
    return set_mario_action(m, action, actionArg);
}

void check_ledge_climb_down(struct MarioState *m) {
    struct WallCollisionData wallCols;
    struct Surface *floor, *wall;

    if (m->forwardVel < 10.0f) {
        wallCols.x = m->pos[0];
        wallCols.y = m->pos[1];
        wallCols.z = m->pos[2];
        wallCols.radius = 10.0f;
        wallCols.offsetY = -10.0f;

        if (find_wall_collisions(&wallCols) != 0) {
            f32 floorHeight = find_floor(wallCols.x, wallCols.y, wallCols.z, &floor);
            if (floor != NULL && (wallCols.y - floorHeight) > 160.0f) {
                wall = wallCols.walls[wallCols.numWalls - 1];
                s16 wallAngle = SURFACE_YAW(wall);

                if (abs_angle_diff(wallAngle, m->faceAngle[1]) < 0x4000) {
                    m->pos[0] = wallCols.x - 20.0f * wall->normal.x;
                    m->pos[2] = wallCols.z - 20.0f * wall->normal.z;

                    m->faceAngle[0] = 0x0;
                    m->faceAngle[1] = wallAngle + 0x8000;

                    set_mario_action(m, ACT_LEDGE_CLIMB_DOWN, 0);
                    set_mario_animation(m, MARIO_ANIM_CLIMB_DOWN_LEDGE);
                }
            }
        }
    }
}

void slide_bonk(struct MarioState *m, u32 fastAction, u32 slowAction) {
    if (m->forwardVel > 16.0f) {
        mario_bonk_reflection(m, TRUE);
        drop_and_set_mario_action(m, fastAction, 0);
    } else {
        mario_set_forward_vel(m, 0.0f);
        set_mario_action(m, slowAction, 0);
    }
}

s32 set_triple_jump_action(struct MarioState *m, UNUSED u32 action, UNUSED u32 actionArg) {
    if (m->flags & MARIO_WING_CAP) {
        return set_mario_action(m, ACT_FLYING_TRIPLE_JUMP, 0);
    } else if (m->forwardVel > 20.0f) {
        return set_mario_action(m, ACT_TRIPLE_JUMP, 0);
    } else {
        return set_mario_action(m, ACT_JUMP, 0);
    }

    return FALSE;
}

void update_sliding_angle(struct MarioState *m, f32 accel, f32 lossFactor) {
    s32 newFacingDYaw;
    s16 facingDYaw;

    struct Surface *floor = m->floor;
    s16 slopeAngle = atan2s(floor->normal.z, floor->normal.x);
    f32 steepness = sqrtf(floor->normal.x * floor->normal.x + floor->normal.z * floor->normal.z);

    m->slideVelX += accel * steepness * sins(slopeAngle);
    m->slideVelZ += accel * steepness * coss(slopeAngle);

    m->slideVelX *= lossFactor;
    m->slideVelZ *= lossFactor;

    m->slideYaw = atan2s(m->slideVelZ, m->slideVelX);

    facingDYaw = m->faceAngle[1] - m->slideYaw;
    newFacingDYaw = facingDYaw;

    if (newFacingDYaw > 0 && newFacingDYaw <= 0x4000) {
        if ((newFacingDYaw -= 0x200) < 0) {
            newFacingDYaw = 0;
        }
    } else if (newFacingDYaw >= -0x4000 && newFacingDYaw < 0) {
        if ((newFacingDYaw += 0x200) > 0) {
            newFacingDYaw = 0;
        }
    } else if (newFacingDYaw > 0x4000 && newFacingDYaw < 0x8000) {
        if ((newFacingDYaw += 0x200) > 0x8000) {
            newFacingDYaw = 0x8000;
        }
    } else if (newFacingDYaw > -0x8000 && newFacingDYaw < -0x4000) {
        if ((newFacingDYaw -= 0x200) < -0x8000) {
            newFacingDYaw = -0x8000;
        }
    }

    m->faceAngle[1] = m->slideYaw + newFacingDYaw;

    m->vel[0] = m->slideVelX;
    m->vel[1] = 0.0f;
    m->vel[2] = m->slideVelZ;

    mario_update_moving_sand(m);
    mario_update_windy_ground(m);

    //! Speed is capped a frame late (butt slide HSG)
    m->forwardVel = sqrtf(sqr(m->slideVelX) + sqr(m->slideVelZ));
    if (m->forwardVel > 100.0f) {
        m->slideVelX = m->slideVelX * 100.0f / m->forwardVel;
        m->slideVelZ = m->slideVelZ * 100.0f / m->forwardVel;
    }

    if (newFacingDYaw < -0x4000 || newFacingDYaw > 0x4000) {
        m->forwardVel *= -1.0f;
    }
}

s32 update_sliding(struct MarioState *m, f32 stopSpeed) {
    f32 lossFactor;
    f32 accel;
    f32 oldSpeed;
    f32 newSpeed;

    s32 stopped = FALSE;

    s16 intendedDYaw = m->intendedYaw - m->slideYaw;
    f32 forward = coss(intendedDYaw);
    f32 sideward = sins(intendedDYaw);

    //! 10k glitch
    if (forward < 0.0f && m->forwardVel >= 0.0f) {
        forward *= 0.5f + 0.5f * m->forwardVel / 100.0f;
    }

    //the closer lossfactor is to 1, the less friction
    switch (mario_get_floor_class(m)) {
        case SURFACE_CLASS_VERY_SLIPPERY:
            accel = 10.0f;
            lossFactor = m->intendedMag / 32.0f * forward * 0.02f + 0.98f;
            break;

        case SURFACE_CLASS_SLIPPERY:
            accel = 8.0f;
            lossFactor = m->intendedMag / 32.0f * forward * 0.02f + 0.96f;
            break;

        default:
            accel = 7.0f;
            lossFactor = m->intendedMag / 32.0f * forward * 0.02f + 0.92f;
            break;

        case SURFACE_CLASS_NOT_SLIPPERY:
            accel = 5.0f;
            lossFactor = m->intendedMag / 32.0f * forward * 0.02f + 0.92f;
            break;
    }

    if (m->flags & MARIO_SUBMERGED) {
        accel = 4.0f; //slightly slower acceleration with underwater metal cap
        lossFactor = m->intendedMag / 32.0f * forward * 0.02f + 0.90f;
    }

    if (check_for_passive(PASSIVE_LUIGI_PHYSICS)){
        // lossFactor = 0.97f;
        if(lossFactor < (m->intendedMag / 32.0f * forward * 0.02f + 0.96f)) {
            lossFactor = m->intendedMag / 32.0f * forward * 0.02f + 0.96f; //for luigi, every surface is at least as slippery as a "SLIPPERY" surface
        }
    }
    if (check_for_passive(PASSIVE_BUTTERY)){
        if(lossFactor < (m->intendedMag / 32.0f * forward * 0.02f + 0.98f)) {
            lossFactor = m->intendedMag / 32.0f * forward * 0.02f + 0.98f; //buttery is even slipperier
        }
    }
    

    oldSpeed = sqrtf(m->slideVelX * m->slideVelX + m->slideVelZ * m->slideVelZ);

    //! This is attempting to use trig derivatives to rotate Mario's speed.
    // It is slightly off/asymmetric since it uses the new X speed, but the old
    // Z speed.
    m->slideVelX += m->slideVelZ * (m->intendedMag / 32.0f) * sideward * 0.05f;
    m->slideVelZ -= m->slideVelX * (m->intendedMag / 32.0f) * sideward * 0.05f;

    newSpeed = sqrtf(m->slideVelX * m->slideVelX + m->slideVelZ * m->slideVelZ);

    if (oldSpeed > 0.0f && newSpeed > 0.0f) {
        m->slideVelX = m->slideVelX * oldSpeed / newSpeed;
        m->slideVelZ = m->slideVelZ * oldSpeed / newSpeed;
    }

    update_sliding_angle(m, accel, lossFactor);

    if (!mario_floor_is_slope(m) && m->forwardVel * m->forwardVel < stopSpeed * stopSpeed) {
        mario_set_forward_vel(m, 0.0f);
        stopped = TRUE;
    }

    return stopped;
}

void apply_slope_accel(struct MarioState *m) {
    f32 slopeAccel;

    struct Surface *floor = m->floor;
    f32 steepness = sqrtf(sqr(floor->normal.x) + sqr(floor->normal.z));

    s16 floorDYaw = abs_angle_diff(m->floorYaw, m->faceAngle[1]);

    if (mario_floor_is_slope(m)) {
        s16 slopeClass = 0;

        if (m->action != ACT_SOFT_BACKWARD_GROUND_KB && m->action != ACT_SOFT_FORWARD_GROUND_KB) {
            slopeClass = mario_get_floor_class(m);
        }

        switch (slopeClass) {
            case SURFACE_CLASS_VERY_SLIPPERY:
                if(check_for_passive(PASSIVE_LUIGI_PHYSICS)) {
                    slopeAccel = 7.7f;
                } else {
                    slopeAccel = 5.3f;
                }

                if (check_for_passive(PASSIVE_BUTTERY)){
                    slopeAccel *= 1.5;
                }
                break;
            case SURFACE_CLASS_SLIPPERY:
                if(check_for_passive(PASSIVE_LUIGI_PHYSICS)) {
                    slopeAccel = 5.3f;
                } else {
                    slopeAccel = 2.7f;
                }

                if (check_for_passive(PASSIVE_BUTTERY)){
                    slopeAccel *= 1.5;
                }
                break;
            default:
                if(check_for_passive(PASSIVE_LUIGI_PHYSICS)) {
                    slopeAccel = 2.7f;
                } else {
                    slopeAccel = 1.7f;
                }

                if (check_for_passive(PASSIVE_BUTTERY)){
                    slopeAccel *= 1.5;
                }
                break;
            case SURFACE_CLASS_NOT_SLIPPERY:
                slopeAccel = 0.0f;
                break;
        }

        
        if (floorDYaw < 0x4000) {
            m->forwardVel += slopeAccel * steepness;
        } else {
            m->forwardVel -= slopeAccel * steepness;
        }
    }

    m->slideYaw = m->faceAngle[1];

    m->slideVelX = m->forwardVel * sins(m->faceAngle[1]);
    m->slideVelZ = m->forwardVel * coss(m->faceAngle[1]);

    m->vel[0] = m->slideVelX;
    m->vel[1] = 0.0f;
    m->vel[2] = m->slideVelZ;

    mario_update_moving_sand(m);
    mario_update_windy_ground(m);
}

s32 apply_landing_accel(struct MarioState *m, f32 frictionFactor) {
    s32 stopped = FALSE;

    apply_slope_accel(m);

    if (!mario_floor_is_slope(m)) {
        m->forwardVel *= frictionFactor;
        if (m->forwardVel * m->forwardVel < 1.0f) {
            mario_set_forward_vel(m, 0.0f);
            stopped = TRUE;
        }
    }

    return stopped;
}

void update_shell_speed(struct MarioState *m) {
    f32 maxTargetSpeed;
    f32 targetSpeed;

    if (m->floorHeight < m->waterLevel) {
        set_mario_floor(m, &gWaterSurfacePseudoFloor, m->waterLevel);
        m->floor->originOffset = -m->waterLevel;
        // m->floor->originOffset = m->waterLevel; //! (Original code) Negative origin offset
    }

    if (m->floor != NULL && m->floor->type == SURFACE_SLOW) {
        maxTargetSpeed = 48.0f;
    } else {
        maxTargetSpeed = 64.0f;
    }

    targetSpeed = m->intendedMag * 2.0f;
    if (targetSpeed > maxTargetSpeed) {
        targetSpeed = maxTargetSpeed;
    }
    if (targetSpeed < 24.0f) {
        targetSpeed = 24.0f;
    }

    if (m->forwardVel <= 0.0f) {
        m->forwardVel += 1.1f;
    } else if (m->forwardVel <= targetSpeed) {
        m->forwardVel += 1.1f - m->forwardVel / 58.0f;
    } else if (m->floor->normal.y >= 0.95f) {
        m->forwardVel -= 1.0f;
    }

    //! No backward speed cap (shell hyperspeed)
    if (m->forwardVel > 64.0f) {
        m->forwardVel = 64.0f;
    }

    m->faceAngle[1] =
        m->intendedYaw - approach_s32((s16)(m->intendedYaw - m->faceAngle[1]), 0, 0x800, 0x800);

    apply_slope_accel(m);
}

s32 apply_slope_decel(struct MarioState *m, f32 decelCoef) {
    f32 decel;
    s32 stopped = FALSE;

    switch (mario_get_floor_class(m)) {
        case SURFACE_CLASS_VERY_SLIPPERY:
            decel = decelCoef * 0.2f;

            if(check_for_passive(PASSIVE_LUIGI_PHYSICS)) {
                decel *= 0.33f;           
            }

            if(check_for_passive(PASSIVE_BUTTERY)) {
                decel *= 0.25f; //very slippery        
            }
            break;
        case SURFACE_CLASS_SLIPPERY:
            decel = decelCoef * 0.7f;
            if(check_for_passive(PASSIVE_LUIGI_PHYSICS)) {
                decel *= 0.33f;           
            }

            if(check_for_passive(PASSIVE_BUTTERY)) {
                decel *= 0.25f; //very slippery        
            }
            break;
        default:
            decel = decelCoef * 2.0f;
            if(check_for_passive(PASSIVE_LUIGI_PHYSICS)) {
                decel *= 0.33f;           
            }

            if(check_for_passive(PASSIVE_BUTTERY)) {
                decel *= 0.25f; //very slippery        
            }
            break;
        case SURFACE_CLASS_NOT_SLIPPERY:
            decel = decelCoef * 3.0f;
            break;
    }

    
    

    if (check_for_passive(PASSIVE_RELEASIO)){
        m->forwardVel = 96.0f;
    } else if ((m->forwardVel = approach_f32(m->forwardVel, 0.0f, decel, decel)) == 0.0f) {
        stopped = TRUE;
    }

    apply_slope_accel(m);
    return stopped;
}

s32 update_decelerating_speed(struct MarioState *m) {
    s32 stopped = FALSE;
    f32 decelFactor = 1.0f;

    if(check_for_passive(PASSIVE_LUIGI_PHYSICS)) {
        decelFactor *= 0.50f;
    }

    if(check_for_passive(PASSIVE_BUTTERY)) {
        decelFactor *= 0.20f;
    }
    
   

    

    if ((m->forwardVel = approach_f32(m->forwardVel, 0.0f, decelFactor, decelFactor)) == 0.0f) {
        stopped = TRUE;
    }
  


    mario_set_forward_vel(m, m->forwardVel);
    mario_update_moving_sand(m);
    mario_update_windy_ground(m);

    return stopped;
}

void update_walking_speed(struct MarioState *m) {
    f32 maxTargetSpeed;
    f32 targetSpeed;

    if (check_for_passive(PASSIVE_WALKIES)) {
        maxTargetSpeed = 18.0f;
    }
    else if (m->floor != NULL && m->floor->type == SURFACE_SLOW) {
        maxTargetSpeed = 24.0f;
    }
    else {
        maxTargetSpeed = 32.0f;
    }

    targetSpeed = m->intendedMag < maxTargetSpeed ? m->intendedMag : maxTargetSpeed;

    if (m->flags & MARIO_SUBMERGED) {
        targetSpeed *= 0.667f; //roughly one third speed
    }

    if (m->quicksandDepth > 10.0f) {
        targetSpeed *= 6.25f / m->quicksandDepth;
    }

    if (m->forwardVel <= 0.0f) {
        // Slow down if moving backwards
        m->forwardVel += 1.1f;
    } else if (m->forwardVel <= targetSpeed) {
        // If accelerating
        m->forwardVel += 1.1f - m->forwardVel / 43.0f;
    } else if (m->floor->normal.y >= 0.95f) {
        m->forwardVel -= 1.0f;
    }

    if (m->forwardVel > 48.0f) {
        m->forwardVel = 48.0f;
    }

    if (m->flags & MARIO_SUBMERGED) {
        if (m->forwardVel > 32.0f) {
            m->forwardVel = 32.0f;
        }   
    }

#ifdef VELOCITY_BASED_TURN_SPEED
    if ((m->heldObj == NULL) && !(m->action & ACT_FLAG_SHORT_HITBOX)) {
        if (m->forwardVel >= 16.0f) {
            s16 turnRange = abs_angle_diff(m->faceAngle[1], m->intendedYaw);
            f32 fac = (m->forwardVel + m->intendedMag);
            turnRange *= (1.0f - (CLAMP(fac, 0.0f, 32.0f) / 32.0f));
            turnRange = MAX(turnRange, 0x800);

            approach_angle_bool(&m->faceAngle[1], m->intendedYaw, turnRange);
        } else {
            m->faceAngle[1] = m->intendedYaw;
        }
    } else {
        m->faceAngle[1] = m->intendedYaw - approach_s32((s16)(m->intendedYaw - m->faceAngle[1]), 0, 0x800, 0x800);
    }
#else
    // Vanilla
    m->faceAngle[1] = m->intendedYaw - approach_s32((s16)(m->intendedYaw - m->faceAngle[1]), 0, 0x800, 0x800);
#endif
    apply_slope_accel(m);
}

s32 should_begin_sliding(struct MarioState *m) {
    if(check_for_passive(PASSIVE_GLUE_MAN)) {
        return FALSE; //the glue man never slides
    }

    if (m->input & INPUT_ABOVE_SLIDE) {
        s32 superSlippery = (m->floor != NULL) && (m->floor->type == SURFACE_SUPER_SLIPPERY);
        s32 slideLevel = (m->area->terrainType & TERRAIN_MASK) == TERRAIN_SLIDE;
        s32 movingBackward = m->forwardVel <= -1.0f;

        if (superSlippery || slideLevel || movingBackward || mario_facing_downhill(m, FALSE)) {
            return TRUE;
        }
    }

    return FALSE;
}

#define analog_stick_held_back(m) (abs_angle_diff((m)->intendedYaw, (m)->faceAngle[1]) > 0x471C)


s32 begin_braking_action(struct MarioState *m) {
    mario_drop_held_object(m);

    if (m->actionState == ACT_STATE_WALKING_REACH_WALL) {
        m->faceAngle[1] = m->actionArg;
        return set_mario_action(m, ACT_STANDING_AGAINST_WALL, 0);
    }

    if (m->forwardVel >= 16.0f && m->floor->normal.y >= COS80) {
        return set_mario_action(m, ACT_BRAKING, 0);
    }

    return set_mario_action(m, ACT_DECELERATING, 0);
}

void anim_and_audio_for_walk(struct MarioState *m) {
    s32 animSpeed;
    struct Object *marioObj = m->marioObj;
    s32 inLoop = TRUE;
    s16 targetPitch = 0;

    f32 intendedSpeed = MAX(m->intendedMag, m->forwardVel);

    if (intendedSpeed < 4.0f) {
        intendedSpeed = 4.0f;
    }

    if (check_for_passive(PASSIVE_WALKIES)) {
        if (m->actionTimer == WALK_SPEED_RUNNING) {
            m->actionTimer = WALK_SPEED_WALKING; //if you're running, no you're not
        }
    }

    if (m->quicksandDepth > 50.0f) {
        animSpeed = (s32)(intendedSpeed / 4.0f * 0x10000);
        set_mario_anim_with_accel(m, MARIO_ANIM_MOVE_IN_QUICKSAND, animSpeed);
        play_step_sound(m, 19, 93);
        m->actionTimer = WALK_SPEED_START_TIPTOE;
    } else {
        while (inLoop) {
            switch (m->actionTimer) {
                case WALK_SPEED_START_TIPTOE:
                    if (intendedSpeed > 8.0f) {
                        m->actionTimer = WALK_SPEED_WALKING;
                    } else {
                        //! (Speed Crash) If Mario's speed is more than 2^17.
                        animSpeed = (s32)(intendedSpeed / 4.0f * 0x10000);
                        if (animSpeed < 0x1000) {
                            animSpeed = 0x1000;
                        }
                        set_mario_anim_with_accel(m, MARIO_ANIM_START_TIPTOE, animSpeed);
                        play_step_sound(m, 7, 22);
                        if (is_anim_past_frame(m, 23)) {
                            m->actionTimer = WALK_SPEED_WALKING;
                        }

                        inLoop = FALSE;
                    }
                    break;

                case WALK_SPEED_TIPTOE:
                    if (intendedSpeed > 8.0f) {
                        m->actionTimer = WALK_SPEED_WALKING;
                    } else {
                        //! (Speed Crash) If Mario's speed is more than 2^17.
                        animSpeed = (s32)(intendedSpeed * 0x10000);
                        if (animSpeed < 0x1000) {
                            animSpeed = 0x1000;
                        }
                        set_mario_anim_with_accel(m, MARIO_ANIM_TIPTOE, animSpeed);
                        play_step_sound(m, 14, 72);

                        inLoop = FALSE;
                    }
                    break;

                case WALK_SPEED_WALKING:
                    if (intendedSpeed < 5.0f) {
                        m->actionTimer = WALK_SPEED_TIPTOE;
                    } else if (intendedSpeed > 22.0f && (!check_for_passive(PASSIVE_WALKIES))) {
                        m->actionTimer = WALK_SPEED_RUNNING;
                    } else {
                        //! (Speed Crash) If Mario's speed is more than 2^17.
                        animSpeed = (s32)(intendedSpeed / 4.0f * 0x10000);
                        set_mario_anim_with_accel(m, MARIO_ANIM_WALKING, animSpeed);
                        play_step_sound(m, 10, 49);

                        inLoop = FALSE;
                    }
                    break;

                case WALK_SPEED_RUNNING:
                    if (intendedSpeed < 18.0f) {
                        m->actionTimer = WALK_SPEED_WALKING;
                    } else {
                        //! (Speed Crash) If Mario's speed is more than 2^17.
                        animSpeed = (s32)(intendedSpeed / 4.0f * 0x10000);
                        set_mario_anim_with_accel(m, MARIO_ANIM_RUNNING, animSpeed);
                        play_step_sound(m, 9, 45);
                        targetPitch = tilt_body_running(m);

                        inLoop = FALSE;
                    }
                    break;
            }
        }
    }

    marioObj->oMarioWalkingPitch = approach_s32_symmetric(marioObj->oMarioWalkingPitch, targetPitch, 0x800);
    marioObj->header.gfx.angle[0] = marioObj->oMarioWalkingPitch;
}

void anim_and_audio_for_hold_walk(struct MarioState *m) {
    s32 animSpeed;
    s32 inLoop = TRUE;

    f32 intendedSpeed = MAX(m->intendedMag, m->forwardVel);

    if (intendedSpeed < 2.0f) {
        intendedSpeed = 2.0f;
    }

    while (inLoop) {
        switch (m->actionTimer) {
            case HOLD_WALK_SPEED_SLOW:
                if (intendedSpeed > 6.0f) {
                    m->actionTimer = HOLD_WALK_SPEED_WALKING;
                } else {
                    //! (Speed Crash) Crashes if Mario's speed exceeds or equals 2^15.
                    animSpeed = (s32)(intendedSpeed * 0x10000);
                    set_mario_anim_with_accel(m, MARIO_ANIM_SLOW_WALK_WITH_LIGHT_OBJ, animSpeed);
                    play_step_sound(m, 12, 62);

                    inLoop = FALSE;
                }
                break;

            case HOLD_WALK_SPEED_WALKING:
                if (intendedSpeed < 3.0f) {
                    m->actionTimer = HOLD_WALK_SPEED_SLOW;
                } else if (intendedSpeed > 11.0f) {
                    m->actionTimer = HOLD_WALK_SPEED_RUN;
                } else {
                    //! (Speed Crash) Crashes if Mario's speed exceeds or equals 2^15.
                    animSpeed = (s32)(intendedSpeed * 0x10000);
                    set_mario_anim_with_accel(m, MARIO_ANIM_WALK_WITH_LIGHT_OBJ, animSpeed);
                    play_step_sound(m, 12, 62);

                    inLoop = FALSE;
                }
                break;

            case HOLD_WALK_SPEED_RUN:
                if (intendedSpeed < 8.0f) {
                    m->actionTimer = HOLD_WALK_SPEED_WALKING;
                } else {
                    //! (Speed Crash) Crashes if Mario's speed exceeds or equals 2^16.
                    animSpeed = (s32)(intendedSpeed / 2.0f * 0x10000);
                    set_mario_anim_with_accel(m, MARIO_ANIM_RUN_WITH_LIGHT_OBJ, animSpeed);
                    play_step_sound(m, 10, 49);

                    inLoop = FALSE;
                }
                break;
        }
    }
}

void anim_and_audio_for_heavy_walk(struct MarioState *m) {
    s32 animSpeed = (s32)(m->intendedMag * 0x10000);
    set_mario_anim_with_accel(m, MARIO_ANIM_WALK_WITH_HEAVY_OBJ, animSpeed);
    play_step_sound(m, 26, 79);
}

void push_or_sidle_wall(struct MarioState *m, Vec3f startPos) {
    s16 wallAngle;
    s16 dWallAngle;
    f32 dx = m->pos[0] - startPos[0];
    f32 dz = m->pos[2] - startPos[2];
    f32 movedDistance = sqrtf(sqr(dx) + sqr(dz));
    //! (Speed Crash) If a wall is after moving 16384 distance, this crashes.
    s32 animSpeed = (s32)(movedDistance * 2.0f * 0x10000);

    if (m->forwardVel > 6.0f) {
        mario_set_forward_vel(m, 6.0f);
    }
    
    if (m->wall != NULL) {
        wallAngle = m->wallYaw;
        dWallAngle = wallAngle - m->faceAngle[1];
    }

    if (m->wall == NULL || dWallAngle <= -DEGREES(160) || dWallAngle >= DEGREES(160)) {
        m->flags |= MARIO_PUSHING;
        set_mario_animation(m, MARIO_ANIM_PUSHING);
        play_step_sound(m, 6, 18);
    } else {
        if (dWallAngle < 0) {
            set_mario_anim_with_accel(m, MARIO_ANIM_SIDESTEP_RIGHT, animSpeed);
        } else {
            set_mario_anim_with_accel(m, MARIO_ANIM_SIDESTEP_LEFT, animSpeed);
        }

        if (m->marioObj->header.gfx.animInfo.animFrame < 20) {
            play_sound((SOUND_MOVING_TERRAIN_SLIDE + m->terrainSoundAddend), m->marioObj->header.gfx.cameraToObject);
            m->particleFlags |= PARTICLE_DUST;
        }

        m->actionState = ACT_STATE_PUSH_OR_SIDLE_WALL_SIDLING;
        m->actionArg = wallAngle + 0x8000;
        m->marioObj->header.gfx.angle[1] = wallAngle + 0x8000;
        if(!check_for_passive(PASSIVE_HOVERBOOTS)) {
            m->marioObj->header.gfx.angle[2] = find_floor_slope(m, 0x4000);
        }
        
        
    }
    
}

void tilt_body_walking(struct MarioState *m, s16 startYaw) {
    struct MarioBodyState *marioBodyState = m->marioBodyState;
    s16 animID = m->marioObj->header.gfx.animInfo.animID;

    //dizzy passive overrides the tilt, so don't touch it
    if(!check_for_passive(PASSIVE_DIZZY)) {
        if (animID == MARIO_ANIM_WALKING || animID == MARIO_ANIM_RUNNING) {
            s16 dYaw = m->faceAngle[1] - startYaw;
            //! (Speed Crash) These casts can cause a crash if (dYaw * forwardVel / 12) or
            //! (forwardVel * 170) exceed or equal 2^31.
            s16 nextBodyRoll = -(s16)(dYaw * m->forwardVel / 12.0f);
            s16 nextBodyPitch = (s16)(m->forwardVel * 170.0f);
    
            nextBodyRoll  = CLAMP(nextBodyRoll, -DEGREES(30), DEGREES(30));
            nextBodyPitch = CLAMP(nextBodyPitch,         0x0, DEGREES(30));
    
            marioBodyState->torsoAngle[2] = approach_s32(marioBodyState->torsoAngle[2], nextBodyRoll, 0x400, 0x400);
            marioBodyState->torsoAngle[0] = approach_s32(marioBodyState->torsoAngle[0], nextBodyPitch, 0x400, 0x400);
        } else {
            marioBodyState->torsoAngle[2] = 0;
            marioBodyState->torsoAngle[0] = 0;
        }
    }

}

void tilt_body_ground_shell(struct MarioState *m, s16 startYaw) {
    struct MarioBodyState *marioBodyState = m->marioBodyState;
    struct Object *marioObj = m->marioObj;
    s16 dYaw = m->faceAngle[1] - startYaw;
    //! (Speed Crash) These casts can cause a crash if (dYaw * forwardVel / 12) or
    //! (forwardVel * 170) exceed or equal 2^31. Harder (if not impossible to do)
    //! while on a Koopa Shell making this less of an issue.
    s16 nextBodyRoll = -(s16)(dYaw * m->forwardVel / 12.0f);
    s16 nextBodyPitch = (s16)(m->forwardVel * 170.0f);

    nextBodyRoll  = CLAMP(nextBodyRoll, -0x1800, 0x1800);
    nextBodyPitch = CLAMP(nextBodyPitch,      0, 0x1000);

    marioBodyState->torsoAngle[2] = approach_s32_symmetric(marioBodyState->torsoAngle[2], nextBodyRoll,  0x200);
    marioBodyState->torsoAngle[0] = approach_s32_symmetric(marioBodyState->torsoAngle[0], nextBodyPitch, 0x200);
    marioBodyState->headAngle[2] = -marioBodyState->torsoAngle[2];

    marioObj->header.gfx.angle[2] = marioBodyState->torsoAngle[2];
    marioObj->header.gfx.pos[1] += 45.0f;
}


u64 sBLJFlickerFrames = 0b101010101010101010100100100100100100100100100010001000100010001;


s32 act_charge_blj(struct MarioState *m) {
    s16 startYaw = m->faceAngle[1];
    struct Object *marioObj = m->marioObj;


    set_mario_animation(m, MARIO_ANIM_SLOW_LONGJUMP);

    if (m->forwardVel >= 0) {
        m->forwardVel = -10.0f;
    }
    
    //charge up
    if ((m->actionTimer < 64) && ((1ULL << m->actionTimer) & sBLJFlickerFrames)) {
        m->flags &= ~MARIO_MARIO_SOUND_PLAYED; //bro you are going to yyyyyyyyyyyyahoo
        play_mario_sound(m, SOUND_ACTION_TERRAIN_JUMP, SOUND_MARIO_YAHOO);
        marioObj->header.gfx.animInfo.animFrame = 0;
        if (m->forwardVel > -1000.0f) {
            m->forwardVel *= 1.5f;
        }
    }
    else if (m->actionTimer >= 64 && m->actionTimer % 2 == 0){
        m->flags &= ~MARIO_MARIO_SOUND_PLAYED; //bro you are going to yyyyyyyyyyyyahoo
        play_mario_sound(m, SOUND_ACTION_TERRAIN_JUMP, SOUND_MARIO_YAHOO);
        marioObj->header.gfx.animInfo.animFrame = 0;
        if (m->forwardVel > -1000.0f) {
            m->forwardVel *= 1.5f;
        }
    }

    if(!((m->input & INPUT_B_DOWN && PlayerHand[0].enum_id == ACTIVE_CARD_BLJ) || (m->input & INPUT_A_DOWN && PlayerHand[1].enum_id == ACTIVE_CARD_BLJ) || (m->input & INPUT_Z_DOWN && PlayerHand[2].enum_id == ACTIVE_CARD_BLJ) || (m->input & INPUT_R_DOWN && PlayerHand[3].enum_id == ACTIVE_CARD_BLJ))) {
        set_mario_action(m, ACT_LONG_JUMP, 0);
    }

    if (m->forwardVel > -12632) {
        tilt_body_walking(m, startYaw);
    }

    m->actionTimer++;
    vec3s_set(m->marioObj->header.gfx.angle, 0, m->faceAngle[1], 0);

    return FALSE;
}


s32 act_walking(struct MarioState *m) {
    Vec3f startPos;
    s16 startYaw = m->faceAngle[1];

    mario_drop_held_object(m);

    if (should_begin_sliding(m)) {
        return set_mario_action(m, ACT_BEGIN_SLIDING, 0);
    }

    if (m->input & INPUT_FIRST_PERSON) {
        return begin_braking_action(m);
    }



    if (m->input & INPUT_IDLE) {
        return begin_braking_action(m);
    }


    if (analog_stick_held_back(m) && m->forwardVel >= 16.0f) {
        return set_mario_action(m, ACT_TURNING_AROUND, 0);
    }

    m->actionState = ACT_STATE_WALKING_NO_WALL;

    vec3f_copy(startPos, m->pos);
    update_walking_speed(m);

    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, ACT_FREEFALL, 0);
            set_mario_animation(m, MARIO_ANIM_GENERAL_FALL);
            break;

        case GROUND_STEP_NONE:
            anim_and_audio_for_walk(m);
            if (m->intendedMag - m->forwardVel > 16.0f) {
                m->particleFlags |= PARTICLE_DUST;
            }
            break;

        case GROUND_STEP_HIT_WALL:
            push_or_sidle_wall(m, startPos);
            m->actionTimer = 0;
            break;
    }

    check_ledge_climb_down(m);
    tilt_body_walking(m, startYaw);

    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

    return FALSE;
}

s32 act_move_punching(struct MarioState *m) {
    if (should_begin_sliding(m)) {
        return set_mario_action(m, ACT_BEGIN_SLIDING, 0);
    }


    m->actionState = ACT_STATE_MOVE_PUNCHING_NO_JUMP_KICK;

    mario_update_punch_sequence(m);

    if (m->forwardVel >= 0.0f) {
        apply_slope_decel(m, 0.5f);
    } else {
        if ((m->forwardVel += 8.0f) >= 0.0f) {
            m->forwardVel = 0.0f;
        }
        apply_slope_accel(m);
    }

    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, ACT_FREEFALL, 0);
            break;

        case GROUND_STEP_NONE:
            m->particleFlags |= PARTICLE_DUST;
            break;
    }

    return FALSE;
}

s32 act_hold_walking(struct MarioState *m) {
    if (m->heldObj->behavior == segmented_to_virtual(bhvJumpingBox)) {
        return set_mario_action(m, ACT_CRAZY_BOX_BOUNCE, 0);
    }

    if (m->marioObj->oInteractStatus & INT_STATUS_MARIO_DROP_OBJECT) {
        return drop_and_set_mario_action(m, ACT_WALKING, 0);
    }

    if (should_begin_sliding(m)) {
        return set_mario_action(m, ACT_HOLD_BEGIN_SLIDING, 0);
    }

    if (m->input & INPUT_IDLE) {
        return set_mario_action(m, ACT_HOLD_DECELERATING, 0);
    }


    m->intendedMag *= 0.4f;

    update_walking_speed(m);

    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, ACT_HOLD_FREEFALL, 0);
            break;

        case GROUND_STEP_HIT_WALL:
            if (m->forwardVel > 16.0f) {
                mario_set_forward_vel(m, 16.0f);
            }
            break;
    }

    anim_and_audio_for_hold_walk(m);

    if (0.4f * m->intendedMag - m->forwardVel > 10.0f) {
        m->particleFlags |= PARTICLE_DUST;
    }


    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

    //throw an object for free, if a card wasn't used
    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED) && m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
        gCardUsedThisFrame = TRUE;
        return set_mario_action(m, ACT_THROWING, 0); //throw a light thing
    }    

    return FALSE;
}

s32 act_hold_heavy_walking(struct MarioState *m) {



    if (m->input & INPUT_ABRZ_PRESSED) {
        return set_mario_action(m, ACT_HEAVY_THROW, 0);
    }

    if (should_begin_sliding(m)) {
        return drop_and_set_mario_action(m, ACT_BEGIN_SLIDING, 0);
    }

    if (m->input & INPUT_IDLE) {
        return set_mario_action(m, ACT_HOLD_HEAVY_IDLE, 0);
    }

    m->intendedMag *= 0.1f;

    update_walking_speed(m);

    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            drop_and_set_mario_action(m, ACT_FREEFALL, 0);
            break;

        case GROUND_STEP_HIT_WALL:
            if (m->forwardVel > 10.0f) {
                mario_set_forward_vel(m, 10.0f);
            }
            break;
    }

    anim_and_audio_for_heavy_walk(m);


    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

    return FALSE;
}

s32 act_turning_around(struct MarioState *m) {
    if (m->input & INPUT_ABOVE_SLIDE) {
        return set_mario_action(m, ACT_BEGIN_SLIDING, 0);
    }



    if (m->input & INPUT_IDLE) {
        return set_mario_action(m, ACT_BRAKING, 0);
    }

    if (!analog_stick_held_back(m)) {
        return set_mario_action(m, ACT_WALKING, 0);
    }

    if (apply_slope_decel(m, 2.0f)) {
        return begin_walking_action(m, 8.0f, ACT_FINISH_TURNING_AROUND, 0);
    }

    play_sound(SOUND_MOVING_TERRAIN_SLIDE + m->terrainSoundAddend, m->marioObj->header.gfx.cameraToObject);

    adjust_sound_for_speed(m);

    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, ACT_FREEFALL, 0);
            break;

        case GROUND_STEP_NONE:
            m->particleFlags |= PARTICLE_DUST;
            break;
    }

    if (m->forwardVel >= 18.0f) {
        set_mario_animation(m, MARIO_ANIM_TURNING_PART1);
    } else {
        set_mario_animation(m, MARIO_ANIM_TURNING_PART2);
        if (is_anim_at_end(m)) {
            if (m->forwardVel > 0.0f) {
                begin_walking_action(m, -m->forwardVel, ACT_WALKING, 0);
            } else {
                begin_walking_action(m, 8.0f, ACT_WALKING, 0);
            }
        }
    }

    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

    return FALSE;
}

s32 act_finish_turning_around(struct MarioState *m) {
    if (m->input & INPUT_ABOVE_SLIDE) {
        return set_mario_action(m, ACT_BEGIN_SLIDING, 0);
    }



#ifdef RESET_DIRECTION_WHEN_TURNING_AROUND
    if (analog_stick_held_back(m)) {
        return set_mario_action(m, ACT_TURNING_AROUND, 0);
    }
#endif

    update_walking_speed(m);
    set_mario_animation(m, MARIO_ANIM_TURNING_PART2);

    if (perform_ground_step(m) == GROUND_STEP_LEFT_GROUND) {
        set_mario_action(m, ACT_FREEFALL, 0);
    }

    if (is_anim_at_end(m)) {
        set_mario_action(m, ACT_WALKING, 0);
    }

#ifdef RESET_DIRECTION_WHEN_TURNING_AROUND
    if (m->input & INPUT_NONZERO_ANALOG) {
        m->marioObj->header.gfx.angle[1] += 0x8000;
    } else {
        m->faceAngle[1] = m->intendedYaw;
        m->marioObj->header.gfx.angle[1] = m->faceAngle[1] + 0x8000;
    }
#else
    m->marioObj->header.gfx.angle[1] += 0x8000;
#endif

    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

    return FALSE;
}

s32 act_braking(struct MarioState *m) {


    if (apply_slope_decel(m, 2.0f)) {
        return set_mario_action(m, ACT_BRAKING_STOP, 0);
    }


    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, ACT_FREEFALL, 0);
            break;

        case GROUND_STEP_NONE:
            m->particleFlags |= PARTICLE_DUST;
            break;

        case GROUND_STEP_HIT_WALL:
            slide_bonk(m, ACT_BACKWARD_GROUND_KB, ACT_BRAKING_STOP);
            break;
    }

    play_sound(SOUND_MOVING_TERRAIN_SLIDE + m->terrainSoundAddend, m->marioObj->header.gfx.cameraToObject);
    adjust_sound_for_speed(m);
    set_mario_animation(m, MARIO_ANIM_SKID_ON_GROUND);

    if (!gCardUsedThisFrame && !(m->input & INPUT_FIRST_PERSON) && (m->input & (INPUT_NONZERO_ANALOG | INPUT_ABRZ_PRESSED | INPUT_OFF_FLOOR | INPUT_ABOVE_SLIDE))) {
        return check_common_action_exits_with_cards(m);
    }

    return FALSE;
}

s32 act_decelerating(struct MarioState *m) {
    s16 slopeClass = mario_get_floor_class(m);

    if (!(m->input & INPUT_FIRST_PERSON)) {
        if (should_begin_sliding(m)) {
            return set_mario_action(m, ACT_BEGIN_SLIDING, 0);
        }



        if (m->input & INPUT_NONZERO_ANALOG) {
            return set_mario_action(m, ACT_WALKING, 0);
        }
    }

    if (update_decelerating_speed(m)) {
        return set_mario_action(m, ACT_IDLE, 0);
    }

    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, ACT_FREEFALL, 0);
            break;

        case GROUND_STEP_HIT_WALL:
            if (slopeClass == SURFACE_CLASS_VERY_SLIPPERY) {
                mario_bonk_reflection(m, TRUE);
            } else {
                mario_set_forward_vel(m, 0.0f);
            }
            break;
    }

    if (slopeClass == SURFACE_CLASS_VERY_SLIPPERY) {
        set_mario_animation(m, MARIO_ANIM_IDLE_HEAD_LEFT);
        play_sound(SOUND_MOVING_TERRAIN_SLIDE + m->terrainSoundAddend, m->marioObj->header.gfx.cameraToObject);
        adjust_sound_for_speed(m);
        m->particleFlags |= PARTICLE_DUST;
    } else {
        // (Speed Crash) Crashes if speed exceeds 2^17.
        s32 animSpeed = (s32)(m->forwardVel / 4.0f * 0x10000);
        if (animSpeed < 0x1000) {
            animSpeed = 0x1000;
        }

        set_mario_anim_with_accel(m, MARIO_ANIM_WALKING, animSpeed);
        play_step_sound(m, 10, 49);
    }

    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

    return FALSE;
}

s32 act_hold_decelerating(struct MarioState *m) {
    s16 slopeClass = mario_get_floor_class(m);

    if (m->marioObj->oInteractStatus & INT_STATUS_MARIO_DROP_OBJECT) {
        return drop_and_set_mario_action(m, ACT_WALKING, 0);
    }

    if (should_begin_sliding(m)) {
        return set_mario_action(m, ACT_HOLD_BEGIN_SLIDING, 0);
    }



    if (m->input & INPUT_NONZERO_ANALOG) {
        return set_mario_action(m, ACT_HOLD_WALKING, 0);
    }

    if (update_decelerating_speed(m)) {
        return set_mario_action(m, ACT_HOLD_IDLE, 0);
    }

    m->intendedMag *= 0.4f;

    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, ACT_HOLD_FREEFALL, 0);
            break;

        case GROUND_STEP_HIT_WALL:
            if (slopeClass == SURFACE_CLASS_VERY_SLIPPERY) {
                mario_bonk_reflection(m, TRUE);
            } else {
                mario_set_forward_vel(m, 0.0f);
            }
            break;
    }

    if (slopeClass == SURFACE_CLASS_VERY_SLIPPERY) {
        set_mario_animation(m, MARIO_ANIM_IDLE_WITH_LIGHT_OBJ);
        play_sound(SOUND_MOVING_TERRAIN_SLIDE + m->terrainSoundAddend, m->marioObj->header.gfx.cameraToObject);
        adjust_sound_for_speed(m);
        m->particleFlags |= PARTICLE_DUST;
    } else {
        //! (Speed Crash) This crashes if Mario has more speed than 2^15 speed.
        s32 animSpeed = (s32)(m->forwardVel * 0x10000);
        if (animSpeed < 0x1000) {
            animSpeed = 0x1000;
        }

        set_mario_anim_with_accel(m, MARIO_ANIM_WALK_WITH_LIGHT_OBJ, animSpeed);
        play_step_sound(m, 12, 62);
    }

    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

    //throw an object for free, if a card wasn't used
    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED) && m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
        gCardUsedThisFrame = TRUE;
        return set_mario_action(m, ACT_THROWING, 0); //throw a light thing
    }  

    return FALSE;
}

s32 act_riding_shell_ground(struct MarioState *m) {
    s16 startYaw = m->faceAngle[1];




    update_shell_speed(m);
    set_mario_animation(m, m->actionArg == 0 ? MARIO_ANIM_START_RIDING_SHELL : MARIO_ANIM_RIDING_SHELL);

    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, ACT_RIDING_SHELL_FALL, 0);
            break;

        case GROUND_STEP_HIT_WALL:
            mario_stop_riding_object(m);
            play_sound(m->flags & MARIO_METAL_CAP ? SOUND_ACTION_METAL_BONK : SOUND_ACTION_BONK,
                       m->marioObj->header.gfx.cameraToObject);
            m->particleFlags |= PARTICLE_VERTICAL_STAR;
            set_mario_action(m, ACT_BACKWARD_GROUND_KB, 0);
            break;
    }

    tilt_body_ground_shell(m, startYaw);
    if (m->floor->type == SURFACE_BURNING) {
        play_sound(SOUND_MOVING_RIDING_SHELL_LAVA, m->marioObj->header.gfx.cameraToObject);
    } else {
        play_sound(SOUND_MOVING_TERRAIN_RIDING_SHELL + m->terrainSoundAddend,
                   m->marioObj->header.gfx.cameraToObject);
    }

    adjust_sound_for_speed(m);
#if ENABLE_RUMBLE
    reset_rumble_timers_slip();
#endif

    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

    return FALSE;
}

s32 act_crawling(struct MarioState *m) {
    if (should_begin_sliding(m)) {
        return set_mario_action(m, ACT_BEGIN_SLIDING, 0);
    }

    if (m->input & INPUT_FIRST_PERSON) {
        return set_mario_action(m, ACT_STOP_CRAWLING, 0);
    }



    if (m->input & INPUT_IDLE) {
        return set_mario_action(m, ACT_STOP_CRAWLING, 0);
    }

    // if (!(m->input & INPUT_Z_DOWN)) {
    //     return set_mario_action(m, ACT_STOP_CRAWLING, 0);
    // }

    m->intendedMag *= 0.1f;

    update_walking_speed(m);

    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, ACT_FREEFALL, 0);
            break;

        case GROUND_STEP_HIT_WALL:
            if (m->forwardVel > 10.0f) {
                mario_set_forward_vel(m, 10.0f);
            }
            //! Possibly unintended missing break
            FALL_THROUGH;

        case GROUND_STEP_NONE:
            align_with_floor(m);
            break;
    }

    //only stop crouching if none of the four potential crouch buttons are being held
    if (m->input & INPUT_B_DOWN && PlayerHand[0].enum_id == ACTIVE_CARD_GROUND_POUND_CROUCH) {
        s32 animSpeed = (s32)(m->intendedMag * 2.0f * 0x10000);
        set_mario_anim_with_accel(m, MARIO_ANIM_CRAWLING, animSpeed);
        play_step_sound(m, 26, 79);
        return FALSE;
    }
    if (m->input & INPUT_A_DOWN && PlayerHand[1].enum_id == ACTIVE_CARD_GROUND_POUND_CROUCH) {
        s32 animSpeed = (s32)(m->intendedMag * 2.0f * 0x10000);
        set_mario_anim_with_accel(m, MARIO_ANIM_CRAWLING, animSpeed);
        play_step_sound(m, 26, 79);
        return FALSE;
    }
    if (m->input & INPUT_Z_DOWN && PlayerHand[2].enum_id == ACTIVE_CARD_GROUND_POUND_CROUCH) {
        s32 animSpeed = (s32)(m->intendedMag * 2.0f * 0x10000);
        set_mario_anim_with_accel(m, MARIO_ANIM_CRAWLING, animSpeed);
        play_step_sound(m, 26, 79);
        return FALSE;
    }
    if (m->input & INPUT_R_DOWN && PlayerHand[3].enum_id == ACTIVE_CARD_GROUND_POUND_CROUCH) {
        s32 animSpeed = (s32)(m->intendedMag * 2.0f * 0x10000);
        set_mario_anim_with_accel(m, MARIO_ANIM_CRAWLING, animSpeed);
        play_step_sound(m, 26, 79);
        return FALSE;
    }

    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

    return set_mario_action(m, ACT_STOP_CRAWLING, 0);


}

s32 act_burning_ground(struct MarioState *m) {
    //sorry no jumping your ass gets to burn
    m->marioObj->oMarioBurnTimer += 2;
    if (m->marioObj->oMarioBurnTimer > 160) {
        return set_mario_action(m, ACT_WALKING, 0);
    }

    if (m->waterLevel - m->floorHeight > 50.0f) {
        play_sound(SOUND_GENERAL_FLAME_OUT, m->marioObj->header.gfx.cameraToObject);
        return set_mario_action(m, ACT_WALKING, 0);
    }

    if (m->forwardVel < 8.0f) {
        m->forwardVel = 8.0f;
    }
    if (m->forwardVel > 48.0f) {
        m->forwardVel = 48.0f;
    }

    m->forwardVel = approach_f32(m->forwardVel, 32.0f, 4.0f, 1.0f);

    if (m->input & INPUT_NONZERO_ANALOG) {
        m->faceAngle[1] = approach_angle(m->faceAngle[1], m->intendedYaw, 0x600);
    }

    apply_slope_accel(m);

    if (perform_ground_step(m) == GROUND_STEP_LEFT_GROUND) {
        set_mario_action(m, ACT_BURNING_FALL, 0);
    }

    set_mario_anim_with_accel(m, MARIO_ANIM_RUNNING, (s32)(m->forwardVel / 2.0f * 0x10000));
    play_step_sound(m, 9, 45);

    m->particleFlags |= PARTICLE_FIRE;
    play_sound(SOUND_MOVING_LAVA_BURN, m->marioObj->header.gfx.cameraToObject);

    m->health -= 10;
    if (m->health < 0x100) {
        set_mario_action(m, ACT_STANDING_DEATH, 0);
    }

    m->marioBodyState->eyeState = MARIO_EYES_DEAD;
#if ENABLE_RUMBLE
    reset_rumble_timers_slip();
#endif
    return FALSE;
}

void tilt_body_butt_slide(struct MarioState *m) {
    s16 intendedDYaw = m->intendedYaw - m->faceAngle[1];
    f32 mag = DEGREES(30) * m->intendedMag / 32.0f;
    m->marioBodyState->torsoAngle[0] = (s32)(mag * coss(intendedDYaw));
    m->marioBodyState->torsoAngle[2] = (s32)(-(mag * sins(intendedDYaw)));
}

void common_slide_action(struct MarioState *m, u32 endAction, u32 airAction, s32 animation) {
    play_sound(SOUND_MOVING_TERRAIN_SLIDE + m->terrainSoundAddend, m->marioObj->header.gfx.cameraToObject);

#if ENABLE_RUMBLE
    reset_rumble_timers_slip();
#endif

    adjust_sound_for_speed(m);

    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, airAction, 0);
            if (m->forwardVel < -50.0f || 50.0f < m->forwardVel) {
                play_sound(SOUND_MARIO_HOOHOO, m->marioObj->header.gfx.cameraToObject);
            }
            break;

        case GROUND_STEP_NONE:
            set_mario_animation(m, animation);
            align_with_floor(m);
            m->particleFlags |= PARTICLE_DUST;
            break;

        case GROUND_STEP_HIT_WALL:
            if (!mario_floor_is_slippery(m)) {
                if (m->forwardVel > 16.0f) {
                    m->particleFlags |= PARTICLE_VERTICAL_STAR;
                }
                slide_bonk(m, ACT_GROUND_BONK, endAction);
            } else if (m->wall != NULL) {
                s16 wallAngle = m->wallYaw;
                f32 slideSpeed = sqrtf(sqr(m->slideVelX) + sqr(m->slideVelZ)) * 0.9f;

                if (slideSpeed < 4.0f) {
                    slideSpeed = 4.0f;
                }

                m->slideYaw = wallAngle - (s16)(m->slideYaw - wallAngle) + 0x8000;

                m->vel[0] = m->slideVelX = slideSpeed * sins(m->slideYaw);
                m->vel[2] = m->slideVelZ = slideSpeed * coss(m->slideYaw);
            }

            align_with_floor(m);
            break;
    }
}

s32 common_slide_action_with_jump(struct MarioState *m, u32 stopAction, u32 jumpAction, u32 airAction,
                                  s32 animation) {
#ifdef SLOPE_BUFFER
    if (m->input & INPUT_A_PRESSED) {
        m->actionState = 1;
    } else if (!(m->input & INPUT_A_DOWN)) {
        m->actionState = 0;
    }
    if (m->actionTimer == 5) {
        if (m->actionState == 1) {
            return set_jumping_action(m, jumpAction, 0);
        }
    } else {
        m->actionTimer++;
    }
#else
    if (m->actionTimer == 5) {
        if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
            return check_common_action_exits_with_cards(m);
        }
    } else {
        m->actionTimer++;
    }
#endif

    if (update_sliding(m, 4.0f)) {
        return set_mario_action(m, stopAction, 0);
    }

    common_slide_action(m, stopAction, airAction, animation);
    return FALSE;
}

s32 act_butt_slide(struct MarioState *m) {
    s32 cancel = common_slide_action_with_jump(m, ACT_BUTT_SLIDE_STOP, ACT_JUMP, ACT_BUTT_SLIDE_AIR,
                                               MARIO_ANIM_SLIDE);
    tilt_body_butt_slide(m);
    return cancel;
}

s32 act_hold_butt_slide(struct MarioState *m) {
    if (m->marioObj->oInteractStatus & INT_STATUS_MARIO_DROP_OBJECT) {
        return drop_and_set_mario_action(m, ACT_BUTT_SLIDE, 0);
    }

    s32 cancel = common_slide_action_with_jump(m, ACT_HOLD_BUTT_SLIDE_STOP, ACT_HOLD_JUMP, ACT_HOLD_BUTT_SLIDE_AIR,
                                               MARIO_ANIM_SLIDING_ON_BOTTOM_WITH_LIGHT_OBJ);
    tilt_body_butt_slide(m);
    return cancel;
}

s32 act_crouch_slide(struct MarioState *m) {
    if (m->input & INPUT_ABOVE_SLIDE) {
        return set_mario_action(m, ACT_BUTT_SLIDE, 0);
    }

    if (m->actionTimer < 30) {
        m->actionTimer++;
        if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
            return check_common_action_exits_with_cards(m);
        }
    }


    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

    if (m->input & INPUT_FIRST_PERSON) {
        return set_mario_action(m, ACT_BRAKING, 0);
    }

    return common_slide_action_with_jump(m, ACT_CROUCHING, ACT_JUMP, ACT_FREEFALL,
                                         MARIO_ANIM_START_CROUCHING);
}

s32 act_slide_kick_slide(struct MarioState *m) {


    set_mario_animation(m, MARIO_ANIM_SLIDE_KICK);
    if (is_anim_at_end(m) && m->forwardVel < 1.0f) {
        return set_mario_action(m, ACT_SLIDE_KICK_SLIDE_STOP, 0);
    }

    update_sliding(m, 1.0f);
    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, ACT_FREEFALL, 2);
            break;

        case GROUND_STEP_HIT_WALL:
            mario_bonk_reflection(m, TRUE);
            m->particleFlags |= PARTICLE_VERTICAL_STAR;
            set_mario_action(m, ACT_BACKWARD_GROUND_KB, 0);
            break;
    }

    play_sound(SOUND_MOVING_TERRAIN_SLIDE + m->terrainSoundAddend, m->marioObj->header.gfx.cameraToObject);
    m->particleFlags |= PARTICLE_DUST;

    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

    return FALSE;
}

s32 act_ground_galaxy_spin(struct MarioState *m) {
    s16 startTwirlYaw = m->twirlYaw;
    s16 yawVelTarget;

    m->particleFlags |= PARTICLE_SPARKLES;

    play_mario_sound(m, SOUND_ACTION_THROW, SOUND_MARIO_WAH2);


    yawVelTarget = (0xFFFF/5);

    m->angleVel[1] = approach_s32_symmetric(m->angleVel[1], yawVelTarget, 0x2000);
    m->twirlYaw += m->angleVel[1];

    if (++(m->actionTimer) == 4) {
        play_sound(SOUND_ACTION_TWIRL, m->marioObj->header.gfx.cameraToObject);
        m->forwardVel *= 0.8f;
    }



    if (m->actionTimer == 7) {
        mario_throw_held_object(m);
    }

    if (mario_check_object_grab(m)) {
        mario_grab_used_object(m);
        m->marioBodyState->grabPos = GRAB_POS_LIGHT_OBJ;
        return TRUE;
    }
    

    set_mario_animation(m, m->actionArg == 0 ? MARIO_ANIM_START_TWIRL : MARIO_ANIM_TWIRL);
    if (is_anim_past_end(m)) {
        m->actionArg = 1;
    }

    //ten frames of spinning
    if(m->actionTimer == 10) {
        set_mario_action(m, ACT_WALKING, 0);
        m->angleVel[1] = 0;
    }


    update_sliding(m, 1.0f);
    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, ACT_FREEFALL, 2);
            // m->angleVel[1] = 0;
            break;

        case GROUND_STEP_HIT_WALL:
            mario_bonk_reflection(m, TRUE);
            m->particleFlags |= PARTICLE_VERTICAL_STAR;
            // set_mario_action(m, ACT_BACKWARD_GROUND_KB, 0);
            break;
    }

    m->particleFlags |= PARTICLE_DUST | PARTICLE_SPARKLES;
    m->marioObj->header.gfx.angle[1] += m->twirlYaw;
    return FALSE;
}

s32 act_ground_yoshi_tongue(struct MarioState *m) {

    m->particleFlags |= PARTICLE_DUST;
    update_decelerating_speed(m);
    

    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
        set_mario_action(m, ACT_AIR_YOSHI_TONGUE, m->actionTimer);
            break;

        case GROUND_STEP_HIT_WALL: 
            mario_set_forward_vel(m, 0.0f);
            break;
    }

    if (is_anim_at_end(m) && (m->actionTimer > 3)) {
        if (m->health < 0x100) {
            set_mario_action(m, ACT_STANDING_DEATH, 0);
        } else {
            set_mario_action(m, ACT_IDLE, 0);
        }
    }

    set_mario_animation(m, MARIO_ANIM_YOSHI_TONGUE_GROUND); //(yoshi tongue animation)

    if(m->actionArg != 0) {
        //actionArg was passed in with a frame to start on
        m->marioObj->header.gfx.animInfo.animFrame = m->actionArg;
        m->actionTimer = m->actionArg;
        m->actionArg = 0;
    }
    
    if(m->actionTimer > 30) {
        //failsafe to prevent softlocks?
        set_mario_action(m, ACT_IDLE, 0);
    }

    m->actionTimer++;

    return FALSE;
}


s32 stomach_slide_action(struct MarioState *m, u32 stopAction, u32 airAction, s32 animation) {


    if (update_sliding(m, 4.0f)) {
        return set_mario_action(m, stopAction, 0);
    }

    if (m->actionTimer == 5) {
        if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
            return check_common_action_exits_with_cards(m);
        }
    } else {
        m->actionTimer++;
    }

    common_slide_action(m, stopAction, airAction, animation);
    return FALSE;
}




s32 act_stomach_slide(struct MarioState *m) {
    return stomach_slide_action(m, ACT_STOMACH_SLIDE_STOP, ACT_FREEFALL, MARIO_ANIM_SLIDE_DIVE);
}

s32 act_hold_stomach_slide(struct MarioState *m) {
    if (m->marioObj->oInteractStatus & INT_STATUS_MARIO_DROP_OBJECT) {
        return drop_and_set_mario_action(m, ACT_STOMACH_SLIDE, 0);
    }

    return stomach_slide_action(m, ACT_DIVE_PICKING_UP, ACT_HOLD_FREEFALL, MARIO_ANIM_SLIDE_DIVE);
}

s32 act_dive_slide(struct MarioState *m) {
    if (!(m->input & INPUT_ABOVE_SLIDE) && (m->input & (INPUT_ABRZ_PRESSED))) {
        return check_common_action_exits_with_cards(m);
    }

    play_mario_landing_sound_once(m, SOUND_ACTION_TERRAIN_BODY_HIT_GROUND);

    //! If the dive slide ends on the same frame that we pick up on object,
    // Mario will not be in the dive slide action for the call to
    // mario_check_object_grab, and so will end up in the regular picking action,
    // rather than the picking up after dive action.

    if (update_sliding(m, 8.0f) && is_anim_at_end(m)) {
        mario_set_forward_vel(m, 0.0f);
        set_mario_action(m, ACT_STOMACH_SLIDE_STOP, 0);
    }

    if (mario_check_object_grab(m)) {
        mario_grab_used_object(m);
        m->marioBodyState->grabPos = GRAB_POS_LIGHT_OBJ;
        return TRUE;
    }

    common_slide_action(m, ACT_STOMACH_SLIDE_STOP, ACT_FREEFALL, MARIO_ANIM_DIVE);
    return FALSE;
}

s32 common_ground_knockback_action(struct MarioState *m, s32 animation, s32 checkFrame, s32 playLandingSound, s32 actionArg) {
    if (playLandingSound) {
        play_mario_heavy_landing_sound_once(m, SOUND_ACTION_TERRAIN_BODY_HIT_GROUND);
    }

    if (actionArg > 0) {
        play_sound_if_no_flag(m, SOUND_MARIO_ATTACKED, MARIO_MARIO_SOUND_PLAYED);
    } else {
        play_sound_if_no_flag(m, SOUND_MARIO_OOOF2, MARIO_MARIO_SOUND_PLAYED);
    }

    if (m->forwardVel > 32.0f) {
        m->forwardVel = 32.0f;
    }
    if (m->forwardVel < -32.0f) {
        m->forwardVel = -32.0f;
    }

    s32 animFrame = set_mario_animation(m, animation);
    if (animFrame < checkFrame) {
        apply_landing_accel(m, 0.9f);
    } else if (m->forwardVel >= 0.0f) {
        mario_set_forward_vel(m, 0.1f);
    } else {
        mario_set_forward_vel(m, -0.1f);
    }

    if (perform_ground_step(m) == GROUND_STEP_LEFT_GROUND) {
        if (m->forwardVel >= 0.0f) {
            set_mario_action(m, ACT_FORWARD_AIR_KB, actionArg);
        } else {
            set_mario_action(m, ACT_BACKWARD_AIR_KB, actionArg);
        }
    } else if (is_anim_at_end(m)) {
        if (m->health < 0x100) {
            set_mario_action(m, ACT_STANDING_DEATH, 0);
        } else {
            if (actionArg > 0) {
                m->invincTimer = 30;
            }
            set_mario_action(m, ACT_IDLE, 0);
        }
    }

    return animFrame;
}

s32 act_hard_backward_ground_kb(struct MarioState *m) {
    s32 animFrame =
        common_ground_knockback_action(m, MARIO_ANIM_FALL_OVER_BACKWARDS, 43, TRUE, m->actionArg);
    if (animFrame == 43 && m->health < 0x100) {
        set_mario_action(m, ACT_DEATH_ON_BACK, 0);
    }

    if (animFrame == 54 && m->prevAction == ACT_SPECIAL_DEATH_EXIT) {
        play_sound(SOUND_MARIO_MAMA_MIA, m->marioObj->header.gfx.cameraToObject);
    }

    if (animFrame == 69) {
        play_mario_landing_sound_once(m, SOUND_ACTION_TERRAIN_LANDING);
    }

    return FALSE;
}

s32 act_hard_forward_ground_kb(struct MarioState *m) {
    s32 animFrame =
        common_ground_knockback_action(m, MARIO_ANIM_LAND_ON_STOMACH, 21, TRUE, m->actionArg);
    if (animFrame == 23 && m->health < 0x100) {
        set_mario_action(m, ACT_DEATH_ON_STOMACH, 0);
    }

    return FALSE;
}

s32 act_backward_ground_kb(struct MarioState *m) {
    common_ground_knockback_action(m, MARIO_ANIM_BACKWARD_KB, 22, TRUE, m->actionArg);
    return FALSE;
}

s32 act_forward_ground_kb(struct MarioState *m) {
    common_ground_knockback_action(m, MARIO_ANIM_FORWARD_KB, 20, TRUE, m->actionArg);
    return FALSE;
}

s32 act_soft_backward_ground_kb(struct MarioState *m) {
    common_ground_knockback_action(m, MARIO_ANIM_SOFT_BACK_KB, 100, FALSE, m->actionArg);
    return FALSE;
}

s32 act_soft_forward_ground_kb(struct MarioState *m) {
    common_ground_knockback_action(m, MARIO_ANIM_SOFT_FRONT_KB, 100, FALSE, m->actionArg);
    return FALSE;
}

s32 act_ground_bonk(struct MarioState *m) {
    s32 animFrame =
        common_ground_knockback_action(m, MARIO_ANIM_GROUND_BONK, 32, TRUE, m->actionArg);
    if (animFrame == 32) {
        play_mario_landing_sound(m, SOUND_ACTION_TERRAIN_LANDING);
    }
    return FALSE;
}

s32 act_death_exit_land(struct MarioState *m) {
    s32 animFrame;

    apply_landing_accel(m, 0.9f);
    play_mario_heavy_landing_sound_once(m, SOUND_ACTION_TERRAIN_BODY_HIT_GROUND);

    animFrame = set_mario_animation(m, MARIO_ANIM_FALL_OVER_BACKWARDS);

    if (animFrame == 54) {
        play_sound(SOUND_MARIO_MAMA_MIA, m->marioObj->header.gfx.cameraToObject);
    }
    if (animFrame == 68) {
        play_mario_landing_sound(m, SOUND_ACTION_TERRAIN_LANDING);
    }

    if (is_anim_at_end(m)) {
        set_mario_action(m, ACT_IDLE, 0);
    }

    return FALSE;
}

u32 common_landing_action(struct MarioState *m, s16 animation, u32 airAction) {
    u32 stepResult;

    if (m->input & INPUT_NONZERO_ANALOG) {
        apply_landing_accel(m, 0.98f);
    } else if (m->forwardVel >= 16.0f) {
        apply_slope_decel(m, 2.0f);
    } else {
        m->vel[1] = 0.0f;
    }

    stepResult = perform_ground_step(m);
    switch (stepResult) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, airAction, 0);
            break;

        case GROUND_STEP_HIT_WALL:
            set_mario_animation(m, MARIO_ANIM_PUSHING);
            break;
    }

    if (m->forwardVel > 16.0f) {
        m->particleFlags |= PARTICLE_DUST;
    }

    set_mario_animation(m, animation);
    play_mario_landing_sound_once(m, SOUND_ACTION_TERRAIN_LANDING);

    if (m->floor->type >= SURFACE_SHALLOW_QUICKSAND && m->floor->type <= SURFACE_MOVING_QUICKSAND) {
        m->quicksandDepth += (4 - m->actionTimer) * 3.5f - 0.5f;
    }

    return stepResult;
}

s32 common_landing_cancels(struct MarioState *m, struct LandingAction *landingAction, s32 (*setAPressAction)(struct MarioState *m, u32 action, u32 actionArg)) {
    //! Everything here, including floor steepness, is checked before checking
    // if Mario is actually on the floor. This leads to e.g. remote sliding.

    if (m->floor->normal.y < COS73) {
        return mario_push_off_steep_floor(m, landingAction->verySteepAction, 0);
    }

    m->doubleJumpTimer = landingAction->doubleJumpTimer;

    if (should_begin_sliding(m)) {
        return set_mario_action(m, landingAction->slideAction, 0);
    }

    if (m->input & INPUT_FIRST_PERSON) {
        return set_mario_action(m, landingAction->endAction, 0);
    }

    if (++m->actionTimer >= landingAction->numFrames) {
        return set_mario_action(m, landingAction->endAction, 0);
    }

    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

    if (m->input & INPUT_OFF_FLOOR) {
        return set_mario_action(m, landingAction->offFloorAction, 0);
    }

    return FALSE;
}

s32 act_jump_land(struct MarioState *m) {
    if (common_landing_cancels(m, &sJumpLandAction, set_jumping_action)) {
        return TRUE;
    }

    common_landing_action(m, MARIO_ANIM_LAND_FROM_SINGLE_JUMP, ACT_FREEFALL);
    return FALSE;
}

s32 act_freefall_land(struct MarioState *m) {
    if (common_landing_cancels(m, &sFreefallLandAction, set_jumping_action)) {
        return TRUE;
    }

    common_landing_action(m, MARIO_ANIM_GENERAL_LAND, ACT_FREEFALL);
    return FALSE;
}

s32 act_side_flip_land(struct MarioState *m) {
    if (common_landing_cancels(m, &sSideFlipLandAction, set_jumping_action)) {
        return TRUE;
    }

    if (common_landing_action(m, MARIO_ANIM_SLIDEFLIP_LAND, ACT_FREEFALL) != GROUND_STEP_HIT_WALL) {
        m->marioObj->header.gfx.angle[1] += 0x8000;
    }
    return FALSE;
}

s32 act_hold_jump_land(struct MarioState *m) {
    if (m->marioObj->oInteractStatus & INT_STATUS_MARIO_DROP_OBJECT) {
        return drop_and_set_mario_action(m, ACT_JUMP_LAND_STOP, 0);
    }

    if (common_landing_cancels(m, &sHoldJumpLandAction, set_jumping_action)) {
        return TRUE;
    }

    common_landing_action(m, MARIO_ANIM_JUMP_LAND_WITH_LIGHT_OBJ, ACT_HOLD_FREEFALL);
    return FALSE;
}

s32 act_hold_freefall_land(struct MarioState *m) {
    if (m->marioObj->oInteractStatus & INT_STATUS_MARIO_DROP_OBJECT) {
        return drop_and_set_mario_action(m, ACT_FREEFALL_LAND_STOP, 0);
    }

    if (common_landing_cancels(m, &sHoldFreefallLandAction, set_jumping_action)) {
        return TRUE;
    }

    common_landing_action(m, MARIO_ANIM_FALL_LAND_WITH_LIGHT_OBJ, ACT_HOLD_FREEFALL);
    return FALSE;
}

s32 act_long_jump_land(struct MarioState *m) {
#if defined (VERSION_SH) || defined(DISABLE_BLJ)
    // BLJ (Backwards Long Jump) speed build up fix, crushing SimpleFlips's dreams since July 1997
    if (m->forwardVel < 0.0f) {
        m->forwardVel = 0.0f;
    }
#endif

    // if (!(m->input & INPUT_Z_DOWN)) {
    //     m->input &= ~INPUT_A_PRESSED;
    // }

    if (common_landing_cancels(m, &sLongJumpLandAction, set_jumping_action)) {
        return TRUE;
    }

    if (!(m->input & INPUT_NONZERO_ANALOG)) {
        play_sound_if_no_flag(m, SOUND_MARIO_UH_LONG_JUMP_LAND, MARIO_MARIO_SOUND_PLAYED);
    }

    common_landing_action(m,
                          !m->marioObj->oMarioLongJumpIsSlow ? MARIO_ANIM_CROUCH_FROM_FAST_LONGJUMP
                                                             : MARIO_ANIM_CROUCH_FROM_SLOW_LONGJUMP,
                          ACT_FREEFALL);
    return FALSE;
}

s32 act_double_jump_land(struct MarioState *m) {
    if (common_landing_cancels(m, &sDoubleJumpLandAction, set_triple_jump_action)) {
        return TRUE;
    }
    common_landing_action(m, MARIO_ANIM_LAND_FROM_DOUBLE_JUMP, ACT_FREEFALL);
    return FALSE;
}

s32 act_triple_jump_land(struct MarioState *m) {
    // m->input &= ~INPUT_A_PRESSED;

    if (common_landing_cancels(m, &sTripleJumpLandAction, set_jumping_action)) {
        return TRUE;
    }

    if (!(m->input & INPUT_NONZERO_ANALOG)) {
        play_sound_if_no_flag(m, SOUND_MARIO_HAHA, MARIO_MARIO_SOUND_PLAYED);
    }

    common_landing_action(m, MARIO_ANIM_TRIPLE_JUMP_LAND, ACT_FREEFALL);
    return FALSE;
}

s32 act_backflip_land(struct MarioState *m) {
    // if (!(m->input & INPUT_Z_DOWN)) {
    //     m->input &= ~INPUT_A_PRESSED;
    // }

    if (common_landing_cancels(m, &sBackflipLandAction, set_jumping_action)) {
        return TRUE;
    }

    if (!(m->input & INPUT_NONZERO_ANALOG)) {
        play_sound_if_no_flag(m, SOUND_MARIO_HAHA, MARIO_MARIO_SOUND_PLAYED);
    }

    common_landing_action(m, MARIO_ANIM_TRIPLE_JUMP_LAND, ACT_FREEFALL);
    return FALSE;
}

s32 quicksand_jump_land_action(struct MarioState *m, s32 animation1, s32 animation2, u32 endAction,
                               u32 airAction) {
    if (m->actionTimer++ < 6) {
        m->quicksandDepth -= (7 - m->actionTimer) * 0.8f;
        if (m->quicksandDepth < 1.0f) {
            m->quicksandDepth = 1.1f;
        }

        play_mario_jump_sound(m);
        set_mario_animation(m, animation1);
    } else {
        if (m->actionTimer >= 13) {
            return set_mario_action(m, endAction, 0);
        }

        set_mario_animation(m, animation2);
    }

    apply_landing_accel(m, 0.95f);
    if (perform_ground_step(m) == GROUND_STEP_LEFT_GROUND) {
        set_mario_action(m, airAction, 0);
    }

    return FALSE;
}

s32 act_quicksand_jump_land(struct MarioState *m) {
    return quicksand_jump_land_action(m, MARIO_ANIM_SINGLE_JUMP,
                                         MARIO_ANIM_LAND_FROM_SINGLE_JUMP,
                                         ACT_JUMP_LAND_STOP,
                                         ACT_FREEFALL);
}

s32 act_hold_quicksand_jump_land(struct MarioState *m) {
    return quicksand_jump_land_action(m, MARIO_ANIM_JUMP_WITH_LIGHT_OBJ,
                                         MARIO_ANIM_JUMP_LAND_WITH_LIGHT_OBJ,
                                         ACT_HOLD_JUMP_LAND_STOP,
                                         ACT_HOLD_FREEFALL);
}

s32 act_superjump_crouch(struct MarioState *m){

    if (should_begin_sliding(m)) {
        return set_mario_action(m, ACT_STOP_CROUCHING, 0);
    }

    if (m->input & INPUT_FIRST_PERSON) {
        return set_mario_action(m, ACT_STOP_CROUCHING, 0);
    }



    /*if (m->input & INPUT_IDLE) {
        return set_mario_action(m, ACT_STOP_CROUCHING, 0);
    }*/

    // if (!(m->input & INPUT_Z_DOWN)) {
    //     return set_mario_action(m, ACT_STOP_CRAWLING, 0);
    // }

    mario_set_forward_vel(m, 0.0f);


    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, ACT_FREEFALL, 0);
            break;

        case GROUND_STEP_HIT_WALL:
            if (m->forwardVel > 10.0f) {
                mario_set_forward_vel(m, 10.0f);
            }
            //! Possibly unintended missing break
            FALL_THROUGH;

        case GROUND_STEP_NONE:
            align_with_floor(m);
            break;
    }

    if (m->actionState == 0) {
        if (m->actionTimer % 6 == 0) {
            m->flags |= MARIO_METAL_SHOCK;
        }
    } else {
        if (m->actionTimer % 3 == 0) {
            m->flags |= MARIO_METAL_SHOCK;
        }
    }

    if (m->actionTimer > 60) {
        m->actionState = 1;
    }

    //only stop crouching if none of the four potential crouch buttons are being held
    if (m->input & INPUT_B_DOWN && PlayerHand[0].enum_id == ACTIVE_CARD_SUPERJUMP) {
        set_mario_animation(m, MARIO_ANIM_CROUCHING);
        m->actionTimer++;
        return FALSE;
    }
    if (m->input & INPUT_A_DOWN && PlayerHand[1].enum_id == ACTIVE_CARD_SUPERJUMP) {
        set_mario_animation(m, MARIO_ANIM_CROUCHING);
        m->actionTimer++;
        return FALSE;
    }
    if (m->input & INPUT_Z_DOWN && PlayerHand[2].enum_id == ACTIVE_CARD_SUPERJUMP) {
        set_mario_animation(m, MARIO_ANIM_CROUCHING);
        m->actionTimer++;
        return FALSE;
    }
    if (m->input & INPUT_R_DOWN && PlayerHand[3].enum_id == ACTIVE_CARD_SUPERJUMP) {
        set_mario_animation(m, MARIO_ANIM_CROUCHING);
        m->actionTimer++;
        return FALSE;
    }

    

    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

    if (m->actionState == 1) {
        m->actionTimer = 60;
    }

    return set_mario_action(m, ACT_SUPERJUMP, m->actionTimer);
}

s32 act_shoulder_bash(struct MarioState *m){

   if (m->actionArg != 0) {
        m->actionTimer = m->actionArg;
   } if (m->actionTimer == 0 && m->actionArg == 0){
        play_sound(SOUND_MARIO_YAHOO_WAHA_YIPPEE, m->marioObj->header.gfx.cameraToObject);
        play_sound(SOUND_OBJ_POUNDING_CANNON, m->marioObj->header.gfx.cameraToObject);
    }

    if (should_begin_sliding(m)) {
        return set_mario_action(m, ACT_BEGIN_SLIDING, 0);
    }

    mario_set_forward_vel(m, 64.0f);
    m->faceAngle[1] = m->intendedYaw - approach_s32((s16)(m->intendedYaw - m->faceAngle[1]), 0, 0x200, 0x200);
    tilt_body_running(m);
    m->particleFlags |= PARTICLE_DUST;
    apply_slope_accel(m);

    switch (perform_ground_step(m)) {
        case GROUND_STEP_LEFT_GROUND:
            set_mario_action(m, ACT_SHOULDER_BASH_AIR, m->actionTimer);
            break;

        case GROUND_STEP_HIT_WALL:
            if (m->wall != NULL && m->wall->object != NULL && m->wall->object->behavior == segmented_to_virtual(bhvBreakableBox)){
                m->particleFlags |= PARTICLE_VERTICAL_STAR;
            } else {
                mario_bonk_reflection(m, TRUE);
                set_mario_action(m, ACT_BACKWARD_GROUND_KB, 0);
            }
            break;

        case GROUND_STEP_NONE:
            align_with_floor(m);
            break;
    }


    m->actionTimer++;

    if (!gCardUsedThisFrame && (m->input & INPUT_ABRZ_PRESSED)) {
        return check_common_action_exits_with_cards(m);
    }

     if (m->input & INPUT_B_DOWN && PlayerHand[0].enum_id == ACTIVE_CARD_SHOULDER_BASH) {
        set_mario_animation(m, MARIO_ANIM_SHOULDER_BASH);
        play_step_sound(m, 3, 6);
        return FALSE;
    }
    if (m->input & INPUT_A_DOWN && PlayerHand[1].enum_id == ACTIVE_CARD_SHOULDER_BASH) {
        set_mario_animation(m, MARIO_ANIM_SHOULDER_BASH);
        play_step_sound(m, 3, 6);
        return FALSE;
    }
    if (m->input & INPUT_Z_DOWN && PlayerHand[2].enum_id == ACTIVE_CARD_SHOULDER_BASH) {
        set_mario_animation(m, MARIO_ANIM_SHOULDER_BASH);
        play_step_sound(m, 3, 6);
        return FALSE;
    }
    if (m->input & INPUT_R_DOWN && PlayerHand[3].enum_id == ACTIVE_CARD_SHOULDER_BASH) {
        set_mario_animation(m, MARIO_ANIM_SHOULDER_BASH);
        play_step_sound(m, 3, 6);
        return FALSE;
    }
    //if you're not holding down a button, back to walking for you, buddy
    return set_mario_action(m, ACT_WALKING, 0);
    // if (m->actionTimer > 30) {
    //     return set_mario_action(m, ACT_WALKING, 0);
    // } else {
    //     return FALSE;
    // }
}

s32 check_common_moving_cancels(struct MarioState *m) {
    if (m->pos[1] < m->waterLevel - 100) {
        m->flags |= MARIO_SUBMERGED; //set the submerged flag
    }

    //only plunge (drown and be reset to dry land) if not metal cap
    if(m->flags & MARIO_SUBMERGED && !(m->flags & MARIO_METAL_CAP)) {
        return set_water_plunge_action(m);
    }

    if (m->input & INPUT_SQUISHED) {
        return drop_and_set_mario_action(m, ACT_SQUISHED, 0);
    }

    if (!(m->action & ACT_FLAG_INVULNERABLE)) {
        if (m->health < 0x100) {
            return drop_and_set_mario_action(m, ACT_STANDING_DEATH, 0);
        }
    }

    return FALSE;
}

s32 mario_execute_moving_action(struct MarioState *m) {
    s32 cancel = FALSE;

    if (check_common_moving_cancels(m)) {
        return TRUE;
    }

    if (mario_update_quicksand(m, 0.25f)) {
        return TRUE;
    }

    /* clang-format off */
    switch (m->action) {
        case ACT_WALKING:                  cancel = act_walking(m);                  break;
        case ACT_CHARGE_BLJ:               cancel = act_charge_blj(m);               break;
        case ACT_HOLD_WALKING:             cancel = act_hold_walking(m);             break;
        case ACT_HOLD_HEAVY_WALKING:       cancel = act_hold_heavy_walking(m);       break;
        case ACT_TURNING_AROUND:           cancel = act_turning_around(m);           break;
        case ACT_FINISH_TURNING_AROUND:    cancel = act_finish_turning_around(m);    break;
        case ACT_BRAKING:                  cancel = act_braking(m);                  break;
        case ACT_RIDING_SHELL_GROUND:      cancel = act_riding_shell_ground(m);      break;
        case ACT_CRAWLING:                 cancel = act_crawling(m);                 break;
        case ACT_BURNING_GROUND:           cancel = act_burning_ground(m);           break;
        case ACT_DECELERATING:             cancel = act_decelerating(m);             break;
        case ACT_HOLD_DECELERATING:        cancel = act_hold_decelerating(m);        break;
        case ACT_BUTT_SLIDE:               cancel = act_butt_slide(m);               break;
        case ACT_STOMACH_SLIDE:            cancel = act_stomach_slide(m);            break;
        case ACT_HOLD_BUTT_SLIDE:          cancel = act_hold_butt_slide(m);          break;
        case ACT_HOLD_STOMACH_SLIDE:       cancel = act_hold_stomach_slide(m);       break;
        case ACT_DIVE_SLIDE:               cancel = act_dive_slide(m);               break;
        case ACT_MOVE_PUNCHING:            cancel = act_move_punching(m);            break;
        case ACT_GROUND_GALAXY_SPIN:       cancel = act_ground_galaxy_spin(m);       break;
        case ACT_GROUND_YOSHI_TONGUE:      cancel = act_ground_yoshi_tongue(m);      break;
        case ACT_CROUCH_SLIDE:             cancel = act_crouch_slide(m);             break;
        case ACT_SLIDE_KICK_SLIDE:         cancel = act_slide_kick_slide(m);         break;
        case ACT_HARD_BACKWARD_GROUND_KB:  cancel = act_hard_backward_ground_kb(m);  break;
        case ACT_HARD_FORWARD_GROUND_KB:   cancel = act_hard_forward_ground_kb(m);   break;
        case ACT_BACKWARD_GROUND_KB:       cancel = act_backward_ground_kb(m);       break;
        case ACT_FORWARD_GROUND_KB:        cancel = act_forward_ground_kb(m);        break;
        case ACT_SOFT_BACKWARD_GROUND_KB:  cancel = act_soft_backward_ground_kb(m);  break;
        case ACT_SOFT_FORWARD_GROUND_KB:   cancel = act_soft_forward_ground_kb(m);   break;
        case ACT_GROUND_BONK:              cancel = act_ground_bonk(m);              break;
        case ACT_DEATH_EXIT_LAND:          cancel = act_death_exit_land(m);          break;
        case ACT_JUMP_LAND:                cancel = act_jump_land(m);                break;
        case ACT_FREEFALL_LAND:            cancel = act_freefall_land(m);            break;
        case ACT_DOUBLE_JUMP_LAND:         cancel = act_double_jump_land(m);         break;
        case ACT_SIDE_FLIP_LAND:           cancel = act_side_flip_land(m);           break;
        case ACT_HOLD_JUMP_LAND:           cancel = act_hold_jump_land(m);           break;
        case ACT_HOLD_FREEFALL_LAND:       cancel = act_hold_freefall_land(m);       break;
        case ACT_TRIPLE_JUMP_LAND:         cancel = act_triple_jump_land(m);         break;
        case ACT_BACKFLIP_LAND:            cancel = act_backflip_land(m);            break;
        case ACT_QUICKSAND_JUMP_LAND:      cancel = act_quicksand_jump_land(m);      break;
        case ACT_HOLD_QUICKSAND_JUMP_LAND: cancel = act_hold_quicksand_jump_land(m); break;
        case ACT_LONG_JUMP_LAND:           cancel = act_long_jump_land(m);           break;
        case ACT_SUPERJUMP_CROUCH:         cancel = act_superjump_crouch(m);         break;
        case ACT_SHOULDER_BASH:            cancel = act_shoulder_bash(m);            break;
    }
    /* clang-format on */

    if (!cancel && (m->input & INPUT_IN_WATER)) {
        m->particleFlags |= PARTICLE_WAVE_TRAIL;
        m->particleFlags &= ~PARTICLE_DUST;
    }

    //sticky glue trail
    if(check_for_passive(PASSIVE_GLUE_MAN)) {
        m->particleFlags &= ~PARTICLE_DUST;
    }

    return cancel;
}
