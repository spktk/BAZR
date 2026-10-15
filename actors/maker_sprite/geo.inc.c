#include "src/game/envfx_snow.h"

const GeoLayout maker_sprite_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
		GEO_SWITCH_CASE(4, geo_switch_anim_state),
		GEO_OPEN_NODE(),
			GEO_DISPLAY_LIST(LAYER_ALPHA, maker_sprite_Plane_mesh_layer_4_baby),
			GEO_DISPLAY_LIST(LAYER_ALPHA, maker_sprite_Plane_mesh_layer_4_pig),
			GEO_DISPLAY_LIST(LAYER_ALPHA, maker_sprite_Plane_mesh_layer_4_musicnote),
			GEO_DISPLAY_LIST(LAYER_ALPHA, maker_sprite_Plane_mesh_layer_4_darkswirl),
		GEO_CLOSE_NODE(),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
