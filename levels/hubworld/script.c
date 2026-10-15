#include <ultra64.h>
#include "sm64.h"
#include "behavior_data.h"
#include "model_ids.h"
#include "seq_ids.h"
#include "dialog_ids.h"
#include "segment_symbols.h"
#include "level_commands.h"

#include "game/level_update.h"

#include "levels/scripts.h"


#include "make_const_nonconst.h"
#include "levels/hubworld/header.h"

#include "game/hubworld.h"

/* Fast64 begin persistent block [scripts] */
#include "actors/common0.h"
/* Fast64 end persistent block [scripts] */

const LevelScript fast64_hubworld_loads[] = {
	LOAD_MODEL_FROM_GEO(MODEL_CASINO_RESETTI, CasinoResetti_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_VELVET_ROPE, velvet_rope_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_REROLLBUTTON, RerollButton_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_CASINO_LUIGI, CasinoLuigi_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_WITCH, witch_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_VIVIAN, vivian_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_CASINO_TOAD, CasinoToad_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_MONTY, CasinoMonty_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_PACK, pack_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_TEXTPRINTER, textprinter_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_HUBWORLD_CLOCK_MINUTE_HAND, hubworld_geo_minute_hand), 
	LOAD_MODEL_FROM_GEO(MODEL_HUBWORLD_CLOCK_HOUR_HAND, hubworld_geo_hour_hand), 
	RETURN(), 
};

//monty mole, ukiki, fwoosh
const LevelScript hubworld_load_group6[] = {
	LOAD_YAY0(        /*seg*/ 0x05, _group6_yay0SegmentRomStart, _group6_yay0SegmentRomEnd),
    LOAD_RAW(         /*seg*/ 0x0C, _group6_geoSegmentRomStart, _group6_geoSegmentRomEnd),
	RETURN(), 
};

//spindrift, mr blizzard, penguin
const LevelScript hubworld_load_group7[] = {
	LOAD_YAY0(        /*seg*/ 0x05, _group7_yay0SegmentRomStart, _group7_yay0SegmentRomEnd),
    LOAD_RAW(         /*seg*/ 0x0C, _group7_geoSegmentRomStart, _group7_geoSegmentRomEnd),
	RETURN(), 
};

//boo, bookend
const LevelScript hubworld_load_group9[] = {
	LOAD_YAY0(        /*seg*/ 0x05, _group9_yay0SegmentRomStart, _group9_yay0SegmentRomEnd),
    LOAD_RAW(         /*seg*/ 0x0C, _group9_geoSegmentRomStart, _group9_geoSegmentRomEnd),
	RETURN(), 
};

//peach, yoshi
const LevelScript hubworld_load_group10[] = {
	LOAD_YAY0(        /*seg*/ 0x05, _group10_yay0SegmentRomStart, _group10_yay0SegmentRomEnd),
    LOAD_RAW(         /*seg*/ 0x0C, _group10_geoSegmentRomStart, _group10_geoSegmentRomEnd),
	RETURN(), 
};

//bubba, skeeter
const LevelScript hubworld_load_group13[] = {
	LOAD_YAY0(        /*seg*/ 0x06, _group13_yay0SegmentRomStart, _group13_yay0SegmentRomEnd),
    LOAD_RAW(         /*seg*/ 0x0D, _group13_geoSegmentRomStart, _group13_geoSegmentRomEnd),
	RETURN(), 
};

//koopa, whomp, chain chomp, piranha plant
const LevelScript hubworld_load_group14[] = {
	LOAD_YAY0(        /*seg*/ 0x06, _group14_yay0SegmentRomStart, _group14_yay0SegmentRomEnd),
    LOAD_RAW(         /*seg*/ 0x0D, _group14_geoSegmentRomStart, _group14_geoSegmentRomEnd),
	RETURN(), 
};

//lakitu, toad, mips
const LevelScript hubworld_load_group15[] = {
	LOAD_YAY0(        /*seg*/ 0x06, _group15_yay0SegmentRomStart, _group15_yay0SegmentRomEnd),
    LOAD_RAW(         /*seg*/ 0x0D, _group15_geoSegmentRomStart, _group15_geoSegmentRomEnd),
	RETURN(), 
};

