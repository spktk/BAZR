// spawn_star_exit.inc.c

void bhv_ccm_touched_star_spawn_loop(void) {
    //slip slidin' away star spawner
    u8 starFlags;

    //only check once at init
    if(o->oTimer == 0) {
        starFlags = save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gCurrCourseNum));
        if(starFlags & (1 << (GET_BPARAM1(o->oBehParams)))) {
            //no lump if you got its star already
            o->activeFlags = ACTIVE_FLAG_DEACTIVATED;
            return;
        }
    }


    if (gCCMEnteredSlide & 1) {
        o->oPosY += 100.0f;
        o->oPosX = 2780.0f;
        o->oPosZ = 4666.0f;
        spawn_default_star(2500.0f, -4350.0f, 5750.0f);
        obj_mark_for_deletion(o);
    }
}
