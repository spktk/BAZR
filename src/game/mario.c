#include <PR/ultratypes.h>

#include "sm64.h"
#include "area.h"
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
#include "mario_actions_cutscene.h"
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

#include "actors/cstm_default.h"
#include "actors/cstm_peach.h"
#include "actors/cstm_bowser.h"
#include "actors/cstm_luigi.h"
#include "actors/cstm_chaos.h"
#include "actors/cstm_gold.h"
#include "actors/cstm_may.h"
#include "actors/cstm_skeleton.h"
#include "actors/cstm_simple.h"
#include "actors/cstm_tas.h"
#include "actors/cstm_pizza.h"
#include "actors/cstm_panen.h"
#include "actors/cstm_demon.h"
#include "actors/cstm_baby.h"
#include "actors/cstm_t60.h"
#include "actors/cstm_toad.h"
#include "actors/cstm_toadette.h"
#include "actors/cstm_sonic.h"
#include "actors/cstm_yoshi.h"
#include "actors/cstm_glass.h"
#include "actors/cstm_dizzy.h"
#include "actors/cstm_wario.h"
#include "actors/cstm_bomb.h"
#include "actors/cstm_iron.h"

#include "card_system.h"
#include "event.h"

enum MarioCostume gLoadedCostume = COSTUME_DEFAULT;

