// pole_base.inc.c

void bhv_pole_base_loop(void) {
    if (
        o->oPosY - 10.0f < gMarioObject->oPosY
        && gMarioObject->oPosY < o->oPosY + o->hitboxHeight + 30.0f
        && o->oTimer > 10
        && !(gMarioState->action & MARIO_PUNCHING)
    ) {
        cur_obj_push_mario_away(70.0f);
    }

    if(obj_has_behavior(o->parentObj, bhvKoopa)) {
        //if its parent is a koopa, then this is koopa the quick's flag
        if(o->oTimer == 0) {
            if(save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gCurrCourseNum)) & (1 << 1)) {
                //BOB Koopa the quick star
                o->activeFlags = ACTIVE_FLAG_DEACTIVATED;
            }
        }
    }
}
