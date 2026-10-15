#include <ultra64.h>

#include "sm64.h"
#include "rendering_graph_node.h"
#include "mario_misc.h"
#include "skybox.h"
#include "engine/math_util.h"
#include "camera.h"
#include "envfx_snow.h"
#include "level_geo.h"

#include "save_file.h"

u8 gHubworldBankToLoad;
u8 gHubworldCharacterList;

#define NUM_CHARACTER_LISTS 12

/**
 * Update intro functions to handle title screen actions.
 * Returns a level ID after their criteria is met.
 */
s32 hubworld_get_bank_to_load(s16 arg, UNUSED s32 unusedArg) {
    return gHubworldBankToLoad;
}


s32 hubworld_get_character_list(s16 arg, UNUSED s32 unusedArg) {
    return gHubworldCharacterList;
}

//updates the character list to pick a new one, returns the group to load
s32 hubworld_update_character_list(s16 arg, UNUSED s32 unusedArg) {
    //1 in 2 chance of getting a character list at all
    if(random_u16() % 2 == 0 && (save_file_get_flags() & SAVE_FLAG_HEARD_TOAD_INTRO)) {
    // if(TRUE) {

        gHubworldCharacterList = (random_u16() % NUM_CHARACTER_LISTS) + 1;
        // gHubworldCharacterList++;
    }
    else {
        gHubworldCharacterList = 0;
    }

    
    switch (gHubworldCharacterList)
    {
    case 0:
        /* no character list */
        gHubworldBankToLoad = 0;
        break;
    
    case 1:
        /* Yoshi on a barstool*/
        gHubworldBankToLoad = 10; //yoshi's in group 10
        break;
    
    case 2:
        /* Ukiki by the card tables*/
        gHubworldBankToLoad = 6; //ukiki's in group 6
        break;
    
    case 3:
        /* 6 Mr. I's at the bar */
        gHubworldBankToLoad = 17; //mr i's in group 17
        break;
    
    case 4:
        /* slots koopa */
        gHubworldBankToLoad = 14; //koopa's in group 14
        break;

    case 5:
        /* three toads */
        gHubworldBankToLoad = 15; //toad's in group 15
        break;
    
    case 6:
        /* penguin family */
        gHubworldBankToLoad = 7; //penguin's in group 7
        break;

    case 7:
        /* boos all around */
        gHubworldBankToLoad = 9; //boo's in group 9
        break;
    
    case 8:
        /* piranha plants in the planters */
        gHubworldBankToLoad = 14; //plant's in group 14
        break;
    
    case 9:
        /* peach by the painting */
        gHubworldBankToLoad = 10; //peach's in group 10
        break;

    case 10:
        /* mips by the fountain */
        gHubworldBankToLoad = 15; //mips's in group 15
        break;
    
    case 11:
        /* big bob omb buddy by roulette tables */
        gHubworldBankToLoad = 0; //bob ombs are global
        break;

    case 12:
        /* bathroom whimp and koopas */
        gHubworldBankToLoad = 14; //koopa's in group 14
        break;

    default:
        gHubworldBankToLoad = 0;
        break;
    }

    return gHubworldBankToLoad;

}


s32 hubworld_choose_music(s16 arg, UNUSED s32 unusedArg) {
    //SEQ_BAZR if 0xf0, or seq_luigi_casino otherwise
    return sWarpDest.nodeId;
}