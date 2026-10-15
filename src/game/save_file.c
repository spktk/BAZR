#include <ultra64.h>
#include <stddef.h>

#include "sm64.h"
#include "game_init.h"
#include "main.h"
#include "audio/external.h"
#include "engine/math_util.h"
#include "area.h"
#include "level_update.h"
#include "save_file.h"
#include "sound_init.h"
#include "level_table.h"
#include "course_table.h"
#include "level_commands.h"
#include "rumble_init.h"
#include "config.h"
#include "emutest.h"
#ifdef SRAM
#include "sram.h"
#endif
#include "puppycam2.h"

#include "game/card_system.h"

#ifdef UNIQUE_SAVE_DATA
u16 MENU_DATA_MAGIC = 0x4849;
u16 SAVE_FILE_MAGIC = 0x4441;
#else
#define MENU_DATA_MAGIC 0x4849
#define SAVE_FILE_MAGIC 0x4441
#endif

//STATIC_ASSERT(sizeof(struct SaveBuffer) == EEPROM_SIZE, "eeprom buffer size must match");

extern struct SaveBuffer gSaveBuffer;

struct WarpCheckpoint gWarpCheckpoint;

s8 gMainMenuDataModified;
s8 gSaveFileModified;

u8 gLastCompletedCourseNum = COURSE_NONE;
u8 gLastCompletedStarNum = 0;
s8 sUnusedGotGlobalCoinHiScore = FALSE;
u8 gGotFileCoinHiScore = FALSE;
u8 gCurrCourseStarFlags = 0;

u8 gSpecialTripleJump = FALSE;
u8 skipYapping = FALSE;

#define STUB_LEVEL(_0, _1, courseenum, _3, _4, _5, _6, _7, _8) courseenum,
#define DEFINE_LEVEL(_0, _1, courseenum, _3, _4, _5, _6, _7, _8, _9, _10) courseenum,

s8 gLevelToCourseNumTable[] = {
    #include "levels/level_defines.h"
};
#undef STUB_LEVEL
#undef DEFINE_LEVEL

STATIC_ASSERT(ARRAY_COUNT(gLevelToCourseNumTable) == LEVEL_COUNT - 1,
              "change this array if you are adding levels");
#ifdef EEP
#include "vc_ultra.h"

/**
 * Read from EEPROM to a given address.
 * The EEPROM address is computed using the offset of the destination address from gSaveBuffer.
 * Try at most 4 times, and return 0 on success. On failure, return the status returned from
 * osEepromLongRead. It also returns 0 if EEPROM isn't loaded correctly in the system.
 */
static s32 read_eeprom_data(void *buffer, s32 size) {
    s32 status = 0;

    if (gEepromProbe != 0) {
        s32 triesLeft = 4;
        u32 offset = (u32)((u8 *) buffer - (u8 *) &gSaveBuffer) / 8;

        do {
#if ENABLE_RUMBLE
            block_until_rumble_pak_free();
#endif
            triesLeft--;
            status = (gEmulator & EMU_WIIVC)
                   ? osEepromLongReadVC(&gSIEventMesgQueue, offset, buffer, size)
                   : osEepromLongRead  (&gSIEventMesgQueue, offset, buffer, size);
#if ENABLE_RUMBLE
            release_rumble_pak_control();
#endif
        } while (triesLeft > 0 && status != 0);
    }

    return status;
}

/**
 * Write data to EEPROM.
 * The EEPROM address is computed using the offset of the source address from gSaveBuffer.
 * Try at most 4 times, and return 0 on success. On failure, return the status returned from
 * osEepromLongWrite. Unlike read_eeprom_data, return 1 if EEPROM isn't loaded.
 */
static s32 write_eeprom_data(void *buffer, s32 size) {
    s32 status = 1;

    if (gEepromProbe != 0) {
        s32 triesLeft = 4;
        u32 offset = (u32)((u8 *) buffer - (u8 *) &gSaveBuffer) >> 3;

        do {
#if ENABLE_RUMBLE
            block_until_rumble_pak_free();
#endif
            triesLeft--;
            status = (gEmulator & EMU_WIIVC)
                   ? osEepromLongWriteVC(&gSIEventMesgQueue, offset, buffer, size)
                   : osEepromLongWrite  (&gSIEventMesgQueue, offset, buffer, size);
#if ENABLE_RUMBLE
            release_rumble_pak_control();
#endif
        } while (triesLeft > 0 && status != 0);
    }

    return status;
}
#endif
#ifdef SRAM
/**
 * Read from SRAM to a given address.
 * The SRAM address is computed using the offset of the destination address from gSaveBuffer.
 * Try at most 4 times, and return 0 on success. On failure, return the status returned from
 * nuPiReadSram. It also returns 0 if SRAM isn't loaded correctly in the system.
 */
