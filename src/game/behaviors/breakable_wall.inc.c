// breakable_wall.inc.c

void bhv_wf_breakable_wall_loop(void) {
    u8 starFlags;
    if(o->oTimer == 0) {
        if (cur_obj_has_behavior(bhvWfBreakableWallRight)) {
            starFlags = save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gCurrCourseNum));
            if(starFlags & (1 << 5)) {
                //break away the wall
                o->activeFlags = ACTIVE_FLAG_DEACTIVATED;
            }
        }
    }

    if (cur_obj_was_attacked_or_ground_pounded()) 
    {
        if (cur_obj_has_behavior(bhvWfBreakableWallRight)) {
            play_puzzle_jingle();
        }
        obj_explode_and_spawn_coins(80.0f, COIN_TYPE_NONE);
        create_sound_spawner(SOUND_GENERAL_BREAK_BOX);
    }
}
