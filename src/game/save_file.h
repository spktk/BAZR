#ifndef SAVE_FILE_H
#define SAVE_FILE_H

#include <PR/ultratypes.h>

#include "types.h"
#include "area.h"
#include "puppycam2.h"

#include "course_table.h"
#include "game/card_system.h"

#if defined(SRAM)
    #define EEPROM_SIZE 0x8000
#elif defined(EEP16K)
    #define EEPROM_SIZE 0x800
#else
    #define EEPROM_SIZE 0x200
#endif

#define NUM_SAVE_FILES 1

// Size of SaveFile.courseStars. Changing this changes the save layout and invalidates existing saves.
// Course indices at or past this have no star byte; the star accessors treat them as empty.
#define SAVE_COURSE_STAR_BYTES 28

struct SaveBlockSignature {
    u16 magic;
    u16 chksum;
};


struct SaveFileCard {
    u8 globalCardID; //ID of the card, if all types of cards were in one big list
    u8 uses; //Total amount of uses this card has. 
};

/*
things we need to save

save flags for progression
stars collected
total coin count
current cards in the deck
save flags for completion of decks
total wins
total losses


save flags for which interesting cards the witch has mentioned

*/

struct SaveFile {

    u32 flags;

    // Star flags for each course.
    // The most significant bit of the byte *following* each course is set if the
    // cannon is open.
    u8 courseStars[SAVE_COURSE_STAR_BYTES]; // NOT COURSE_COUNT: there are more courses than bytes, so always go through the bounds-checked accessors
    u16 coinCount; //total coins
    u8 livesCount; //total lives
    struct SaveFileCard savedDeck[50]; //(0x23)
    struct SaveFileCard savedLuigiDeck[6]; //(0x87)
    struct SaveFileCard savedMontyDeck[5];  //(0x93)
    struct SaveFileCard savedCardPickupDeck[14]; //(0x9D)
    u8 currentPainting; //(0xB9)
    u32 totalTime; //(0xBA) total time spent per run
    u16 totalCoinsCollected; //(0xBE) total coins collected in a run (what's going wrong here...)
    u16 totalCoinsSpent; //(0xC0) total coins spent in a run
    u8 totalWins;
    u8 totalLosses;
    u32 normalModeDeckWins; //bitflags for decks beaten on normal mode
    u8 currentDeck; //the playermodel/challenge deck chosen
    u8 laminatedPassives[3]; //the potentially 3 laminated passive you could have
    u32 easyModeDeckWins;
    u32 montyModeDeckWins;

    struct SaveBlockSignature signature; // 32 bits
};

//Save file format from BAZR 1.0.3 and older. kept around for save file migration
struct OldSaveFile {

    u32 flags;

    // Star flags for each course.
    // The most significant bit of the byte *following* each course is set if the
    // cannon is open.
    u8 courseStars[COURSE_COUNT]; // 200 bits (25 bytes)
    u16 coinCount; //total coins
    u8 livesCount; //total lives
    struct SaveFileCard savedDeck[50]; //(0x23)
    struct SaveFileCard savedLuigiDeck[6]; //(0x87)
    struct SaveFileCard savedMontyDeck[5];  //(0x93)
    struct SaveFileCard savedCardPickupDeck[14]; //(0x9D)
    u8 currentPainting; //(0xB9)
    u32 totalTime; //(0xBA) total time spent per run
    u16 totalCoinsCollected; //(0xBE) total coins collected in a run (what's going wrong here...)
    u16 totalCoinsSpent; //(0xC0) total coins spent in a run
    u8 totalWins;
    u8 totalLosses;
    u32 cardExplainedFlags;
    u8 currentDeck; //the playermodel/challenge deck chosen
    u8 laminatedPassives[3]; //the potentially 3 laminated passive you could have
    struct SaveBlockSignature signature; // 32 bits
};

enum SaveFileIndex {
    SAVE_FILE_A,
    SAVE_FILE_B,
    SAVE_FILE_C,
    SAVE_FILE_D
};

struct MainMenuSaveData {
    // Each save file has a 2 bit "age" for each course. The higher this value,
    // the older the high score is. This is used for tie-breaking when displaying
    // on the high score screen.

