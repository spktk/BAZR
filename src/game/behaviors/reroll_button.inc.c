// reroll_button.inc.c

#include "src/game/card_system.h"

extern ALIGNED8 u8 selectable_painting_textures[];

extern Texture hubworld_dl_rgba16_painting_top_rgba16[];
extern Texture hubworld_dl_rgba16_painting_bottom_rgba16[];

extern Texture card_static_CardFace_0_rgba16[];
extern Texture card_static_CardFace_1_rgba16[];
extern Texture card_static_CardFace_2_rgba16[];
extern Texture card_static_CardFace_3_rgba16[];
extern Texture card_static_CardFace_4_rgba16[];
extern Texture card_static_CardFace_5_rgba16[];
extern Texture card_static_CardFace_6_rgba16[];
extern Texture card_static_CardFace_7_rgba16[];



extern ALIGNED8 u8 active_card_face_textures[];
extern ALIGNED8 u8 passive_card_face_textures[];
extern ALIGNED8 u8 special_card_face_textures[];

#define NUM_PLAYABLE_LEVELS NUM_LEVELS
//the index of levels in this list is the index of their painting in selectable_painting_textures[]; (in dma_list.c)
static const u8 playableLevels[NUM_PLAYABLE_LEVELS] = {
    LEVEL_BOB,
    LEVEL_CCM,
    LEVEL_WF,
    LEVEL_TTM,
    LEVEL_JOLLYROGERBAYREMIX,
    LEVEL_WDWR,
    LEVEL_LLL,
    LEVEL_TTC,
    LEVEL_RR,
    LEVEL_BBH,
    LEVEL_SSL,
    LEVEL_SL,
    LEVEL_HMC,
    LEVEL_THI,
    // LEVEL_GBK,
    // LEVEL_DDDR
};

u8 freeRerollsCheat = FALSE;

u8 rerollBag[NUM_PLAYABLE_LEVELS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13/*, 14, 15*/};
u8 rerollBagTemp[NUM_PLAYABLE_LEVELS];

s8 rerollBagIndex = -1;

extern u8 gCurrPaintingWarp;

u16 gCurrRerollCost = 10;
u8 gCurrPaintingID = 0;
u8 gForceReroll = FALSE;


//shuffles the reroll bag, giving a randomized order of levels.
void shuffle_reroll_bag(void) {
    u8 n = NUM_PLAYABLE_LEVELS;
    rerollBagIndex = 0;

    while (n > 0) {
        // Generate a random index in the range [0, n-1]
        u8 j = random_u16() % n;

        // Move the selected card to the buffer
        rerollBagTemp[rerollBagIndex++] = rerollBag[j];

        // Move the last level to the current position of the selected level
        rerollBag[j] = rerollBag[n - 1];

        // Reduce the size of the original pool
        n--;
    }

    for (u8 i = 0; i < rerollBagIndex; i++) {
        rerollBag[i] = rerollBagTemp[i];
    }
}


/*
* Main function that chooses new levels.
* avoids getting the same level twice or picking levels with their stars all collected
*/
s16 reroll_pick_next_level(u8 easyLevel) {
    u8 courses_seen_count = 0;
    
    for (u8 i = 0; i < NUM_PLAYABLE_LEVELS; i++)
    {
        u8 level = playableLevels[rerollBag[i]];
        if(save_file_get_course_seen(COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[level - 1]))) {
            courses_seen_count++;
            continue; // This course has been seen before. Skip it.
        }
        else if(save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[level - 1])) == 0x3F) {
            continue; // All stars in this level are collected. Skip it.
        }
        else if(rerollBag[i] == gCurrPaintingID) {
            continue; // This is the course that was just rerolled. Skip it.
        }
        else if(easyLevel && ((level == LEVEL_RR) || (level == LEVEL_HMC) || (level == LEVEL_TTC) || (level == LEVEL_THI) || (level == LEVEL_SL) || (level == LEVEL_SSL))) {
            continue; // We want an easy starting level, but this level's not an easy one. Skip it.
        }
        else {
            // If all the checks pass, this is a suitable next level to roll. Return it and we're done.
            gCurrPaintingID = rerollBag[i];
            save_file_set_painting_id(gCurrPaintingID);
            save_file_set_course_seen(COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[playableLevels[rerollBag[i]] - 1])); //mark the course as seen so we won't see it again for a while.
            return gCurrPaintingID;
        }
    }

    if(courses_seen_count == NUM_PLAYABLE_LEVELS) {
        //if every course has been seen, mark all courses as unseen, reshuffle the bag, and try once more. 
        for(u8 i = 0; i < NUM_PLAYABLE_LEVELS; i++) {
            save_file_set_course_unseen(COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[playableLevels[rerollBag[i]] - 1]));
        }
        shuffle_reroll_bag();
        return reroll_pick_next_level(easyLevel);
    }
    else {
        //something has gone horribly wrong here. if we went through the loop, but didn't find any eligible next course... What even happened??
        return FALSE;
    }
    
}


