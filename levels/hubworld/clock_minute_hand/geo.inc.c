// 0x0E001530
const GeoLayout hubworld_geo_minute_hand[] = {
   GEO_CULLING_RADIUS(300),
   GEO_OPEN_NODE(),
      GEO_DISPLAY_LIST(LAYER_OPAQUE, hubworld_clock_dl_minute_hand),
   GEO_CLOSE_NODE(),
   GEO_END(),
};