#define COSTUME_STRUCT_ENTRY(costume, marioGeo) { \
    .yay0Start = GLUE2(_ ## costume, _yay0SegmentRomStart), \
    .yay0End = GLUE2(_ ## costume, _yay0SegmentRomEnd), \
    .geoStart = GLUE2(_ ## costume, _geoSegmentRomStart), \
    .geoEnd = GLUE2(_ ## costume, _geoSegmentRomEnd), \
    .marioModelGeo = (GeoLayout *) marioGeo, \
}

const struct MarioCostumeData gMarioCostumes[25] = {
    [STARTER_MARIO]         = COSTUME_STRUCT_ENTRY(cstm_default, mario_geo),
    [STARTER_LUIGI]         = COSTUME_STRUCT_ENTRY(cstm_luigi, mario_luigi_geo),
    [STARTER_TOAD]          = COSTUME_STRUCT_ENTRY(cstm_toad, mario_toad_geo),
    [STARTER_PEACH]         = COSTUME_STRUCT_ENTRY(cstm_peach, mario_peach_geo),
    [STARTER_BABY]          = COSTUME_STRUCT_ENTRY(cstm_baby, mario_baby_geo),
    [STARTER_FALLOUT]       = COSTUME_STRUCT_ENTRY(cstm_t60, t60_geo),
    [STARTER_PIZZA]         = COSTUME_STRUCT_ENTRY(cstm_pizza, mario_pizza_geo),
    [STARTER_MAY]           = COSTUME_STRUCT_ENTRY(cstm_may, mario_may_geo),
    [STARTER_SKELETON]      = COSTUME_STRUCT_ENTRY(cstm_skeleton, mario_skeleton_geo),
    [STARTER_ABC]           = COSTUME_STRUCT_ENTRY(cstm_panen, mario_panen_geo),
    [STARTER_DEMON]         = COSTUME_STRUCT_ENTRY(cstm_demon, mario_demon_geo),
    [STARTER_SIMPLE]        = COSTUME_STRUCT_ENTRY(cstm_simple, mario_simple_geo),
    [STARTER_WALKIES]       = COSTUME_STRUCT_ENTRY(cstm_toadette, mario_toadette_geo),
    [STARTER_TAS]           = COSTUME_STRUCT_ENTRY(cstm_tas, mario_tas_geo),
    [STARTER_TEST]          = COSTUME_STRUCT_ENTRY(cstm_default, mario_geo),
    [STARTER_BOWSER]        = COSTUME_STRUCT_ENTRY(cstm_bowser, mario_bowser_geo),
    [STARTER_GOLD]          = COSTUME_STRUCT_ENTRY(cstm_gold, mario_gold_geo),
    [STARTER_CHAOS]         = COSTUME_STRUCT_ENTRY(cstm_chaos, mario_chaos_geo),
    [STARTER_YOSHI]         = COSTUME_STRUCT_ENTRY(cstm_yoshi, mario_yoshi_geo),
    [STARTER_SONIC]         = COSTUME_STRUCT_ENTRY(cstm_sonic, mario_sonic_geo),
    [STARTER_GLASS]         = COSTUME_STRUCT_ENTRY(cstm_glass, mario_glass_geo),
    [STARTER_DIZZY]         = COSTUME_STRUCT_ENTRY(cstm_dizzy, mario_dizzy_geo),
    [STARTER_WARIO]         = COSTUME_STRUCT_ENTRY(cstm_wario, mario_wario_geo),
    [STARTER_BOMB]          = COSTUME_STRUCT_ENTRY(cstm_bomb, mario_bomb_geo),
    [STARTER_IRON]          = COSTUME_STRUCT_ENTRY(cstm_iron, mario_iron_geo),
};

//used to count up time until a mario maker effect happens
f32 gSpeedAccumulator = 0;

/**************************************************
 *                    ANIMATIONS                  *
 **************************************************/

/**
 * Checks if Mario's animation has reached its end point.
 */
s32 is_anim_at_end(struct MarioState *m) {
    struct Object *marioObj = m->marioObj;

    return (marioObj->header.gfx.animInfo.animFrame + 1) == marioObj->header.gfx.animInfo.curAnim->loopEnd;
}

/**
 * Checks if Mario's animation has surpassed 2 frames before its end point.
 */
s32 is_anim_past_end(struct MarioState *m) {
    struct Object *marioObj = m->marioObj;

    return marioObj->header.gfx.animInfo.animFrame >= (marioObj->header.gfx.animInfo.curAnim->loopEnd - 2);
}

/**
 * Sets Mario's animation without any acceleration, running at its default rate.
 */
s16 set_mario_animation(struct MarioState *m, s32 targetAnimID) {
    struct Object *marioObj = m->marioObj;
    struct Animation *targetAnim = m->animList->bufTarget;

    if (load_patchable_table(m->animList, targetAnimID)) {
        targetAnim->values = (void *) VIRTUAL_TO_PHYSICAL((u8 *) targetAnim + (uintptr_t) targetAnim->values);
        targetAnim->index  = (void *) VIRTUAL_TO_PHYSICAL((u8 *) targetAnim + (uintptr_t) targetAnim->index);
    }

    if (marioObj->header.gfx.animInfo.animID != targetAnimID) {
        marioObj->header.gfx.animInfo.animID = targetAnimID;
        marioObj->header.gfx.animInfo.curAnim = targetAnim;
        marioObj->header.gfx.animInfo.animAccel = 0;
        marioObj->header.gfx.animInfo.animYTrans = m->animYTrans;

        if (targetAnim->flags & ANIM_FLAG_NO_ACCEL) {
            marioObj->header.gfx.animInfo.animFrame = targetAnim->startFrame;
        } else {
            if (targetAnim->flags & ANIM_FLAG_FORWARD) {
                marioObj->header.gfx.animInfo.animFrame = targetAnim->startFrame + 1;
            } else {
                marioObj->header.gfx.animInfo.animFrame = targetAnim->startFrame - 1;
            }
        }
    }

    return marioObj->header.gfx.animInfo.animFrame;
}

/**
 * Sets Mario's animation where the animation is sped up or
 * slowed down via acceleration.
 */
s16 set_mario_anim_with_accel(struct MarioState *m, s32 targetAnimID, s32 accel) {
    struct Object *marioObj = m->marioObj;
    struct Animation *targetAnim = m->animList->bufTarget;

    if (load_patchable_table(m->animList, targetAnimID)) {
        targetAnim->values = (void *) VIRTUAL_TO_PHYSICAL((u8 *) targetAnim + (uintptr_t) targetAnim->values);
        targetAnim->index = (void *) VIRTUAL_TO_PHYSICAL((u8 *) targetAnim + (uintptr_t) targetAnim->index);
    }

    if (marioObj->header.gfx.animInfo.animID != targetAnimID) {
        marioObj->header.gfx.animInfo.animID = targetAnimID;
        marioObj->header.gfx.animInfo.curAnim = targetAnim;
        marioObj->header.gfx.animInfo.animYTrans = m->animYTrans;

        if (targetAnim->flags & ANIM_FLAG_NO_ACCEL) {
            marioObj->header.gfx.animInfo.animFrameAccelAssist = (targetAnim->startFrame << 0x10);
        } else {
            if (targetAnim->flags & ANIM_FLAG_FORWARD) {
                marioObj->header.gfx.animInfo.animFrameAccelAssist = (targetAnim->startFrame << 0x10) + accel;
            } else {
                marioObj->header.gfx.animInfo.animFrameAccelAssist = (targetAnim->startFrame << 0x10) - accel;
            }
        }

        marioObj->header.gfx.animInfo.animFrame = (marioObj->header.gfx.animInfo.animFrameAccelAssist >> 0x10);
    }

    marioObj->header.gfx.animInfo.animAccel = accel;

    return marioObj->header.gfx.animInfo.animFrame;
}

/**
 * Sets the animation to a specific "next" frame from the frame given.
 */
void set_anim_to_frame(struct MarioState *m, s16 animFrame) {
    struct AnimInfo *animInfo = &m->marioObj->header.gfx.animInfo;
    struct Animation *curAnim = animInfo->curAnim;

    if (animInfo->animAccel) {
        if (curAnim->flags & ANIM_FLAG_FORWARD) {
            animInfo->animFrameAccelAssist = (animFrame << 0x10) + animInfo->animAccel;
        } else {
            animInfo->animFrameAccelAssist = (animFrame << 0x10) - animInfo->animAccel;
        }
    } else {
        if (curAnim->flags & ANIM_FLAG_FORWARD) {
            animInfo->animFrame = animFrame + 1;
        } else {
            animInfo->animFrame = animFrame - 1;
        }
    }
}

s32 is_anim_past_frame(struct MarioState *m, s16 animFrame) {
    s32 isPastFrame;
    s32 acceleratedFrame = animFrame << 0x10;
    struct AnimInfo *animInfo = &m->marioObj->header.gfx.animInfo;
    struct Animation *curAnim = animInfo->curAnim;

    if (animInfo->animAccel) {
        if (curAnim->flags & ANIM_FLAG_FORWARD) {
            isPastFrame =
                (animInfo->animFrameAccelAssist > acceleratedFrame)
                && (acceleratedFrame >= (animInfo->animFrameAccelAssist - animInfo->animAccel));
        } else {
            isPastFrame =
                (animInfo->animFrameAccelAssist < acceleratedFrame)
                && (acceleratedFrame <= (animInfo->animFrameAccelAssist + animInfo->animAccel));
        }
    } else {
        if (curAnim->flags & ANIM_FLAG_FORWARD) {
            isPastFrame = (animInfo->animFrame == (animFrame + 1));
        } else {
            isPastFrame = ((animInfo->animFrame + 1) == animFrame);
        }
    }

    return isPastFrame;
}

/**
 * Rotates the animation's translation into the global coordinate system
 * and returns the animation's flags.
 */
s16 find_mario_anim_flags_and_translation(struct Object *obj, s32 yaw, Vec3s translation) {
    f32 dx, dz;

    struct Animation *curAnim = (void *) obj->header.gfx.animInfo.curAnim;
    s16 animFrame = geo_update_animation_frame(&obj->header.gfx.animInfo, NULL);
    u16 *animIndex = segmented_to_virtual((void *) curAnim->index);
    s16 *animValues = segmented_to_virtual((void *) curAnim->values);

    f32 s = (f32) sins(yaw);
    f32 c = (f32) coss(yaw);

    dx = *(animValues + (retrieve_animation_index(animFrame, &animIndex))) / 4.0f;
    translation[1] = *(animValues + (retrieve_animation_index(animFrame, &animIndex))) / 4.0f;
    dz = *(animValues + (retrieve_animation_index(animFrame, &animIndex))) / 4.0f;

    translation[0] = ( dx * c) + (dz * s);
    translation[2] = (-dx * s) + (dz * c);

    return curAnim->flags;
}

/**
 * Updates Mario's position from his animation's translation.
 */
void update_mario_pos_for_anim(struct MarioState *m) {
    Vec3s translation;
    s16 flags;

    flags = find_mario_anim_flags_and_translation(m->marioObj, m->faceAngle[1], translation);

    if (flags & (ANIM_FLAG_HOR_TRANS | ANIM_FLAG_NO_TRANS)) {
        m->pos[0] += (f32) translation[0];
        m->pos[2] += (f32) translation[2];
    }

    if (flags & (ANIM_FLAG_VERT_TRANS | ANIM_FLAG_NO_TRANS)) {
        m->pos[1] += (f32) translation[1];
    }
}

/**
 * Finds the vertical translation from Mario's animation.
 */
s16 return_mario_anim_y_translation(struct MarioState *m) {
    Vec3s translation;
    find_mario_anim_flags_and_translation(m->marioObj, 0, translation);

    return translation[1];
}

/**************************************************
 *                      AUDIO                     *
 **************************************************/

/**
 * Plays a sound if if Mario doesn't have the flag being checked.
 */
void play_sound_if_no_flag(struct MarioState *m, u32 soundBits, u32 flags) {
    if (!(m->flags & flags)) {
        play_sound(soundBits, m->marioObj->header.gfx.cameraToObject);
        m->flags |= flags;
    }
}

/**
 * Plays a jump sound if one has not been played since the last action change.
 */
void play_mario_jump_sound(struct MarioState *m) {
    if (!(m->flags & MARIO_MARIO_SOUND_PLAYED)) {
        if (m->action == ACT_TRIPLE_JUMP) {
            play_sound(SOUND_MARIO_YAHOO_WAHA_YIPPEE + ((gAudioRandom % 5) << 16),
                       m->marioObj->header.gfx.cameraToObject);
        } else {
            play_sound(SOUND_MARIO_YAH_WAH_HOO + ((gAudioRandom % 3) << 16),
                       m->marioObj->header.gfx.cameraToObject);
        }
        m->flags |= MARIO_MARIO_SOUND_PLAYED;
    }
}

/**
 * Adjusts the volume/pitch of sounds from Mario's speed.
 */
void adjust_sound_for_speed(struct MarioState *m) {
    s32 absForwardVel = (m->forwardVel > 0.0f) ? m->forwardVel : -m->forwardVel;
    set_sound_moving_speed(SOUND_BANK_MOVING, (absForwardVel > 100) ? 100 : absForwardVel);
}

/**
 * Spawns particles if the step sound says to, then either plays a step sound or relevant other sound.
 */
void play_sound_and_spawn_particles(struct MarioState *m, u32 soundBits, u32 waveParticleType) {
    if (m->terrainSoundAddend == (SOUND_TERRAIN_WATER << 16) && !check_for_passive(PASSIVE_GLUE_MAN)) {
        if (waveParticleType != 0) {
            m->particleFlags |= PARTICLE_SHALLOW_WATER_SPLASH;
        } else {
            m->particleFlags |= PARTICLE_SHALLOW_WATER_WAVE;
        }
    } else {
        if (m->terrainSoundAddend == (SOUND_TERRAIN_SAND << 16)) {
            if(gCurrLevelNum != LEVEL_JOLLYROGERBAYREMIX) {
                m->particleFlags |= PARTICLE_DIRT; //no sand particles there, sand is wet i guess
            }
            
        } else if (m->terrainSoundAddend == (SOUND_TERRAIN_SNOW << 16)) {
            m->particleFlags |= PARTICLE_SNOW;
        }
    }

    //metal footsteps or not
    if ((m->flags & MARIO_METAL_CAP) || gLoadedCostume == STARTER_GOLD || gLoadedCostume == STARTER_FALLOUT || gLoadedCostume == STARTER_IRON || soundBits == SOUND_ACTION_UNSTUCK_FROM_GROUND || soundBits == SOUND_MARIO_PUNCH_HOO) {
        play_sound(soundBits, m->marioObj->header.gfx.cameraToObject);
    } else {
        play_sound(m->terrainSoundAddend + soundBits, m->marioObj->header.gfx.cameraToObject);
    }
}

/**
 * Plays an environmental sound if one has not been played since the last action change.
 */
void play_mario_action_sound(struct MarioState *m, u32 soundBits, u32 waveParticleType) {
    if (!(m->flags & MARIO_ACTION_SOUND_PLAYED)) {
        play_sound_and_spawn_particles(m, soundBits, waveParticleType);
        m->flags |= MARIO_ACTION_SOUND_PLAYED;
    }
}

/**
 * Plays a landing sound, accounting for metal cap.
 */
void play_mario_landing_sound(struct MarioState *m, u32 soundBits) {
    if(m->flags & MARIO_SUBMERGED) {
        m->particleFlags |= PARTICLE_MIST_CIRCLE;
        
        play_sound_if_no_flag(m, SOUND_ACTION_METAL_LAND_WATER, MARIO_ACTION_SOUND_PLAYED);
    }
    else {
        play_sound_and_spawn_particles(m, (m->flags & MARIO_METAL_CAP) ? SOUND_ACTION_METAL_LANDING : soundBits, 1);
    }
    
}

/**
 * Plays a landing sound, accounting for metal cap. Unlike play_mario_landing_sound,
 * this function uses play_mario_action_sound, making sure the sound is only
 * played once per action.
 */
void play_mario_landing_sound_once(struct MarioState *m, u32 soundBits) {
    if(m->flags & MARIO_SUBMERGED) {
        if (!(m->flags & MARIO_ACTION_SOUND_PLAYED)) {
            m->particleFlags |= PARTICLE_MIST_CIRCLE;
        }
        
        play_sound_if_no_flag(m, SOUND_ACTION_METAL_LAND_WATER, MARIO_ACTION_SOUND_PLAYED);
    }
    else {
        play_mario_action_sound(m, (m->flags & MARIO_METAL_CAP) ? SOUND_ACTION_METAL_LANDING : soundBits, 1);
    }
    
}

/**
 * Plays a heavy landing (ground pound, etc.) sound, accounting for metal cap.
 */
void play_mario_heavy_landing_sound(struct MarioState *m, u32 soundBits) {
    if(m->flags & MARIO_SUBMERGED) {
        if (!(m->flags & MARIO_ACTION_SOUND_PLAYED)) {
            m->particleFlags |= PARTICLE_MIST_CIRCLE;
        }
        
        play_sound_if_no_flag(m, SOUND_ACTION_METAL_LAND_WATER, MARIO_ACTION_SOUND_PLAYED);
    }
    else {
        play_sound_and_spawn_particles(m, (m->flags & MARIO_METAL_CAP) ? SOUND_ACTION_METAL_HEAVY_LANDING : soundBits, 1);
    }
    
}

/**
 * Plays a heavy landing (ground pound, etc.) sound, accounting for metal cap.
 * Unlike play_mario_heavy_landing_sound, this function uses play_mario_action_sound,
 * making sure the sound is only played once per action.
 */
void play_mario_heavy_landing_sound_once(struct MarioState *m, u32 soundBits) {
    if(m->flags & MARIO_SUBMERGED) {
        if (!(m->flags & MARIO_ACTION_SOUND_PLAYED)) {
            m->particleFlags |= PARTICLE_MIST_CIRCLE;
        }
        
        play_sound_if_no_flag(m, SOUND_ACTION_METAL_LAND_WATER, MARIO_ACTION_SOUND_PLAYED);
    }
    else {
        play_mario_action_sound(m, (m->flags & MARIO_METAL_CAP) ? SOUND_ACTION_METAL_HEAVY_LANDING : soundBits, 1);
    }
    
}

/**
 * Plays action and Mario sounds relevant to what was passed into the function.
 */
void play_mario_sound(struct MarioState *m, s32 actionSound, s32 marioSound) {
    if (actionSound == SOUND_ACTION_TERRAIN_JUMP) {
        if(m->flags & MARIO_SUBMERGED) {
            if (!(m->flags & MARIO_ACTION_SOUND_PLAYED)) {
                m->particleFlags |= PARTICLE_MIST_CIRCLE;
            }

            play_sound_if_no_flag(m, SOUND_ACTION_METAL_JUMP_WATER, MARIO_ACTION_SOUND_PLAYED);
        }
        else {
            play_mario_action_sound(m, (m->flags & MARIO_METAL_CAP) ? (s32) SOUND_ACTION_METAL_JUMP : (s32) SOUND_ACTION_TERRAIN_JUMP, 1);    
        }

        
    } else {
        play_sound_if_no_flag(m, actionSound, MARIO_ACTION_SOUND_PLAYED);
    }

    if (marioSound == 0) {
        play_mario_jump_sound(m);
    }

    if (marioSound != -1) {
        play_sound_if_no_flag(m, marioSound, MARIO_MARIO_SOUND_PLAYED);
    }
}

/**************************************************
 *                     ACTIONS                    *
 **************************************************/

/**
 * Sets Mario's other velocities from his forward speed.
 */
void mario_set_forward_vel(struct MarioState *m, f32 forwardVel) {
    m->forwardVel = forwardVel;
    

    m->slideVelX = sins(m->faceAngle[1]) * m->forwardVel;
    m->slideVelZ = coss(m->faceAngle[1]) * m->forwardVel;

    m->vel[0] = (f32) m->slideVelX;
    m->vel[2] = (f32) m->slideVelZ;
}

/**
 * Returns the slipperiness class of Mario's floor.
 */
s32 mario_get_floor_class(struct MarioState *m) {
    s32 floorClass;

    // The slide terrain type defaults to slide slipperiness.
    // This doesn't matter too much since normally the slide terrain
    // is checked for anyways.
    if ((m->area->terrainType & TERRAIN_MASK) == TERRAIN_SLIDE) {
        floorClass = SURFACE_CLASS_VERY_SLIPPERY;
    } else {
        floorClass = SURFACE_CLASS_DEFAULT;
    }

    if (m->floor != NULL) {
        switch (m->floor->type) {
            case SURFACE_NOT_SLIPPERY:
            case SURFACE_HARD_NOT_SLIPPERY:
            case SURFACE_SWITCH:
                floorClass = SURFACE_CLASS_NOT_SLIPPERY;
                break;

            case SURFACE_SLIPPERY:
            case SURFACE_NOISE_SLIPPERY:
            case SURFACE_HARD_SLIPPERY:
            case SURFACE_NO_CAM_COL_SLIPPERY:
                floorClass = SURFACE_CLASS_SLIPPERY;
                break;

            case SURFACE_SUPER_SLIPPERY:
            case SURFACE_VERY_SLIPPERY:
            case SURFACE_ICE:
            case SURFACE_HARD_VERY_SLIPPERY:
            case SURFACE_NOISE_VERY_SLIPPERY_73:
            case SURFACE_NOISE_VERY_SLIPPERY_74:
            case SURFACE_NOISE_VERY_SLIPPERY:
            case SURFACE_NO_CAM_COL_VERY_SLIPPERY:
                floorClass = SURFACE_CLASS_VERY_SLIPPERY;
                break;
        }
    }

    // Crawling allows Mario to not slide on certain steeper surfaces.
    if (m->action == ACT_CRAWLING && m->floor->normal.y > 0.5f && floorClass == SURFACE_CLASS_DEFAULT) {
        floorClass = SURFACE_CLASS_NOT_SLIPPERY;
    }

    return floorClass;
}

// clang-format off
s8 sTerrainSounds[7][6] = {
    // default,              hard,                 slippery,
    // very slippery,        noisy default,        noisy slippery
    { SOUND_TERRAIN_DEFAULT, SOUND_TERRAIN_STONE,  SOUND_TERRAIN_GRASS,
      SOUND_TERRAIN_GRASS,   SOUND_TERRAIN_GRASS,  SOUND_TERRAIN_DEFAULT }, // TERRAIN_GRASS
    { SOUND_TERRAIN_STONE,   SOUND_TERRAIN_STONE,  SOUND_TERRAIN_STONE,
      SOUND_TERRAIN_STONE,   SOUND_TERRAIN_GRASS,  SOUND_TERRAIN_GRASS }, // TERRAIN_STONE
    { SOUND_TERRAIN_SNOW,    SOUND_TERRAIN_ICE,    SOUND_TERRAIN_SNOW,
      SOUND_TERRAIN_ICE,     SOUND_TERRAIN_STONE,  SOUND_TERRAIN_STONE }, // TERRAIN_SNOW
    { SOUND_TERRAIN_SAND,    SOUND_TERRAIN_STONE,  SOUND_TERRAIN_SAND,
      SOUND_TERRAIN_SAND,    SOUND_TERRAIN_STONE,  SOUND_TERRAIN_STONE }, // TERRAIN_SAND
    { SOUND_TERRAIN_SPOOKY,  SOUND_TERRAIN_SPOOKY, SOUND_TERRAIN_SPOOKY,
      SOUND_TERRAIN_SPOOKY,  SOUND_TERRAIN_STONE,  SOUND_TERRAIN_STONE }, // TERRAIN_SPOOKY
    { SOUND_TERRAIN_DEFAULT, SOUND_TERRAIN_STONE,  SOUND_TERRAIN_GRASS,
      SOUND_TERRAIN_ICE,     SOUND_TERRAIN_SAND,  SOUND_TERRAIN_ICE }, // TERRAIN_WATER
    { SOUND_TERRAIN_STONE,   SOUND_TERRAIN_STONE,  SOUND_TERRAIN_STONE,
      SOUND_TERRAIN_STONE,   SOUND_TERRAIN_ICE,    SOUND_TERRAIN_ICE }, // TERRAIN_SLIDE
};
// clang-format on

/**
 * Computes a value that should be added to terrain sounds before playing them.
 * This depends on surfaces and terrain.
 */
u32 mario_get_terrain_sound_addend(struct MarioState *m) {
    s16 floorSoundType;
    s16 terrainType = m->area->terrainType & TERRAIN_MASK;
    s32 ret = SOUND_TERRAIN_DEFAULT << 16;
    s32 floorType;

    if (m->floor != NULL) {
        floorType = m->floor->type;

        if ((gCurrLevelNum != LEVEL_LLL) && (m->floorHeight < (m->waterLevel - 10))) {
            // Water terrain sound, excluding LLL since it uses water in the volcano.
            ret = SOUND_TERRAIN_WATER << 16;
        }
        else if (SURFACE_IS_QUICKSAND(floorType)) {
            ret = SOUND_TERRAIN_SAND << 16;
        }
        else {
            switch (floorType) {
                default:
                    floorSoundType = 0;
                    break;

                case SURFACE_NOT_SLIPPERY:
                case SURFACE_HARD:
                case SURFACE_HARD_NOT_SLIPPERY:
                case SURFACE_SWITCH:
                    floorSoundType = 1;
                    break;

                case SURFACE_SLIPPERY:
                case SURFACE_HARD_SLIPPERY:
                case SURFACE_NO_CAM_COL_SLIPPERY:
                    floorSoundType = 2;
                    break;

                case SURFACE_SUPER_SLIPPERY:
                case SURFACE_VERY_SLIPPERY:
                case SURFACE_ICE:
                case SURFACE_HARD_VERY_SLIPPERY:
                case SURFACE_NOISE_VERY_SLIPPERY_73:
                case SURFACE_NOISE_VERY_SLIPPERY_74:
                case SURFACE_NOISE_VERY_SLIPPERY:
                case SURFACE_NO_CAM_COL_VERY_SLIPPERY:
                    floorSoundType = 3;
                    break;

                case SURFACE_NOISE_DEFAULT:
                    floorSoundType = 4;
                    break;

                case SURFACE_NOISE_SLIPPERY:
                    floorSoundType = 5;
                    break;
            }

            ret = sTerrainSounds[terrainType][floorSoundType] << 16;
        }
    }

    if(check_for_passive(PASSIVE_GLUE_MAN)) {
        ret = SOUND_TERRAIN_WATER << 16; //every step the glue man takes is kinda wet
    }

    return ret;
}

/**
 * Determines if Mario is facing "downhill."
 */
s32 mario_facing_downhill(struct MarioState *m, s32 turnYaw) {
    // Forces Mario to do a belly slide rather than a butt slide when on a super slippery floor, no matter his angle, so that the player can't jump.
    if (m->floor && m->floor->type == SURFACE_SUPER_SLIPPERY)
        return FALSE;

    s16 faceAngleYaw = m->faceAngle[1];

    // This is never used in practice, as turnYaw is
    // always passed as zero.
    if (turnYaw && m->forwardVel < 0.0f) {
        faceAngleYaw += 0x8000;
    }

    faceAngleYaw = m->floorYaw - faceAngleYaw;

    return (-0x4000 < faceAngleYaw) && (faceAngleYaw < 0x4000);
}

/**
 * Determines if a surface is slippery based on the surface class.
 */
u32 mario_floor_is_slippery(struct MarioState *m) {
    f32 normY;

    if(check_for_passive(PASSIVE_GLUE_MAN)) {
        return m->floor->normal.y <= 0.0f; //not slippery
    }

    if (((m->area->terrainType & TERRAIN_MASK) == TERRAIN_SLIDE  && m->floor->normal.y < COS1) || (m->floor->type == SURFACE_SUPER_SLIPPERY)) {
        return TRUE;
    }

    switch (mario_get_floor_class(m)) {
        case SURFACE_CLASS_VERY_SLIPPERY: normY = COS10; break;
        case SURFACE_CLASS_SLIPPERY:      normY = COS20; break;
        default:                          normY = COS38; break;
        case SURFACE_CLASS_NOT_SLIPPERY:  normY = 0.0f;  break;
    }

    return m->floor->normal.y <= normY;
}

/**
 * Determines if a surface is a slope based on the surface class.
 */
s32 mario_floor_is_slope(struct MarioState *m) {
    f32 normY;

    if(check_for_passive(PASSIVE_GLUE_MAN)) {
        return FALSE; //not a slope.
    }

    if (((m->area->terrainType & TERRAIN_MASK) == TERRAIN_SLIDE
        && m->floor->normal.y < COS1) || (m->floor->type == SURFACE_SUPER_SLIPPERY)) {
        return TRUE;
    }

    switch (mario_get_floor_class(m)) {
        case SURFACE_CLASS_VERY_SLIPPERY: normY = COS5;  break;
        case SURFACE_CLASS_SLIPPERY:      normY = COS10; break;
        default:                          normY = COS15; break;
        case SURFACE_CLASS_NOT_SLIPPERY:  normY = COS20; break;
    }

    return m->floor->normal.y <= normY;
}

/**
 * Determines if a surface is steep based on the surface class.
 */
s32 mario_floor_is_steep(struct MarioState *m) {
    f32 normY;

    if(check_for_passive(PASSIVE_GLUE_MAN)) {
        return FALSE; //nothing is steep to the glue man
    }

    if (m->floor->type == SURFACE_SUPER_SLIPPERY)
        return TRUE;

#ifdef JUMP_KICK_FIX
    if (m->floor->type == SURFACE_NOT_SLIPPERY) {
        return FALSE;
    }
#endif

    // Interestingly, this function does not check for the
    // slide terrain type. This means that steep behavior persists for
    // non-slippery and slippery surfaces.
    // This does not matter in vanilla game practice.
    if (!mario_facing_downhill(m, FALSE)) {
        switch (mario_get_floor_class(m)) {
            case SURFACE_CLASS_VERY_SLIPPERY: normY = COS15; break;
            case SURFACE_CLASS_SLIPPERY:      normY = COS20; break;
            default:                          normY = COS30; break;
            case SURFACE_CLASS_NOT_SLIPPERY:  normY = COS30; break;
        }

        return m->floor->normal.y <= normY;
    }

    return FALSE;
}

/**
 * Finds the floor height relative from Mario given polar displacement.
 */
f32 find_floor_height_relative_polar(struct MarioState *m, s16 angleFromMario, f32 distFromMario) {
    struct Surface *floor;

    f32 y = sins(m->faceAngle[1] + angleFromMario) * distFromMario;
    f32 x = coss(m->faceAngle[1] + angleFromMario) * distFromMario;

    return find_floor(m->pos[0] + y, m->pos[1] + 100.0f, m->pos[2] + x, &floor);
}

/**
 * Returns the slope of the floor based off points around Mario.
 */
s16 find_floor_slope(struct MarioState *m, s16 yawOffset) {
    struct Surface *floor = m->floor;
    f32 forwardFloorY, backwardFloorY;
    f32 forwardYDelta, backwardYDelta;
    s16 result;

    f32 x = sins(m->faceAngle[1] + yawOffset) * 5.0f;
    f32 z = coss(m->faceAngle[1] + yawOffset) * 5.0f;
#ifdef FAST_FLOOR_ALIGN
    if (absf(m->forwardVel) > FAST_FLOOR_ALIGN) {
        forwardFloorY  = get_surface_height_at_location(m->pos[0] + x, m->pos[2] + z, floor);
        backwardFloorY = get_surface_height_at_location(m->pos[0] - x, m->pos[2] - z, floor);
    } else {
        forwardFloorY  = find_floor(m->pos[0] + x, m->pos[1] + 100.0f, m->pos[2] + z, &floor);
        if (floor == NULL)  forwardFloorY = m->floorHeight; // handle OOB slopes
        backwardFloorY = find_floor(m->pos[0] - x, m->pos[1] + 100.0f, m->pos[2] - z, &floor);
        if (floor == NULL) backwardFloorY = m->floorHeight; // handle OOB slopes
    }
#else
    forwardFloorY  = find_floor(m->pos[0] + x, m->pos[1] + 100.0f, m->pos[2] + z, &floor);
    if (floor == NULL)  forwardFloorY = m->floorHeight; // handle OOB slopes
    backwardFloorY = find_floor(m->pos[0] - x, m->pos[1] + 100.0f, m->pos[2] - z, &floor);
    if (floor == NULL) backwardFloorY = m->floorHeight; // handle OOB slopes
#endif

    forwardYDelta = forwardFloorY - m->pos[1];
    backwardYDelta = m->pos[1] - backwardFloorY;

    if (sqr(forwardYDelta) < sqr(backwardYDelta)) {
        result = atan2s(5.0f, forwardYDelta);
    } else {
        result = atan2s(5.0f, backwardYDelta);
    }

    return result;
}

Bool32 set_mario_wall(struct MarioState *m, struct Surface *wall) {
    if (m->wall != wall) {
        m->wall = wall;
        if (m->wall != NULL) m->wallYaw = SURFACE_YAW(wall);
    }
    return (m->wall != NULL);
}

Bool32 set_mario_ceil(struct MarioState *m, struct Surface *ceil, f32 ceilHeight) {
    if (m->ceil != ceil) {
        m->ceil = ceil;
        if (m->ceil != NULL) m->ceilYaw = SURFACE_YAW(ceil);
    }
    m->ceilHeight = ceilHeight;
    return (m->ceil != NULL);
}

Bool32 set_mario_floor(struct MarioState *m, struct Surface *floor, f32 floorHeight) {
    if (m->floor != floor) {
        m->floor = floor;
        if (m->floor != NULL) m->floorYaw = SURFACE_YAW(floor);
    }
    m->floorHeight = floorHeight;
    return (m->floor != NULL);
}

/**
 * Adjusts Mario's camera and sound based on his action status.
 */
void update_mario_sound_and_camera(struct MarioState *m) {
    u32 action = m->action;
    s32 camPreset = m->area->camera->mode;

    if (action == ACT_FIRST_PERSON) {
        raise_background_noise(2);
        gCameraMovementFlags &= ~CAM_MOVE_C_UP_MODE;
        // Go back to the last camera mode
        set_camera_mode(m->area->camera, -1, 1);
    } else if (action == ACT_SLEEPING) {
        raise_background_noise(2);
    }

    if (!(action & (ACT_FLAG_SWIMMING | ACT_FLAG_METAL_WATER)) && (camPreset == DEEP_WATER_CAMERA_MODE || camPreset == WATER_SURFACE_CAMERA_MODE)) {
        set_camera_mode(m->area->camera, m->area->camera->defMode, 1);
    }
}

/**
 * Transitions Mario to a steep jump action.
 */
void set_steep_jump_action(struct MarioState *m) {
    m->marioObj->oMarioSteepJumpYaw = m->faceAngle[1];

    if (m->forwardVel > 0.0f) {
        //! ((s16)0x8000) has undefined behavior. Therefore, this downcast has
        // undefined behavior if m->floorYaw >= 0.
        s16 angleTemp = m->floorYaw + 0x8000;
        s16 faceAngleTemp = m->faceAngle[1] - angleTemp;

        f32 y = sins(faceAngleTemp) * m->forwardVel;
        f32 x = coss(faceAngleTemp) * m->forwardVel * 0.75f;

        m->forwardVel = sqrtf(sqr(y) + sqr(x));
        m->faceAngle[1] = atan2s(x, y) + angleTemp;
    }

    drop_and_set_mario_action(m, ACT_STEEP_JUMP, 0);
}

/**
 * Sets Mario's vertical speed from his forward speed.
 */
void set_mario_y_vel_based_on_fspeed(struct MarioState *m, f32 initialVelY, f32 multiplier) {
    // get_additive_y_vel_for_jumps is always 0 and a stubbed function.
    // It was likely trampoline related based on code location.
    m->vel[1] = initialVelY + get_additive_y_vel_for_jumps() + m->forwardVel * multiplier;

    if (m->squishTimer != 0 || m->quicksandDepth > 1.0f) {
        if (check_for_passive(PASSIVE_SQUISHED)){
            m->vel[1] *= 0.75;
        } else {
            m->vel[1] *= 0.5f;
        }
    }
}

/**
 * Transitions for a variety of airborne actions.
 */
u32 set_mario_action_airborne(struct MarioState *m, u32 action, u32 actionArg) {
    f32 forwardVel;

    if ((m->squishTimer != 0 || m->quicksandDepth >= 1.0f)
        && (action == ACT_DOUBLE_JUMP || action == ACT_TWIRLING)
        && !check_for_passive(PASSIVE_SQUISHED)) {
        action = ACT_JUMP;
    }

    switch (action) {
        case ACT_DOUBLE_JUMP:
            if(m->flags & MARIO_SUBMERGED) {
                set_mario_y_vel_based_on_fspeed(m, 39.0f, 0.25f);
            }
            else {
                set_mario_y_vel_based_on_fspeed(m, 52.0f, 0.25f);
            }
            m->forwardVel *= 0.8f;
            break;

        case ACT_BACKFLIP:
            m->marioObj->header.gfx.animInfo.animID = -1;
            if(m->flags & MARIO_SUBMERGED) {
                set_mario_y_vel_based_on_fspeed(m, 46.0f, 0.0f);
            }
            else {
                set_mario_y_vel_based_on_fspeed(m, 62.0f, 0.0f);
            }
            m->forwardVel = -16.0f;
            break;

        case ACT_SPECIAL_TRIPLE_JUMP:
        case ACT_TRIPLE_JUMP:
            if(m->flags & MARIO_SUBMERGED) {
                set_mario_y_vel_based_on_fspeed(m, 52.0f, 0.0f);
            }
            else {
                set_mario_y_vel_based_on_fspeed(m, 69.0f, 0.0f);
            }
            
            m->forwardVel *= 0.8f;
            break;
        
        case ACT_BETA_TRIPLE_JUMP:
            if(m->flags & MARIO_SUBMERGED) {
                set_mario_y_vel_based_on_fspeed(m, 48.0f, 0.0f);
            }
            else {
                set_mario_y_vel_based_on_fspeed(m, 65.0f, 0.0f);
            }
            m->forwardVel *= 0.75f;
            break;

        case ACT_FLYING_TRIPLE_JUMP:
            if(m->flags & MARIO_SUBMERGED) {
                set_mario_y_vel_based_on_fspeed(m, 60.0f, 0.0f);
            }
            else {
                set_mario_y_vel_based_on_fspeed(m, 82.0f, 0.0f);
            }
            break;

        case ACT_WATER_JUMP:
        case ACT_HOLD_WATER_JUMP:
            if (actionArg == 0) {
                set_mario_y_vel_based_on_fspeed(m, 42.0f, 0.0f);
            }
            break;

        case ACT_BURNING_JUMP:
            

            if(m->flags & MARIO_SUBMERGED) {
                m->vel[1] = 23.5f;
            }
            else {
                m->vel[1] = 31.5f;
            }
            m->forwardVel = 8.0f;
            break;

        case ACT_RIDING_SHELL_JUMP:
            set_mario_y_vel_based_on_fspeed(m, 42.0f, 0.25f);
            break;

        case ACT_LEVITATE:
        case ACT_JUMP:
        case ACT_HOLD_JUMP:
        
            m->marioObj->header.gfx.animInfo.animID = -1;
            if(m->flags & MARIO_SUBMERGED) {
                set_mario_y_vel_based_on_fspeed(m, 32.0f, 0.25f);
            }
            else {
                set_mario_y_vel_based_on_fspeed(m, 42.0f, 0.25f);    
            }

            
            m->forwardVel *= 0.8f;
            break;

        case ACT_SMW_SPIN_JUMP:
            m->marioObj->header.gfx.animInfo.animID = -1;
            if(m->flags & MARIO_SUBMERGED) {
                set_mario_y_vel_based_on_fspeed(m, 28.0f, 0.25f);
            }
            else {
                set_mario_y_vel_based_on_fspeed(m, 38.0f, 0.25f);    
            }
            
            m->forwardVel *= 0.8f;
            break;

        case ACT_HOLD_WEAK_JUMP:
        case ACT_WEAK_JUMP:
            m->marioObj->header.gfx.animInfo.animID = -1;
            set_mario_y_vel_based_on_fspeed(m, 22.0f, 0.25f);
            //if weak jump were any worse in the water, you just wouldn't leave the ground, I think
            m->forwardVel *= 0.8f;
            break;

        case ACT_WALL_KICK_AIR:
        case ACT_TOP_OF_POLE_JUMP:
            set_mario_y_vel_based_on_fspeed(m, 62.0f, 0.0f);
            if (m->forwardVel < 24.0f) {
                m->forwardVel = 24.0f;
            }
            m->wallKickTimer = 0;
            break;

        case ACT_SIDE_FLIP:
            if(m->flags & MARIO_SUBMERGED) {
                set_mario_y_vel_based_on_fspeed(m, 46.5f, 0.0f);
            }
            else {
                set_mario_y_vel_based_on_fspeed(m, 62.0f, 0.0f);
            }
            m->forwardVel = 8.0f;
            m->faceAngle[1] = m->intendedYaw;
            break;

        case ACT_STEEP_JUMP:
            m->marioObj->header.gfx.animInfo.animID = -1;
            
            if(m->flags & MARIO_SUBMERGED) {
                set_mario_y_vel_based_on_fspeed(m, 31.5f, 0.25f);
            }
            else {
                set_mario_y_vel_based_on_fspeed(m, 42.0f, 0.25f);
            }
            m->faceAngle[0] = -0x2000;
            break;

        case ACT_LAVA_BOOST:
            if(m->flags & MARIO_SUBMERGED) {
                m->vel[1] = 63.0f;
            }
            else {
                m->vel[1] = 84.0f;
            }

            if (actionArg == 0) {
                m->forwardVel = 0.0f;
            }
            break;

        case ACT_DIVE:
            if ((forwardVel = m->forwardVel + 15.0f) > 48.0f) {
                forwardVel = 48.0f;
            }
            mario_set_forward_vel(m, forwardVel);
            break;

        case ACT_LONG_JUMP:
            m->marioObj->header.gfx.animInfo.animID = -1;
            
            if(m->flags & MARIO_SUBMERGED) {
                set_mario_y_vel_based_on_fspeed(m, 22.5f, 0.0f);
            }
            else {
                set_mario_y_vel_based_on_fspeed(m, 30.0f, 0.0f);
            }

            m->marioObj->oMarioLongJumpIsSlow = m->forwardVel > 16.0f ? FALSE : TRUE;

            //! (BLJ's) This properly handles long jumps from getting forward speed with
            //  too much velocity, but misses backwards longs allowing high negative speeds.
            if ((m->forwardVel *= 1.5f) > 48.0f) {
                m->forwardVel = 48.0f;
            }
            break;

        case ACT_SLIDE_KICK:
            m->vel[1] = 12.0f;
            if (m->forwardVel < 32.0f) {
                m->forwardVel = 32.0f;
            }
            break;

        case ACT_JUMP_KICK:
            m->vel[1] = 20.0f;
            break;
    }

    m->peakHeight = m->pos[1];
    m->flags |= MARIO_JUMPING;

    return action;
}

/**
 * Transitions for a variety of moving actions.
 */
u32 set_mario_action_moving(struct MarioState *m, u32 action, UNUSED u32 actionArg) {
    s16 floorClass = mario_get_floor_class(m);
    f32 forwardVel = m->forwardVel;
    f32 mag = MIN(m->intendedMag, 8.0f);

    switch (action) {
        case ACT_WALKING:
            if (floorClass != SURFACE_CLASS_VERY_SLIPPERY) {
                if (0.0f <= forwardVel && forwardVel < mag) {
                    m->forwardVel = mag;
                }
            }

            m->marioObj->oMarioWalkingPitch = 0;
            break;

        case ACT_HOLD_WALKING:
            if (0.0f <= forwardVel && forwardVel < mag / 2.0f) {
                m->forwardVel = mag / 2.0f;
            }
            break;

        case ACT_BEGIN_SLIDING:
            if (mario_facing_downhill(m, FALSE)) {
                action = ACT_BUTT_SLIDE;
            } else {
                action = ACT_STOMACH_SLIDE;
            }
            break;

        case ACT_HOLD_BEGIN_SLIDING:
            if (mario_facing_downhill(m, FALSE)) {
                action = ACT_HOLD_BUTT_SLIDE;
            } else {
                action = ACT_HOLD_STOMACH_SLIDE;
            }
            break;
    }

    return action;
}

/**
 * Transition for certain submerged actions, which is actually just the metal jump actions.
 */
u32 set_mario_action_submerged(struct MarioState *m, u32 action, UNUSED u32 actionArg) {
    if (action == ACT_METAL_WATER_JUMP || action == ACT_HOLD_METAL_WATER_JUMP) {
        m->vel[1] = 32.0f;
    }

    //get him out of there he's not supposed to be in the water (metal cap is allowed tho)
    if(!(m->flags & MARIO_METAL_CAP)) {
        action = ACT_BEING_REMOVED_FROM_WATER;
    }
    

    return action;
}

/**
 * Transitions for a variety of cutscene actions.
 */
u32 set_mario_action_cutscene(struct MarioState *m, u32 action, UNUSED u32 actionArg) {
    switch (action) {
        case ACT_EMERGE_FROM_PIPE:
            m->vel[1] = 52.0f;
            break;

        case ACT_FALL_AFTER_STAR_GRAB:
            mario_set_forward_vel(m, 0.0f);
            break;

        case ACT_SPAWN_SPIN_AIRBORNE:
            mario_set_forward_vel(m, 2.0f);
            break;

        case ACT_SPECIAL_EXIT_AIRBORNE:
        case ACT_SPECIAL_DEATH_EXIT:
            m->vel[1] = 64.0f;
            break;
    }

    return action;
}

u32 check_all_exodia_parts(struct MarioState *m) {
    u8 starFlags = save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gCurrCourseNum));
    u8 *texture_location_in_ram;
    struct Object *starObj;
    u8 exodia1 = FALSE;
    u8 exodia2 = FALSE;
    u8 exodia3 = FALSE;
    u8 exodia4 = FALSE;

    //if you don't have the passive then don't even bother checking
    if(PlayerHand[4].enum_id == PASSIVE_EXODIA_5) {
        if(PlayerHand[0].enum_id == ACTIVE_CARD_EXODIA_1 || PlayerHand[1].enum_id == ACTIVE_CARD_EXODIA_1 || PlayerHand[2].enum_id == ACTIVE_CARD_EXODIA_1 || PlayerHand[3].enum_id == ACTIVE_CARD_EXODIA_1) {
            exodia1 = TRUE;
        }
        if(PlayerHand[0].enum_id == ACTIVE_CARD_EXODIA_2 || PlayerHand[1].enum_id == ACTIVE_CARD_EXODIA_2 || PlayerHand[2].enum_id == ACTIVE_CARD_EXODIA_2 || PlayerHand[3].enum_id == ACTIVE_CARD_EXODIA_2) {
            exodia2 = TRUE;
        }
        if(PlayerHand[0].enum_id == ACTIVE_CARD_EXODIA_3 || PlayerHand[1].enum_id == ACTIVE_CARD_EXODIA_3 || PlayerHand[2].enum_id == ACTIVE_CARD_EXODIA_3 || PlayerHand[3].enum_id == ACTIVE_CARD_EXODIA_3) {
            exodia3 = TRUE;
        }
        if(PlayerHand[0].enum_id == ACTIVE_CARD_EXODIA_4 || PlayerHand[1].enum_id == ACTIVE_CARD_EXODIA_4 || PlayerHand[2].enum_id == ACTIVE_CARD_EXODIA_4 || PlayerHand[3].enum_id == ACTIVE_CARD_EXODIA_4) {
            exodia4 = TRUE;
        }

        if(exodia1 && exodia2 && exodia3 && exodia4) {
            play_sound(SOUND_MM2_YAY, m->marioObj->header.gfx.cameraToObject); //yay!
            play_sound(SOUND_AIR_BOWSER_SPIT_FIRE, &gGlobalSoundSource); //burn them
            play_puzzle_jingle(); //you solved my exodia puzzle

            //discard all parts of exodia if it's used
            PlayerHand[0].card_type = TYPE_EMPTY;
            PlayerHand[1].card_type = TYPE_EMPTY;
            PlayerHand[2].card_type = TYPE_EMPTY;
            PlayerHand[3].card_type = TYPE_EMPTY;

            PlayerHand[4].card_type == TYPE_EMPTY;
            gCurrPassive = 0;

            //burn all the exodia cards images
            texture_location_in_ram = segmented_to_virtual(card_static_CardFace_0_rgba16);
            dma_read(texture_location_in_ram, segmented_to_virtual(burnt_card_texture), segmented_to_virtual(burnt_card_texture)+(11520));

            texture_location_in_ram = segmented_to_virtual(card_static_CardFace_1_rgba16);
            dma_read(texture_location_in_ram, segmented_to_virtual(burnt_card_texture), segmented_to_virtual(burnt_card_texture)+(11520));

            texture_location_in_ram = segmented_to_virtual(card_static_CardFace_2_rgba16);
            dma_read(texture_location_in_ram, segmented_to_virtual(burnt_card_texture), segmented_to_virtual(burnt_card_texture)+(11520));

            texture_location_in_ram = segmented_to_virtual(card_static_CardFace_3_rgba16);
            dma_read(texture_location_in_ram, segmented_to_virtual(burnt_card_texture), segmented_to_virtual(burnt_card_texture)+(11520));

            texture_location_in_ram = segmented_to_virtual(card_static_CardFace_4_rgba16);
            dma_read(texture_location_in_ram, segmented_to_virtual(burnt_card_texture), segmented_to_virtual(burnt_card_texture)+(11520));

            

            if (gCurrLevelNum == LEVEL_BITDW){
                return set_mario_action(m, ACT_RANDOM_TELEPORT_FADE_OUT, LEVEL_BITDW);
            }
            else if (gCurrLevelNum == LEVEL_BITFS) {
                return set_mario_action(m, ACT_RANDOM_TELEPORT_FADE_OUT, LEVEL_BITFS);
            }
            else if (gCurrLevelNum == LEVEL_BITS) {
                return set_mario_action(m, ACT_RANDOM_TELEPORT_FADE_OUT, LEVEL_BITS);
            }
            else {
                //find the first uncollected star
                for(u8 i = 0; i < 6; i++) {
                    if(!(starFlags & (1 << i))) {
                        //star ID i is uncollected
                        starObj = spawn_object(o, MODEL_NONE, bhvStarSpawner);
                        starObj->oBehParams = i << 24;
                        starObj->oPosY += 100.0f;
                        return TRUE;
                    }
                }
            }
            
        }
    }
    play_sound(SOUND_MM2_AWW, m->marioObj->header.gfx.cameraToObject); //aww
    return FALSE;
}

/**
 * Puts Mario into a given action, putting Mario through the appropriate
 * specific function if needed.
 */
u32 set_mario_action(struct MarioState *m, u32 action, u32 actionArg) {
    switch (action & ACT_GROUP_MASK) {
        case ACT_GROUP_MOVING:    action = set_mario_action_moving(   m, action, actionArg); break;
        case ACT_GROUP_AIRBORNE:  action = set_mario_action_airborne( m, action, actionArg); break;
        case ACT_GROUP_SUBMERGED: action = set_mario_action_submerged(m, action, actionArg); break;
        case ACT_GROUP_CUTSCENE:  action = set_mario_action_cutscene( m, action, actionArg); break;
    }

    // Resets the sound played flags, meaning Mario can play those sound types again.
    m->flags &= ~(MARIO_ACTION_SOUND_PLAYED | MARIO_MARIO_SOUND_PLAYED);

    if (!(m->action & ACT_FLAG_AIR)) {
        m->flags &= ~MARIO_FALL_SOUND_PLAYED;
    }

    // Initialize the action information.
    m->prevAction = m->action;
    m->action = action;
    m->actionArg = actionArg;
    m->actionState = 0;
    m->actionTimer = 0;

    return TRUE;
}

/**
 * Puts Mario into a specific jumping action from a landing action.
 */
s32 set_jump_from_landing(struct MarioState *m) {
    if (m->quicksandDepth >= 11.0f) {
        if (m->heldObj == NULL) {
            return set_mario_action(m, ACT_QUICKSAND_JUMP_LAND, 0);
        } else {
            return set_mario_action(m, ACT_HOLD_QUICKSAND_JUMP_LAND, 0);
        }
    }

    if (mario_floor_is_steep(m)) {
        set_steep_jump_action(m);
    } else {
        if ((m->doubleJumpTimer == 0) || (m->squishTimer != 0)) {
            set_mario_action(m, ACT_JUMP, 0);
        } else {
            switch (m->prevAction) {
                case ACT_JUMP_LAND:
                    set_mario_action(m, ACT_DOUBLE_JUMP, 0);
                    break;

                case ACT_FREEFALL_LAND:
                    set_mario_action(m, ACT_DOUBLE_JUMP, 0);
                    break;

                case ACT_SIDE_FLIP_LAND_STOP:
                    set_mario_action(m, ACT_DOUBLE_JUMP, 0);
                    break;

                case ACT_DOUBLE_JUMP_LAND:
                    // If Mario has a wing cap, he ignores the typical speed
                    // requirement for a triple jump.
                    if (m->flags & MARIO_WING_CAP) {
                        set_mario_action(m, ACT_FLYING_TRIPLE_JUMP, 0);
                    } else if (m->forwardVel > 20.0f) {
                        set_mario_action(m, ACT_TRIPLE_JUMP, 0);
                    } else {
                        set_mario_action(m, ACT_JUMP, 0);
                    }
                    break;

                default:
                    set_mario_action(m, ACT_JUMP, 0);
                    break;
            }
        }
    }

    m->doubleJumpTimer = 0;

    return TRUE;
}

/**
 * Puts Mario in a given action, as long as it is not overruled by
 * either a quicksand or steep jump.
 */
s32 set_jumping_action(struct MarioState *m, u32 action, u32 actionArg) {
    if (m->quicksandDepth >= 11.0f) {
        // Checks whether Mario is holding an object or not.
        if (m->heldObj == NULL) {
            return set_mario_action(m, ACT_QUICKSAND_JUMP_LAND, 0);
        } else {
            return set_mario_action(m, ACT_HOLD_QUICKSAND_JUMP_LAND, 0);
        }
    }

    if (mario_floor_is_steep(m)) {
        set_steep_jump_action(m);
    } else {
        set_mario_action(m, action, actionArg);
    }

    return TRUE;
}

/**
 * Drop anything Mario is holding and set a new action.
 */
s32 drop_and_set_mario_action(struct MarioState *m, u32 action, u32 actionArg) {
    mario_stop_riding_and_holding(m);

    return set_mario_action(m, action, actionArg);
}

/**
 * Increment Mario's hurt counter and set a new action.
 */
s32 hurt_and_set_mario_action(struct MarioState *m, u32 action, u32 actionArg, s16 hurtCounter) {
    m->hurtCounter = hurtCounter;

    return set_mario_action(m, action, actionArg);
}

/**
 * Checks a variety of inputs for common transitions between many different
 * actions. A common variant of the below function.
 */
s32 check_common_action_exits(struct MarioState *m) {
    if (m->input & INPUT_A_PRESSED) {
        return set_mario_action(m, ACT_JUMP, 0);
    }
    if (m->input & INPUT_OFF_FLOOR) {
        return set_mario_action(m, ACT_FREEFALL, 0);
    }
    if (m->input & INPUT_NONZERO_ANALOG) {
        return set_mario_action(m, ACT_WALKING, 0);
    }
    if (m->input & INPUT_ABOVE_SLIDE) {
        return set_mario_action(m, ACT_BEGIN_SLIDING, 0);
    }

    return FALSE;
}

/**
 * Checks a variety of inputs for common transitions between many different
 * object holding actions. A holding variant of the above function.
 */
s32 check_common_hold_action_exits(struct MarioState *m) {
    if (m->input & INPUT_A_PRESSED     ) return set_mario_action(m, ACT_HOLD_JUMP,          0);
    if (m->input & INPUT_OFF_FLOOR     ) return set_mario_action(m, ACT_HOLD_FREEFALL,      0);
    if (m->input & INPUT_NONZERO_ANALOG) return set_mario_action(m, ACT_HOLD_WALKING,       0);
    if (m->input & INPUT_ABOVE_SLIDE   ) return set_mario_action(m, ACT_HOLD_BEGIN_SLIDING, 0);
    return FALSE;
}


/**
 * Puts Mario into a given action, putting Mario through the appropriate
 * specific function if needed.
 */
u32 set_mario_action_from_card(struct MarioState *m, u32 enum_id, u8 activatedSlot) {
    struct Object *obj;
    u8 cardSlot = 0;

    // Resets the sound played flags, meaning Mario can play those sound types again.
    m->flags &= ~(MARIO_ACTION_SOUND_PLAYED | MARIO_MARIO_SOUND_PLAYED);

    if (!(m->action & ACT_FLAG_AIR)) {
        m->flags &= ~MARIO_FALL_SOUND_PLAYED;
    }

    switch (enum_id)
    {
    case ACTIVE_CARD_JUMP:
        mario_stop_riding_object(m);
        if (m->heldObj == NULL) {
            return set_mario_action(m, ACT_JUMP, 0);
        } else {
            return set_mario_action(m, ACT_HOLD_JUMP, 0);
        }
        break;

    case ACTIVE_CARD_WEAK_JUMP:
        mario_stop_riding_object(m);
        if (m->heldObj == NULL) {
            return drop_and_set_mario_action(m, ACT_WEAK_JUMP, 0);
        } else {
            return set_mario_action(m, ACT_HOLD_WEAK_JUMP, 0);
        }
        
        break;
    
    case ACTIVE_CARD_TRIPLE_JUMP:
        mario_stop_riding_object(m);
        if (m->flags & MARIO_WING_CAP) {
            m->angleVel[1]; //cancel out yaw angular velocity 
            return set_mario_action(m, ACT_FLYING_TRIPLE_JUMP, 0);
        }
        else {
            return drop_and_set_mario_action(m, ACT_TRIPLE_JUMP, 0);
        }
        
        
        break;
    
    case ACTIVE_CARD_SPECIAL_TRIPLE_JUMP:
        mario_stop_riding_object(m);
        if (m->flags & MARIO_WING_CAP) {
            m->angleVel[1]; //cancel out yaw angular velocity 
            return set_mario_action(m, ACT_FLYING_TRIPLE_JUMP, 0);
        }
        else {
            return drop_and_set_mario_action(m, ACT_SPECIAL_TRIPLE_JUMP, 0);
        }
        
        break;
    
    case ACTIVE_CARD_BETA_JUMP:
        mario_stop_riding_object(m);
        return drop_and_set_mario_action(m, ACT_BETA_TRIPLE_JUMP, 0);
        break;
    
    case ACTIVE_CARD_BACKFLIP_SIDEFLIP:
        mario_stop_riding_object(m);
        if(m->forwardVel < 12.0f) {
            return drop_and_set_mario_action(m, ACT_BACKFLIP, 0);
        }
        else {
            return drop_and_set_mario_action(m, ACT_SIDE_FLIP, 0);
        }
        break;

    case ACTIVE_CARD_PUNCH:

        if(m->input & INPUT_OFF_FLOOR) {
            //special case for throwing object in the air
            PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free

            if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
                return set_mario_action(m, ACT_AIR_THROW, 0); //throw a light thing (in the air)
            }
            else {
                //buzz
                play_sound(SOUND_MENU_CAMERA_BUZZ, gGlobalSoundSource);
            }
        }
        else {
            mario_stop_riding_object(m);

            if (m->heldObj != NULL && m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_HEAVY_THROW, 0); //throw a heavy thing
            }
            else if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_THROWING, 0); //throw a light thing
            }

            if(m->forwardVel >= 29.0f) {
                return set_mario_action(m, ACT_MOVE_PUNCHING, 0);
            }
            else {
                return set_mario_action(m, ACT_PUNCHING, 0);
            }
        }
        break;
    
    case ACTIVE_CARD_DIVE_KICK:
        mario_stop_riding_object(m);
        if(m->input & INPUT_OFF_FLOOR) {
            if(m->forwardVel >= 28.0f) {
                return set_mario_action(m, ACT_DIVE, 0); //air dive
            }
            else {
                return set_mario_action(m, ACT_JUMP_KICK, 0); //air kick
            }
            
        } else {
            if (m->forwardVel >= 29.0f && m->controller->stickMag > 48.0f) {
                m->vel[1] = 20.0f;
                return set_mario_action(m, ACT_DIVE, 1); //ground dive
            }
            else {
                return set_mario_action(m, ACT_JUMP_KICK, 0); //air kick
            }
            
        }
        break;
    
    case ACTIVE_CARD_AIR_JUMP:
        mario_stop_riding_object(m);
        m->particleFlags |= PARTICLE_MIST_CIRCLE; //little mist circle when you jump
        return set_mario_action(m, ACT_JUMP, 0); //it's an air jump because mario's in the air
        break;
    
    case ACTIVE_CARD_ROCKET_LAUNCH:
        mario_stop_riding_object(m);
        play_sound(SOUND_ACTION_FLYING_FAST, gMarioObject->header.gfx.cameraToObject);
        play_sound(SOUND_OBJ_POUNDING_CANNON, gMarioObject->header.gfx.cameraToObject);
        m->vel[1] += 150.0f;
        m->vel[0] = 0;
        m->vel[2] = 0;
        return set_mario_action(m, ACT_DIVE, 0); //up ya go
        break;
    
    case ACTIVE_CARD_GALAXY_SPIN:
        mario_stop_riding_object(m);
        
        

        if(m->input & INPUT_OFF_FLOOR) {
            //throw in the air if you're holding something
            if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_AIR_THROW, 0); //throw a light thing
            }

            return set_mario_action(m, ACT_GALAXY_SPIN, 0); //spin in the air
        }
        else {
            //throw if you're holding something, instead of spinning
            if (m->heldObj != NULL && m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_HEAVY_THROW, 0); //throw a heavy thing
            }
            else if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_THROWING, 0); //throw a light thing
            }

            return set_mario_action(m, ACT_GROUND_GALAXY_SPIN, 0); //spin on the ground
        }

        break;
    
    case ACTIVE_CARD_WARP_FORWARD:
        mario_stop_riding_object(m);
        //sends mario 160 units forwards, should be able to warp him through a wall with a little bit of leeway
        play_mario_sound(m, SOUND_ACTION_TERRAIN_HEAVY_LANDING, SOUND_MARIO_YAH_WAH_HOO);
        m->pos[0] += 160.0f * sins(m->faceAngle[1]);
        m->pos[2] += 160.0f * coss(m->faceAngle[1]);

        if(m->action == ACT_RIDING_SHELL_GROUND || m->action == ACT_RIDING_SHELL_FALL || m->action == ACT_RIDING_SHELL_JUMP) {
            set_mario_action(m, ACT_IDLE, 0);//failsafe so mario doesn't end up riding nothing
        }
        break;
    
    case ACTIVE_CARD_GROUND_POUND_CROUCH:
        mario_stop_riding_object(m);
        if(m->input & INPUT_OFF_FLOOR) {
            return drop_and_set_mario_action(m, ACT_GROUND_POUND, 0);
        }
        else {
            if(m->forwardVel > 10.0f) {
                return drop_and_set_mario_action(m, ACT_CROUCH_SLIDE, 0); //and you stay crouching if the button's held
            }
            else {
                return drop_and_set_mario_action(m, ACT_START_CROUCHING, 0); //and you stay crouching if the button's held
            }
            
        }
        break;
    
    case ACTIVE_CARD_LONGJUMP:
        mario_stop_riding_object(m);
        return set_mario_action(m, ACT_LONG_JUMP, 0);
        break;
    
    case ACTIVE_CARD_TOTSUGEKI:
        mario_stop_riding_object(m);
        return set_mario_action(m, ACT_TOTSUGEKI, 0);
        break;
    
    case ACTIVE_CARD_BALLOON:
        mario_stop_riding_object(m);
        return set_mario_action(m, ACT_BALLOON, 0);
        break;
    
    case ACTIVE_CARD_BLJ:
        mario_stop_riding_object(m);
        drop_and_set_mario_action(m, ACT_CHARGE_BLJ, 0);
        break;
    
    case ACTIVE_CARD_THROW_BOMB:
        mario_stop_riding_object(m);

        //if you're holding something else, throw it instead of a bomb
        if(m->input & INPUT_OFF_FLOOR) {
            if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_AIR_THROW, 0); //throw a light thing (in the air)
            }
        }
        else {
            if (m->heldObj != NULL && m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_HEAVY_THROW, 0); //throw a heavy thing
            }
            else if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_THROWING, 0); //throw a light thing
            }
        }


        //spawn a bob-omb, put it in mario's hands, and do the throw action
        obj = spawn_object(m->marioObj, MODEL_BLACK_BOBOMB, bhvBobomb);

        obj->oFaceAngleYaw = m->faceAngle[1];
        obj->oPosX = m->pos[0];
        obj->oPosY = m->pos[1];
        obj->oPosZ = m->pos[2];
        obj->oBobombFuseLit = TRUE;

        obj->oHeldState = HELD_HELD;
        m->heldObj = obj;
        obj->parentObj = m->marioObj;

        obj->oBehParams2ndByte = 2; //this parameter will make the bob-omb not respawn

        if(m->input & INPUT_OFF_FLOOR) {
            return set_mario_action(m, ACT_AIR_THROW, 0);
        }
        else {
            return set_mario_action(m, ACT_THROWING, 0);
        }
        
        break;

    case ACTIVE_CARD_SPAWN_TORNADO:
        mario_stop_riding_object(m);
        obj = spawn_object(m->marioObj, MODEL_TWEESTER_CARD, bhvTweester);
        break;

    case ACTIVE_CARD_CRAZY_BOX:
        mario_stop_riding_object(m);
        mario_drop_held_object(m);

        obj = spawn_object(m->marioObj, MODEL_BREAKABLE_BOX, bhvJumpingBox);

        obj->oFaceAngleYaw = m->faceAngle[1];
        obj->oPosX = m->pos[0];
        obj->oPosY = m->pos[1];
        obj->oPosZ = m->pos[2];

        vec3_same(obj->header.gfx.scale, 0.5f);

        obj->oHeldState = HELD_HELD;
        m->heldObj = obj;
        obj->parentObj = m->marioObj;
        
        return set_mario_action(m, ACT_CRAZY_BOX_BOUNCE, 0);
        break;

    case ACTIVE_CARD_SHELL_SPAWN:
        mario_stop_riding_object(m);
        obj = spawn_object(m->marioObj, MODEL_KOOPA_SHELL, bhvKoopaShell);

        obj->oFaceAngleYaw = m->faceAngle[1];
        obj->oPosX = m->pos[0];
        obj->oPosY = m->pos[1];
        obj->oPosZ = m->pos[2];

        obj->oAction = KOOPA_SHELL_ACT_MARIO_RIDING;
        vec3_same(obj->header.gfx.scale, 0.5f);

        m->riddenObj = obj;
        return set_mario_action(m, ACT_RIDING_SHELL_GROUND, 0);
        break;

    case ACTIVE_CARD_CANNON_LAUNCH:
        mario_stop_riding_object(m);
        return drop_and_set_mario_action(m, ACT_IN_CANNON, 0);
        break;
    
    case ACTIVE_CARD_CLOUD_FLOWER:
        mario_stop_riding_object(m);
        obj = spawn_object(m->marioObj, MODEL_CLOUD_PLATFORM, bhvCloudPlatform);

        obj->oFaceAngleYaw = m->faceAngle[1];
        obj->oPosX = m->pos[0];
        obj->oPosY = m->pos[1] - 15.0f;
        obj->oPosZ = m->pos[2];

        m->slideVelX = 0;
        m->slideVelZ = 0;
        m->forwardVel = 0;

        //cap downwards speed so you don't clip through
        if(m->vel[1] < 0) {
            m->vel[1] = 0;
        }

        if(m->input & INPUT_OFF_FLOOR) {
            //throw in the air if you're holding something
            if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
                return set_mario_action(m, ACT_AIR_THROW, 0); //throw a light thing
            }

            return set_mario_action(m, ACT_GALAXY_SPIN, 0); //spin in the air
        }
        else {
            //throw if you're holding something, instead of spinning
            if (m->heldObj != NULL && m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO) {

                return set_mario_action(m, ACT_HEAVY_THROW, 0); //throw a heavy thing
            }
            else if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {

                return set_mario_action(m, ACT_THROWING, 0); //throw a light thing
            }

            return set_mario_action(m, ACT_GROUND_GALAXY_SPIN, 0); //spin on the ground
        }

        break;
    
    case ACTIVE_CARD_UPDRAFT_WIND:
        mario_stop_riding_object(m);
        m->vel[1] = 50.0f;
        return drop_and_set_mario_action(m, ACT_VERTICAL_WIND, 0);
        break;
    
    case ACTIVE_CARD_BREAKDANCE:
        mario_stop_riding_object(m);
        if (m->forwardVel >= 10.0f) {
            m->vel[1] = 20.0f;
            return drop_and_set_mario_action(m, ACT_SLIDE_KICK, 0); //ground dive
        }
        else {
            return drop_and_set_mario_action(m, ACT_PUNCHING, ACT_ARG_PUNCH_SEQUENCE_BREAKDANCE);
        }
        break;
    
    case ACTIVE_CARD_SHOULDER_BASH:
        mario_stop_riding_object(m);
        if(m->input & INPUT_OFF_FLOOR) {
            return drop_and_set_mario_action(m, ACT_SHOULDER_BASH_AIR, 0);
        }
        else {
            return drop_and_set_mario_action(m, ACT_SHOULDER_BASH, 0);
        }
        break;
    
    case ACTIVE_CARD_BACKWARDS_KNOCKBACK:
        mario_stop_riding_object(m);
        if(m->input & INPUT_OFF_FLOOR) {
            m->vel[1] = 30.0f;
            m->forwardVel = 15.0f;
            m->faceAngle[1] += 0x8000; //flip mario around so he flies "backwards" in the direction you were already moving
            return drop_and_set_mario_action(m, ACT_HARD_BACKWARD_AIR_KB, 0);
        }
        else {
            m->forwardVel = 20.0f;
            return drop_and_set_mario_action(m, ACT_HARD_BACKWARD_GROUND_KB, 0);
        }
        break;

    case ACTIVE_CARD_TRIP:
        mario_stop_riding_object(m);
        return drop_and_set_mario_action(m, ACT_HARD_FORWARD_GROUND_KB, 0);
        break;
    
    case ACTIVE_CARD_STUCK_IN_GROUND:
        mario_stop_riding_object(m);
        return drop_and_set_mario_action(m, ACT_HEALING_STUCK_IN_GROUND, 0);
        break;
    
    case ACTIVE_CARD_HEALTH_REFILL:
        play_sound(SOUND_GENERAL_HEART_SPIN, m->marioObj->header.gfx.cameraToObject);
        m->healCounter = 31;
        break;

    case ACTIVE_CARD_WING_CAP:
        mario_stop_riding_object(m);
        m->capTimer = 1800;
        m->flags |= MARIO_WING_CAP | MARIO_CAP_ON_HEAD;

        m->angleVel[1]; //cancel out any angular velocity that might have been stored

        play_sound(SOUND_MENU_STAR_SOUND, m->marioObj->header.gfx.cameraToObject);
        play_sound(SOUND_MARIO_HERE_WE_GO, m->marioObj->header.gfx.cameraToObject);
        play_cap_music(SEQUENCE_ARGS(4, SEQ_EVENT_POWERUP));
        
        return drop_and_set_mario_action(m, ACT_FLYING_TRIPLE_JUMP, 0);
        break;
    
    case ACTIVE_CARD_LOSE_1_HEALTH:
        play_mario_sound(m, SOUND_ACTION_TERRAIN_JUMP, SOUND_MARIO_UH);
        m->hurtCounter += 4;
        break;
    
    case ACTIVE_CARD_REAL_CARD:
        // it doesn't do anything. (except make a little card sound)
        switch (random_u16() % 2)
        {
            case 0:
                play_sound(SOUND_MENU_CARD_1, m->marioObj->header.gfx.cameraToObject); //card sound
                break;
            case 1:
                play_sound(SOUND_MENU_CARD_2, m->marioObj->header.gfx.cameraToObject); //card sound
                break;
        }
        break;
    
    case ACTIVE_CARD_MYSTERY_CARD:        
        switch (random_u16() % 10)
        {
        case 0:
            //lose 2 health
            m->hurtCounter += 8;
            play_sound(SOUND_MM2_AWW, m->marioObj->header.gfx.cameraToObject); //aww
            break;
        case 1:
            //get tripped
            mario_stop_riding_object(m);
            play_sound(SOUND_MM2_AWW, m->marioObj->header.gfx.cameraToObject); //aww
            return drop_and_set_mario_action(m, ACT_HARD_FORWARD_GROUND_KB, 0);
            break;
        case 2:
            //get a shell
            mario_stop_riding_object(m);
            obj = spawn_object(m->marioObj, MODEL_KOOPA_SHELL, bhvKoopaShell);

            obj->oFaceAngleYaw = m->faceAngle[1];
            obj->oPosX = m->pos[0];
            obj->oPosY = m->pos[1];
            obj->oPosZ = m->pos[2];

            obj->oAction = KOOPA_SHELL_ACT_MARIO_RIDING;
            vec3_same(obj->header.gfx.scale, 0.5f);

            m->riddenObj = obj;
            return set_mario_action(m, ACT_RIDING_SHELL_GROUND, 0);
            play_sound(SOUND_MM2_YAY, m->marioObj->header.gfx.cameraToObject); //yay!
            break;
        case 3:
            //10 bucks and a full heal
            m->healCounter = 31;
            spawn_object(m->marioObj, MODEL_SPARKLES, bhvCoinSparklesSpawner);
            m->numCoins += 10;
            if(check_for_passive(PASSIVE_2X_COINS)) {
                m->numCoins += 10; //double coins
            }
            play_sound(SOUND_MM2_YAY, m->marioObj->header.gfx.cameraToObject); //yay!
            break;
        case 4:
            m->flags |= MARIO_VANISH_CAP | MARIO_METAL_CAP | MARIO_WING_CAP;
            m->capTimer = 600;
            
            play_sound(SOUND_MENU_STAR_SOUND, m->marioObj->header.gfx.cameraToObject);
            play_sound(SOUND_MARIO_HERE_WE_GO, m->marioObj->header.gfx.cameraToObject);

            play_cap_music(SEQUENCE_ARGS(4, SEQ_EVENT_METAL_CAP));
            break;
        case 5:
            mario_stop_riding_object(m);
            obj = spawn_object(o, MODEL_EXPLOSION, bhvExplosion);
            obj->oGraphYOffset += 100.0f;

            //doesn't hurt if you have metal cap
            if(!(m->flags & MARIO_METAL_CAP)) {
                m->hurtCounter += 8;
            }
            
            m->vel[1] = 60.0f;
            m->forwardVel = 22.0f;
            return drop_and_set_mario_action(m, ACT_HARD_FORWARD_AIR_KB, 0);
            break;
        case 6:
            mario_stop_riding_object(m);
            play_sound(SOUND_MARIO_HEY_STINKY, m->marioObj->header.gfx.cameraToObject);
            break;
        case 7:
            mario_stop_riding_object(m);
            play_sound(SOUND_ACTION_FLYING_FAST, gMarioObject->header.gfx.cameraToObject);
            play_sound(SOUND_OBJ_POUNDING_CANNON, gMarioObject->header.gfx.cameraToObject);
            play_sound(SOUND_MM2_YAY, m->marioObj->header.gfx.cameraToObject);
            m->vel[1] += 100.0f;
            m->vel[0] = 0;
            m->vel[2] = 0;
            return set_mario_action(m, ACT_DIVE, 0); //up ya go
            break;
        case 8:
            drop_card_from_hand(m);

            if (is_player_hand_empty()) {
                //if this took your last card... die.
                level_trigger_warp(m, WARP_OP_DEATH_INSTANT);
            }
            else {
                play_sound(SOUND_MM2_AWW, m->marioObj->header.gfx.cameraToObject);
            }

            break;
        case 9:
            for (u8 i = 0; i < 5; i++)
            {
                //repair all cards in the hand by 5, except for restore durability cards, to avoid infinite loops
                if(PlayerHand[i].enum_id != ACTIVE_CARD_MYSTERY_CARD) {
                    PlayerHand[i].min_uses += 5;
                    if(PlayerHand[i].min_uses > PlayerHand[i].max_uses) {
                        PlayerHand[i].min_uses = PlayerHand[i].max_uses; //don't overheal
                    }
                }
            }

            play_sound(SOUND_MM2_YAY, m->marioObj->header.gfx.cameraToObject);
            break;
        default:
            break;
        }
        break;
    
    case ACTIVE_CARD_SPHEAL:
        //TODO: Implement this action
        break;
    
    case ACTIVE_CARD_CHARIZARD:
        //TODO: Implement this action
        break;
    
    case ACTIVE_CARD_AMOONGUSS:
        //TODO: Implement this action
        break;
    
    case ACTIVE_CARD_ROCKET_JUMP_DAMAGE:
        mario_stop_riding_object(m);
        obj = spawn_object(o, MODEL_EXPLOSION, bhvExplosion);
        obj->oGraphYOffset += 100.0f;

        //doesn't hurt if you have metal cap
        if(!(m->flags & MARIO_METAL_CAP)) {
            if (!(check_for_passive(PASSIVE_BOMB_JACKET))){
                m->hurtCounter += 8;
                m->invincTimer = 30; //add invincibility frames
            }
        }
        
        m->vel[1] = 60.0f;
        m->forwardVel = 22.0f;
        return drop_and_set_mario_action(m, ACT_HARD_FORWARD_AIR_KB, 0);
        
        break;

    case ACTIVE_CARD_RANDOM_TELEPORT:
        mario_stop_riding_object(m);
        set_mario_action(m, ACT_RANDOM_TELEPORT_FADE_OUT, 0);
        break;

    case ACTIVE_CARD_10_COINS:
        spawn_object(m->marioObj, MODEL_SPARKLES, bhvCoinSparklesSpawner);
        m->numCoins += 10;
        if(check_for_passive(PASSIVE_2X_COINS)) {
            m->numCoins += 10; //double coins
        }
        break;
    
    case ACTIVE_CARD_L_LEVITATE:
        mario_stop_riding_object(m);
        set_mario_action(m, ACT_LEVITATE, 0);
        break;
    
    case ACTIVE_CARD_EXODIA_1:
        check_all_exodia_parts(gMarioState);
        break;
    
    case ACTIVE_CARD_EXODIA_2:
        check_all_exodia_parts(gMarioState);
        break;

    case ACTIVE_CARD_EXODIA_3:
        check_all_exodia_parts(gMarioState);
        break;

    case ACTIVE_CARD_EXODIA_4:
        check_all_exodia_parts(gMarioState);
        break;
    
    case ACTIVE_CARD_SPAWN_ARROW_LIFT:
        mario_stop_riding_object(m);
        if(m->input & INPUT_OFF_FLOOR) {
            obj = spawn_object(m->marioObj, MODEL_ARROW_PLATFORM_CARD, bhvControllablePlatform);

            obj->oFaceAngleYaw = 0;
            obj->oControllablePlatformSingle = 1;
            obj->oPosX = m->pos[0];
            obj->oPosY = m->pos[1] - 15.0f;
            obj->oPosZ = m->pos[2];
        } else {
            obj = spawn_object(m->marioObj, MODEL_ARROW_PLATFORM_CARD, bhvControllablePlatform);

            obj->oFaceAngleYaw = 0;
            obj->oControllablePlatformSingle = 1;
            obj->oPosX = m->pos[0] + (sins(m->faceAngle[1]) * 200.0f);
            obj->oPosY = m->pos[1] + 15.0f;
            obj->oPosZ = m->pos[2] + (coss(m->faceAngle[1]) * 200.0f);
        }

        //cap downwards speed so you don't clip through
        if(m->vel[1] < 0) {
            m->vel[1] = 0;
        }
        
        if(m->input & INPUT_OFF_FLOOR) {
            //throw in the air if you're holding something
            if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
                return set_mario_action(m, ACT_AIR_THROW, 0); //throw a light thing
            }

            return set_mario_action(m, ACT_GALAXY_SPIN, 0); //spin in the air
        }
        else {
            //throw if you're holding something, instead of spinning
            if (m->heldObj != NULL && m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO) {
                return set_mario_action(m, ACT_HEAVY_THROW, 0); //throw a heavy thing
            }
            else if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
                return set_mario_action(m, ACT_THROWING, 0); //throw a light thing
            }

            return set_mario_action(m, ACT_GROUND_GALAXY_SPIN, 0); //spin on the ground
        }
        break;
    
    case ACTIVE_CARD_HEY_STINKY:
        play_sound(SOUND_MARIO_HEY_STINKY, m->marioObj->header.gfx.cameraToObject);
        break;
    
    case ACTIVE_CARD_FORWARD_ROLLOUT:
        mario_stop_riding_object(m);
        return drop_and_set_mario_action(m, m->forwardVel > 0.0f ? ACT_FORWARD_ROLLOUT : ACT_BACKWARD_ROLLOUT,0);
        break;
    
    case ACTIVE_CARD_RESTORE_DURABILITY:
        for (u8 i = 0; i < 5; i++)
        {
            //repair all cards in the hand by 5, except for restore durability cards, to avoid infinite loops
            if(PlayerHand[i].enum_id != ACTIVE_CARD_RESTORE_DURABILITY) {
                PlayerHand[i].min_uses += 5;
                if(PlayerHand[i].min_uses > PlayerHand[i].max_uses) {
                    PlayerHand[i].min_uses = PlayerHand[i].max_uses; //don't overheal
                }
            }
        }
        break;
    
    case ACTIVE_CARD_LAUNCH_TOWARD_STAR:
        mario_stop_riding_object(m);
        //it's a little wonky but mostly works. 
        obj = cur_obj_nearest_object_with_behavior(bhvStar);
        if(obj != NULL) {
            gMarioState->faceAngle[0] = atan2s(sqrtf((obj->oPosY - gMarioObject->oPosY) * (obj->oPosY - gMarioObject->oPosY) + (obj->oPosX - gMarioObject->oPosX) * (obj->oPosX - gMarioObject->oPosX)), -1* (obj->oPosZ - gMarioObject->oPosZ)) + M_PI;
            gMarioState->faceAngle[1] = obj_angle_to_object(gMarioObject, obj);

            f32 cosPitch = coss(m->faceAngle[0]);
            m->forwardVel = 100.0f * cosPitch;

            f32 sinPitch = sins(m->faceAngle[0]);
            m->vel[1] = 50.0f * sinPitch;

            cosPitch *= 120.0f;

            m->pos[0] += cosPitch * sins(m->faceAngle[1]);
            m->pos[1] += 120.0f * sinPitch;
            m->pos[2] += cosPitch * coss(m->faceAngle[1]);

            play_sound(SOUND_ACTION_FLYING_FAST, gMarioObject->header.gfx.cameraToObject);
            play_sound(SOUND_OBJ_POUNDING_CANNON, gMarioObject->header.gfx.cameraToObject);

            gMarioObject->header.gfx.node.flags |= GRAPH_RENDER_ACTIVE;

            set_mario_action(m, ACT_SHOT_FROM_CANNON, 0);
        }

        break;
    
    case ACTIVE_CARD_ALL_3_CAPS:
        m->flags |= MARIO_VANISH_CAP | MARIO_METAL_CAP | MARIO_WING_CAP;
        m->capTimer = 600;
        
        play_sound(SOUND_MENU_STAR_SOUND, m->marioObj->header.gfx.cameraToObject);
        play_sound(SOUND_MARIO_HERE_WE_GO, m->marioObj->header.gfx.cameraToObject);

        play_cap_music(SEQUENCE_ARGS(4, SEQ_EVENT_METAL_CAP));
        break;
    
    case ACTIVE_CARD_PEACH_HOVER:
        mario_stop_riding_object(m);
        if (m->heldObj == NULL) {
            set_mario_action(m, ACT_PEACH_HOVER, 0);
        } else {
            set_mario_action(m, ACT_PEACH_HOVER_HOLD, 0);
        }
        break;

    case ACTIVE_CARD_FLUTTER:
        mario_stop_riding_object(m);
        if (m->heldObj == NULL) {
            return set_mario_action(m, ACT_FLUTTER, 0);
        } else {
            return set_mario_action(m, ACT_FLUTTER_HOLD, 0);
        }
        break;
    case ACTIVE_CARD_BULLET_BILL:
        mario_stop_riding_and_holding(m);
        obj = spawn_object(m->marioObj, MODEL_CARD_BULLET_BILL, bhvCardBulletBill);
        obj->oFaceAngleYaw = m->faceAngle[1];
        obj->oPosX = m->pos[0];
        obj->oPosY = m->pos[1] + 32.0f;
        obj->oPosZ = m->pos[2];
        play_sound(SOUND_ACTION_FLYING_FAST, gMarioObject->header.gfx.cameraToObject);
        play_sound(SOUND_OBJ_POUNDING_CANNON, gMarioObject->header.gfx.cameraToObject);
        play_sound(SOUND_MARIO_HERE_WE_GO, m->marioObj->header.gfx.cameraToObject);
        return set_mario_action(m, ACT_BULLET_BILL, 0);
    
    case ACTIVE_CARD_LAVA_BOOST:
        mario_stop_riding_object(m);
        if (!(m->flags & MARIO_METAL_CAP)) {
            m->hurtCounter += (m->flags & MARIO_CAP_ON_HEAD) ? 12 : 18;
        }
        return drop_and_set_mario_action(m, ACT_LAVA_BOOST, 0);
        break;
    
    case ACTIVE_CARD_CHUCKYA_FRIEND:
        obj = spawn_object(m->marioObj, MODEL_CHUCKYA, bhvChuckya);

        obj->oFaceAngleYaw = m->faceAngle[1];
        obj->oPosX = m->pos[0];
        obj->oPosY = m->pos[1];
        obj->oPosZ = m->pos[2];
        obj->oCloudFwooshMovementRadius = 1;
        obj->oAnimState = 1; //make him friend

        //manually grab mario
        mario_stop_riding_and_holding(m);
        obj->oInteractStatus = INT_STATUS_INTERACTED | INT_STATUS_GRABBED_MARIO;

        m->faceAngle[1] = obj->oMoveAngleYaw;
        m->interactObj  = obj;
        m->usedObj      = obj;

        update_mario_sound_and_camera(m);
        play_sound(SOUND_MARIO_OOOF, m->marioObj->header.gfx.cameraToObject);
        return set_mario_action(m, ACT_GRABBED, 0);
        break;
    
    case ACTIVE_CARD_MAGIC_MIRROR:
        mario_stop_riding_object(m);
        set_mario_action(m, ACT_MAGIC_MIRROR_FADE_OUT, 0);
        break;
    
    case ACTIVE_CARD_THROW_FIREBALL:
        mario_stop_riding_object(m);

        //if you're already holding something, throw that instead
        if(m->input & INPUT_OFF_FLOOR) {
            if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_AIR_THROW, 0); //throw a light thing (in the air)
            }
        }
        else {
            if (m->heldObj != NULL && m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_HEAVY_THROW, 0); //throw a heavy thing
            }
            else if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_THROWING, 0); //throw a light thing
            }
        }

        obj = spawn_object(m->marioObj, MODEL_RED_FLAME, bhvThrownFireball);

        obj->oFaceAngleYaw = m->faceAngle[1];
        obj->oPosX = m->pos[0];
        obj->oPosY = m->pos[1];
        obj->oPosZ = m->pos[2];

        obj->oHeldState = HELD_HELD;
        m->heldObj = obj;
        obj->parentObj = m->marioObj;

        play_sound(SOUND_GENERAL_FLAME_OUT, m->marioObj->header.gfx.cameraToObject);

        if(m->input & INPUT_OFF_FLOOR) {
            return set_mario_action(m, ACT_AIR_THROW, 0);
        }
        else {
            return set_mario_action(m, ACT_THROWING, 0);
        }
        
        break;

    case ACTIVE_CARD_SUPERJUMP:
        mario_stop_riding_object(m);
        return set_mario_action(m, ACT_SUPERJUMP_CROUCH, 0);
        break;
    
    case ACTIVE_CARD_METAL_CAP:
        gMarioState->flags |= (MARIO_METAL_CAP | MARIO_CAP_ON_HEAD);
        m->capTimer = 600;
        play_sound(SOUND_MENU_STAR_SOUND, m->marioObj->header.gfx.cameraToObject);
        play_sound(SOUND_MARIO_HERE_WE_GO, m->marioObj->header.gfx.cameraToObject);

        play_cap_music(SEQUENCE_ARGS(4, SEQ_EVENT_METAL_CAP));
        break;
    
    case ACTIVE_CARD_VANISH_CAP:
        gMarioState->flags |= (MARIO_VANISH_CAP | MARIO_CAP_ON_HEAD);
        m->capTimer = 600;
        play_sound(SOUND_MENU_STAR_SOUND, m->marioObj->header.gfx.cameraToObject);
        play_sound(SOUND_MARIO_HERE_WE_GO, m->marioObj->header.gfx.cameraToObject);

        play_cap_music(SEQUENCE_ARGS(4, SEQ_EVENT_POWERUP));
        break;

    case ACTIVE_CARD_YOSHI_TONGUE:
        mario_stop_riding_object(m);
        
        
        if(m->input & INPUT_OFF_FLOOR) {
            //throw in the air if you're holding something
            if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_AIR_THROW, 0); //throw a light thing
            }

            play_sound(SOUND_MARIO_COUGHING1, m->marioObj->header.gfx.cameraToObject);
            obj = spawn_object(m->marioObj, MODEL_YOSHI_TONGUE_END, bhvYoshiTongue);
            return set_mario_action(m, ACT_AIR_YOSHI_TONGUE, 0); //tongue in the air
        }
        else {
            //throw if you're holding something, instead of tongue
            if (m->heldObj != NULL && m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_HEAVY_THROW, 0); //throw a heavy thing
            }
            else if (m->heldObj != NULL && !(m->heldObj->oInteractionSubtype & INT_SUBTYPE_GRABS_MARIO)) {
                PlayerHand[activatedSlot].min_uses++; //cancel out the card use to make sure it's free
                return set_mario_action(m, ACT_THROWING, 0); //throw a light thing
            }

            play_sound(SOUND_MARIO_COUGHING1, m->marioObj->header.gfx.cameraToObject);
            obj = spawn_object(m->marioObj, MODEL_YOSHI_TONGUE_END, bhvYoshiTongue);
            return set_mario_action(m, ACT_GROUND_YOSHI_TONGUE, 0); //tongue on the ground
        }
        break;
    
    case ACTIVE_CARD_SMW_SPIN_JUMP:
        mario_stop_riding_object(m);
        return drop_and_set_mario_action(m, ACT_SMW_SPIN_JUMP, 0);
        break;

    default:
        break;
    }

    return FALSE;
}