//calculates the value for rerolling any given level based on its current stars collected
u16 calc_reroll_cost(u32 starFlags) {
    u16 count = 0;

    if(freeRerollsCheat) {
        return 0;
    }

    while (starFlags) {
        count += starFlags & 1; // Add the least significant bit
        starFlags >>= 1; // Right shift the number
    }
    //count is the number of stars collected
    //costs five coins per star not collected, plus a 10 coin base charge
    //minimum cost of 8 coins for one star left, max cost of 18 coins for all stars left
    return ((6 - count) * 3) + 5;
}


void bhv_reroll_button_init(void) {
    u8 painting_id = save_file_get_painting_id();
    gCurrPaintingID = painting_id;

    //whether or not the button should force an easier level to be generated first, to be nicer to new players and ease them in.
    u8 easyLevel = FALSE;
    shuffle_reroll_bag(); //just shuffle the bag whenever the object is initialized.

    if(save_file_get_win_count() == 0) {
        easyLevel = TRUE; //100% chance at an easy starting level if you've never won before.
    }
    else if(save_file_get_win_count() <= 3) {
        easyLevel = (random_u16() % 2) ? TRUE : FALSE; //50% chance at an easy starting level if you have 1 - 3 wins
    }
    //otherwise, you're on your own, pal.

    //painting will just reroll if a run isn't active
    if((save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[playableLevels[painting_id] - 1])) == 0x3F) || !gRunActive || gForceReroll) {
        //all stars collected in this course, so just instant free reroll to the next
        painting_id = reroll_pick_next_level(easyLevel);
    }

    gForceReroll = FALSE;

    //calculate the initial reroll cost for just this level
    gCurrRerollCost = calc_reroll_cost(save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[playableLevels[painting_id] - 1])));
    if(gCurrRerollCost > 9999) {
        gCurrRerollCost = 9999; //max cost so the string doesn't get too long and start overwriting stuff
    }

    //reload the painting texture to what it should be
    gCurrPaintingWarp = playableLevels[painting_id];

    gCurrentArea->paintingWarpNodes[0].destLevel = playableLevels[painting_id];
    gCurrentArea->paintingWarpNodes[1].destLevel = playableLevels[painting_id];
    gCurrentArea->paintingWarpNodes[2].destLevel = playableLevels[painting_id];

    
    //if you just got back with your 16th star, then set it up for bowser gauntlet time
    if(gMarioState->numStars == STARS_TO_WIN) {
        play_music(SEQ_PLAYER_ENV, SEQUENCE_ARGS(0, SEQ_EVENT_KOOPA_MESSAGE), 0);
        cur_obj_play_sound_2(SOUND_OBJ_BOWSER_INTRO_LAUGH);

        gCurrPaintingWarp = LEVEL_BITDW;
        gCurrPaintingID = 0;

        gCurrentArea->paintingWarpNodes[0].destLevel = LEVEL_BITDW;
        gCurrentArea->paintingWarpNodes[1].destLevel = LEVEL_BITDW;
        gCurrentArea->paintingWarpNodes[2].destLevel = LEVEL_BITDW;

        painting_id = 14; //bowser painting
    }
    else if (gMarioState->numStars > STARS_TO_WIN) {
        //so it looks right as you leave with your win
        gCurrPaintingWarp = LEVEL_BITDW;
        gCurrPaintingID = 0;

        gCurrentArea->paintingWarpNodes[0].destLevel = LEVEL_BITDW;
        gCurrentArea->paintingWarpNodes[1].destLevel = LEVEL_BITDW;
        gCurrentArea->paintingWarpNodes[2].destLevel = LEVEL_BITDW;

        painting_id = NUM_PLAYABLE_LEVELS; //bowser painting ID
    }
    

    //dma_read only does 4kb at a time, so each texture is done separate
    painting_id*=2;
    u8 *texture_location_in_ram = segmented_to_virtual(hubworld_dl_rgba16_painting_top_rgba16);
    dma_read(texture_location_in_ram, (painting_id*(4096))+selectable_painting_textures, (painting_id*(4096))+selectable_painting_textures+(4096));

    painting_id++;
    texture_location_in_ram = segmented_to_virtual(hubworld_dl_rgba16_painting_bottom_rgba16);
    dma_read(texture_location_in_ram, (painting_id*(4096))+selectable_painting_textures, (painting_id*(4096))+selectable_painting_textures+(4096));
    
}

