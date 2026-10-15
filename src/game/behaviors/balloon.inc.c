void bhv_balloon_init(void){
        obj_scale_xyz(o, 0.0f, 0.0f, 0.0f);
        spawn_mist_particles_variable(0, 0, 30.0f);
}

void bhv_balloon_loop(void){
    f32 xScale = o->header.gfx.scale[0];
    f32 yScale = o->header.gfx.scale[1];
    f32 zScale = o->header.gfx.scale[2];
    f32 maxScale = 4.0f;

    obj_set_pos(o, gMarioState->pos[0], gMarioState->pos[1] + 32.0f, gMarioState->pos[2]);
    o->oFaceAngleYaw = gMarioState->faceAngle[1];
    o->oFaceAnglePitch = 0.0f;

    if (gMarioState->action != ACT_BALLOON) {
        
        o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], 0.0f, 0.15f);
        o->header.gfx.scale[1] = approach_f32_asymptotic(o->header.gfx.scale[1], 0.0f, 0.15f);
        o->header.gfx.scale[2] = approach_f32_asymptotic(o->header.gfx.scale[2], 0.0f, 0.15f);

        if (o->header.gfx.scale[0] <= 0.0f) {
            obj_mark_for_deletion(o);
        }

    } else {
        if (o->header.gfx.scale[0] < maxScale) {
            o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], maxScale, 0.15f);
            o->header.gfx.scale[1] = approach_f32_asymptotic(o->header.gfx.scale[1], maxScale, 0.15f);
            o->header.gfx.scale[2] = approach_f32_asymptotic(o->header.gfx.scale[2], maxScale, 0.15f);
        }
        if (o->header.gfx.scale[0] >= maxScale){
            o->header.gfx.scale[0] = maxScale;
            o->header.gfx.scale[1] = maxScale;
            o->header.gfx.scale[2] = maxScale;
        }
    }
}