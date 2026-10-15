#include "src/game/envfx_snow.h"

const GeoLayout maker_bubble_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
		GEO_SWITCH_CASE(2, geo_switch_anim_state),
		GEO_OPEN_NODE(),
			GEO_DISPLAY_LIST(LAYER_ALPHA, maker_bubble_Plane_mesh_layer_4_dingdong),
			GEO_DISPLAY_LIST(LAYER_ALPHA, maker_bubble_Plane_mesh_layer_4_wrong),
		GEO_CLOSE_NODE(),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