static s32 read_eeprom_data(void *buffer, s32 size) {
    s32 status = 0;

    if (gSramProbe != 0) {
        s32 triesLeft = 4;
        u32 offset = (u32)((u8 *) buffer - (u8 *) &gSaveBuffer);

        do {
#if ENABLE_RUMBLE
            block_until_rumble_pak_free();
#endif
            triesLeft--;
            status = nuPiReadSram(offset, buffer, ALIGN4(size));
#if ENABLE_RUMBLE
            release_rumble_pak_control();
#endif
        } while (triesLeft > 0 && status != 0);
    }

    return status;
}

/**
 * Write data to SRAM.
 * The SRAM address is computed using the offset of the source address from gSaveBuffer.
 * Try at most 4 times, and return 0 on success. On failure, return the status returned from
 * nuPiWriteSram. Unlike read_eeprom_data, return 1 if SRAM isn't loaded.
 */
static s32 write_eeprom_data(void *buffer, s32 size) {
    s32 status = 1;

    if (gSramProbe != 0) {
        s32 triesLeft = 4;
        u32 offset = (u32)((u8 *) buffer - (u8 *) &gSaveBuffer);

        do {
#if ENABLE_RUMBLE
            block_until_rumble_pak_free();
#endif
            triesLeft--;
            status = nuPiWriteSram(offset, buffer, ALIGN4(size));
#if ENABLE_RUMBLE
            release_rumble_pak_control();
#endif
        } while (triesLeft > 0 && status != 0);
    }

    return status;
}
#endif


/**
 * Sum the bytes in data to data + size - 2. The last two bytes are ignored
 * because that is where the checksum is stored.
 */
static u16 calc_checksum(u8 *data, s32 size) {
    u16 chksum = 0;

    while (size-- > 2) {
        chksum += *data++;
    }
    return chksum;
}

/**
 * Verify the signature at the end of the block to check if the data is valid.
 */
static s32 verify_save_block_signature(void *buffer, s32 size, u16 magic) {
    struct SaveBlockSignature *sig = (struct SaveBlockSignature *) ((size - 4) + (u8 *) buffer);

    if (sig->magic != magic) {
        return FALSE;
    }
    if (sig->chksum != calc_checksum(buffer, size)) {
        return FALSE;
    }
    return TRUE;
}

/**
 * Write a signature at the end of the block to make sure the data is valid
 */
static void add_save_block_signature(void *buffer, s32 size, u16 magic) {
    struct SaveBlockSignature *sig = (struct SaveBlockSignature *) ((size - 4) + (u8 *) buffer);

    sig->magic = magic;
    sig->chksum = calc_checksum(buffer, size);
}

static void save_main_menu_data(void) {
    if (gMainMenuDataModified) {
        // Compute checksum
        add_save_block_signature(&gSaveBuffer.menuData, sizeof(gSaveBuffer.menuData), MENU_DATA_MAGIC);

        // Write to EEPROM
        write_eeprom_data(&gSaveBuffer.menuData, sizeof(gSaveBuffer.menuData));

        gMainMenuDataModified = FALSE;
    }
}

static void wipe_main_menu_data(void) {
    bzero(&gSaveBuffer.menuData, sizeof(gSaveBuffer.menuData));


    gMainMenuDataModified = TRUE;
    save_main_menu_data();
}



/**
 * Copy save file data from one backup slot to the other slot.
 */
static void restore_save_file_data(s32 fileIndex, s32 srcSlot) {
    s32 destSlot = srcSlot ^ 1;

    // Compute checksum on source data
    add_save_block_signature(&gSaveBuffer.files[fileIndex][srcSlot],
                             sizeof(gSaveBuffer.files[fileIndex][srcSlot]), SAVE_FILE_MAGIC);

    // Copy source data to destination slot
    bcopy(&gSaveBuffer.files[fileIndex][srcSlot], &gSaveBuffer.files[fileIndex][destSlot],
          sizeof(gSaveBuffer.files[fileIndex][destSlot]));

    // Write destination data to EEPROM
    write_eeprom_data(&gSaveBuffer.files[fileIndex][destSlot],
                      sizeof(gSaveBuffer.files[fileIndex][destSlot]));
}

void save_file_do_save(s32 fileIndex) {
    if (gSaveFileModified) {
        // Compute checksum
        add_save_block_signature(&gSaveBuffer.files[fileIndex][0],
                                 sizeof(gSaveBuffer.files[fileIndex][0]), SAVE_FILE_MAGIC);

        // Copy to backup slot
        bcopy(&gSaveBuffer.files[fileIndex][0], &gSaveBuffer.files[fileIndex][1],
              sizeof(gSaveBuffer.files[fileIndex][1]));

        // Write to EEPROM
        write_eeprom_data(&gSaveBuffer.files[fileIndex], sizeof(gSaveBuffer.files[fileIndex]));

        gSaveFileModified = FALSE;
    }

    save_main_menu_data();
}