    u8 soundMode: 2;
#ifdef WIDE
    u8 wideMode: 1;
#endif

#if MULTILANG
    u8 language: 2;
#define SUBTRAHEND 8
#else
#define SUBTRAHEND 6
#endif
    u8 firstBoot;

    #ifdef PUPPYCAM
    struct gPuppyOptions saveOptions;
    #endif
    struct SaveBlockSignature signature;
};

struct SaveBuffer {
    // Each of the four save files has two copies. If one is bad, the other is used as a backup.
    struct SaveFile files[NUM_SAVE_FILES][2];
    // Main menu data, storing config options.
    struct MainMenuSaveData menuData;
};

struct OldSaveBuffer {
    // Each of the four save files has two copies. If one is bad, the other is used as a backup.
    struct OldSaveFile files[NUM_SAVE_FILES][2];
    // Main menu data, storing config options.
    struct MainMenuSaveData menuData;
};

#ifdef PUPPYCAM
extern void puppycam_set_save(void);
extern void puppycam_get_save(void);
extern void puppycam_check_save(void);
#endif

STATIC_ASSERT(sizeof(struct SaveBuffer) <= EEPROM_SIZE, "ERROR: Save struct too big for specified save type");

extern u8 gLastCompletedCourseNum;
extern u8 gLastCompletedStarNum;
extern s8 sUnusedGotGlobalCoinHiScore;
extern u8 gGotFileCoinHiScore;
extern u8 gCurrCourseStarFlags;
extern u8 gSpecialTripleJump;
extern s8 gLevelToCourseNumTable[];

enum CourseFlags {
    COURSE_FLAG_CARD_COLLECTED       = (1 <<  7), /* 0x00000080 */
    COURSE_FLAG_SEEN_BEFORE          = (1 <<  6), /* 0x00000040 */
};

// game progress flags (all of these can be replaced)
enum SaveProgressFlags {
    SAVE_FLAG_FILE_EXISTS            = (1 <<  0), /* 0x00000001 */
    SAVE_FLAG_RUN_IN_PROGRESS        = (1 <<  1), /* 0x00000002 */
    SAVE_FLAG_TALKED_TO_WITCH        = (1 <<  2), /* 0x00000004 */
    SAVE_FLAG_TALKED_TO_CARDBOB      = (1 <<  3), /* 0x00000008 */
    SAVE_FLAG_HEARD_TOAD_INTRO       = (1 <<  4), /* 0x00000010 */
    SAVE_FLAG_IS_IN_LEVEL            = (1 <<  5), /* 0x00000020 */
    SAVE_FLAG_COLLECTED_BOWSER_KEY   = (1 <<  6), /* 0x00000040 */
    SAVE_FLAG_GOT_999_COINS          = (1 <<  7), /* 0x00000080 */
    SAVE_FLAG_BEAT_KB                = (1 <<  8), /* 0x00000100 */
    SAVE_FLAG_BEAT_KW                = (1 <<  9), /* 0x00000200 */
    SAVE_FLAG_BEAT_BB                = (1 << 10), /* 0x00000400 */
    SAVE_FLAG_BEAT_ER                = (1 << 11), /* 0x00000800 */
    SAVE_FLAG_BEAT_WG                = (1 << 12), /* 0x00001000 */
    SAVE_FLAG_PERFECT_RUN            = (1 << 13), /* 0x00002000 */
    SAVE_FLAG_UNUSED_7               = (1 << 14), /* 0x00004000 */
    SAVE_FLAG_UNUSED_8               = (1 << 15), /* 0x00008000 */
    SAVE_FLAG_UNUSED_9               = (1 << 16), /* 0x00010000 */
    SAVE_FLAG_UNUSED_10              = (1 << 17), /* 0x00020000 */
    SAVE_FLAG_UNUSED_11              = (1 << 18), /* 0x00040000 */
    SAVE_FLAG_UNUSED_12              = (1 << 19), /* 0x00080000 */
    SAVE_FLAG_UNUSED_13              = (1 << 20), /* 0x00100000 */
    SAVE_FLAG_UNUSED_14              = (1 << 21), /* 0x00200000 */
    SAVE_FLAG_UNUSED_15              = (1 << 22), /* 0x00400000 */
    SAVE_FLAG_UNUSED_16              = (1 << 23), /* 0x00800000 */
    SAVE_FLAG_UNUSED_17              = (1 << 24), /* 0x01000000 */
    SAVE_FLAG_UNUSED_18              = (1 << 25), /* 0x02000000 */
    SAVE_FLAG_UNUSED_19              = (1 << 26), /* 0x04000000 */
    SAVE_FLAG_UNUSED_20              = (1 << 27), /* 0x08000000 */
    SAVE_FLAG_UNUSED_21              = (1 << 28), /* 0x10000000 */
    SAVE_FLAG_UNUSED_22              = (1 << 29), /* 0x20000000 */
    SAVE_FLAG_UNUSED_23              = (1 << 30), /* 0x40000000 */
    SAVE_FLAG_IS_UPDATED_SAVE_FILE   = (1 << 31), /* 0x80000000 */
};