/**
 * Checks a variety of inputs for common transitions between many different
 * actions.
 * But now with card stuff that Kaitlyn wrote.
 */
s32 check_common_action_exits_with_cards(struct MarioState *m) {
    //card order in the hand is A, B, R, Z, Passive
    u8 activatedCardID = 0;
    u8 activatedSlot = 0xFF;

    //slot 0: B
    if (m->input & INPUT_B_PRESSED) {
        if ((PlayerHand[0].card_type != TYPE_EMPTY) && (PlayerHand[0].card_type != TYPE_DEPLETED)) {
            
            activatedCardID = PlayerHand[0].enum_id;
            activatedSlot = 0;
            gCardUsedThisFrame = TRUE;
        }
        else {
                //you don't have a card bub
                if(gCurrLevelNum != LEVEL_HUBWORLD) {
                    play_sound(SOUND_MENU_CAMERA_BUZZ, gGlobalSoundSource);
                }
                
                return FALSE;
        }
    }
    else if (m->input & INPUT_A_PRESSED) {
        if ((PlayerHand[1].card_type != TYPE_EMPTY) && (PlayerHand[1].card_type != TYPE_DEPLETED)) {
            
            activatedCardID = PlayerHand[1].enum_id;
            activatedSlot = 1;
            gCardUsedThisFrame = TRUE;
        }
        else {
                //you don't have a card bub
                if(gCurrLevelNum != LEVEL_HUBWORLD) {
                    play_sound(SOUND_MENU_CAMERA_BUZZ, gGlobalSoundSource);
                }
                return FALSE;
        }
    }
    else if (m->input & INPUT_Z_PRESSED) {
        if ((PlayerHand[2].card_type != TYPE_EMPTY) && (PlayerHand[2].card_type != TYPE_DEPLETED)) {
            
            activatedCardID = PlayerHand[2].enum_id;
            activatedSlot = 2;
            gCardUsedThisFrame = TRUE;
        }
        else {
                //you don't have a card bub
                if(gCurrLevelNum != LEVEL_HUBWORLD) {
                    play_sound(SOUND_MENU_CAMERA_BUZZ, gGlobalSoundSource);
                }
                return FALSE;
        }
    }
    else if (m->input & INPUT_R_PRESSED) {
        if ((PlayerHand[3].card_type != TYPE_EMPTY) && (PlayerHand[3].card_type != TYPE_DEPLETED)) {
            
            activatedCardID = PlayerHand[3].enum_id;
            activatedSlot = 3;
            gCardUsedThisFrame = TRUE;
        }
        else {
                //you don't have a card bub
                if(gCurrLevelNum != LEVEL_HUBWORLD) {
                    play_sound(SOUND_MENU_CAMERA_BUZZ, gGlobalSoundSource);
                }
                return FALSE;
        }
    }
    m->slotPressed = activatedSlot;

    //check if this card's action is doable according to its flags, and if so, do it and decrease the card's uses
    if (m->input & INPUT_OFF_FLOOR) {
        if(activatedSlot != 0xFF) {
            if(PlayerHand[activatedSlot].card_flags & FLAG_CARD_AIR && !gAirMoveUsed) {
                //mario's in the air and the card can be used in the air. (and he hasn't used an air move since last touching ground)
                
                gAirMoveUsed = TRUE;
                PlayerHand[activatedSlot].min_uses--; //subtract a use. cards with the held flag won't discard until their button has been released
                return set_mario_action_from_card(m, PlayerHand[activatedSlot].enum_id, activatedSlot);
            }
            else {
                //tried to activate a non-air card in the air
                play_sound(SOUND_MENU_CAMERA_BUZZ, gGlobalSoundSource);
                return FALSE;
            }
        }
        if(m->heldObj == NULL) {
            return set_mario_action(m, ACT_FREEFALL, 0); //if mario does nothing here he just starts to fall
        }
        else {
            return set_mario_action(m, ACT_HOLD_FREEFALL, 0);
        }

        
    }
    else {
        if(activatedSlot != 0xFF) {
            if(PlayerHand[activatedSlot].card_flags & FLAG_CARD_GROUNDED) {
                //mario's on the ground and the card can be used on the ground.
                PlayerHand[activatedSlot].min_uses--; //subtract a use. cards with the held flag won't discard until their button has been released
                return set_mario_action_from_card(m, PlayerHand[activatedSlot].enum_id, activatedSlot);
            }
            else {
                //tried to activate a non-grounded card on the ground
                play_sound(SOUND_MENU_CAMERA_BUZZ, gGlobalSoundSource);
                return FALSE;
            }
        }
    }
    

    //these can stay as they are, this is core movement and won't be changed
    // also accounts for held objects now
    if(m->heldObj == NULL) {
        if (m->input & INPUT_NONZERO_ANALOG) return set_mario_action(m, ACT_WALKING,       0);
        if (m->input & INPUT_ABOVE_SLIDE   ) return set_mario_action(m, ACT_BEGIN_SLIDING, 0);
    }
    else {
        if (m->input & INPUT_NONZERO_ANALOG) return set_mario_action(m, ACT_HOLD_WALKING,       0);
        if (m->input & INPUT_ABOVE_SLIDE   ) return set_mario_action(m, ACT_HOLD_BEGIN_SLIDING, 0);
    }
    

    
    

    return FALSE;
}


