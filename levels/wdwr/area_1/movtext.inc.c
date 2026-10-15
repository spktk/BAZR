
//water box corners... (-6544, -4448) (7532, 7038)
static Movtex wdwr_movtex_area1_water_data[] = {
    MOV_TEX_INIT_LOAD(    1),
    MOV_TEX_ROT_SPEED(   10),
    MOV_TEX_ROT_SCALE(   10),
    MOV_TEX_4_BOX_TRIS( 7532, -4448),
    MOV_TEX_4_BOX_TRIS( 7532,  7038),
    MOV_TEX_4_BOX_TRIS(-6544,  7038),
    MOV_TEX_4_BOX_TRIS(-6544, -4448),
    MOV_TEX_ROT(     ROTATE_COUNTER_CLOCKWISE),
    MOV_TEX_ALPHA(    0x96),
    MOV_TEX_DEFINE(  TEXTURE_WATER),
    MOV_TEX_END(),
};

// 0x07018748
const struct MovtexQuadCollection wdwr_movtex_area1_water[] = {
    {0, wdwr_movtex_area1_water_data},
    {-1, NULL},
};