enum DecksBeaten {
    DECK_SAVE_FLAG_WON_MARIO    = (1 <<  0), /* 0x00000001 */
    DECK_SAVE_FLAG_WON_LUIGI    = (1 <<  1), /* 0x00000002 */
    DECK_SAVE_FLAG_WON_TOAD     = (1 <<  2), /* 0x00000004 */
    DECK_SAVE_FLAG_WON_PEACH    = (1 <<  3), /* 0x00000008 */
    DECK_SAVE_FLAG_WON_BABY     = (1 <<  4), /* 0x00000010 */
    DECK_SAVE_FLAG_WON_FALLOUT  = (1 <<  5), /* 0x00000020 */
    DECK_SAVE_FLAG_WON_PIZZA    = (1 <<  6), /* 0x00000040 */
    DECK_SAVE_FLAG_WON_MAY      = (1 <<  7), /* 0x00000080 */
    DECK_SAVE_FLAG_WON_SKELETON = (1 <<  8), /* 0x00000100 */
    DECK_SAVE_FLAG_WON_ABC      = (1 <<  9), /* 0x00000200 */
    DECK_SAVE_FLAG_WON_DEMON    = (1 << 10), /* 0x00000400 */
    DECK_SAVE_FLAG_WON_SIMPLE   = (1 << 11), /* 0x00000800 */
    DECK_SAVE_FLAG_WON_WALKIES  = (1 << 12), /* 0x00001000 */
    DECK_SAVE_FLAG_WON_GOLD     = (1 << 13), /* 0x00002000 */
    DECK_SAVE_FLAG_WON_BOWSER   = (1 << 14), /* 0x00004000 */
    DECK_SAVE_FLAG_WON_TAS      = (1 << 15), /* 0x00008000 */
    DECK_SAVE_FLAG_WON_CHAOS    = (1 << 16), /* 0x00010000 */
    DECK_SAVE_FLAG_WON_YOSHI    = (1 << 17), /* 0x00020000 */
    DECK_SAVE_FLAG_WON_SONIC    = (1 << 18), /* 0x00040000 */
    DECK_SAVE_FLAG_WON_GLASS    = (1 << 19), /* 0x00080000 */
    DECK_SAVE_FLAG_WON_DIZZY    = (1 << 20), /* 0x00100000 */
    DECK_SAVE_FLAG_WON_WARIO    = (1 << 21), /* 0x00200000 */
    DECK_SAVE_FLAG_WON_BOMB     = (1 << 22), /* 0x00400000 */
    DECK_SAVE_FLAG_WON_IRON     = (1 << 23), /* 0x00800000 */
    DECK_SAVE_FLAG_UNUSED_7     = (1 << 24), /* 0x01000000 */
    DECK_SAVE_FLAG_UNUSED_8     = (1 << 25), /* 0x02000000 */
    DECK_SAVE_FLAG_UNUSED_9     = (1 << 26), /* 0x04000000 */
    DECK_SAVE_FLAG_UNUSED_10    = (1 << 27), /* 0x08000000 */
    DECK_SAVE_FLAG_UNUSED_11    = (1 << 28), /* 0x10000000 */
    DECK_SAVE_FLAG_UNUSED_12    = (1 << 29), /* 0x20000000 */
    DECK_SAVE_FLAG_UNUSED_13    = (1 << 30), /* 0x40000000 */
    DECK_SAVE_FLAG_UNUSED_14    = (1 << 31), /* 0x80000000 */
};


