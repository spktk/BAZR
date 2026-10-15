//star lump

extern void scroll_StarLump_StarLump_mesh_layer_1_vtx_0();
extern void scroll_JollyRogerBayRemix_level_geo_StarLump();

#include "levels/JollyRogerBayRemix/StarLump/geo_header.h"
#include "levels/JollyRogerBayRemix/header.h"

//if jrbr is reimported, put this at the end of its spline.inc.c
/*
const Trajectory *const jrbr_trajectory_lump[] = {
    JollyRogerBayRemix_area_1_spline_jrbr_lump_trajectory_0, JollyRogerBayRemix_area_1_spline_jrbr_lump_trajectory_1,
    JollyRogerBayRemix_area_1_spline_jrbr_lump_trajectory_2, JollyRogerBayRemix_area_1_spline_jrbr_lump_trajectory_3,
    JollyRogerBayRemix_area_1_spline_jrbr_lump_trajectory_4, JollyRogerBayRemix_area_1_spline_jrbr_lump_trajectory_5,
	JollyRogerBayRemix_area_1_spline_jrbr_lump_trajectory_6, JollyRogerBayRemix_area_1_spline_jrbr_lump_trajectory_7,
	JollyRogerBayRemix_area_1_spline_jrbr_lump_trajectory_8, JollyRogerBayRemix_area_1_spline_jrbr_lump_trajectory_9,
	JollyRogerBayRemix_area_1_spline_jrbr_lump_trajectory_10, JollyRogerBayRemix_area_1_spline_jrbr_lump_trajectory_11,
};
*/

static struct ObjectHitbox sLumpHitbox = {
    /* interactType:      */ INTERACT_BOUNCE_TOP,
    /* downOffset:        */ 0,
    /* damageOrCoinValue: */ 0,
    /* health:            */ 0,
    /* numLootCoins:      */ -1,
    /* radius:            */ 160,
    /* height:            */ 80,
    /* hurtboxRadius:     */ 50,
    /* hurtboxHeight:     */ 30,
};

/**
 * Attack handlers for unshelled koopa and tiny shelled koopa.
 */
static u8 sLumpAttackHandlers[] = {
    /* ATTACK_PUNCH:                 */ ATTACK_HANDLER_SQUISHED,
    /* ATTACK_KICK_OR_TRIP:          */ ATTACK_HANDLER_SQUISHED,
    /* ATTACK_FROM_ABOVE:            */ ATTACK_HANDLER_SQUISHED,
    /* ATTACK_GROUND_POUND_OR_TWIRL: */ ATTACK_HANDLER_SQUISHED,
    /* ATTACK_FAST_ATTACK:           */ ATTACK_HANDLER_SQUISHED,
    /* ATTACK_FROM_BELOW:            */ ATTACK_HANDLER_NOP,
    /* ATTACK_SPIN_JUMPED:           */ ATTACK_HANDLER_SPIN_JUMPED,
};


void starlump_scroll_texture() {
	int i = 0;
	int count = 25;
	int width = 64 * 0x20;
	int height = 32 * 0x20;

	static int currentX = 0;
	int deltaX;
	static int currentY = 0;
	int deltaY;

	Vtx *vertices = segmented_to_virtual(StarLump_StarLump_mesh_layer_1_vtx_0);

    //one texture repetition is either Width or Height


	deltaX = (int)(((o->oHomeX - o->oPosX) / -1600.0f) * (f32)width);
	deltaY = (int)(((o->oHomeZ - o->oPosZ) / -1600.0f) * (f32)height);


    //keep within the UV bounds
	if (absi(currentX) > width) {
		deltaX -= (int)(absi(currentX) / width) * width * signum_positive(deltaX);
	}
	if (absi(currentY) > height) {
		deltaY -= (int)(absi(currentY) / height) * height * signum_positive(deltaY);
	}

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] += deltaX;
		vertices[i].n.tc[1] += deltaY;
	}
	currentX += deltaX;
    currentY += deltaY;
}






/**
 * Behavior for LUMP (everyone's favorite pile of sand).
 */



/**
 * Helper function that finds the waypoint that is both within 800 units of LUMP
 * and furthest from Mario's current location.
 */
s32 bhv_lump_find_furthest_waypoint_to_mario(void) {
    s8 i;
    Vec3s pos;
    s16 furthestWaypointIndex = -1;
    f32 furthestWaypointDistance = -10000.0f;
    f32 distanceToMario;
    struct Waypoint **pathBase = segmented_to_virtual(&jrbr_trajectory_lump);
    f32 dx, dz;

    f32 deltax;
    f32 deltaz;
    

    // for each trajectory in the list...
    for (i = 0; i < 12; i++) {
        struct Waypoint *waypoint = segmented_to_virtual(pathBase[i]);
        vec3s_copy(pos, waypoint->pos);
        deltax = (f32)pos[0] - o->oPosX;
        deltaz = (f32)pos[2] - o->oPosZ;

        // Is the first waypoint within 400 units of LUMP?
        if((deltax * deltax + deltaz * deltaz) < 640000) {

        // if (is_point_close_to_object(o, pos[0], pos[1], pos[2], 20)) {
            // Is this further from Mario than the last waypoint?
            dx = pos[0] - gMarioObject->header.gfx.pos[0];
            dz = pos[2] - gMarioObject->header.gfx.pos[2];
            distanceToMario = sqr(dx) + sqr(dz);
            if (furthestWaypointDistance < distanceToMario) {
                furthestWaypointIndex = i;
                furthestWaypointDistance = distanceToMario;
            }
        }
    }

    // Set LUMP's next waypoint to be the closest waypoint to Mario.
    o->oMipsStartWaypointIndex = furthestWaypointIndex;
    return (s16) o->oMipsStartWaypointIndex;
}

