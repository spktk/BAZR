// Door

// 0x03009CE0

// 0x03009CF8

// 0x03009D10

// 0x0300BD10
ALIGNED8 static const Texture door_whomps_texture_rough_wooden_door[] = {
#include "actors/door/rough_wooden_door.rgba16.inc.c"
};

// 0x0300CD10
ALIGNED8 static const Texture door_whomps_texture_rough_wooden_door_sides[] = {
#include "actors/door/rough_wooden_door_overlay.rgba16.inc.c"
};

// 0x03014558
static const Vtx door_whomps_vertex_themed_door_sides[] = {
    {{{    -8,   1000,    -60}, 0, {     0,     70}, {0x81, 0x00, 0x00, 0xff}}},
    {{{    -8,      0,    -60}, 0, {     0,    936}, {0x81, 0x00, 0x00, 0xff}}},
    {{{    -8,      0,     60}, 0, {   992,    936}, {0x81, 0x00, 0x00, 0xff}}},
    {{{    -8,      0,    -60}, 0, {   992,    114}, {0x00, 0x81, 0x00, 0xff}}},
    {{{   591,      0,    -60}, 0, {   992,    856}, {0x00, 0x81, 0x00, 0xff}}},
    {{{   591,      0,     60}, 0, {     0,    856}, {0x00, 0x81, 0x00, 0xff}}},
    {{{    -8,      0,     60}, 0, {     0,    114}, {0x00, 0x81, 0x00, 0xff}}},
    {{{    -8,   1000,     60}, 0, {     0,    114}, {0x00, 0x7f, 0x00, 0xff}}},
    {{{   591,   1000,    -60}, 0, {   992,    856}, {0x00, 0x7f, 0x00, 0xff}}},
    {{{    -8,   1000,    -60}, 0, {   992,    114}, {0x00, 0x7f, 0x00, 0xff}}},
    {{{   591,   1000,     60}, 0, {     0,    856}, {0x00, 0x7f, 0x00, 0xff}}},
    {{{   591,   1000,     60}, 0, {   992,     70}, {0x7f, 0x00, 0x00, 0xff}}},
    {{{   591,      0,     60}, 0, {   992,    936}, {0x7f, 0x00, 0x00, 0xff}}},
    {{{   591,      0,    -60}, 0, {     0,    936}, {0x7f, 0x00, 0x00, 0xff}}},
    {{{   591,   1000,    -60}, 0, {     0,     70}, {0x7f, 0x00, 0x00, 0xff}}},
    {{{    -8,   1000,     60}, 0, {   992,     70}, {0x81, 0x00, 0x00, 0xff}}},
};

// 0x03014658
static const Vtx door_whomps_vertex_themed_door[] = {
    {{{    -8,      0,     60}, 0, {   992,   2016}, {0x00, 0x00, 0x7f, 0xff}}},
    {{{   591,   1000,     60}, 0, {     0,      0}, {0x00, 0x00, 0x7f, 0xff}}},
    {{{    -8,   1000,     60}, 0, {   992,      0}, {0x00, 0x00, 0x7f, 0xff}}},
    {{{   591,      0,     60}, 0, {     0,   2016}, {0x00, 0x00, 0x7f, 0xff}}},
    {{{   591,      0,    -60}, 0, {     0,   2016}, {0x00, 0x00, 0x81, 0xff}}},
    {{{    -8,      0,    -60}, 0, {   992,   2016}, {0x00, 0x00, 0x81, 0xff}}},
    {{{    -8,   1000,    -60}, 0, {   992,      0}, {0x00, 0x00, 0x81, 0xff}}},
    {{{   591,   1000,    -60}, 0, {     0,      0}, {0x00, 0x00, 0x81, 0xff}}},
};