// game progress flags (all of these can be replaced)
enum OldSaveProgressFlags {
    OLD_SAVE_FLAG_FILE_EXISTS            = (1 <<  0), /* 0x00000001 */
    OLD_SAVE_FLAG_RUN_IN_PROGRESS        = (1 <<  1), /* 0x00000002 */
    OLD_SAVE_FLAG_TALKED_TO_WITCH        = (1 <<  2), /* 0x00000004 */
    OLD_SAVE_FLAG_TALKED_TO_CARDBOB      = (1 <<  3), /* 0x00000008 */
    OLD_SAVE_FLAG_HEARD_TOAD_INTRO       = (1 <<  4), /* 0x00000010 */
    OLD_SAVE_FLAG_IS_IN_LEVEL            = (1 <<  5), /* 0x00000020 */
    OLD_SAVE_FLAG_COLLECTED_BOWSER_KEY   = (1 <<  6), /* 0x00000040 */
    OLD_SAVE_FLAG_UNLOCKED_UPSTAIRS_DOOR = (1 <<  7), /* 0x00000080 */
    OLD_SAVE_FLAG_DDD_MOVED_BACK         = (1 <<  8), /* 0x00000100 */
    OLD_SAVE_FLAG_MOAT_DRAINED           = (1 <<  9), /* 0x00000200 */
    OLD_SAVE_FLAG_UNLOCKED_PSS_DOOR      = (1 << 10), /* 0x00000400 */
    OLD_SAVE_FLAG_UNLOCKED_WF_DOOR       = (1 << 11), /* 0x00000800 */
    OLD_SAVE_FLAG_GOT_999_COINS          = (1 << 12), /* 0x00001000 */
    OLD_SAVE_FLAG_WON_MARIO_DECK         = (1 << 13), /* 0x00002000 */
    OLD_SAVE_FLAG_WON_LUIGI_DECK         = (1 << 14), /* 0x00004000 */
    OLD_SAVE_FLAG_WON_TOAD_DECK          = (1 << 15), /* 0x00008000 */
    OLD_SAVE_FLAG_WON_PEACH_DECK         = (1 << 16), /* 0x00010000 */
    OLD_SAVE_FLAG_WON_BABY_DECK          = (1 << 17), /* 0x00020000 */
    OLD_SAVE_FLAG_WON_FALLOUT_DECK       = (1 << 18), /* 0x00040000 */
    OLD_SAVE_FLAG_WON_PIZZA_DECK         = (1 << 19), /* 0x00080000 */
    OLD_SAVE_FLAG_WON_MAY_DECK           = (1 << 20), /* 0x00100000 */
    OLD_SAVE_FLAG_WON_SKELETON_DECK      = (1 << 21), /* 0x00200000 */
    OLD_SAVE_FLAG_WON_ABC_DECK           = (1 << 22), /* 0x00400000 */
    OLD_SAVE_FLAG_WON_DEMON_DECK         = (1 << 23), /* 0x00800000 */
    OLD_SAVE_FLAG_WON_SIMPLE_DECK        = (1 << 24), /* 0x01000000 */
    OLD_SAVE_FLAG_WON_WALKIES_DECK       = (1 << 25), /* 0x02000000 */
    OLD_SAVE_FLAG_WON_GOLD_DECK          = (1 << 26), /* 0x04000000 */
    OLD_SAVE_FLAG_WON_BOWSER_DECK        = (1 << 27), /* 0x08000000 */
    OLD_SAVE_FLAG_WON_TAS_DECK           = (1 << 28), /* 0x10000000 */
    OLD_SAVE_FLAG_WON_CHAOS_DECK         = (1 << 29), /* 0x20000000 */
    OLD_SAVE_FLAG_UNUSED_5               = (1 << 30), /* 0x40000000 */
    OLD_SAVE_FLAG_IS_UPDATED_SAVE_FILE   = (1 << 31), /* 0x80000000 */
};