void save_file_erase(s32 fileIndex) {
    bzero(&gSaveBuffer.files[fileIndex][0], sizeof(gSaveBuffer.files[fileIndex][0]));

    gSaveFileModified = TRUE;
    save_file_do_save(fileIndex);
}

void save_file_copy(s32 srcFileIndex, s32 destFileIndex) {
    bcopy(&gSaveBuffer.files[srcFileIndex][0], &gSaveBuffer.files[destFileIndex][0],
          sizeof(gSaveBuffer.files[destFileIndex][0]));

    gSaveFileModified = TRUE;
    save_file_do_save(destFileIndex);
}

#ifdef UNIQUE_SAVE_DATA
// This should only be called once on boot and never again.
static void calculate_unique_save_magic(void) {
    u16 checksum = 0;

    for (s32 i = 0; i < 20; i++) {
        checksum += (u16) INTERNAL_ROM_NAME[i] << (i & 0x07);
    }

    MENU_DATA_MAGIC += checksum;
    SAVE_FILE_MAGIC += checksum;
}
#endif

void save_file_load_all(void) {
    s32 file;
    s32 validSlots;

#ifdef UNIQUE_SAVE_DATA
    calculate_unique_save_magic(); // This should only be called once on boot and never again.
#endif

    gMainMenuDataModified = FALSE;
    gSaveFileModified = FALSE;

    bzero(&gSaveBuffer, sizeof(gSaveBuffer));
    read_eeprom_data(&gSaveBuffer, sizeof(gSaveBuffer));


    if (!(save_file_get_flags() & SAVE_FLAG_IS_UPDATED_SAVE_FILE)) {
        //if this flag isn't set, then this must be an old save file (BAZR v1.0.3 or older).
        //so, read the old save file without questioning its integrity, migrate the data to the new format, and then give it a new checksum.
        u32 newSaveFlags = 0;
        u32 newDeckBeatenFlags = 0;

        //first few flags haven't moved
        newSaveFlags |= (save_file_get_flags() & (OLD_SAVE_FLAG_FILE_EXISTS | OLD_SAVE_FLAG_RUN_IN_PROGRESS | OLD_SAVE_FLAG_TALKED_TO_WITCH | OLD_SAVE_FLAG_TALKED_TO_CARDBOB | OLD_SAVE_FLAG_HEARD_TOAD_INTRO | OLD_SAVE_FLAG_IS_IN_LEVEL | OLD_SAVE_FLAG_COLLECTED_BOWSER_KEY));
        if(save_file_get_flags() & OLD_SAVE_FLAG_GOT_999_COINS) {
            newSaveFlags |= SAVE_FLAG_GOT_999_COINS; //this one still exists, but was moved.
        }
        //it will be an updated save file once we're done with it
        newSaveFlags |= SAVE_FLAG_IS_UPDATED_SAVE_FILE;

        //get the deck beaten flags
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_MARIO_DECK) ? DECK_SAVE_FLAG_WON_MARIO : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_LUIGI_DECK) ? DECK_SAVE_FLAG_WON_LUIGI : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_TOAD_DECK) ? DECK_SAVE_FLAG_WON_TOAD : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_PEACH_DECK) ? DECK_SAVE_FLAG_WON_PEACH : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_BABY_DECK) ? DECK_SAVE_FLAG_WON_BABY : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_FALLOUT_DECK) ? DECK_SAVE_FLAG_WON_FALLOUT : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_PIZZA_DECK) ? DECK_SAVE_FLAG_WON_PIZZA : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_MAY_DECK) ? DECK_SAVE_FLAG_WON_MAY : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_SKELETON_DECK) ? DECK_SAVE_FLAG_WON_SKELETON : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_ABC_DECK) ? DECK_SAVE_FLAG_WON_ABC : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_DEMON_DECK) ? DECK_SAVE_FLAG_WON_DEMON : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_SIMPLE_DECK) ? DECK_SAVE_FLAG_WON_SIMPLE : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_WALKIES_DECK) ? DECK_SAVE_FLAG_WON_WALKIES : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_GOLD_DECK) ? DECK_SAVE_FLAG_WON_GOLD : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_BOWSER_DECK) ? DECK_SAVE_FLAG_WON_BOWSER : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_TAS_DECK) ? DECK_SAVE_FLAG_WON_TAS : 0;
        newDeckBeatenFlags |= (save_file_get_flags() & OLD_SAVE_FLAG_WON_CHAOS_DECK) ? DECK_SAVE_FLAG_WON_CHAOS : 0;

        
        gSaveBuffer.files[0][0].flags = newSaveFlags; //save the new flags
        
        gSaveBuffer.files[0][0].normalModeDeckWins = newDeckBeatenFlags; //old deck beaten flags now count as normal mode
        gSaveBuffer.files[0][0].easyModeDeckWins = newDeckBeatenFlags; //if you've beaten a deck in normal, that counts for easy as well

        gSaveBuffer.files[0][0].montyModeDeckWins &= 0; //make sure monty mode wins are cleared
        gSaveFileModified = TRUE;

        save_file_do_save(0); //resave in the new format
    }
    else {
        // Verify the main menu data and wipe it if invalid.
        validSlots = verify_save_block_signature(&gSaveBuffer.menuData, sizeof(gSaveBuffer.menuData), MENU_DATA_MAGIC);
        if (!validSlots) {
            wipe_main_menu_data();
        }

        for (file = 0; file < NUM_SAVE_FILES; file++) {
            // Verify the save file and create a backup copy if only one of the slots is valid.
            validSlots = verify_save_block_signature(&gSaveBuffer.files[file][0], sizeof(gSaveBuffer.files[file][0]), SAVE_FILE_MAGIC);
            validSlots |= verify_save_block_signature(&gSaveBuffer.files[file][1], sizeof(gSaveBuffer.files[file][1]), SAVE_FILE_MAGIC) << 1;
            switch (validSlots) {
                case 0: // Neither copy is correct
                    save_file_erase(file);
                    break;
                case 1: // Slot 0 is correct and slot 1 is incorrect
                    restore_save_file_data(file, 0);
                    break;
                case 2: // Slot 1 is correct and slot 0 is incorrect
                    restore_save_file_data(file, 1);
                    break;
            }
        }
    }


}

