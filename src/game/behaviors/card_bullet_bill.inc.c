void bhv_card_bullet_bill_init(void){
        obj_scale_xyz(o, 0.0f, 0.0f, 0.0f);
        spawn_mist_particles_variable(0, 0, 30.0f);
}

void bhv_card_bullet_bill_loop(void){
    f32 xScale = o->header.gfx.scale[0];
    f32 yScale = o->header.gfx.scale[1];
    f32 zScale = o->header.gfx.scale[2];
    f32 maxScale = 0.5f;

    obj_set_pos(o, gMarioState->pos[0], gMarioState->pos[1] + 32.0f, gMarioState->pos[2]);
    o->oFaceAngleYaw = gMarioState->faceAngle[1];
    o->oFaceAnglePitch = 0.0f;

    if (gMarioState->action != ACT_BULLET_BILL) {
        
        struct Object *explosion = try_to_spawn_object(0, 1.0f, o, MODEL_EXPLOSION, bhvExplosion);
        if(explosion != NULL) {
            explosion->oGraphYOffset += 100.0f;
        }


        obj_mark_for_deletion(o);

    } else {
        spawn_object(o, MODEL_SMOKE, bhvWhitePuffSmoke);

        if (o->header.gfx.scale[0] < maxScale) {
            o->header.gfx.scale[0] = approach_f32_asymptotic(o->header.gfx.scale[0], maxScale, 0.15f);
            o->header.gfx.scale[1] = approach_f32_asymptotic(o->header.gfx.scale[1], maxScale, 0.15f);
            o->header.gfx.scale[2] = approach_f32_asymptotic(o->header.gfx.scale[2], maxScale, 0.15f);
        } else if (o->header.gfx.scale[0] >= maxScale - 0.05){
            o->header.gfx.scale[0] = maxScale;
            o->header.gfx.scale[1] = maxScale;
            o->header.gfx.scale[2] = maxScale; 
        }
    }
}