// 0x030146D8
static const Vtx door_whomps_vertex_themed_handle_near_1[] = {
    {{{   492,    468,   -154}, 0, {     0,      0}, {0xe8, 0x47, 0x9a, 0xff}}},
    {{{   414,    412,   -100}, 0, {     0,      0}, {0x82, 0x00, 0x00, 0xff}}},
    {{{   492,    491,   -100}, 0, {     0,      0}, {0x00, 0x7e, 0x00, 0xff}}},
    {{{   492,    468,    154}, 0, {     0,      0}, {0x18, 0x47, 0x66, 0xff}}},
    {{{   492,    357,    154}, 0, {     0,      0}, {0xe9, 0xb8, 0x65, 0xff}}},
    {{{   546,    412,    154}, 0, {     0,      0}, {0x5b, 0xe2, 0x53, 0xff}}},
    {{{   437,    412,    154}, 0, {     0,      0}, {0xa5, 0x1d, 0x53, 0xff}}},
    {{{   492,    491,    100}, 0, {     0,      0}, {0x00, 0x7e, 0x00, 0xff}}},
    {{{   569,    412,    100}, 0, {     0,      0}, {0x7e, 0x00, 0x00, 0xff}}},
    {{{   492,    334,    100}, 0, {     0,      0}, {0x00, 0x82, 0x00, 0xff}}},
    {{{   414,    412,    100}, 0, {     0,      0}, {0x82, 0x00, 0x00, 0xff}}},
    {{{   492,    468,     44}, 0, {     0,      0}, {0xdb, 0x6f, 0xd1, 0xff}}},
    {{{   437,    412,     44}, 0, {     0,      0}, {0x91, 0xdb, 0xd2, 0xff}}},
    {{{   492,    357,     44}, 0, {     0,      0}, {0x26, 0x91, 0xd2, 0xff}}},
    {{{   546,    412,     44}, 0, {     0,      0}, {0x70, 0x24, 0xd2, 0xff}}},
};

// 0x030147C8
static const Vtx door_whomps_vertex_themed_handle_near_2[] = {
    {{{   492,    491,   -100}, 0, {     0,      0}, {0x00, 0x7e, 0x00, 0xff}}},
    {{{   437,    412,    -44}, 0, {     0,      0}, {0x90, 0x24, 0x2e, 0xff}}},
    {{{   492,    468,    -44}, 0, {     0,      0}, {0x26, 0x6f, 0x2f, 0xff}}},
    {{{   492,    468,   -154}, 0, {     0,      0}, {0xe8, 0x47, 0x9a, 0xff}}},
    {{{   546,    412,   -154}, 0, {     0,      0}, {0x5b, 0x1d, 0xae, 0xff}}},
    {{{   492,    357,   -154}, 0, {     0,      0}, {0x18, 0xb9, 0x9b, 0xff}}},
    {{{   437,    412,   -154}, 0, {     0,      0}, {0xa6, 0xe2, 0xad, 0xff}}},
    {{{   414,    412,   -100}, 0, {     0,      0}, {0x82, 0x00, 0x00, 0xff}}},
    {{{   569,    412,   -100}, 0, {     0,      0}, {0x7e, 0x00, 0x00, 0xff}}},
    {{{   492,    334,   -100}, 0, {     0,      0}, {0x00, 0x82, 0x00, 0xff}}},
    {{{   492,    357,    -44}, 0, {     0,      0}, {0xdb, 0x90, 0x2e, 0xff}}},
    {{{   546,    412,    -44}, 0, {     0,      0}, {0x70, 0xdb, 0x2e, 0xff}}},
};

// 0x03014888 - 0x030149C0
const Gfx door_whomps_sub_dl_themed_handle_near[] = { // TODO: Combine vertices
    gsSPVertex(door_whomps_vertex_themed_handle_near_1, 15, 0),
    gsSP2Triangles( 0,  1,  2, 0x0,  3,  4,  5, 0x0),
    gsSP2Triangles( 3,  6,  4, 0x0,  7,  6,  3, 0x0),
    gsSP2Triangles( 8,  3,  5, 0x0,  8,  7,  3, 0x0),
    gsSP2Triangles( 9,  5,  4, 0x0, 10,  9,  4, 0x0),
    gsSP2Triangles(10,  4,  6, 0x0,  9,  8,  5, 0x0),
    gsSP2Triangles( 7, 10,  6, 0x0, 11, 12, 10, 0x0),
    gsSP2Triangles(11, 10,  7, 0x0, 12,  9, 10, 0x0),
    gsSP2Triangles(12, 13,  9, 0x0, 13,  8,  9, 0x0),
    gsSP2Triangles(14,  7,  8, 0x0, 13, 14,  8, 0x0),
    gsSP1Triangle(14, 11,  7, 0x0),
    gsSPVertex(door_whomps_vertex_themed_handle_near_2, 12, 0),
    gsSP2Triangles( 0,  1,  2, 0x0,  3,  4,  5, 0x0),
    gsSP2Triangles( 3,  6,  7, 0x0,  4,  3,  0, 0x0),
    gsSP2Triangles( 5,  4,  8, 0x0,  6,  5,  9, 0x0),
    gsSP2Triangles( 5,  8,  9, 0x0,  3,  5,  6, 0x0),
    gsSP2Triangles( 6,  9,  7, 0x0,  4,  0,  8, 0x0),
    gsSP2Triangles( 7,  9, 10, 0x0,  9, 11, 10, 0x0),
    gsSP2Triangles( 9,  8, 11, 0x0,  0,  7,  1, 0x0),
    gsSP2Triangles( 7, 10,  1, 0x0,  8,  0,  2, 0x0),
    gsSP1Triangle( 8,  2, 11, 0x0),
    gsSPEndDisplayList(),
};