enum CardExplainedFlags {
    CARD_EXPLAIN_FLAG_WEAK_JUMP          = (1 <<  0), /* 0x00000001 */
    CARD_EXPLAIN_FLAG_GALAXY_SPIN        = (1 <<  1), /* 0x00000002 */
    CARD_EXPLAIN_FLAG_AIR_JUMP           = (1 <<  2), /* 0x00000004 */
    CARD_EXPLAIN_FLAG_CROUCH             = (1 <<  3), /* 0x00000008 */
    CARD_EXPLAIN_FLAG_WARP_FORWARD       = (1 <<  4), /* 0x00000010 */
    CARD_EXPLAIN_FLAG_BLJ                = (1 <<  5), /* 0x00000020 */
    CARD_EXPLAIN_FLAG_UPDRAFT            = (1 <<  6), /* 0x00000040 */
    CARD_EXPLAIN_FLAG_REAL_CARD          = (1 <<  7), /* 0x00000080 */
    CARD_EXPLAIN_FLAG_EXODIA             = (1 <<  8), /* 0x00000100 */
    CARD_EXPLAIN_FLAG_STUCK_GROUND       = (1 <<  9), /* 0x00000200 */
    CARD_EXPLAIN_FLAG_LAUNCH_TO_STAR     = (1 << 10), /* 0x00000400 */
    CARD_EXPLAIN_FLAG_MYSTERY            = (1 << 11), /* 0x00000800 */
    CARD_EXPLAIN_FLAG_BALLOON            = (1 << 12), /* 0x00001000 */
    CARD_EXPLAIN_FLAG_WALLKICK           = (1 << 13), /* 0x00002000 */
    CARD_EXPLAIN_FLAG_RNG_MANIP          = (1 << 14), /* 0x00004000 */
    CARD_EXPLAIN_FLAG_GREEN_DEMON        = (1 << 15), /* 0x00008000 */
    CARD_EXPLAIN_FLAG_XBOX               = (1 << 16), /* 0x00010000 */
    CARD_EXPLAIN_FLAG_WALKIES            = (1 << 17), /* 0x00020000 */
    CARD_EXPLAIN_FLAG_REVERSE_CONTROLS   = (1 << 18), /* 0x00040000 */
    CARD_EXPLAIN_FLAG_STAR_MAGNET        = (1 << 19), /* 0x00080000 */
    CARD_EXPLAIN_FLAG_DS_DPAD            = (1 << 20), /* 0x00100000 */
    CARD_EXPLAIN_FLAG_SHUFFLER           = (1 << 21), /* 0x01000000 */
    CARD_EXPLAIN_FLAG_SHELL_SPAWN        = (1 << 22), /* 0x02000000 */
    CARD_EXPLAIN_FLAG_TRIP               = (1 << 23), /* 0x04000000 */
    CARD_EXPLAIN_FLAG_BUTTON_LOCK        = (1 << 24), /* 0x08000000 */
    CARD_EXPLAIN_FLAG_METAL_CAP          = (1 << 25), /* 0x10000000 */
    CARD_EXPLAIN_FLAG_VANISH_CAP         = (1 << 26), /* 0x10000000 */
    CARD_EXPLAIN_FLAG_BUTTERY            = (1 << 27), /* 0x10000000 */
    CARD_EXPLAIN_FLAG_RESTORE_DURABILITY = (1 << 28), /* 0x10000000 */
    CARD_EXPLAIN_FLAG_CRASH_SCREEN       = (1 << 29), /* 0x10000000 */
    CARD_EXPLAIN_FLAG_HOVERBOOTS         = (1 << 30), /* 0x10000000 */
    CARD_EXPLAIN_FLAG_PIZZA_TIME         = (1 << 31), /* 0x10000000 */
    
};