#ifdef PUPPYCAM
void puppycam_get_save(void) {
    gPuppyCam.options = gSaveBuffer.menuData.saveOptions;

    gSaveBuffer.menuData.firstBoot = gSaveBuffer.menuData.firstBoot;
#ifdef WIDE
    gConfig.widescreen = save_file_get_widescreen_mode();
#endif

    puppycam_check_save();
}

void puppycam_set_save(void) {
    gSaveBuffer.menuData.saveOptions = gPuppyCam.options;

    gSaveBuffer.menuData.firstBoot = 4;

#ifdef WIDE
    save_file_set_widescreen_mode(gConfig.widescreen);
#endif

    gMainMenuDataModified = TRUE;
    save_main_menu_data();
}

void puppycam_check_save(void) {
    if (gSaveBuffer.menuData.firstBoot != 4) {
        wipe_main_menu_data();
        gSaveBuffer.menuData.firstBoot = 4;
        puppycam_default_config();
        puppycam_set_save();
    }
}
#endif

/**
 * Reload the current save file from its backup copy, which is effectively a
 * a cached copy of what has been written to EEPROM.
 * This is used after getting a game over.
 */
void save_file_reload(void) {
    // Copy save file data from backup
    bcopy(&gSaveBuffer.files[gCurrSaveFileNum - 1][1], &gSaveBuffer.files[gCurrSaveFileNum - 1][0],
          sizeof(gSaveBuffer.files[gCurrSaveFileNum - 1][0]));

    gMainMenuDataModified = FALSE;
    gSaveFileModified = FALSE;
}


void save_file_set_painting_id(u8 paintingID) {
    gSaveBuffer.files[0][0].currentPainting = paintingID;
    gSaveBuffer.files[0][0].flags |= SAVE_FLAG_FILE_EXISTS;
    gSaveFileModified = TRUE;
}

u8 save_file_get_painting_id(void) {
    if (gSaveBuffer.files[0][0].currentPainting < NUM_LEVELS /*NUM_PLAYABLE_LEVELS*/) {
        return gSaveBuffer.files[0][0].currentPainting;
    }
    else {
        return 0; // failsafe if there's a weird painting ID
    }
    
}

/**
 * Update the current save file after collecting a star or a key.
 */
void save_file_collect_star_or_key(s16 coinScore, s16 starIndex) {
    s32 fileIndex = gCurrSaveFileNum - 1;
    s32 courseIndex = COURSE_NUM_TO_INDEX(gCurrCourseNum);
    s32 starFlag = 1 << starIndex;

    gLastCompletedCourseNum = courseIndex + 1;
    gLastCompletedStarNum = starIndex + 1;
    gGotFileCoinHiScore = FALSE;


    if (!(save_file_get_star_flags(fileIndex, courseIndex) & starFlag)) {
        save_file_set_star_flags(fileIndex, courseIndex, starFlag);
    }
}


//checks if a reset was done (the in level flag is set while in the hub), and increments firstboot (keeps track of the number of resets)
//returns 0 if no reset was detected, or the number of resets counted if a reset was detected
u8 save_file_check_reset(void) {

    //if the skip yapping cheat is enabled, just forgive any reset that may have happened
    if(skipYapping) {
        save_file_clear_flags(SAVE_FLAG_IS_IN_LEVEL); //put that back how it's supposed to be.
        gMainMenuDataModified = TRUE;
        save_main_menu_data();
        return 0;
    }

    if((save_file_get_flags() & SAVE_FLAG_IS_IN_LEVEL) != 0) {
        gSaveBuffer.menuData.firstBoot++; //reset counter
        save_file_clear_flags(SAVE_FLAG_IS_IN_LEVEL); //put that back how it's supposed to be.
        gMainMenuDataModified = TRUE;
        save_main_menu_data();

        return gSaveBuffer.menuData.firstBoot;
    }
    
    return 0;
}




