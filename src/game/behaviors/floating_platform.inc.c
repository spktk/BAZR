// floating_platform.inc.c


void bhv_floating_platform_normals_init(void) {
    //vec3f_set(&o->oFloatingPlatformNormalVec, 0.0f, 1.0f, 0.0f);
    //mtxf_align_terrain_normal(o->transform, &o->oFloatingPlatformNormalVec, &o->oPosVec, o->oFaceAngleYaw);
    obj_orient_graph(o, 0.0f, 1.0f, 0.0f);
}

f32 floating_platform_find_home_y(void) {
    struct Surface *floor;
    f32 waterLevel  = find_water_level(o->oPosX, o->oPosZ);
    f32 floorHeight = find_floor(o->oPosX, o->oPosY, o->oPosZ, &floor);

    if (waterLevel > floorHeight + o->oFloatingPlatformHeightOffset) {
        o->oFloatingPlatformIsOnFloor = FALSE;
        return (waterLevel + o->oFloatingPlatformHeightOffset);
    } else {
        o->oFloatingPlatformIsOnFloor = TRUE;
        return (floorHeight + o->oFloatingPlatformHeightOffset);
    }
}

void floating_platform_act_move_to_home(void) {

    Vec3f targetNormal;
    // Mat4 *transform = &o->transform;

    if (gMarioObject->platform == o) {
        /*f32 dx = gMarioObject->header.gfx.pos[0] - o->oPosX;
        f32 dz = gMarioObject->header.gfx.pos[2] - o->oPosZ;
        f32 cy = coss(-o->oMoveAngleYaw);
        f32 sy = sins(-o->oMoveAngleYaw);
        o->oFaceAnglePitch = ((dz * cy) + (dx * sy)) * 2;
        o->oFaceAngleRoll = -((dx * cy) + (dz * sy)) * 2;
        */
        //Bullshit
        targetNormal[0] = gMarioStates[0].pos[0] - o->oPosX;
        targetNormal[2] = gMarioStates[0].pos[2] - o->oPosZ;
        targetNormal[1] = 500.0f;
        vec3f_normalize(targetNormal);

        o->oVelY -= 1.0f;
        if (o->oVelY < 0.0f) {
            o->oVelY = 0.0f;
        }

        o->oFloatingPlatformMarioWeightWobbleOffset += o->oVelY;
        if (o->oFloatingPlatformMarioWeightWobbleOffset > 90.0f) {
            o->oFloatingPlatformMarioWeightWobbleOffset = 90.0f;
        }
    } else {
        /*o->oFaceAnglePitch /= 2;
        o->oFaceAngleRoll /= 2;*/
        // Target normal is directly upwards when Mario is not on the platform.
        vec3f_set(targetNormal, 0.0f, 1.0f, 0.0f);

        o->oFloatingPlatformMarioWeightWobbleOffset -= 5.0f;

        o->oVelY = 10.0f;

        if (o->oFloatingPlatformMarioWeightWobbleOffset < 0.0f) {
            o->oFloatingPlatformMarioWeightWobbleOffset = 0.0f;
        }
    }

    o->oPosY = o->oHomeY - 64.0f - o->oFloatingPlatformMarioWeightWobbleOffset
               + sins(o->oFloatingPlatformWaterSurfaceWobbleOffset * 0x800) * 10.0f;

    o->oFloatingPlatformWaterSurfaceWobbleOffset++;

    if (o->oFloatingPlatformWaterSurfaceWobbleOffset == 32) {
        o->oFloatingPlatformWaterSurfaceWobbleOffset = 0;
    }


    // Approach the normals by 0.01f towards the new goal, then create a transform matrix and orient the object. 
    // Outside of the other conditionals since it needs to tilt regardless of whether Mario is on.
    approach_f32_symmetric_bool(&o->oFloatingPlatformNormalX, targetNormal[0], 0.0025f);
    approach_f32_symmetric_bool(&o->oFloatingPlatformNormalY, targetNormal[1], 0.0025f);
    approach_f32_symmetric_bool(&o->oFloatingPlatformNormalZ, targetNormal[2], 0.0025f);
    //mtxf_align_terrain_normal(*transform, &o->oFloatingPlatformNormalVec, &o->oPosVec, o->oFaceAngleYaw);
    obj_orient_graph(o, o->oFloatingPlatformNormalX, o->oFloatingPlatformNormalY, o->oFloatingPlatformNormalZ);
}

void bhv_floating_platform_loop(void) {
    o->oHomeY = floating_platform_find_home_y();

    // o->oAction = o->oFloatingPlatformIsOnFloor;
    if (o->oFloatingPlatformIsOnFloor) {
        o->oPosY = o->oHomeY;
    } else {
        floating_platform_act_move_to_home();
    }
}
