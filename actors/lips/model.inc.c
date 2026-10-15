Gfx lips_laughinglips_rgba16_rgba16_aligner[] = {gsSPEndDisplayList()};

u8 lips_laughinglips_pink_rgba16[] = {
	#include "actors/lips/laughinglips_pink.rgba16.inc.c"
};

u8 lips_laughinglips_blue_rgba16[] = {
	#include "actors/lips/laughinglips_blue.rgba16.inc.c"
};

u8 lips_laughinglips_orange_rgba16[] = {
	#include "actors/lips/laughinglips_orange.rgba16.inc.c"
};

u8 lips_laughinglips_green_rgba16[] = {
	#include "actors/lips/laughinglips_green.rgba16.inc.c"
};

Vtx lips_Plane_mesh_layer_4_vtx_cull[8] = {
	{{ {-60, -50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-60, 50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-60, 50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-60, -50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {60, -50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {60, 50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {60, 50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {60, -50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx lips_Plane_mesh_layer_4_vtx_0[4] = {
	{{ {-60, -50, 0}, 0, {-16, 1008}, {255, 255, 255, 255} }},
	{{ {60, -50, 0}, 0, {1008, 1008}, {255, 255, 255, 255} }},
	{{ {60, 50, 0}, 0, {1008, -16}, {255, 255, 255, 255} }},
	{{ {-60, 50, 0}, 0, {-16, -16}, {255, 255, 255, 255} }},
};

Gfx lips_Plane_mesh_layer_4_tri_0[] = {
	gsSPVertex(lips_Plane_mesh_layer_4_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};


Gfx mat_lips_laughing_lips_pink[] = {
	gsSPGeometryMode(G_SHADE | G_LIGHTING | G_SHADING_SMOOTH, 0),
	gsDPPipeSync(),
	gsDPSetCombineLERP(1, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, 1, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0),
	gsDPSetAlphaDither(G_AD_NOISE),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 1, lips_laughinglips_pink_rgba16),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 1023, 256),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0),
	gsDPSetTileSize(0, 0, 0, 124, 124),
	gsSPEndDisplayList(),
};

Gfx mat_lips_laughing_lips_blue[] = {
	gsSPGeometryMode(G_SHADE | G_LIGHTING | G_SHADING_SMOOTH, 0),
	gsDPPipeSync(),
	gsDPSetCombineLERP(1, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, 1, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0),
	gsDPSetAlphaDither(G_AD_NOISE),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 1, lips_laughinglips_blue_rgba16),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 1023, 256),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0),
	gsDPSetTileSize(0, 0, 0, 124, 124),
	gsSPEndDisplayList(),
};

Gfx mat_lips_laughing_lips_green[] = {
	gsSPGeometryMode(G_SHADE | G_LIGHTING | G_SHADING_SMOOTH, 0),
	gsDPPipeSync(),
	gsDPSetCombineLERP(1, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, 1, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0),
	gsDPSetAlphaDither(G_AD_NOISE),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 1, lips_laughinglips_green_rgba16),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 1023, 256),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0),
	gsDPSetTileSize(0, 0, 0, 124, 124),
	gsSPEndDisplayList(),
};

Gfx mat_lips_laughing_lips_orange[] = {
	gsSPGeometryMode(G_SHADE | G_LIGHTING | G_SHADING_SMOOTH, 0),
	gsDPPipeSync(),
	gsDPSetCombineLERP(1, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, 1, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0),
	gsDPSetAlphaDither(G_AD_NOISE),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 1, lips_laughinglips_orange_rgba16),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 1023, 256),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0),
	gsDPSetTileSize(0, 0, 0, 124, 124),
	gsSPEndDisplayList(),
};

Gfx mat_revert_lips_laughing_lips[] = {
	gsSPGeometryMode(0, G_SHADE | G_LIGHTING | G_SHADING_SMOOTH),
	gsDPPipeSync(),
	gsDPSetAlphaDither(G_AD_DISABLE),
	gsSPEndDisplayList(),
};

Gfx lips_Plane_mesh_layer_4_1[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(lips_Plane_mesh_layer_4_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_lips_laughing_lips_pink),
	gsSPDisplayList(lips_Plane_mesh_layer_4_tri_0),
	gsSPDisplayList(mat_revert_lips_laughing_lips),
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPClearGeometryMode(G_TEXTURE_GEN),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT, 0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT),
	gsSPTexture(65535, 65535, 0, 0, 0),
	gsDPSetEnvColor(255, 255, 255, 255),
	gsDPSetAlphaCompare(G_AC_NONE),
	gsSPEndDisplayList(),
};

Gfx lips_Plane_mesh_layer_4_2[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(lips_Plane_mesh_layer_4_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_lips_laughing_lips_blue),
	gsSPDisplayList(lips_Plane_mesh_layer_4_tri_0),
	gsSPDisplayList(mat_revert_lips_laughing_lips),
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPClearGeometryMode(G_TEXTURE_GEN),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT, 0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT),
	gsSPTexture(65535, 65535, 0, 0, 0),
	gsDPSetEnvColor(255, 255, 255, 255),
	gsDPSetAlphaCompare(G_AC_NONE),
	gsSPEndDisplayList(),
};

Gfx lips_Plane_mesh_layer_4_3[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(lips_Plane_mesh_layer_4_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_lips_laughing_lips_green),
	gsSPDisplayList(lips_Plane_mesh_layer_4_tri_0),
	gsSPDisplayList(mat_revert_lips_laughing_lips),
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPClearGeometryMode(G_TEXTURE_GEN),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT, 0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT),
	gsSPTexture(65535, 65535, 0, 0, 0),
	gsDPSetEnvColor(255, 255, 255, 255),
	gsDPSetAlphaCompare(G_AC_NONE),
	gsSPEndDisplayList(),
};

Gfx lips_Plane_mesh_layer_4_4[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(lips_Plane_mesh_layer_4_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_lips_laughing_lips_orange),
	gsSPDisplayList(lips_Plane_mesh_layer_4_tri_0),
	gsSPDisplayList(mat_revert_lips_laughing_lips),
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPClearGeometryMode(G_TEXTURE_GEN),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT, 0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT),
	gsSPTexture(65535, 65535, 0, 0, 0),
	gsDPSetEnvColor(255, 255, 255, 255),
	gsDPSetAlphaCompare(G_AC_NONE),
	gsSPEndDisplayList(),
};
