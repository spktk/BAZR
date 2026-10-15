#include "src/game/envfx_snow.h"

const GeoLayout boat_geo[] = {
	GEO_CULLING_RADIUS(5000),
	GEO_OPEN_NODE(),
		GEO_DISPLAY_LIST(LAYER_OPAQUE, boat_boat_mesh_layer_1),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