//mr i, swoop, scuttlebug, dorrie
const LevelScript hubworld_load_group17[] = {
	LOAD_YAY0(        /*seg*/ 0x06, _group17_yay0SegmentRomStart, _group17_yay0SegmentRomEnd),
    LOAD_RAW(         /*seg*/ 0x0D, _group17_geoSegmentRomStart, _group17_geoSegmentRomEnd),
	RETURN(), 
};




//yoshi on a barstool
static const LevelScript script_func_local_1[] = {
    OBJECT(/*model*/ MODEL_YOSHI, /*pos*/ 2660, 100, 700,    /*angle*/ 0,   0, 0, /*behParam*/ DIALOG_320, /*beh*/ bhvCasinoYoshiNPC),
    RETURN(),
};

//ukiki by luigi
static const LevelScript script_func_local_2[] = {
    OBJECT(/*model*/ MODEL_UKIKI, /*pos*/ -891, 100, 1481,    /*angle*/ 0, 180, 0, /*behParam*/ DIALOG_321, /*beh*/ bhvCasinoUkikiNPC),
    RETURN(),
};

//6 mr i at the bar
static const LevelScript script_func_local_3[] = {
    OBJECT(/*model*/ MODEL_MR_I_BODY, /*pos*/ 2699, 250, 942,    /*angle*/ 0,   0, 0, /*behParam*/ DIALOG_322, /*beh*/ bhvCasinoMrINPC),
	// OBJECT(/*model*/ MODEL_MR_I_BODY, /*pos*/ 2594, 192, 931,    /*angle*/ 0,   0, 0, /*behParam*/ DIALOG_322, /*beh*/ bhvCasinoMrINPC),
	OBJECT(/*model*/ MODEL_MR_I_BODY, /*pos*/ 2430, 250, 1007,   /*angle*/ 0,   0, 0, /*behParam*/ DIALOG_322, /*beh*/ bhvCasinoMrINPC),
	OBJECT(/*model*/ MODEL_MR_I_BODY, /*pos*/ 2163, 250, 1302,   /*angle*/ 0,   0, 0, /*behParam*/ DIALOG_322, /*beh*/ bhvCasinoMrINPC),
	// OBJECT(/*model*/ MODEL_MR_I_BODY, /*pos*/ 2142, 192, 1428,   /*angle*/ 0,   0, 0, /*behParam*/ DIALOG_322, /*beh*/ bhvCasinoMrINPC),
	OBJECT(/*model*/ MODEL_MR_I_BODY, /*pos*/ 2135, 250, 1524,   /*angle*/ 0,   0, 0, /*behParam*/ DIALOG_322, /*beh*/ bhvCasinoMrINPC),
    RETURN(),
};

//slot machine koopa
static const LevelScript script_func_local_4[] = {
    OBJECT(/*model*/ MODEL_KOOPA_WITHOUT_SHELL, /*pos*/ -1322, 100, -666,    /*angle*/ 0, 270, 0, /*behParam*/ DIALOG_323, /*beh*/ bhvCasinoKoopaNPC),
    RETURN(),
};

//gaggle of toads
static const LevelScript script_func_local_5[] = {
    OBJECT(/*model*/ MODEL_TOAD, /*pos*/ -289, 100, -1039,     /*angle*/ 0, 320, 0, /*behParam*/ DIALOG_324, /*beh*/ bhvCasinoToadNPC), //par times board
	OBJECT(/*model*/ MODEL_TOAD, /*pos*/ 859, 1012, -1384,    /*angle*/ 0, 90, 0, /*behParam*/ DIALOG_325, /*beh*/ bhvCasinoToadSplashNPC), //fountain
	OBJECT(/*model*/ MODEL_TOAD, /*pos*/ -1398, 100, 711,    /*angle*/ 0, 90, 0, /*behParam*/ DIALOG_326, /*beh*/ bhvCasinoToadNPC), //luigi's shop
    RETURN(),
};