void save_file_set_deck(u8 currentDeck) {
    gSaveBuffer.files[0][0].currentDeck = currentDeck;
}

u8 save_file_get_deck(void) {
    return gSaveBuffer.files[0][0].currentDeck;
}

//updates the total amount of coins stored in the savefile from gTotalCoins
void save_file_update_total_coins(void) {
    //update the total coin count
    

    if(gTotalCoins >= 500) {
        gSaveBuffer.files[0][0].flags |= SAVE_FLAG_GOT_999_COINS;
    }

    //update the three coin storing global vars
    gSaveBuffer.files[0][0].coinCount = gTotalCoins;
    gSaveBuffer.files[0][0].totalCoinsSpent = gTotalSpentCoins;
    gSaveBuffer.files[0][0].totalCoinsCollected = gTotalCollectedCoins;

    gSaveFileModified = TRUE;
    gMarioState->numCoins == 0;
    
}

void save_file_spend_coins(u16 coins) {
    gTotalSpentCoins += coins;
    
    gSaveFileModified = TRUE;
}

void save_file_earn_coins(u16 coins) {
    gTotalCollectedCoins += coins;
    gSaveFileModified = TRUE;
}

u16 save_file_get_spent_coins(void) {
    return gSaveBuffer.files[0][0].totalCoinsSpent;
}

u16 save_file_get_collected_coins(void) {
    return gSaveBuffer.files[0][0].totalCoinsCollected;
}

u16 save_file_get_total_coins(void) {
    return gSaveBuffer.files[0][0].coinCount;
}


s32 save_file_exists(s32 fileIndex) {
    return (gSaveBuffer.files[fileIndex][0].flags & SAVE_FLAG_FILE_EXISTS) != 0;
}


void save_file_set_lives(u32 lives) {
    gSaveBuffer.files[0][0].livesCount = lives;
}

u32 save_file_get_lives(void) {
    return gSaveBuffer.files[0][0].livesCount;
}


s32 save_file_get_course_star_count(s32 fileIndex, s32 courseIndex) {
    s32 i;
    s32 count = 0;
    u8 flag = 1;
    u8 starFlags = save_file_get_star_flags(fileIndex, courseIndex);

    for (i = 0; i < 6; i++, flag <<= 1) {
        if (starFlags & flag) {
            count++;
        }
    }
    return count;
}


s32 save_file_get_total_star_count(s32 fileIndex, s32 minCourse, s32 maxCourse) {
    s32 count = 0;

    // Get standard course star count.
    for (; minCourse <= maxCourse; minCourse++) {
        count += save_file_get_course_star_count(fileIndex, minCourse);
    }
    if(save_file_get_flags() & SAVE_FLAG_COLLECTED_BOWSER_KEY) {
        count++; //the final bowser key counts as a star too
    }
    return count;
}

void save_file_set_flags(u32 flags) {
    gSaveBuffer.files[gCurrSaveFileNum - 1][0].flags |= (flags | SAVE_FLAG_FILE_EXISTS);
    gSaveFileModified = TRUE;
}

void save_file_clear_flags(u32 flags) {
    gSaveBuffer.files[gCurrSaveFileNum - 1][0].flags &= ~flags;
    gSaveBuffer.files[gCurrSaveFileNum - 1][0].flags |= SAVE_FLAG_FILE_EXISTS;
    gSaveFileModified = TRUE;
}

u32 save_file_get_flags(void) {
    if (gCurrCreditsEntry != NULL || gCurrDemoInput != NULL) {
        return 0;
    }
    return gSaveBuffer.files[0][0].flags;
}


u32 save_file_get_easy_mode_decks_beaten(void) {
    return gSaveBuffer.files[0][0].easyModeDeckWins;
}

u32 save_file_get_normal_mode_decks_beaten(void) {
    return gSaveBuffer.files[0][0].normalModeDeckWins;
}

u32 save_file_get_monty_mode_decks_beaten(void) {
    return gSaveBuffer.files[0][0].montyModeDeckWins;
}


//called whenever you win. adds one win to the win counter, and sets the win flag for the deck you won with.
//you can just use the save_file_get_flags to check for deck wins
void save_file_register_win(void) {
    gSaveBuffer.files[0][0].totalWins++;
    gSaveBuffer.files[0][0].normalModeDeckWins |= 1 << (gLoadedCostume); //TODO: this is just normal mode for now.
    gSaveBuffer.files[0][0].currentDeck = 0;
    gSaveFileModified = TRUE;
}

