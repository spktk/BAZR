#include "src/game/envfx_snow.h"

const GeoLayout lips_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
		GEO_OPEN_NODE(),
			GEO_SWITCH_CASE(4, geo_switch_anim_state),
			GEO_OPEN_NODE(),
				GEO_DISPLAY_LIST(LAYER_ALPHA, lips_Plane_mesh_layer_4_1),
				GEO_DISPLAY_LIST(LAYER_ALPHA, lips_Plane_mesh_layer_4_2),
				GEO_DISPLAY_LIST(LAYER_ALPHA, lips_Plane_mesh_layer_4_3),
				GEO_DISPLAY_LIST(LAYER_ALPHA, lips_Plane_mesh_layer_4_4),
			GEO_CLOSE_NODE(),
		GEO_CLOSE_NODE(),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