//penguin family
static const LevelScript script_func_local_6[] = {
    OBJECT(/*model*/ MODEL_PENGUIN, /*pos*/ -1661, 595, -1309,    /*angle*/ 0, 90, 0, /*behParam*/ DIALOG_327, /*beh*/ bhvCasinoPenguinNPC),
	OBJECT(/*model*/ MODEL_PENGUIN,          /*pos*/  -550,  100, -512, /*angle*/ 0,   120, 0, /*behParam*/ 0x00000000, /*beh*/ bhvSmallPenguin),
	OBJECT(/*model*/ MODEL_PENGUIN,          /*pos*/  2042,  100, 227, /*angle*/ 0,   45, 0, /*behParam*/ 0x00000000, /*beh*/ bhvSmallPenguin),
	OBJECT(/*model*/ MODEL_PENGUIN,          /*pos*/  3304,  595, -1023, /*angle*/ 0,   86, 0, /*behParam*/ 0x00000000, /*beh*/ bhvSmallPenguin),
    RETURN(),
};


//ghosts
static const LevelScript script_func_local_7[] = {
	OBJECT(/*model*/ MODEL_BOO, /*pos*/ -1661, 655, -1309,    /*angle*/ 0, 90, 0, /*behParam*/ DIALOG_328, /*beh*/ bhvCasinoBooNPC),
    OBJECT(/*model*/ MODEL_BOO, /*pos*/ -609,   150, -670, /*angle*/ 0,   0, 0, /*behParam*/ 0x00000000, /*beh*/ bhvBooInCastle),
	OBJECT(/*model*/ MODEL_BOO, /*pos*/ 2333,   150, -287, /*angle*/ 0,   0, 0, /*behParam*/ 0x00000000, /*beh*/ bhvBooInCastle),
	OBJECT(/*model*/ MODEL_BOO, /*pos*/ 648,   150, 626, /*angle*/ 0,   0, 0, /*behParam*/ 0x00000000, /*beh*/ bhvBooInCastle),
    RETURN(),
};

//piranha plants in the planters
static const LevelScript script_func_local_8[] = {
	OBJECT(/*model*/ MODEL_PIRANHA_PLANT,     /*pos*/   -1499, 743,  -291, /*angle*/ 0,   45, 0, /*behParam*/ 0x00000000, /*beh*/ bhvCasinoPiranhaPlantNPC),
	OBJECT(/*model*/ MODEL_PIRANHA_PLANT,     /*pos*/   2799,  743,  -291, /*angle*/ 0,  285, 0, /*behParam*/ 0x00000000, /*beh*/ bhvCasinoPiranhaPlantNPC),
    RETURN(),
};

//peach by the painting
static const LevelScript script_func_local_9[] = {
    OBJECT(/*model*/ MODEL_PEACH, /*pos*/ 1325, 100, -680,    /*angle*/ 0, 330, 0, /*behParam*/ DIALOG_329, /*beh*/ bhvCasinoPeachNPC),
    RETURN(),
};

//mips by the fountain
static const LevelScript script_func_local_10[] = {
    OBJECT(/*model*/ MODEL_MIPS, /*pos*/ 15, 995, -1462,    /*angle*/ 0, 90, 0, /*behParam*/ DIALOG_330, /*beh*/ bhvCasinoMipsNPC),
    RETURN(),
};

//big bobomb buddy
static const LevelScript script_func_local_11[] = {
    OBJECT(/*model*/ MODEL_BOBOMB_BUDDY, /*pos*/ 2433, 100, -1322,    /*angle*/ 0, 344, 0, /*behParam*/ DIALOG_331, /*beh*/ bhvCasinoBigBuddyNPC),
    RETURN(),
};