//I think this is unused
void save_file_cheat_almost_perfect(void) {
    gSaveBuffer.files[0][0].totalWins = 16;
    gSaveBuffer.files[0][0].flags &= ~(1 << (13 + STARTER_MARIO)); //mark everything except mario deck completed

    // gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_MARIO);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_LUIGI);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_TOAD);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_PEACH);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_BABY);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_FALLOUT);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_PIZZA);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_MAY);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_SKELETON);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_ABC);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_DEMON);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_SIMPLE);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_WALKIES);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_GOLD);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_BOWSER);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_TAS);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_YOSHI);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_SONIC);
    gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_GLASS);
    // gSaveBuffer.files[0][0].flags |= 1 << (13 + STARTER_CHAOS);

    gSaveFileModified = TRUE;
}

//same thing but for a loss
void save_file_register_loss(void) {
    gSaveBuffer.files[0][0].totalLosses++;
    gSaveBuffer.files[0][0].currentDeck = 0;
    gSaveFileModified = TRUE;
}

u32 save_file_get_win_count(void) {
    return gSaveBuffer.files[0][0].totalWins;
}

u32 save_file_get_loss_count(void) {
    return gSaveBuffer.files[0][0].totalLosses;
}

void save_file_set_win_count(u8 wins) {
    gSaveBuffer.files[0][0].totalWins = wins;
}

void save_file_save_laminated_passives() {
    gSaveBuffer.files[0][0].laminatedPassives[0] = (u8)0x00;
    gSaveBuffer.files[0][0].laminatedPassives[1] = (u8)0x00;
    gSaveBuffer.files[0][0].laminatedPassives[2] = (u8)0x00;

    for (u8 i = 0; i < gCurrNumPermaPassives; i++)
    {
        gSaveBuffer.files[0][0].laminatedPassives[i] = gPermaPassives[i];
    }
}

void save_file_load_laminated_passives() {
    gCurrNumPermaPassives = 0;
    for (u8 i = 0; i < 3; i++)
    {
        gPermaPassives[i] = gSaveBuffer.files[0][0].laminatedPassives[i];
        if(gSaveBuffer.files[0][0].laminatedPassives[i] != 0) {
            gCurrNumPermaPassives++;
        }
    }
}

//resets all the star flags and such when a run ends.
void save_file_reset_run(void) {

    save_file_clear_flags(SAVE_FLAG_RUN_IN_PROGRESS | SAVE_FLAG_TALKED_TO_CARDBOB | SAVE_FLAG_COLLECTED_BOWSER_KEY);

    //erase the file, starting at course stars, then coin count, life count, saved player deck, luigi deck, monty deck, card pickups, current painting, run time, and total coins collected and spent. then save it. 
    //size is taken from the struct layout itself, so it accounts for padding and stays correct if fields change size
    bzero(&gSaveBuffer.files[0][0].courseStars,
        offsetof(struct SaveFile, totalCoinsSpent) + sizeof(gSaveBuffer.files[0][0].totalCoinsSpent)
        - offsetof(struct SaveFile, courseStars));

    //reset dammit
    gSaveBuffer.files[0][0].totalCoinsCollected = 0;
    gSaveBuffer.files[0][0].totalCoinsSpent = 0;
    gSaveFileModified = TRUE;

    save_file_do_save(0);
}





extern Card montyMoleCards[6];
extern Card CardPickupDeck[14];

STATIC_ASSERT(TOTAL_CARD_COUNT <= 255, "UH OH! Too many cards to save count in a single byte!");

/*
* write all the cards in the current master deck to the save buffer
* this should be called whenever leaving a UI where the cards were changed (like the luigi's shop or vivian's bar)
*/
void save_file_save_deck(u8 deckID) {
    Card *deck;
    struct SaveFileCard *saveDeck;
    u8 deckLength = 0;

    switch (deckID)
    {
        case 0:
            //master deck
            deck = &MasterDeck;
            saveDeck = gSaveBuffer.files[0][0].savedDeck;
            deckLength = DECK_MAX;
            break;
        case 1:
            //luigi shop stock
            deck = &LuigiShop;
            saveDeck = gSaveBuffer.files[0][0].savedLuigiDeck;
            deckLength = SHOP_MAX;
            break;
        
        case 2:
            //monty's current set of cards
            deck = &montyMoleCards;
            saveDeck = gSaveBuffer.files[0][0].savedMontyDeck;
            deckLength = 5;
            break;
        
        case 3:
            //the list of card pickups
            deck = &CardPickupDeck;
            saveDeck = gSaveBuffer.files[0][0].savedCardPickupDeck;
            deckLength = 14;
            break;

        default:
            //that's not a valid ID
            return;
    }

    for (u8 i = 0; i < deckLength; i++)
    {
        if(deck[i].card_type == TYPE_ACTIVE) {
            saveDeck[i].globalCardID = deck[i].enum_id;
            saveDeck[i].uses = deck[i].max_uses;
        }
        else if(deck[i].card_type == TYPE_PASSIVE) {
            saveDeck[i].globalCardID = deck[i].enum_id + ACTIVE_CARD_MAX - 1;
            saveDeck[i].uses = deck[i].max_uses;
        }
        else if(deck[i].card_type == TYPE_SPECIAL) {
            saveDeck[i].globalCardID = deck[i].enum_id + ACTIVE_CARD_MAX + PASSIVE_MAX - 2;
            saveDeck[i].uses = deck[i].max_uses;
        }
        else {
            saveDeck[i].globalCardID = 0;
            saveDeck[i].uses = 0;
        }

    }

    gSaveBuffer.files[0][0].flags |= SAVE_FLAG_FILE_EXISTS;
    gSaveFileModified = TRUE;
}

