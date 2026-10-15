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
#include "levels/dddr/header.h"

/* Fast64 begin persistent block [scripts] */
/* Fast64 end persistent block [scripts] */

const LevelScript level_dddr_entry[] = {
	INIT_LEVEL(),
	LOAD_YAY0(0x7, _dddr_segment_7SegmentRomStart, _dddr_segment_7SegmentRomEnd), 
	LOAD_YAY0(0xa, _water_skybox_yay0SegmentRomStart, _water_skybox_yay0SegmentRomEnd), 
	LOAD_YAY0(0x5, _group1_yay0SegmentRomStart, _group1_yay0SegmentRomEnd), 
	LOAD_RAW(0xc, _group1_geoSegmentRomStart, _group1_geoSegmentRomEnd), 
	LOAD_YAY0(0x6, _group14_yay0SegmentRomStart, _group14_yay0SegmentRomEnd), 
	LOAD_RAW(0xd, _group14_geoSegmentRomStart, _group14_geoSegmentRomEnd), 
	ALLOC_LEVEL_POOL(),
	MARIO(MODEL_MARIO, 0x00000001, bhvMario), 
	LOAD_MODEL_FROM_GEO(MODEL_DDDR_VERTICAL_GEAR, vertical_gear_geo), 
	/* Fast64 begin persistent block [level commands] */
	/* Fast64 end persistent block [level commands] */

	AREA(1, dddr_area_1),
		WARP_NODE(0x0A, LEVEL_BOB, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0xF0, LEVEL_HUBWORLD, 0x01, 0xF0, WARP_NO_CHECKPOINT),
		WARP_NODE(0xF1, LEVEL_HUBWORLD, 0x01, 0xF1, WARP_NO_CHECKPOINT),
		MARIO_POS(0x01, -180, -2194, 425, -1669),
		OBJECT(MODEL_STAR, -823, 3415, -4439, 0, 0, 0, (1 << 24), bhvStar),
		OBJECT(MODEL_DDDR_VERTICAL_GEAR, -4693, 894, -2028, 0, 0, 0, 0x00000000, bhvVerticalGear),
		OBJECT(MODEL_DDDR_VERTICAL_GEAR, -4693, 1236, -3352, 0, 0, 0, 0x00000000, bhvVerticalGear2),
		OBJECT(MODEL_DDDR_VERTICAL_GEAR, -1956, 1484, -5830, 0, -90, 0, 0x00000000, bhvVerticalGear),
		OBJECT(MODEL_DDDR_VERTICAL_GEAR, -650, 1847, -5830, 0, -90, 0, 0x00000000, bhvVerticalGear2),
		OBJECT(MODEL_DDDR_VERTICAL_GEAR, 674, 2107, -5830, 0, -90, 0, 0x00000000, bhvVerticalGear),
		OBJECT(MODEL_NONE, -2194, 425, -1669, 0, -180, 0, (0x0A << 16), bhvSpinAirborneWarp),
		TERRAIN(dddr_area_1_collision),
		MACRO_OBJECTS(dddr_area_1_macro_objs),
		SET_BACKGROUND_MUSIC(0x00, SEQ_LEVEL_WATER),
		TERRAIN_TYPE(TERRAIN_WATER),
		/* Fast64 begin persistent block [area commands] */
		/* Fast64 end persistent block [area commands] */
	END_AREA(),
	FREE_LEVEL_POOL(),
	MARIO_POS(0x01, -180, -2194, 425, -1669),
	CALL(0, lvl_init_or_update),
	CALL_LOOP(1, lvl_init_or_update),
	CLEAR_LEVEL(),
	SLEEP_BEFORE_EXIT(1),
	EXIT(),
};