/**
 * Transitions Mario from a submerged action to a walking action.
 */
s32 transition_submerged_to_walking(struct MarioState *m) {
    set_camera_mode(m->area->camera, m->area->camera->defMode, 1);

    vec3_zero(m->angleVel);

    if (m->heldObj == NULL) {
        return set_mario_action(m, ACT_WALKING, 0);
    } else {
        return set_mario_action(m, ACT_HOLD_WALKING, 0);
    }
}

/**
 * Transitions Mario from a submerged action to an airborne action.
 * You may want to change these actions to fit your hack
 */
s32 transition_submerged_to_airborne(struct MarioState *m) {
    set_camera_mode(m->area->camera, m->area->camera->defMode, 1);

    vec3_zero(m->angleVel);

    if (m->heldObj == NULL) {
        if (m->input & INPUT_A_DOWN) return set_mario_action(m, ACT_DIVE, 0);
        else return set_mario_action(m, ACT_FREEFALL, 0);
    } else {
        if (m->input & INPUT_A_DOWN) return set_mario_action(m, ACT_HOLD_JUMP, 0);
        else return set_mario_action(m, ACT_HOLD_FREEFALL, 0);
    }
}

/**
 * This is the transition function typically for entering a submerged action for a
 * non-submerged action. This also applies the water surface camera preset.
 * 
 * basically drown mario and put him back on land
 */