// 0x030149C0 - 0x03014A20
const Gfx door_whomps_sub_dl_themed_door_sides[] = {
    gsSPLightColor(LIGHT_1, 0xffffffff),
    gsSPLightColor(LIGHT_2, 0x3f3f3fff),
    gsSPVertex(door_whomps_vertex_themed_door_sides, 16, 0),
    gsSP2Triangles( 0,  1,  2, 0x0,  3,  4,  5, 0x0),
    gsSP2Triangles( 3,  5,  6, 0x0,  7,  8,  9, 0x0),
    gsSP2Triangles( 7, 10,  8, 0x0, 11, 12, 13, 0x0),
    gsSP2Triangles(11, 13, 14, 0x0,  0,  2, 15, 0x0),
    gsSPEndDisplayList(),
};

// 0x03014A20 - 0x03014A50
const Gfx door_whomps_sub_dl_themed_door[] = {
    gsSPVertex(door_whomps_vertex_themed_door, 8, 0),
    gsSP2Triangles( 0,  1,  2, 0x0,  0,  3,  1, 0x0),
    gsSP2Triangles( 4,  5,  6, 0x0,  4,  6,  7, 0x0),
    gsSPEndDisplayList(),
};

// 0x03014A50 - 0x03014A80
const Gfx door_whomps_sub_dl_themed_door_begin[] = {
    gsDPPipeSync(),
    gsDPSetCombineMode(G_CC_MODULATERGB, G_CC_MODULATERGB),
    gsSPClearGeometryMode(G_SHADING_SMOOTH),
    gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOLOD),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};

// 0x03014A80 - 0x03014B30
const Gfx door_whomps_dl_rough_wooden_door_near[] = {
    gsSPDisplayList(door_whomps_sub_dl_themed_door_begin),
    gsDPTileSync(),
    gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, G_TX_RENDERTILE, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, G_TX_NOLOD, G_TX_WRAP | G_TX_NOMIRROR, 5, G_TX_NOLOD),
    gsDPSetTileSize(0, 0, 0, (32 - 1) << G_TEXTURE_IMAGE_FRAC, (32 - 1) << G_TEXTURE_IMAGE_FRAC),
    gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, door_whomps_texture_rough_wooden_door_sides),
    gsDPLoadSync(),
    gsDPLoadBlock(G_TX_LOADTILE, 0, 0, 32 * 32 - 1, CALC_DXT(32, G_IM_SIZ_16b_BYTES)),
    gsSPDisplayList(door_whomps_sub_dl_themed_door_sides),
    gsDPTileSync(),
    gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_CLAMP, 5, G_TX_NOLOD),
    gsDPSetTileSize(0, 0, 0, (32 - 1) << G_TEXTURE_IMAGE_FRAC, (64 - 1) << G_TEXTURE_IMAGE_FRAC),
    gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, door_whomps_texture_rough_wooden_door),
    gsDPLoadSync(),
    gsDPLoadBlock(G_TX_LOADTILE, 0, 0, 32 * 64 - 1, CALC_DXT(32, G_IM_SIZ_16b_BYTES)),
    gsSPDisplayList(door_whomps_sub_dl_themed_door),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_OFF),
    gsDPPipeSync(),
    gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
    gsSPSetGeometryMode(G_SHADING_SMOOTH),
    gsSPLightColor(LIGHT_1, 0xffff00ff),
    gsSPLightColor(LIGHT_2, 0x3f3f00ff),
    gsSPBranchList(door_whomps_sub_dl_themed_handle_near),
};


