const GeoLayout textprinter_geo[] = {
   GEO_CULLING_RADIUS(500),
   GEO_OPEN_NODE(),
      GEO_SWITCH_CASE(3, geo_switch_anim_state),
      GEO_OPEN_NODE(),
         /*level name print*/
         GEO_NODE_START(),
         GEO_OPEN_NODE(),
            GEO_ASM(0, geo_exec_hubworld_text_levelname),
         GEO_CLOSE_NODE(),

         /*reroll cost print*/
         GEO_NODE_START(),
         GEO_OPEN_NODE(),
            GEO_ASM(0, geo_exec_hubworld_text_reroll_cost),
         GEO_CLOSE_NODE(),

         /*act names print*/
         GEO_NODE_START(),
         GEO_OPEN_NODE(),
            GEO_ASM(0, geo_exec_hubworld_text_actnames),
         GEO_CLOSE_NODE(),

      GEO_CLOSE_NODE(),
   GEO_CLOSE_NODE(),
   GEO_END(),
};