s32 set_water_plunge_action(struct MarioState *m) {
    m->forwardVel = m->forwardVel / 4.0f;
    m->vel[1] = m->vel[1] / 2.0f;

    // m->pos[1] = m->waterLevel - 100; //snap to the surface

    m->faceAngle[2] = 0;

    vec3_zero(m->angleVel);

    if (!(m->action & ACT_FLAG_DIVING)) {
        m->faceAngle[0] = 0;
    }

    // if (m->area->camera->mode != WATER_SURFACE_CAMERA_MODE) {
    //     set_camera_mode(m->area->camera, WATER_SURFACE_CAMERA_MODE, 1);
    // }

    return set_mario_action(m, ACT_WATER_PLUNGE, 0);
}

/**
 * These are the scaling values for the x and z axis for Mario
 * when he is close to unsquishing.
 */
u8 sSquishScaleOverTime[16] = { 0x46, 0x32, 0x32, 0x3C, 0x46, 0x50, 0x50, 0x3C,
                                0x28, 0x14, 0x14, 0x1E, 0x32, 0x3C, 0x3C, 0x28 };

/**
 * Applies the squish to Mario's model via scaling.
 */
void squish_mario_model(struct MarioState *m) {
    if (m->squishTimer != 0xFF) {
        // If no longer squished, scale back to default.
        if (m->squishTimer == 0) {
            vec3f_set(m->marioObj->header.gfx.scale, 1.0f, 1.0f, 1.0f);
        }
        // If timer is less than 16, rubber-band Mario's size scale up and down.
        else if (m->squishTimer <= 16) {
            m->squishTimer -= 1;

            m->marioObj->header.gfx.scale[1] =
                1.0f - ((sSquishScaleOverTime[15 - m->squishTimer] * 0.6f) / 100.0f);
            m->marioObj->header.gfx.scale[0] =
                ((sSquishScaleOverTime[15 - m->squishTimer] * 0.4f) / 100.0f) + 1.0f;

            m->marioObj->header.gfx.scale[2] = m->marioObj->header.gfx.scale[0];
        } else {
            m->squishTimer -= 1;

            vec3f_set(m->marioObj->header.gfx.scale, 1.4f, 0.4f, 1.4f);
        }
    }
}

