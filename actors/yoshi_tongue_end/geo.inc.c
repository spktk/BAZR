#include "src/game/envfx_snow.h"
#include "game/geo_misc.h"

const GeoLayout yoshi_tongue_end_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
		GEO_DISPLAY_LIST(LAYER_ALPHA, yoshi_tongue_end_yoshi_tongue_end_mesh_layer_4),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