//bathroom koopas and whimp
static const LevelScript script_func_local_12[] = {
    OBJECT(/*model*/ MODEL_KOOPA_WITH_SHELL, /*pos*/ 3456, 595, -689,    /*angle*/ 0, 90, 0, /*behParam*/ DIALOG_332, /*beh*/ bhvCasinoKoopaNPC),
	OBJECT(/*model*/ MODEL_KOOPA_WITH_SHELL, /*pos*/ 3288, 595, -686,    /*angle*/ 0, 79, 0, /*behParam*/ DIALOG_333, /*beh*/ bhvCasinoKoopaNPC),
	OBJECT(/*model*/ MODEL_WHOMP, 			 /*pos*/ 2965, 595, -699,    /*angle*/ 0, 94, 0, /*behParam*/ DIALOG_334, /*beh*/ bhvCasinoWhimpNPC),
    RETURN(),
};

//set the music depending on how you enter the hubworld
static const LevelScript script_func_local_BAZR_music[] = {
    SET_BACKGROUND_MUSIC(0x00, SEQ_BAZR),
    RETURN(),
};

static const LevelScript script_func_local_casino_music[] = {
    SET_BACKGROUND_MUSIC(0x00, SEQ_LUIGI_CASINO),
    RETURN(),
};

const LevelScript level_hubworld_entry[] = {
	INIT_LEVEL(),
	LOAD_YAY0(0x7, _hubworld_segment_7SegmentRomStart, _hubworld_segment_7SegmentRomEnd), 
	LOAD_YAY0(0xa, _wdw_skybox_yay0SegmentRomStart, _wdw_skybox_yay0SegmentRomEnd), 
	LOAD_MIO0(0x08, _common0_yay0SegmentRomStart, _common0_yay0SegmentRomEnd), 
	LOAD_RAW(0x0F, _common0_geoSegmentRomStart, _common0_geoSegmentRomEnd),

	//load different object banks
	CALL(/*arg*/ 0, /*func*/ hubworld_update_character_list), //determine which extra group to load
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 6,              hubworld_load_group6),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 7,              hubworld_load_group7),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 9,              hubworld_load_group9),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 10,             hubworld_load_group10),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 13,             hubworld_load_group13),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 14,             hubworld_load_group14),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 15,             hubworld_load_group15),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 17,             hubworld_load_group17),

	ALLOC_LEVEL_POOL(),
	MARIO(MODEL_MARIO, 0x00000001, bhvMario), 
	JUMP_LINK(script_func_global_1), 
	JUMP_LINK(fast64_hubworld_loads),

	CALL(/*arg*/ 0, /*func*/ hubworld_get_bank_to_load), //load the object models for this group
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 6,              script_func_global_7),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 7,              script_func_global_8),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 9,              script_func_global_10),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 10,             script_func_global_11),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 13,             script_func_global_14),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 14,             script_func_global_15),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 15,             script_func_global_16),
	JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 17,             script_func_global_18),

	/* Fast64 begin persistent block [level commands] */
	/* Fast64 end persistent block [level commands] */

	AREA(1, hubworld_area_1),
		PAINTING_WARP_NODE(0x00, LEVEL_JRB, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		PAINTING_WARP_NODE(0x01, LEVEL_JRB, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		PAINTING_WARP_NODE(0x02, LEVEL_JRB, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0xF0, LEVEL_HUBWORLD, 0x01, 0xF0, WARP_NO_CHECKPOINT),
		WARP_NODE(0xF1, LEVEL_HUBWORLD, 0x01, 0xF1, WARP_NO_CHECKPOINT),
		WARP_NODE(0xF2, LEVEL_HUBWORLD, 0x01, 0xF2, WARP_NO_CHECKPOINT),
		WARP_NODE(0xF3, LEVEL_HUBWORLD, 0x01, 0xF3, WARP_NO_CHECKPOINT),
		OBJECT(MODEL_HUBWORLD_CLOCK_HOUR_HAND, 650, 450, -689, 0, 0, 0, 0x00000000, bhvClockHourHand),
		OBJECT(MODEL_HUBWORLD_CLOCK_MINUTE_HAND, 650, 450, -689, 0, 0, 0, 0x00000000, bhvClockMinuteHand),
		OBJECT(MODEL_NONE, 1400, 100, -900, 0, 45, 0, (DIALOG_065 << 16), bhvSignOnWall),
		OBJECT(MODEL_CASINO_LUIGI, -1293, 100, 1394, 0, 135, 0, 0x00000000, bhvCasinoLuigi),
		MARIO_POS(0x01, 0, 647, 100, 839),
		OBJECT(MODEL_REROLLBUTTON, 650, 150, 100, 0, 0, 0, 0x00000000, bhvRerollButton),
		OBJECT(MODEL_CASINO_RESETTI, 534, 100, 590, 0, 31, 0, 0x00000000, bhvCasinoResetti),
		OBJECT(MODEL_TEXTPRINTER, -289, 774, -1075, 0, -45, 0, (2 << 24), bhvTextPrint),
		OBJECT(MODEL_TEXTPRINTER, 179, 852, -681, 0, 0, 0, (0 << 24), bhvTextPrint),
		OBJECT(MODEL_TEXTPRINTER, 650, 105, 306, -70, 0, 0, (1 << 24), bhvTextPrint),
		OBJECT(MODEL_CASINO_TOAD, -729, 100, 1038, 0, 0, 0, 0x00000000, bhvCasinoToad),
		OBJECT(MODEL_VELVET_ROPE, 650, 100, -650, 0, 0, 0, 0x00000000, bhvVelvetRope),
		OBJECT(MODEL_NONE, 650, 350, -800, 0, -180, 0, (0xF1 << 16), bhvPaintingDeathWarp),
		OBJECT(MODEL_NONE, 650, 350, -800, 0, -180, 0, (0xF2 << 16), bhvAirborneDeathWarp),
		OBJECT(MODEL_NONE, 650, 350, -800, 0, -180, 0, (0xF0 << 16), bhvPaintingStarCollectWarp),
		OBJECT(MODEL_NONE, 650, 100, 887, 0, 0, 0, (0xF3 << 16), bhvInstantActiveWarp),
		OBJECT(MODEL_NONE, 733, 3553, -1491, 0, 0, 0, 0x00000000, bhvWaterfallSoundLoop),
		OBJECT(MODEL_MONTY, 3430, 595, -1524, 0, -40, 0, 0x00000000, bhvCasinoMonty),
		OBJECT(MODEL_VIVIAN, 2470, 100, 1277, 0, -135, 0, 0x00000000, bhvVivian),
		OBJECT(MODEL_WITCH, 282, 995, -1341, 0, -68, 0, 0x00000000, bhvCasinoWitch),

		CALL(/*arg*/ 0, /*func*/ hubworld_get_character_list), //load the chosen character list
		JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 1,              script_func_local_1),
		JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 2,              script_func_local_2),
		JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 3,              script_func_local_3),
		JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 4,              script_func_local_4),
		JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 5,              script_func_local_5),
		JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 6,              script_func_local_6),
		JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 7,              script_func_local_7),
		JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 8,              script_func_local_8),
		JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 9,              script_func_local_9),
		JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 10,             script_func_local_10),
		JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 11,             script_func_local_11),
		JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 12,             script_func_local_12),


		TERRAIN(hubworld_area_1_collision),
		MACRO_OBJECTS(hubworld_area_1_macro_objs),
		CALL(0, hubworld_choose_music),

		JUMP_LINK_IF(   /*op*/ OP_EQ, /*arg*/ 0xF0,              script_func_local_BAZR_music),
		JUMP_LINK_IF(   /*op*/ OP_NEQ, /*arg*/ 0xF0,              script_func_local_casino_music),
		
		TERRAIN_TYPE(TERRAIN_STONE),
		/* Fast64 begin persistent block [area commands] */
		/* Fast64 end persistent block [area commands] */
	END_AREA(),
	FREE_LEVEL_POOL(),
	MARIO_POS(0x01, 0, 647, 100, 839),
	CALL(0, lvl_init_or_update),
	CALL_LOOP(1, lvl_init_or_update),
	CLEAR_LEVEL(),
	SLEEP_BEFORE_EXIT(1),
	EXIT(),
};