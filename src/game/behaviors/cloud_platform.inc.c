
f32 cloud_scale_wobble(f32 targetScale, f32 currScale) {
    if(currScale > targetScale) {
        o->oCloudPlatformScaleSpeed -= o->oCloudPlatformAccel;
    }
    else {
        o->oCloudPlatformScaleSpeed += o->oCloudPlatformAccel;
    }
    
    // o->oCloudPlatformAccel *= 0.95f;

    if(o->oCloudPlatformScaleSpeed > 0.3f) {
        o->oCloudPlatformScaleSpeed = 0.3f;
    }
    if(o->oCloudPlatformScaleSpeed < -0.3f) {
        o->oCloudPlatformScaleSpeed = -0.3f;
    }

    currScale += o->oCloudPlatformScaleSpeed;
    return currScale;
}


void bhv_cloud_platform_loop(void) {
    s32 marioOnPlatform = (gMarioObject->platform == o);

    if(cur_obj_is_mario_ground_pounding_platform()) {
        o->oAction = 4;
    }

    switch (o->oAction)
    {
    case 0:
        //spawning in
        if(o->oTimer == 0) {
            o->header.gfx.scale[0] = 0;
            o->header.gfx.scale[1] = 0;
            o->header.gfx.scale[2] = 0;

            o->oCloudPlatformAccel = 0.05f;
            o->oCloudPlatformScaleSpeed = 0.15f;
            spawn_mist_particles();
        }
        
        o->header.gfx.scale[1] = approach_f32_asymptotic(o->header.gfx.scale[1], 1.1f, 0.1f); //full size
        o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], 1.2f, 0.5f);
        o->header.gfx.scale[2] = o->header.gfx.scale[0];
        if(o->header.gfx.scale[0] >= 1.15f) {
            o->oAction++;
        }
        break;
    
    case 1:
        o->header.gfx.scale[1] = approach_f32_asymptotic(o->header.gfx.scale[1], 1.0f, 0.1f); //full size
        o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], 1.0f, 0.5f);
        o->header.gfx.scale[2] = o->header.gfx.scale[0];
        if(o->header.gfx.scale[0] <= 1.1f) {
            o->oAction++;
        }
        break;
    case 2:
        if(marioOnPlatform) {
            o->header.gfx.scale[1] = approach_f32_asymptotic(o->header.gfx.scale[1], 0.9f, 0.1f); //full size
            o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY - 25.0f, 0.1f);
            o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], 1.1f, 0.1f);
            o->header.gfx.scale[2] = o->header.gfx.scale[0];
        }
        else {
            o->header.gfx.scale[1] = approach_f32_asymptotic(o->header.gfx.scale[1], 1.0f, 0.1f); //full size
            o->oPosY = approach_f32_asymptotic(o->oPosY, o->oHomeY, 0.1f);
            o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], 1.0f, 0.1f);
            o->header.gfx.scale[2] = o->header.gfx.scale[0];
        }
        if(o->oTimer > 90) {
            o->oAction++;
        }
        break;
    case 3:
        o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], 0.0f, 0.25f); //full size
        o->header.gfx.scale[1] = o->header.gfx.scale[0];
        o->header.gfx.scale[2] = o->header.gfx.scale[0];
        if(o->header.gfx.scale[0] < 0.1f) {
            spawn_mist_particles();
            mark_obj_for_deletion(o);
        }
        break;
    case 4:
        spawn_mist_particles();
        mark_obj_for_deletion(o);
        break;
    default:
        break;
    }

    

}