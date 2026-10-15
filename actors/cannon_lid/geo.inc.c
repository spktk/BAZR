const GeoLayout cannon_lid_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
	GEO_SWITCH_CASE(2, geo_switch_anim_state),
        GEO_OPEN_NODE(),
			GEO_DISPLAY_LIST(LAYER_OPAQUE, cannon_lid_seg8_dl_080048E0),
			GEO_DISPLAY_LIST(LAYER_OPAQUE, cannon_lid_seg8_dl_inert),
		GEO_CLOSE_NODE(),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