/**
 * Wait until Mario comes close, then resume following our path.
 */
void bhv_lump_act_wait_for_nearby_mario(void) {
    o->oForwardVel = approach_f32_asymptotic(o->oForwardVel, 0.0f, 0.1f); //skid to a halt
    
    object_step();

    
    // If Mario is within 600 units...
    if (o->oDistanceToMario < 600.0f) {
        // If we fail to find a suitable waypoint...
        if (bhv_lump_find_furthest_waypoint_to_mario() == -1) {
            // Call it quits.
            o->oAction = MIPS_ACT_IDLE;
        } else {
            // Resume path following.
            
            o->oAction = MIPS_ACT_FOLLOW_PATH;
        }
    }
}

/**
 * Continue to follow our path around the beach area.
 */
void bhv_lump_act_follow_path(void) {
    // Retrieve current waypoint.
    struct Waypoint **pathBase = segmented_to_virtual(&jrbr_trajectory_lump);
    struct Waypoint *waypoint = segmented_to_virtual(*(pathBase + o->oMipsStartWaypointIndex));

    // Set start waypoint and follow the path from there.
    o->oPathedStartWaypoint = waypoint;
    s32 followStatus = cur_obj_follow_path();



    // If we are at the end of the path, do idle animation and wait for Mario.
    if (followStatus == PATH_REACHED_END) {
        o->oAction = MIPS_ACT_WAIT_FOR_NEARBY_MARIO;
    }
    else {
        // Update velocity and angle and do movement.
        o->oForwardVel = o->oMipsForwardVelocity;
        o->oMoveAngleYaw = o->oPathedTargetYaw;
        object_step();
    }

    
    // Play sounds during walk animation.
    
}


/**
 * Idle loop, if LUMP can't find a path and gives up
 */
void bhv_lump_act_idle(void) {
    o->oForwardVel = 0.0f;
    object_step();
}


static s32 approach_f32_ptr(f32 *px, f32 target, f32 delta) {
    if (*px > target) {
        delta = -delta;
    }

    *px += delta;

    if ((*px - target) * delta >= 0) {
        *px = target;
        return TRUE;
    }
    return FALSE;
}


void bhv_lump_act_squished(void) {

    o->header.gfx.scale[1] = approach_f32_asymptotic(o->header.gfx.scale[1], 0.1f, 0.1f); //squash down
    o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], 1.5f, 0.1f); //squish out
    o->header.gfx.scale[2] = o->header.gfx.scale[0];



    if (o->oTimer >= 16) {
        spawn_default_star(o->oPosX, o->oPosY + 150.0f ,o->oPosZ);
        spawn_mist_particles_with_sound(o->oDeathSound);
        obj_mark_for_deletion(o);
    }
    
}


void lump_check_interactions(void) {
    obj_set_hitbox(o, &sLumpHitbox);
    s32 attackType;
    attackType = o->oInteractStatus & INT_STATUS_ATTACK_MASK;

    switch (sLumpAttackHandlers[attackType - 1]) {
        case ATTACK_HANDLER_NOP:
            break;

        case ATTACK_HANDLER_SQUISHED:
            cur_obj_play_sound_2(SOUND_OBJ_STOMPED);
            o->oAction = OBJ_ACT_SQUISHED;
            break;
        
        case ATTACK_HANDLER_SPIN_JUMPED:
            cur_obj_play_sound_2(SOUND_OBJ_STOMPED);
            o->oAction = OBJ_ACT_SQUISHED;
            break;

    }

    o->oInteractStatus = INT_STATUS_NONE;
}


//scroll UVs so U = X, V = Y
//lump is a 200 unit by 200 unit square, so mapping its coords from -100 xy= 0 UV, and +100 xy = 1 UV
void bhv_starlump_init(void){
    o->oHomeX += 400; //just to line up the UVs

    obj_set_hitbox(o, &sLumpHitbox);

    o->oDeathSound = SOUND_OBJ_ENEMY_DEFEAT_SHRINK;
    //from mips
    o->oMipsForwardVelocity = 60.0f;
    o->oGravity = 15.0f;
    o->oFriction = 0.89f;
    o->oBuoyancy = 1.2f;


    u8 starFlags = save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gCurrCourseNum));
    if(starFlags & (1 << (GET_BPARAM1(o->oBehParams)))) {
        //no lump if you got its star already
        o->activeFlags = ACTIVE_FLAG_DEACTIVATED;
    }
}


void bhv_starlump_loop(void){
    // print_text_fmt_int(20, 20, "waypoint %d", o->oMipsStartWaypointIndex);
    switch (o->oAction)
    {
        case MIPS_ACT_WAIT_FOR_NEARBY_MARIO:
            bhv_lump_act_wait_for_nearby_mario();
            break;

        case MIPS_ACT_FOLLOW_PATH:
            bhv_lump_act_follow_path();
            break;

        case MIPS_ACT_IDLE:
            bhv_lump_act_idle(); 
            break;

        case OBJ_ACT_SQUISHED:
            //it's been attacked, dispense the star and die
            bhv_lump_act_squished();
            break;
    }
    //handle attacks
    lump_check_interactions();

    //play sand sounds while moving
    if (o->oForwardVel > 10.0f) {
        cur_obj_play_sound_1(SOUND_ENV_MOVING_SAND_SNOW);
    }

    //scroll texture, then update Home Pos
    starlump_scroll_texture();
    o->oHomeX = o->oPosX;
    o->oHomeZ = o->oPosZ;
}