#ifdef VANILLA_DEBUG
/**
 * Debug function that prints floor normal, velocity, and action information.
 */
void debug_print_speed_action_normal(struct MarioState *m) {
    f32 steepness;
    f32 floor_nY;

    if (gShowDebugText) {
        steepness = sqrtf(sqr(m->floor->normal.x) + sqr(m->floor->normal.z));
        floor_nY = m->floor->normal.y;

        print_text_fmt_int(210, 88, "ANG %d", (atan2s(floor_nY, steepness) * 180.0f) / 32768.0f);

        print_text_fmt_int(210, 72, "SPD %d", m->forwardVel);

        // STA short for "status," the official action name via SMS map.
        print_text_fmt_int(210, 56, "STA %x", (m->action & ACT_ID_MASK));
    }
}
#endif

/**
 * Update the button inputs for Mario.
 */
void update_mario_button_inputs(struct MarioState *m) {
    if(check_for_passive(PASSIVE_XBOX)) {
        if (m->controller->buttonDown    & A_BUTTON) m->input |= INPUT_B_DOWN;
        if (m->controller->buttonPressed & A_BUTTON) m->input |= INPUT_B_PRESSED;
        if (m->controller->buttonDown    & B_BUTTON) m->input |= INPUT_A_DOWN;
        if (m->controller->buttonPressed & B_BUTTON) m->input |= INPUT_A_PRESSED;
        if (m->controller->buttonDown    & Z_TRIG  ) m->input |= INPUT_R_DOWN;
        if (m->controller->buttonPressed & Z_TRIG  ) m->input |= INPUT_R_PRESSED;
        if (m->controller->buttonDown    & R_TRIG  ) m->input |= INPUT_Z_DOWN;
        if (m->controller->buttonPressed & R_TRIG  ) m->input |= INPUT_Z_PRESSED;
    }
    else {
        if (m->controller->buttonDown    & A_BUTTON) m->input |= INPUT_A_DOWN;
        if (m->controller->buttonPressed & A_BUTTON) m->input |= INPUT_A_PRESSED;
        if (m->controller->buttonDown    & B_BUTTON) m->input |= INPUT_B_DOWN;
        if (m->controller->buttonPressed & B_BUTTON) m->input |= INPUT_B_PRESSED;
        if (m->controller->buttonDown    & Z_TRIG  ) m->input |= INPUT_Z_DOWN;
        if (m->controller->buttonPressed & Z_TRIG  ) m->input |= INPUT_Z_PRESSED;
        if (m->controller->buttonDown    & R_TRIG  ) m->input |= INPUT_R_DOWN;
        if (m->controller->buttonPressed & R_TRIG  ) m->input |= INPUT_R_PRESSED;
    }



    // Don't update for these buttons if squished.
    if (m->squishTimer == 0) {

    }

    if (m->input & INPUT_A_PRESSED) {
        m->framesSinceA = 0;
    } else if (m->framesSinceA < 0xFF) {
        m->framesSinceA++;
    }

    if (m->input & INPUT_B_PRESSED) {
        m->framesSinceB = 0;
    } else if (m->framesSinceB < 0xFF) {
        m->framesSinceB++;
    }

    //new set of inputs, so that means a new frame for cards to be used
    gCardUsedThisFrame = FALSE;
}


f32 dizzyX, dizzyY;


/**
 * Updates the joystick intended magnitude.
 */