/*
* loads into the master deck from the save file (check if there's a run in progress with SAVE_FLAG_RUN_IN_PROGRESS before doing this)
*/
void save_file_load_deck(u8 deckID) {
    Card *deck;
    struct SaveFileCard *saveDeck;
    u8 deckLength = 0;
    u8 emptyType = TYPE_EMPTY;

    switch (deckID)
    {
        case 0:
            //master deck
            deck = &MasterDeck;
            saveDeck = gSaveBuffer.files[0][0].savedDeck;
            deckLength = DECK_MAX;
            break;
        case 1:
            deck = &LuigiShop;
            saveDeck = gSaveBuffer.files[0][0].savedLuigiDeck;
            deckLength = SHOP_MAX;
            emptyType = TYPE_DEPLETED; //luigi shop can have depleted cards filling in gaps.
            break;
        
        case 2:
            deck = &montyMoleCards;
            saveDeck = gSaveBuffer.files[0][0].savedMontyDeck;
            deckLength = 5;
            break;

        case 3:
            //the list of card pickups
            deck = &CardPickupDeck;
            saveDeck = gSaveBuffer.files[0][0].savedCardPickupDeck;
            deckLength = 14;
            break;

        default:
            //that's not a valid ID
            return;
    }
    
    u8 card_id = 0;
    for (u8 i = 0; i < deckLength; i++)
    {
        deck[i] = (Card){emptyType, 0, 0, 0, 0, 0};

        deck[i].max_uses = saveDeck[i].uses;
        deck[i].min_uses = deck[i].max_uses;

        card_id = saveDeck[i].globalCardID;
        if(card_id > ACTIVE_CARD_MAX + PASSIVE_MAX - 2) {
            deck[i].card_type = TYPE_SPECIAL;
            deck[i].enum_id = card_id - (ACTIVE_CARD_MAX + PASSIVE_MAX - 2);
            deck[i].card_flags = Special_Cards[deck[i].enum_id].card_flags;
            deck[i].base_price = Special_Cards[deck[i].enum_id].base_price;
        }
        else if(card_id > ACTIVE_CARD_MAX - 1) {
            deck[i].card_type = TYPE_PASSIVE;
            deck[i].enum_id = card_id - (ACTIVE_CARD_MAX - 1);
            deck[i].card_flags = Passive_Cards[deck[i].enum_id].card_flags;
            deck[i].base_price = Passive_Cards[deck[i].enum_id].base_price;
        }
        else if(card_id != 0){
            deck[i].card_type = TYPE_ACTIVE;
            deck[i].enum_id = card_id;
            deck[i].card_flags = Active_Cards[deck[i].enum_id].card_flags;
            deck[i].base_price = determine_card_value(Active_Cards[deck[i].enum_id].base_price, Active_Cards[deck[i].enum_id].min_uses, deck[i].max_uses);
        }
        //otherwise it's an empty.
    }
}

/**
 * Return the bitset of obtained stars in the specified course.
 * If course is COURSE_NONE, return the bitset of obtained castle secret stars.
 * most significant bit is "Course Card Collected" flag, next is "level seen this run" flag, then the six named stars.
 */

//courseStars has fewer bytes than there are courses, so every access has to be checked against its size
static s32 course_has_star_byte(s32 courseIndex) {
    return courseIndex >= 0 && courseIndex < SAVE_COURSE_STAR_BYTES;
}

u32 save_file_get_star_flags(s32 fileIndex, s32 courseIndex) {
    u32 starFlags;

    if (courseIndex == COURSE_NUM_TO_INDEX(COURSE_NONE)) {
        // only the bowser key is a flag
        starFlags = (save_file_get_flags() & SAVE_FLAG_COLLECTED_BOWSER_KEY) ? 1 : 0; //the bowser key
    } else if (course_has_star_byte(courseIndex)) {
        starFlags = gSaveBuffer.files[fileIndex][0].courseStars[courseIndex] & 0x3F; //0x3F instead of 0x7F since the 100 coin star's not a thing anymore
    } else {
        starFlags = 0; //no star byte for this course
    }

    return starFlags;
}

/**
 * Add to the bitset of obtained stars in the specified course.
 * If course is COURSE_NONE, add to the bitset of obtained castle secret stars.
 */