enum StarFlags {
    STAR_FLAGS_NONE         = (0 << 0), // 0x00
    STAR_FLAG_ACT_1         = (1 << 0), // 0x01
    STAR_FLAG_ACT_2         = (1 << 1), // 0x02
    STAR_FLAG_ACT_3         = (1 << 2), // 0x04
    STAR_FLAG_ACT_4         = (1 << 3), // 0x08
    STAR_FLAG_ACT_5         = (1 << 4), // 0x10
    STAR_FLAG_ACT_6         = (1 << 5), // 0x20
    STAR_FLAG_ACT_100_COINS = (1 << 6), // 0x40
    STAR_FLAG_LAST          = STAR_FLAG_ACT_100_COINS
};

#define SAVE_FLAG_TO_STAR_FLAG(cmd) (((cmd) >> 24) & 0x7F)
#define STAR_FLAG_TO_SAVE_FLAG(cmd) ((cmd) << 24)

// Variable for setting a warp checkpoint.

// possibly a WarpDest struct where arg is a union. TODO: Check?
struct WarpCheckpoint {
    /*0x00*/ u8 actNum;
    /*0x01*/ u8 courseNum;
    /*0x02*/ u8 levelID;
    /*0x03*/ u8 areaNum;
    /*0x04*/ u8 warpNode;
};

extern struct WarpCheckpoint gWarpCheckpoint;

extern s8 gMainMenuDataModified;
extern s8 gSaveFileModified;

void save_file_do_save(s32 fileIndex);
void save_file_erase(s32 fileIndex);
void save_file_copy(s32 srcFileIndex, s32 destFileIndex);
void save_file_load_all(void);
void save_file_reload(void);
void save_file_collect_star_or_key(s16 coinScore, s16 starIndex);

u8 save_file_check_reset(void);

void save_file_set_deck(u8 currentDeck);
u8 save_file_get_deck(void);

void save_file_update_total_coins(void);
u16 save_file_get_total_coins(void);

void save_file_spend_coins(u16 coins);
void save_file_earn_coins(u16 coins);

void save_file_set_lives(u32 lives);
u32 save_file_get_lives(void);

void save_file_save_deck(u8 deckID);
void save_file_load_deck(u8 deckID);

void save_file_set_painting_id(u8 paintingID);
u8 save_file_get_painting_id(void);

s32 save_file_exists(s32 fileIndex);
s32 save_file_get_course_star_count(s32 fileIndex, s32 courseIndex);
s32 save_file_get_total_star_count(s32 fileIndex, s32 minCourse, s32 maxCourse);
void save_file_set_flags(u32 flags);
void save_file_clear_flags(u32 flags);
u32 save_file_get_flags(void);

u32 save_file_get_easy_mode_decks_beaten(void);
u32 save_file_get_normal_mode_decks_beaten(void);
u32 save_file_get_monty_mode_decks_beaten(void);


u16 save_file_get_spent_coins(void);
u16 save_file_get_collected_coins(void);

void save_file_register_win(void);
void save_file_register_loss(void);

void save_file_cheat_almost_perfect(void);

u32 save_file_get_win_count(void);
u32 save_file_get_loss_count(void);

void save_file_set_win_count(u8 wins);

void save_file_save_laminated_passives();
void save_file_load_laminated_passives();

u32 save_file_get_star_flags(s32 fileIndex, s32 courseIndex);
void save_file_set_star_flags(s32 fileIndex, s32 courseIndex, u32 starFlags);
void save_file_reset_run(void);
s32 save_file_get_course_card_collected(void);
void save_file_set_course_card_collected(void);

s32 save_file_get_course_seen(s32 courseIndex);
void save_file_set_course_seen(s32 courseIndex);
void save_file_set_course_unseen(s32 courseIndex);

void save_file_set_total_time(u32 time);
u32 save_file_get_total_time(void);

void save_file_set_sound_mode(u16 mode);
u32 save_file_get_sound_mode(void);

void save_file_cheat_card(void);
#ifdef WIDE
u32 save_file_get_widescreen_mode(void);
void save_file_set_widescreen_mode(u8 mode);
#endif


#define LANGUAGE_ENGLISH 0

#endif // SAVE_FILE_H