void update_mario_joystick_inputs(struct MarioState *m) {
    struct Controller *controller = m->controller;
    
    if(check_for_passive(PASSIVE_DS_DPAD)) {
        if(controller->stickY > 8.0f) {
            controller->stickY = 64.0f;
        }
        else if(controller->stickY < -8.0f) {
            controller->stickY = -64.0f;
        }
        else {
            controller->stickY = 0;
        }

        if(controller->stickX > 8.0f) {
            controller->stickX = 64.0f;
        }
        else if(controller->stickX < -8.0f) {
            controller->stickX = -64.0f;
        }
        else {
            controller->stickX = 0;
        }

        if((controller->stickX != 0) && (controller->stickY != 0)) {
            //this is a diagonal, so divide both stick directions by sqrt(2) to pythagorize our way out of this situation
            controller->stickX /= 1.41421f;
            controller->stickY /= 1.41421f;

        }

        controller->stickMag = sqrtf(controller->stickX * controller->stickX + controller->stickY * controller->stickY);
    }

    if(check_for_passive(PASSIVE_REVERSE_CONTROLS)) {
        controller->stickY *= -1.0f;
        controller->stickX *= -1.0f;
    }

    if(check_for_passive(PASSIVE_MIRROR_MODE)) {
        controller->stickX *= -1.0f;
    }

    if(check_for_passive(PASSIVE_DIZZY)) {
        //have the dizzy pos approach its target
        dizzyX = approach_f32_asymptotic(dizzyX, controller->stickX, 0.085f);
        dizzyY = approach_f32_asymptotic(dizzyY, controller->stickY, 0.085f);

        //small deadzone so mario stops moving when the controller is neutral and the dizzy pos catches up
        if((controller->stickX > -10.0f) && (controller->stickX < 10.0f) && (dizzyX > -10.0f) && (dizzyX < 10.0f)) {
            dizzyX = 0;
        }
        if((controller->stickY > -10.0f) && (controller->stickY < 10.0f) && (dizzyY > -10.0f) && (dizzyY < 10.0f)) {
            dizzyY = 0;
        }

        //dizzy pos flops towards the outside edges
        if(dizzyX > 24) {
            dizzyX += 1;
        }
        if(dizzyX < -24) {
            dizzyX -= 1;
        }

        if(dizzyY > 24) {
            dizzyY += 1;
        }
        if(dizzyY < -24) {
            dizzyY -= 1;
        }

        if(dizzyX > 64.0f) {
            dizzyX = 64.0f;
        }
        if(dizzyX < -64.0f) {
            dizzyX = -64.0f;
        }

        if(dizzyY > 64.0f) {
            dizzyY = 64.0f;
        }
        if(dizzyY < -64.0f) {
            dizzyY = -64.0f;
        }

        controller->stickX = dizzyX;
        controller->stickY = dizzyY;
        
        struct MarioBodyState *marioBodyState = m->marioBodyState;
        s16 nextBodyRoll = -(s16)(dizzyX * -140.0f);
        s16 nextBodyPitch = (s16)(dizzyY * -140.0f);
    
        nextBodyRoll  = CLAMP(nextBodyRoll, -DEGREES(30), DEGREES(30));
        nextBodyPitch = CLAMP(nextBodyPitch,         0x0, DEGREES(30));
    
        marioBodyState->torsoAngle[2] = approach_s32(marioBodyState->torsoAngle[2], nextBodyRoll, 0x400, 0x400);
        marioBodyState->torsoAngle[0] = approach_s32(marioBodyState->torsoAngle[0], nextBodyPitch, 0x400, 0x400);

        marioBodyState->headAngle[2] = marioBodyState->torsoAngle[2];
        marioBodyState->headAngle[0] = marioBodyState->torsoAngle[0];

        //update the stick magnitude
        controller->stickMag = sqrtf(controller->stickX * controller->stickX + controller->stickY * controller->stickY);
    }


    f32 mag = ((controller->stickMag / 64.0f) * (controller->stickMag / 64.0f)) * 64.0f;
    


    if (m->squishTimer == 0) {
        m->intendedMag = mag / 2.0f;
    } else {
        if (check_for_passive(PASSIVE_SQUISHED)){
            m->intendedMag = mag / 4.0f;
        } else {
            m->intendedMag = mag / 8.0f;
        }
    }

    if (m->intendedMag > 0.0f) {
        m->intendedYaw = atan2s(-controller->stickY, controller->stickX) + m->area->camera->yaw;
        m->input |= INPUT_NONZERO_ANALOG;
    } else {
        m->intendedYaw = m->faceAngle[1];
    }
}

/**
 * Resolves wall collisions, and updates a variety of inputs.
 */
void update_mario_geometry_inputs(struct MarioState *m) {
    f32 gasLevel;
    f32 ceilToFloorDist;

    f32_find_wall_collision(&m->pos[0], &m->pos[1], &m->pos[2], 60.0f, 50.0f);
    f32_find_wall_collision(&m->pos[0], &m->pos[1], &m->pos[2], 30.0f, 24.0f);

    m->floorHeight = find_floor(m->pos[0], m->pos[1], m->pos[2], &m->floor);



    // If Mario is OOB, move his position to his graphical position (which was not updated)
    // and check for the floor there.
    // This can cause errant behavior when combined with astral projection,
    // since the graphical position was not Mario's previous location.
    if (m->floor == NULL) {
        vec3f_copy(m->pos, m->marioObj->header.gfx.pos);
        m->floorHeight = find_floor(m->pos[0], m->pos[1], m->pos[2], &m->floor);
    }

    m->ceilHeight = find_mario_ceil(m->pos, m->floorHeight, &m->ceil);
    gasLevel = find_poison_gas_level(m->pos[0], m->pos[2]);
    m->waterLevel = find_water_level(m->pos[0], m->pos[2]);

    if(check_for_passive(PASSIVE_HOVERBOOTS) && m->floorHeight < m->waterLevel) {
        m->floorHeight = m->waterLevel;
        
        m->floor = &gWaterSurfacePseudoFloor;
        m->floor->originOffset = -m->floorHeight;
    }

    if (m->floor != NULL) {
        m->floorYaw = atan2s(m->floor->normal.z, m->floor->normal.x);
        m->terrainSoundAddend = mario_get_terrain_sound_addend(m);

        if ((m->pos[1] > m->waterLevel - 40) && mario_floor_is_slippery(m)) {
            m->input |= INPUT_ABOVE_SLIDE;
        }

        if ((m->floor->flags & SURFACE_FLAG_DYNAMIC)
            || (m->ceil && m->ceil->flags & SURFACE_FLAG_DYNAMIC)) {
            ceilToFloorDist = m->ceilHeight - m->floorHeight;

            if ((0.0f <= ceilToFloorDist) && (ceilToFloorDist <= 150.0f)) {
                m->input |= INPUT_SQUISHED;
            }
        }

        //adjusting the sloppiness of being on a floor?
        if (m->pos[1] > m->floorHeight + 25.0f) {
            m->input |= INPUT_OFF_FLOOR;
        }
        else {
            gAirMoveUsed = FALSE;
        }

        if (m->pos[1] < (m->waterLevel - 10)) {
            m->input |= INPUT_IN_WATER;
        }

        //this is where the toxic gas input flag was set
        if (m->pos[1] < (gasLevel - 100.0f)) {
            m->flags |= MARIO_IN_POISON;
        }
        else {
            m->flags &= ~MARIO_IN_POISON;
        }

    } else {
        level_trigger_warp(m, WARP_OP_DEATH);
    }
}

/**
 * Handles Mario's input flags as well as a couple timers.
 */
void update_mario_inputs(struct MarioState *m) {
    m->particleFlags = PARTICLE_NONE;
    m->input = INPUT_NONE;
    m->collidedObjInteractTypes = m->marioObj->collidedObjInteractTypes;
    m->flags &= 0xFFFFFF;

#ifdef PUPPYCAM
    if (gPuppyCam.mode3Flags & PUPPYCAM_MODE3_ENTER_FIRST_PERSON || (gPuppyCam.flags & PUPPYCAM_BEHAVIOUR_FREE && gPuppyCam.debugFlags & PUPPYDEBUG_LOCK_CONTROLS)) {
        m->input = INPUT_FIRST_PERSON;
        return;
    }
#endif

    update_mario_button_inputs(m);
    update_mario_joystick_inputs(m);
    update_mario_geometry_inputs(m);
#ifdef VANILLA_DEBUG
    debug_print_speed_action_normal(m);
#endif
    if (gCameraMovementFlags & CAM_MOVE_C_UP_MODE) {
        if (m->action & ACT_FLAG_ALLOW_FIRST_PERSON) {
            m->input |= INPUT_FIRST_PERSON;
        } else {
            gCameraMovementFlags &= ~CAM_MOVE_C_UP_MODE;
        }
    }

    if (!(m->input & (INPUT_NONZERO_ANALOG | INPUT_A_PRESSED))) {
        m->input |= INPUT_IDLE;
    }


    if (m->wallKickTimer > 0) {
        m->wallKickTimer--;
    }

    if (m->doubleJumpTimer > 0) {
        m->doubleJumpTimer--;
    }
}

/**
 * Set's the camera preset for submerged action behaviors.
 */
void set_submerged_cam_preset_and_spawn_bubbles(struct MarioState *m) {
    f32 heightBelowWater;
    s16 camPreset;

    if ((m->action & ACT_GROUP_MASK) == ACT_GROUP_SUBMERGED) {
        heightBelowWater = (f32)(m->waterLevel - 80) - m->pos[1];
        camPreset = m->area->camera->mode;

        if (m->action & ACT_FLAG_METAL_WATER) {
#ifdef USE_COURSE_DEFAULT_MODE
            // Being metal and in the water uses the default camera mode
            if (camPreset != m->area->camera->defMode) {
                set_camera_mode(m->area->camera, m->area->camera->defMode, 1);
            }
#else
            if (camPreset != CAMERA_MODE_CLOSE) {
                set_camera_mode(m->area->camera, CAMERA_MODE_CLOSE, 1);
            }
#endif
        } else {
            if ((heightBelowWater > 800.0f) && (camPreset != DEEP_WATER_CAMERA_MODE)) {
                set_camera_mode(m->area->camera, DEEP_WATER_CAMERA_MODE, 1);
            }

            if ((heightBelowWater < 400.0f) && (camPreset != WATER_SURFACE_CAMERA_MODE)) {
                set_camera_mode(m->area->camera, WATER_SURFACE_CAMERA_MODE, 1);
            }

            // As long as Mario isn't drowning or at the top
            // of the water with his head out, spawn bubbles.
            if (!(m->action & ACT_FLAG_INTANGIBLE)) {
                if ((m->pos[1] < (f32)(m->waterLevel - 160)) || (m->faceAngle[0] < -0x800)) {
                    m->particleFlags |= PARTICLE_BUBBLE;
                }
            }
        }
    }
}

void drop_card_from_hand(struct MarioState *m) {
    u8 cardSlot = 0;
    struct Object *obj;

    cardSlot = random_u16() % 4;
    obj = spawn_object(m->marioObj, MODEL_CARD, bhvCardDropped);
    obj->oAnimState = 7; //uses card face 7 for this
    

    if(PlayerHand[cardSlot].card_type == TYPE_ACTIVE && PlayerHand[cardSlot].card_flags & FLAG_CARD_GENERATED) {
        obj->oDroppedCardID = PlayerHand[cardSlot].enum_id;
        PlayerHand[cardSlot] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0}; //take a random active card as punishment
        
    }
    else {
        if(PlayerHand[0].card_type == TYPE_ACTIVE && PlayerHand[0].card_flags & FLAG_CARD_GENERATED) {
            obj->oDroppedCardID = PlayerHand[0].enum_id;
            PlayerHand[0] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0}; 
        }
        else if (PlayerHand[1].card_type == TYPE_ACTIVE && PlayerHand[1].card_flags & FLAG_CARD_GENERATED && !(gLoadedCostume == COSTUME_ABC && PlayerHand[1].enum_id == ACTIVE_CARD_BUTTON_LOCK)) {
            //don't try and drop the A button lock card from ABC deck
            obj->oDroppedCardID = PlayerHand[1].enum_id;
            PlayerHand[1] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
        }
        else if (PlayerHand[2].card_type == TYPE_ACTIVE && PlayerHand[2].card_flags & FLAG_CARD_GENERATED) {
            obj->oDroppedCardID = PlayerHand[2].enum_id;
            PlayerHand[2] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
        }
        else if (PlayerHand[3].card_type == TYPE_ACTIVE && PlayerHand[3].card_flags & FLAG_CARD_GENERATED) {
            obj->oDroppedCardID = PlayerHand[3].enum_id;
            PlayerHand[3] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
        }
    }
}

//drops a bunch of coins like sonic when hit
void drop_coins_on_hit(struct MarioState *m) {
    s16 coinsToDrop;

    struct Object *obj;

    
    if(m->numCoins >= 20) {
        coinsToDrop = 20;
    }
    else {
        coinsToDrop = m->numCoins; //otherwise drop everything you have
    }

    m->numCoins -= coinsToDrop;

    while(coinsToDrop > 0) {
        switch (random_u16() % 2)
        {
        case 0:
            //blue coin
            if(coinsToDrop >= 5) {
                obj = spawn_object(m->marioObj, MODEL_BLUE_COIN, bhvDroppedBlueCoin);
                coinsToDrop -= 5;
            }
            else {
                obj = spawn_object(m->marioObj, MODEL_YELLOW_COIN, bhvDroppedYellowCoin);
                coinsToDrop -= 1;
            }
            break;
        
        case 1:
            //yellow coin
            obj = spawn_object(m->marioObj, MODEL_YELLOW_COIN, bhvDroppedYellowCoin);
            coinsToDrop -= 1;
            break;
        }
    }
}

/**
 * Both increments and decrements Mario's HP.
 */
void update_mario_health(struct MarioState *m) {
    s32 terrainIsSnow;

    if (m->health >= 0x100) {
        // When already healing or hurting Mario, Mario's HP is not changed any more here.
        if (((u32) m->healCounter | (u32) m->hurtCounter) == 0) {
            if ((m->flags & MARIO_IN_POISON) && !(m->action & ACT_FLAG_INTANGIBLE)) {
                if (!(m->flags & MARIO_METAL_CAP) && !gDebugLevelSelect) {
                    m->health -= 4;
                }
            } else {
                if ((m->action & ACT_FLAG_SWIMMING) && !(m->action & ACT_FLAG_INTANGIBLE)) {
                    terrainIsSnow = (m->area->terrainType & TERRAIN_MASK) == TERRAIN_SNOW;

                    // When Mario is near the water surface, recover health (unless in snow),
                    // when in snow terrains lose 3 health.
                    // If using the debug level select, do not lose any HP to water.
                    if ((m->pos[1] >= (m->waterLevel - 140)) && !terrainIsSnow) {
                        m->health += 0x1A;
                    } else if (!gDebugLevelSelect) {
                        m->health -= (terrainIsSnow ? 3 : 1);
                    }
                }
            }
        }

        if (m->healCounter > 0) {
            if (!(check_for_passive(PASSIVE_NO_HEAL))){
                m->health += 0x40;
                m->healCounter--;
            } else {
                m->healCounter = 0;
            }
        }
        if (m->hurtCounter > 0) {

            if (gLoadedCostume == STARTER_IRON) {
                m->health = 0;
            }

            if(check_for_passive(PASSIVE_DELICATE) || check_for_passive(PASSIVE_SONIC_RINGS)) {
                if(check_for_passive(PASSIVE_DELICATE)) {
                    if(is_player_hand_empty()) {
                        //if you have no more cards in your hand, get hurt as normal
                        m->health -= 0x40;
                        m->hurtCounter--;
                    }
                    else {
                        drop_card_from_hand(m); //drop a random card instead of taking damage
                        m->hurtCounter = 0;
                    }
                }

                if(check_for_passive(PASSIVE_SONIC_RINGS)) {
                    if(m->numCoins > 0) {
                        //drop a bunch of coins
                        drop_coins_on_hit(m);
                        m->hurtCounter = 0;
                    }
                    else {
                        m->health = 0; //die instantly since you got hit with no coins
                    }
                }  
            } else {
                //normal damage
                m->health -= 0x40;
                m->hurtCounter--;
            }
            
        }

        if (m->health > 0x880) m->health = 0x880;
        if (m->health < 0x100) m->health = 0xFF;

#ifndef BREATH_METER
        // Play a noise to alert the player when Mario is close to drowning.
        if (((m->action & ACT_GROUP_MASK) == ACT_GROUP_SUBMERGED) && (m->health < 0x300)) {
            play_sound(SOUND_MOVING_ALMOST_DROWNING, gGlobalSoundSource);
#if ENABLE_RUMBLE
            if (gRumblePakTimer == 0) {
                gRumblePakTimer = 36;
                if (is_rumble_finished_and_queue_empty()) {
                    queue_rumble_data(3, 30);
                }
            }
        } else {
            gRumblePakTimer = 0;
#endif
        }
#endif
    }
}

#ifdef BREATH_METER
void update_mario_breath(struct MarioState *m) {
    if (m->breath >= 0x100 && m->health >= 0x100) {
        if (m->pos[1] < (m->waterLevel - 140) && !(m->flags & MARIO_METAL_CAP) && !(m->action & ACT_FLAG_INTANGIBLE)) {
            m->breath--;
            if (m->breath < 0x300) {
                // Play a noise to alert the player when Mario is close to drowning.
                play_sound(SOUND_MOVING_ALMOST_DROWNING, gGlobalSoundSource);
#if ENABLE_RUMBLE
                if (gRumblePakTimer == 0) {
                    gRumblePakTimer = 36;
                    if (is_rumble_finished_and_queue_empty()) {
                        queue_rumble_data(3, 30);
                    }
                }
            } else {
                gRumblePakTimer = 0;
#endif
            }
        }
        if (m->breathCounter > 0) {
            m->breath += 0x40;
            m->breathCounter--;
        }
        if (m->breath > 0x880) m->breath = 0x880;
        if (m->breath < 0x100) {
            // If breath is "zero", set health to "zero"
            m->breath =  0xFF;
            m->health =  0xFF;
        }
    }
}
#endif

/**
 * Updates some basic info for camera usage.
 */
