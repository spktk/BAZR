#include "src/game/envfx_snow.h"

const GeoLayout card_static_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
	GEO_SWITCH_CASE(8, geo_switch_anim_state),
        GEO_OPEN_NODE(),
			GEO_ANIMATED_PART(LAYER_ALPHA, 0, 0, 0, card_static_mesh_face_0),
			GEO_ANIMATED_PART(LAYER_ALPHA, 0, 0, 0, card_static_mesh_face_1),
			GEO_ANIMATED_PART(LAYER_ALPHA, 0, 0, 0, card_static_mesh_face_2),
			GEO_ANIMATED_PART(LAYER_ALPHA, 0, 0, 0, card_static_mesh_face_3),
			GEO_ANIMATED_PART(LAYER_ALPHA, 0, 0, 0, card_static_mesh_face_4),
			GEO_ANIMATED_PART(LAYER_ALPHA, 0, 0, 0, card_static_mesh_face_5),
			GEO_ANIMATED_PART(LAYER_ALPHA, 0, 0, 0, card_static_mesh_face_6),
			GEO_ANIMATED_PART(LAYER_ALPHA, 0, 0, 0, card_static_mesh_face_7),
		GEO_CLOSE_NODE(),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