void save_file_set_star_flags(s32 fileIndex, s32 courseIndex, u32 starFlags) {
    if (courseIndex == COURSE_NUM_TO_INDEX(COURSE_NONE)) {
        gSaveBuffer.files[fileIndex][0].flags |= SAVE_FLAG_COLLECTED_BOWSER_KEY; //it's the bowser key. cannot be anything else
    } else if (course_has_star_byte(courseIndex)) {
        gSaveBuffer.files[fileIndex][0].courseStars[courseIndex] |= starFlags;
    } else {
        return; //no star byte for this course
    }

    gSaveBuffer.files[fileIndex][0].flags |= SAVE_FLAG_FILE_EXISTS;
    gSaveFileModified = TRUE;
}


/**
 * Return TRUE if the course card has been collected in the current course.
 */
s32 save_file_get_course_card_collected(void) {
    s32 courseIndex = COURSE_NUM_TO_INDEX(gCurrCourseNum);
    if (!course_has_star_byte(courseIndex)) {
        return FALSE;
    }
    return (gSaveBuffer.files[0][0].courseStars[courseIndex] & COURSE_FLAG_CARD_COLLECTED) != 0;
}

/**
 * Marks the course card as collected in the current course.
 */
void save_file_set_course_card_collected(void) {
    s32 courseIndex = COURSE_NUM_TO_INDEX(gCurrCourseNum);
    if (!course_has_star_byte(courseIndex)) {
        return;
    }
    gSaveBuffer.files[0][0].courseStars[courseIndex] |= COURSE_FLAG_CARD_COLLECTED;
    gSaveBuffer.files[0][0].flags |= SAVE_FLAG_FILE_EXISTS;
    gSaveFileModified = TRUE;
}


/**
 * Return TRUE if the course has been "seen", 
 */
s32 save_file_get_course_seen(s32 courseIndex) {
    if (!course_has_star_byte(courseIndex)) {
        return FALSE; //bowser stage/hub should not be rolled. this doesn't matter
    }
    return ((gSaveBuffer.files[0][0].courseStars[courseIndex] & COURSE_FLAG_SEEN_BEFORE) ? TRUE : FALSE);
}

/**
 * Sets a course as "seen", so it won't be rolled again this run, at least until every course has been seen
 */
void save_file_set_course_seen(s32 courseIndex) {
    if (!course_has_star_byte(courseIndex)) {
        return; //bowser course? who cares if it's seen, you can't roll it.
    }
    gSaveBuffer.files[0][0].courseStars[courseIndex] |= COURSE_FLAG_SEEN_BEFORE;

    gSaveBuffer.files[0][0].flags |= SAVE_FLAG_FILE_EXISTS;
    gSaveFileModified = TRUE;
}

// marks a course as unseen. Called when every course has been seen this run.
void save_file_set_course_unseen(s32 courseIndex) {
    if (!course_has_star_byte(courseIndex)) {
        return; //bowser course? who cares if it's seen, you can't roll it.
    }
    gSaveBuffer.files[0][0].courseStars[courseIndex] &= ~COURSE_FLAG_SEEN_BEFORE;

    gSaveBuffer.files[0][0].flags |= SAVE_FLAG_FILE_EXISTS;
    gSaveFileModified = TRUE;
}

//sets the total playtime for this run 
void save_file_set_total_time(u32 time) {
    gSaveBuffer.files[0][0].totalTime = time;
}

//returns the total cumulative playtime for this run
u32 save_file_get_total_time(void) {
    return gSaveBuffer.files[0][0].totalTime;
}


void save_file_set_sound_mode(u16 mode) {
    set_sound_mode(mode);
    gSaveBuffer.menuData.soundMode = mode;

    gMainMenuDataModified = TRUE;
    save_main_menu_data();
}

#ifdef WIDE
u32 save_file_get_widescreen_mode(void) {
    return gSaveBuffer.menuData.wideMode;
}

void save_file_set_widescreen_mode(u8 mode) {
    gSaveBuffer.menuData.wideMode = mode;

    gMainMenuDataModified = TRUE;
    save_main_menu_data();
}
#endif

u32 save_file_get_sound_mode(void) {
    if (gSaveBuffer.menuData.soundMode >= SOUND_MODE_COUNT) {
        return 0;
    }

    return gSaveBuffer.menuData.soundMode;
}


void save_file_cheat_card(void) {
    gSaveBuffer.files[0][0].savedDeck[0] = (struct SaveFileCard){ACTIVE_CARD_RANDOM_TELEPORT, 50};
    gSaveBuffer.files[0][0].savedDeck[1] = (struct SaveFileCard){ACTIVE_CARD_L_LEVITATE, 50};
    gSaveBuffer.files[0][0].savedDeck[2] = (struct SaveFileCard){ACTIVE_CARD_ALL_3_CAPS, 50};
}