void update_mario_info_for_cam(struct MarioState *m) {
    m->marioBodyState->action = m->action;
    m->statusForCamera->action = m->action;

    vec3s_copy(m->statusForCamera->faceAngle, m->faceAngle);

    if (!(m->flags & MARIO_LEDGE_CLIMB_CAMERA)) {
        vec3f_copy(m->statusForCamera->pos, m->pos);
    }
}

/**
 * Resets Mario's model, done every time an action is executed.
 */
void mario_reset_bodystate(struct MarioState *m) {
    struct MarioBodyState *bodyState = m->marioBodyState;

    bodyState->capState = MARIO_HAS_DEFAULT_CAP_OFF;
    bodyState->eyeState = MARIO_EYES_BLINK;
    bodyState->handState = MARIO_HAND_FISTS;
    bodyState->modelState = 0;
    bodyState->wingFlutter = FALSE;

    m->flags &= ~MARIO_METAL_SHOCK;
}

/**
 * Adjusts Mario's graphical height for quicksand.
 */
void sink_mario_in_quicksand(struct MarioState *m) {
    struct Object *marioObj = m->marioObj;

    if (marioObj->header.gfx.throwMatrix) {
        (*marioObj->header.gfx.throwMatrix)[3][1] -= m->quicksandDepth;
    }

    marioObj->header.gfx.pos[1] -= m->quicksandDepth;
}

/**
 * Is a binary representation of the frames to flicker Mario's cap when the timer
 * is running out.
 * 0x4444449249255555
 *
 * Equals [1000]^5 . [100]^8 . [10]^9 . [1] in binary, which is
 * 100010001000100010001001001001001001001001001010101010101010101.
 */
u64 sCapFlickerFrames = 0b100010001000100010001001001001001001001001001010101010101010101;

/**
 * Updates the cap flags mainly based on the cap timer.
 */
u32 update_and_return_cap_flags(struct MarioState *m) {
    u32 flags = m->flags;
    u32 action;

    if (m->capTimer > 0) {
        action = m->action;

        if ((m->capTimer <= 60)
            || ((action != ACT_READING_AUTOMATIC_DIALOG) && (action != ACT_READING_NPC_DIALOG)
                && (action != ACT_READING_SIGN) && (action != ACT_IN_CANNON))) {
            m->capTimer -= 1;
        }

        if (m->capTimer == 0) {
            stop_cap_music();

            m->flags &= ~MARIO_SPECIAL_CAPS;
            if (!(m->flags & MARIO_CAPS)) {
                m->flags &= ~MARIO_CAP_ON_HEAD;
            }
        }

        if (m->capTimer == 60) {
            fadeout_cap_music();
        }

        // This code flickers the cap through a long binary string, increasing in how
        // common it flickers near the end.
        if ((m->capTimer < 64) && ((1ULL << m->capTimer) & sCapFlickerFrames)) {
            flags &= ~MARIO_SPECIAL_CAPS;
            if (!(flags & MARIO_CAPS)) {
                flags &= ~MARIO_CAP_ON_HEAD;
            }
        }
    }

    return flags;
}

/**
 * Updates the Mario's cap, rendering, and hitbox.
 */
void mario_update_hitbox_and_cap_model(struct MarioState *m) {
    struct MarioBodyState *bodyState = m->marioBodyState;
    s32 flags = update_and_return_cap_flags(m);

    if (flags & MARIO_VANISH_CAP) {
        bodyState->modelState = MODEL_STATE_NOISE_ALPHA;
    }

    if (flags & (MARIO_METAL_CAP | MARIO_METAL_SHOCK)) {
        bodyState->modelState |= MODEL_STATE_METAL;
    }

    //! (Pause buffered hitstun) Since the global timer increments while paused,
    //  this can be paused through to give continual invisibility. This leads to
    //  no interaction with objects.
    if ((m->invincTimer >= 3) && (gGlobalTimer & 1)) {
        m->marioObj->header.gfx.node.flags |= GRAPH_RENDER_INVISIBLE;
    }

    if (flags & MARIO_CAP_IN_HAND) {
        if (flags & MARIO_WING_CAP) {
            bodyState->handState = MARIO_HAND_HOLDING_WING_CAP;
        } else {
            bodyState->handState = MARIO_HAND_HOLDING_CAP;
        }
    }

    if (flags & MARIO_CAP_ON_HEAD) {
        if (flags & MARIO_WING_CAP) {
            bodyState->capState = MARIO_HAS_WING_CAP_ON;
        } else {
            bodyState->capState = MARIO_HAS_DEFAULT_CAP_ON;
        }
    }

    // Short hitbox for crouching/crawling/etc.
    if (m->action & ACT_FLAG_SHORT_HITBOX) {
        m->marioObj->hitboxHeight = 100.0f;
    } else {
        m->marioObj->hitboxHeight = 160.0f;
    }

    if(check_for_passive(PASSIVE_INVISIBLE)) {
        m->fadeWarpOpacity = 0;
        m->flags |= MARIO_TELEPORTING;
    }

    if ((m->flags & MARIO_TELEPORTING) && (m->fadeWarpOpacity != MODEL_STATE_MASK)) {
        bodyState->modelState &= ~MODEL_STATE_MASK;
        bodyState->modelState |= (MODEL_STATE_ALPHA | m->fadeWarpOpacity);
    }
}




//makes chaos mario's model colours be rainbow
void update_chaos_mario_model(void) {
    if(gLoadedCostume != STARTER_CHAOS) {
        return;
    }
}

/**
 * An unused and possibly a debug function. Z + another button input
 * sets Mario with a different cap.
 */
UNUSED static void debug_update_mario_cap(u16 button, s32 flags, u16 capTimer, u16 capMusic) {
    // This checks for Z_TRIG instead of Z_DOWN flag
    // (which is also what other debug functions do),
    // so likely debug behavior rather than unused behavior.
    if ((gPlayer1Controller->buttonDown & Z_TRIG) && (gPlayer1Controller->buttonPressed & button)
        && !(gMarioState->flags & flags)) {
        gMarioState->flags |= (flags + MARIO_CAP_ON_HEAD);

        if (capTimer > gMarioState->capTimer) {
            gMarioState->capTimer = capTimer;
        }

        play_cap_music(capMusic);
    }
}

#if ENABLE_RUMBLE
void queue_rumble_particles(struct MarioState *m) {
    if (m->particleFlags & PARTICLE_HORIZONTAL_STAR) {
        queue_rumble_data(5, 80);
    } else if (m->particleFlags & PARTICLE_VERTICAL_STAR) {
        queue_rumble_data(5, 80);
    } else if (m->particleFlags & PARTICLE_TRIANGLE) {
        queue_rumble_data(5, 80);
    }
    if (m->heldObj && m->heldObj->behavior == segmented_to_virtual(bhvBobomb)) {
        reset_rumble_timers_slip();
    }
}
#endif

/**
 * Main function for executing Mario's behavior. Returns particleFlags.
 */
s32 execute_mario_action(UNUSED struct Object *obj) {
    s32 inLoop = TRUE;

    // Updates once per frame:
    vec3f_get_dist_and_angle(gMarioState->prevPos, gMarioState->pos, &gMarioState->moveSpeed, &gMarioState->movePitch, &gMarioState->moveYaw);
    vec3f_get_lateral_dist(gMarioState->prevPos, gMarioState->pos, &gMarioState->lateralSpeed);
    vec3f_copy(gMarioState->prevPos, gMarioState->pos);

    if (gMarioState->action) {
#ifdef ENABLE_DEBUG_FREE_MOVE
        if (
            (gMarioState->controller->buttonDown & U_JPAD) &&
            !(gMarioState->controller->buttonDown & L_TRIG)
        ) {
            set_camera_mode(gMarioState->area->camera, CAMERA_MODE_8_DIRECTIONS, 1);
            set_mario_action(gMarioState, ACT_DEBUG_FREE_MOVE, 0);
        }
#endif
#ifdef ENABLE_CREDITS_BENCHMARK
        static s32 startedBenchmark = FALSE;
        if (!startedBenchmark) {
            set_mario_action(gMarioState, ACT_IDLE, 0);
            level_trigger_warp(gMarioState, WARP_OP_CREDITS_START);
            startedBenchmark = TRUE;
        }
#endif

        gMarioState->marioObj->header.gfx.node.flags &= ~GRAPH_RENDER_INVISIBLE;
        mario_reset_bodystate(gMarioState);
        update_mario_inputs(gMarioState);

#ifdef PUPPYCAM
        if (!(gPuppyCam.flags & PUPPYCAM_BEHAVIOUR_FREE)) {
#endif
        mario_handle_special_floors(gMarioState);
#ifdef PUPPYCAM
        }
#endif
        mario_process_interactions(gMarioState);

        // If Mario is OOB, stop executing actions.
        if (gMarioState->floor == NULL) {
            return ACTIVE_PARTICLE_NONE;
        }

        // The function can loop through many action shifts in one frame,
        // which can lead to unexpected sub-frame behavior. Could potentially hang
        // if a loop of actions were found, but there has not been a situation found.
        while (inLoop) {
            switch (gMarioState->action & ACT_GROUP_MASK) {
                case ACT_GROUP_STATIONARY: inLoop = mario_execute_stationary_action(gMarioState); break;
                case ACT_GROUP_MOVING:     inLoop = mario_execute_moving_action(gMarioState);     break;
                case ACT_GROUP_AIRBORNE:   inLoop = mario_execute_airborne_action(gMarioState);   break;
                case ACT_GROUP_SUBMERGED:  inLoop = mario_execute_submerged_action(gMarioState);  break;
                case ACT_GROUP_CUTSCENE:   inLoop = mario_execute_cutscene_action(gMarioState);   break;
                case ACT_GROUP_AUTOMATIC:  inLoop = mario_execute_automatic_action(gMarioState);  break;
                case ACT_GROUP_OBJECT:     inLoop = mario_execute_object_action(gMarioState);     break;
            }
        }

        handle_passive_cards();

        sink_mario_in_quicksand(gMarioState);
        squish_mario_model(gMarioState);
        // set_submerged_cam_preset_and_spawn_bubbles(gMarioState);
        update_mario_health(gMarioState);

        update_mario_info_for_cam(gMarioState);
        mario_update_hitbox_and_cap_model(gMarioState);

        update_chaos_mario_model();

        // Both of the wind handling portions play wind audio only in
        // non-Japanese releases.
        if (gMarioState->floor->type == SURFACE_HORIZONTAL_WIND) {
            spawn_wind_particles(0, (gMarioState->floor->force << 8));
            play_sound(SOUND_ENV_WIND2, gMarioState->marioObj->header.gfx.cameraToObject);
        }

        if (gMarioState->floor->type == SURFACE_VERTICAL_WIND) {
            spawn_wind_particles(1, 0);
            play_sound(SOUND_ENV_WIND2, gMarioState->marioObj->header.gfx.cameraToObject);
        }

        play_infinite_stairs_music();

        if(!(gMarioState->input & INPUT_OFF_FLOOR) && check_for_passive(PASSIVE_GLUE_MAN) && (gMarioState->action != ACT_GRABBED)) {
            cur_obj_align_gfx_with_floor(); //stick to the floor
            // align_with_floor(gMarioState);
        }

        //spawn mario maker spam spawner
        if (check_for_passive(PASSIVE_MAKER_SPAM)) {
            gSpeedAccumulator += absf(gMarioState->forwardVel);
            if(gSpeedAccumulator >= 1000.0f) {
                //play an effect after roughly 200 units of movement
                gMarioState->particleFlags |= PARTICLE_MAKER_SPAM;
                gSpeedAccumulator = random_f32_around_zero(250.0f); //little variance 
            }
        }
        else {
            gMarioState->particleFlags &= ~PARTICLE_MAKER_SPAM;
        }

        //no particles on the surface for submerged metal mario
        if(gMarioState->flags & MARIO_SUBMERGED) {
            gMarioState->particleFlags &= ~(PARTICLE_WAVE_TRAIL | PARTICLE_SHALLOW_WATER_WAVE | PARTICLE_SHALLOW_WATER_SPLASH);
        }


        //bubbles underwater
        if (!(gMarioState->action & ACT_FLAG_INTANGIBLE) && gMarioState->flags & MARIO_SUBMERGED) {
            if ((gMarioState->pos[1] < (f32)(gMarioState->waterLevel - 160)) || (gMarioState->faceAngle[0] < -0x800)) {
                gMarioState->particleFlags |= PARTICLE_BUBBLE;
                
            }
            if(gMarioState->flags & MARIO_SUBMERGED) {
                if((gMarioState->forwardVel > 35.0f || absf(gMarioState->vel[1]) > 35.0f) && gGlobalTimer & 0x1) {
                    gMarioState->particleFlags |= PARTICLE_PLUNGE_BUBBLE; //spawn plunge bubbles if mario's moving fast enough underwater
                }
            }
        }

        gMarioState->marioObj->oInteractStatus = INT_STATUS_NONE;

        return gMarioState->particleFlags;
    }

    return ACTIVE_PARTICLE_NONE;
}

/**************************************************
 *                  INITIALIZATION                *
 **************************************************/

void init_mario(void) {
    u8 *texture_location_in_ram;
    gMarioState->actionTimer = 0;
    gMarioState->framesSinceA = 0xFF;
    gMarioState->framesSinceB = 0xFF;

    gMarioState->invincTimer = 0;

    gMarioState->flags = (MARIO_NORMAL_CAP | MARIO_CAP_ON_HEAD);

    gMarioState->forwardVel = 0.0f;
    gMarioState->squishTimer = 0;

    gMarioState->hurtCounter = 0;
    gMarioState->healCounter = 0;

    gMarioState->capTimer = 0;
    gMarioState->quicksandDepth = 0.0f;

    gMarioState->heldObj = NULL;
    gMarioState->riddenObj = NULL;
    gMarioState->usedObj = NULL;

    gMarioState->waterLevel = find_water_level(gMarioSpawnInfo->startPos[0], gMarioSpawnInfo->startPos[2]);

    gMarioState->area = gCurrentArea;
    gMarioState->marioObj = gMarioObject;
    gMarioState->marioObj->header.gfx.animInfo.animID = -1;
    vec3s_copy(gMarioState->faceAngle, gMarioSpawnInfo->startAngle);
    vec3_zero(gMarioState->angleVel);
    vec3s_to_vec3f(gMarioState->pos, gMarioSpawnInfo->startPos);
    vec3f_copy(gMarioState->prevPos, gMarioState->pos);
    vec3_zero(gMarioState->vel);
    gMarioState->floorHeight =
        find_floor(gMarioState->pos[0], gMarioState->pos[1], gMarioState->pos[2], &gMarioState->floor);

    if (gMarioState->pos[1] < gMarioState->floorHeight) {
        gMarioState->pos[1] = gMarioState->floorHeight;
    }

    gMarioState->marioObj->header.gfx.pos[1] = gMarioState->pos[1];

    gMarioState->action =
        (gMarioState->pos[1] <= (gMarioState->waterLevel - 100)) ? ACT_WATER_IDLE : ACT_IDLE;

    mario_reset_bodystate(gMarioState);
    update_mario_info_for_cam(gMarioState);
    gMarioState->marioBodyState->punchState = 0;

    vec3f_copy(&gMarioState->marioObj->oPosVec, gMarioState->pos);
    vec3s_to_vec3i(&gMarioState->marioObj->oMoveAngleVec, gMarioState->faceAngle);

    vec3f_copy(gMarioState->marioObj->header.gfx.pos, gMarioState->pos);
    vec3s_set(gMarioState->marioObj->header.gfx.angle, 0, gMarioState->faceAngle[1], 0);

    if(gCurrLevelNum == LEVEL_HUBWORLD) {
        discard_passive(gCurrPassive);
        discard_passive(gPermaPassives[0]);
        discard_passive(gPermaPassives[1]);
        discard_passive(gPermaPassives[2]);
        gCurrPassive = 0;
        texture_location_in_ram = segmented_to_virtual(card_static_CardFace_4_rgba16);
        dma_read(texture_location_in_ram, (gCurrPassive)*(11520)+passive_card_face_textures, (gCurrPassive)*(11520)+passive_card_face_textures+(11520));
    }

}

void init_mario_from_save_file(void) {
    gMarioState->playerID = 0;
    gMarioState->flags = MARIO_NONE;
    gMarioState->action = ACT_UNINITIALIZED;
    gMarioState->spawnInfo = &gPlayerSpawnInfos[0];
    gMarioState->statusForCamera = &gPlayerCameraState[0];
    gMarioState->marioBodyState = &gBodyStates[0];
    gMarioState->controller = &gControllers[0];
    gMarioState->animList = &gMarioAnimsBuf;

    gMarioState->numCoins = 0;
    gMarioState->numStars = save_file_get_total_star_count(0, COURSE_MIN - 1, COURSE_MAX - 1);
    gMarioState->slotPressed = 0;

    gMarioState->numLives = save_file_get_lives();

    gMarioState->health = 0x880;

    gMarioState->prevNumStarsForDialog = gMarioState->numStars;
    gMarioState->animYTrans = 0xBD;

    gHudDisplay.wedges = 8;

    gTotalCoins = save_file_get_total_coins();

    gTotalSpentCoins = save_file_get_spent_coins();
    gTotalCollectedCoins = save_file_get_collected_coins();

    gHudDisplay.coins = gTotalCoins; //initialize the hud coins to the total coin count when warping to hubworld

    gLoadedCostume = save_file_get_deck();

    u8 *texture_location_in_ram;
    //load deck back texture
    texture_location_in_ram = segmented_to_virtual(card_static_MarioDeck_rgba16);
    dma_read(texture_location_in_ram, ((gLoadedCostume)*(11520))+deck_face_textures, ((gLoadedCostume)*(11520))+deck_face_textures+(11520));
    
}