// 0x03014DF0
static const Vtx door_whomps_vertex_themed_door_far[] = {
    {{{   591,      0,    -60}, 0, {     0,   2016}, {0x00, 0x00, 0x81, 0xff}}},
    {{{    -8,   1000,    -60}, 0, {   992,      0}, {0x00, 0x00, 0x81, 0xff}}},
    {{{   591,   1000,    -60}, 0, {     0,      0}, {0x00, 0x00, 0x81, 0xff}}},
    {{{    -8,      0,    -60}, 0, {   992,   2016}, {0x00, 0x00, 0x81, 0xff}}},
    {{{    -8,      0,     60}, 0, {   992,   2016}, {0x00, 0x00, 0x7f, 0xff}}},
    {{{   591,   1000,     60}, 0, {     0,      0}, {0x00, 0x00, 0x7f, 0xff}}},
    {{{    -8,   1000,     60}, 0, {   992,      0}, {0x00, 0x00, 0x7f, 0xff}}},
    {{{   591,      0,     60}, 0, {     0,   2016}, {0x00, 0x00, 0x7f, 0xff}}},
};

// 0x03014E70
static const Vtx door_whomps_vertex_themed_handle_far[] = {
    {{{   492,    468,    154}, 0, {     0,      0}, {0x00, 0x00, 0x7f, 0xff}}},
    {{{   492,    357,    154}, 0, {     0,      0}, {0x00, 0x00, 0x7f, 0xff}}},
    {{{   546,    412,    154}, 0, {     0,      0}, {0x00, 0x00, 0x7f, 0xff}}},
    {{{   437,    412,    154}, 0, {     0,      0}, {0x00, 0x00, 0x7f, 0xff}}},
    {{{   492,    468,   -154}, 0, {     0,      0}, {0x00, 0x00, 0x81, 0xff}}},
    {{{   546,    412,   -154}, 0, {     0,      0}, {0x00, 0x00, 0x81, 0xff}}},
    {{{   492,    357,   -154}, 0, {     0,      0}, {0x00, 0x00, 0x81, 0xff}}},
    {{{   437,    412,   -154}, 0, {     0,      0}, {0x00, 0x00, 0x81, 0xff}}},
};

// 0x03014EF0 - 0x03014F30
const Gfx door_whomps_sub_dl_themed_door_far[] = {
    gsSPLightColor(LIGHT_1, 0xffffffff),
    gsSPLightColor(LIGHT_2, 0x3f3f3fff),
    gsSPVertex(door_whomps_vertex_themed_door_far, 8, 0),
    gsSP2Triangles( 0,  1,  2, 0x0,  0,  3,  1, 0x0),
    gsSP2Triangles( 4,  5,  6, 0x0,  4,  7,  5, 0x0),
    gsSPEndDisplayList(),
};

// 0x03014F30 - 0x03014F68
const Gfx door_whomps_sub_dl_themed_handle_far[] = {
    gsSPVertex(door_whomps_vertex_themed_handle_far, 8, 0),
    gsSP2Triangles( 0,  1,  2, 0x0,  0,  3,  1, 0x0),
    gsSP2Triangles( 4,  5,  6, 0x0,  4,  6,  7, 0x0),
    gsSPSetGeometryMode(G_SHADING_SMOOTH),
    gsSPEndDisplayList(),
};

// 0x03014F68 - 0x03014F98
const Gfx door_whomps_sub_dl_themed_door_far_begin[] = {
    gsDPPipeSync(),
    gsDPSetCombineMode(G_CC_MODULATERGB, G_CC_MODULATERGB),
    gsSPClearGeometryMode(G_SHADING_SMOOTH),
    gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOLOD),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};

// 0x03014F98 - 0x03015008
const Gfx door_whomps_dl_rough_wooden_door_far[] = {
    gsSPDisplayList(door_whomps_sub_dl_themed_door_far_begin),
    gsDPTileSync(),
    gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_CLAMP, 5, G_TX_NOLOD),
    gsDPSetTileSize(0, 0, 0, (32 - 1) << G_TEXTURE_IMAGE_FRAC, (64 - 1) << G_TEXTURE_IMAGE_FRAC),
    gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, door_whomps_texture_rough_wooden_door),
    gsDPLoadSync(),
    gsDPLoadBlock(G_TX_LOADTILE, 0, 0, 32 * 64 - 1, CALC_DXT(32, G_IM_SIZ_16b_BYTES)),
    gsSPDisplayList(door_whomps_sub_dl_themed_door_far),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_OFF),
    gsDPPipeSync(),
    gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
    gsSPLightColor(LIGHT_1, 0xffff00ff),
    gsSPLightColor(LIGHT_2, 0x3f3f00ff),
    gsSPBranchList(door_whomps_sub_dl_themed_handle_far),
};
