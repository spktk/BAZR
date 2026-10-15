// sound_waterfall.inc.c

struct WaterDropletParams sFountainDropletParams = {
    /* Flags */ WATER_DROPLET_FLAG_RAND_ANGLE,
    /* Model */ MODEL_WHITE_PARTICLE_SMALL,
    /* Behavior */ bhvWaterDroplet,
    /* Unused (flag-specific) */ 0, 0,
    /* Random fvel offset, scale */ 5.0f, 3.0f,
    /* Random yvel offset, scale */ 30.0f, 20.0f,
    /* Random size offset, scale */ 0.5f, 1.0f
};

void bhv_waterfall_sound_loop(void) {
    // struct Object *obj;
    cur_obj_play_sound_1(SOUND_ENV_WATERFALL2);
    //spawn a droplet every other frame
    // if(o->oTimer & 1) {
    //     obj = spawn_water_droplet(o, &sFountainDropletParams); //spawn little droplets
    //     obj->oPosX = 714.f;
    //     obj->oPosY = 1729.f;
    //     obj->oPosZ = -1482.f;
    // }
}