void bhv_reroll_button_update(void) {
    u8 painting_id;

    switch (o->oAction) {
        /**
         * Set the switch's scale. If Mario is standing on the
         * switch, transition to the pressed state.
         */
        case 0:
            cur_obj_scale(1.0f);
            if (gMarioObject->platform == o) {
                o->oAction = 1;
            }
            break;

        /**
         * slowly collapse the switch downward as you stand on it.
         * leave the state if stepped off of
         */
        case 1:

            //scale down in steps
            if (o->oTimer < 15) {
                o->header.gfx.scale[1] = approach_f32_asymptotic(o->header.gfx.scale[1], 0.9f, 0.25f); //squash down
                
            }
            else if (o->oTimer < 30) {
                o->header.gfx.scale[1] = approach_f32_asymptotic(o->header.gfx.scale[1], 0.8f, 0.25f); //squash down
                
            }
            else if (o->oTimer < 45) {
                o->header.gfx.scale[1] = approach_f32_asymptotic(o->header.gfx.scale[1], 0.6f, 0.25f); //squash down
                
            }
            else {
                o->header.gfx.scale[1] = approach_f32_asymptotic(o->header.gfx.scale[1], 0.2f, 0.25f); //squash down
                
            }

            if (gMarioObject->platform != o) {
                o->oAction = 3; //pop back up if you step off
            }

            //click on specified frames
            switch (o->oTimer)
            {
                case 0:
                    //0 seconds
                    play_sound(SOUND_MENU_REROLL_CLICK + (((u8) 1 - 1) << 16), gGlobalSoundSource);
                    break;
                case 15:
                    //0.5 second
                    play_sound(SOUND_MENU_REROLL_CLICK + (((u8) 2 - 1) << 16), gGlobalSoundSource);
                    break;
                case 30:
                    //1 seconds
                    play_sound(SOUND_MENU_REROLL_CLICK + (((u8) 3 - 1) << 16), gGlobalSoundSource);
                    break;
                
                case 45:
                    //1.5 seconds, switch is done
                    cur_obj_play_sound_2(SOUND_GENERAL2_PURPLE_SWITCH);
                    break;
            }

            
            if (o->oTimer == 48) {
                //only reroll if you can pay the price (and if it's not the bowser gauntlet)
                if(gTotalCoins >= gCurrRerollCost && gCurrPaintingWarp != LEVEL_BITDW) {

                    //allows for level rerolls to be free with this define
                    if(!freeRerollsCheat) {
                        gTotalCoins -= gCurrRerollCost;
                        gMarioState->numCoins = 0; //make sure the coins count down
                        gTotalSpentCoins += gCurrRerollCost;
                        save_file_update_total_coins();
                    }
                    else {
                        cur_obj_play_sound_2(SOUND_MM2_BABY); //is this sound playing? that's because free rerolls cheat is on.
                    }
                    
                    
                    painting_id = reroll_pick_next_level(FALSE);

                    //calculate the price of the next reroll
                    gCurrRerollCost += calc_reroll_cost(save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[playableLevels[painting_id] - 1])));
                    if(gCurrRerollCost > 9999) {
                        gCurrRerollCost = 9999; //max cost so the string doesn't get too long and start overwriting stuff
                    }
                    
                    //update the warps and painting texture
                    gCurrentArea->paintingWarpNodes[0].destLevel = playableLevels[painting_id];
                    gCurrentArea->paintingWarpNodes[1].destLevel = playableLevels[painting_id];
                    gCurrentArea->paintingWarpNodes[2].destLevel = playableLevels[painting_id];

                    

                    gCurrPaintingWarp = playableLevels[painting_id];

                    //dma_read only does 4kb at a time, so each texture is done separate
                    painting_id*=2;
                    u8 *texture_location_in_ram = segmented_to_virtual(hubworld_dl_rgba16_painting_top_rgba16);
                    dma_read(texture_location_in_ram, (painting_id*(4096))+selectable_painting_textures, (painting_id*(4096))+selectable_painting_textures+(4096));

                    painting_id++;
                    texture_location_in_ram = segmented_to_virtual(hubworld_dl_rgba16_painting_bottom_rgba16);
                    dma_read(texture_location_in_ram, (painting_id*(4096))+selectable_painting_textures, (painting_id*(4096))+selectable_painting_textures+(4096));

                    cur_obj_shake_screen(SHAKE_POS_SMALL);
                }
                else {
                    cur_obj_play_sound_2(SOUND_MENU_CAMERA_BUZZ); //you can't pay the price...
                }

                o->oAction = 2; //wait for mario to get off the button
            }
            
            break;

        /**
         * Pop back up once mario's gotten off the button
         */
        case 2:
            if (!cur_obj_is_mario_on_platform() && lateral_dist_between_objects(o, gMarioObject) < 150.5f) {
                o->oAction = 3;
            }
            break;

        /**
         * Make the switch look unpressed again, and transition back to the
         * idle state.
         */
        case 3:
            o->header.gfx.scale[1] = approach_f32_asymptotic(o->header.gfx.scale[1], 1.0f, 0.33f); //squash down
            if (o->oTimer == 4) {
                o->oAction = 0;
            }
            break;
        
        case 4:
            //this case is remotely activated by starting a new run with luigi or toad. the button will reroll the painting, then return to action 0
            gForceReroll = TRUE;
            bhv_reroll_button_init(); //just run the init function again
            o->oAction = 0;
            break;
    }

}

