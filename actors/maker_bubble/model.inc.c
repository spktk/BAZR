Gfx maker_bubble_dingdong_rgba16_rgba16_aligner[] = {gsSPEndDisplayList()};
u8 maker_bubble_dingdong_rgba16_rgba16[] = {
	#include "actors/maker_bubble/dingdong.rgba16.inc.c"
};

u8 maker_bubble_wrong_rgba16_rgba16[] = {
	#include "actors/maker_bubble/wrong.rgba16.inc.c"
};

Vtx maker_bubble_Plane_mesh_layer_4_vtx_cull[8] = {
	{{ {-50, -50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-50, 50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-50, 50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-50, -50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {50, -50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {50, 50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {50, 50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {50, -50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx maker_bubble_Plane_mesh_layer_4_vtx_0[4] = {
	{{ {-50, -50, 0}, 0, {-16, 1008}, {255, 255, 255, 255} }},
	{{ {50, -50, 0}, 0, {1008, 1008}, {255, 255, 255, 255} }},
	{{ {50, 50, 0}, 0, {1008, -16}, {255, 255, 255, 255} }},
	{{ {-50, 50, 0}, 0, {-16, -16}, {255, 255, 255, 255} }},
};

Gfx maker_bubble_Plane_mesh_layer_4_tri_0[] = {
	gsSPVertex(maker_bubble_Plane_mesh_layer_4_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};


Gfx mat_maker_bubble_maker_sprite_dingdong[] = {
	gsSPGeometryMode(G_SHADE | G_LIGHTING | G_SHADING_SMOOTH, 0),
	gsDPPipeSync(),
	gsDPSetCombineLERP(0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0),
	gsDPSetAlphaDither(G_AD_NOISE),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 1, maker_bubble_dingdong_rgba16_rgba16),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 1023, 256),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, 0, 0, G_TX_CLAMP | G_TX_NOMIRROR, 5, 0, G_TX_CLAMP | G_TX_NOMIRROR, 5, 0),
	gsDPSetTileSize(0, 0, 0, 124, 124),
	gsSPEndDisplayList(),
};

Gfx mat_maker_bubble_maker_sprite_wrong[] = {
	gsSPGeometryMode(G_SHADE | G_LIGHTING | G_SHADING_SMOOTH, 0),
	gsDPPipeSync(),
	gsDPSetCombineLERP(0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0),
	gsDPSetAlphaDither(G_AD_NOISE),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 1, maker_bubble_wrong_rgba16_rgba16),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 1023, 256),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, 0, 0, G_TX_CLAMP | G_TX_NOMIRROR, 5, 0, G_TX_CLAMP | G_TX_NOMIRROR, 5, 0),
	gsDPSetTileSize(0, 0, 0, 124, 124),
	gsSPEndDisplayList(),
};

Gfx mat_revert_maker_bubble_maker_sprite[] = {
	gsSPGeometryMode(0, G_SHADE | G_LIGHTING | G_SHADING_SMOOTH),
	gsDPPipeSync(),
	gsDPSetAlphaDither(G_AD_DISABLE),
	gsSPEndDisplayList(),
};

Gfx maker_bubble_Plane_mesh_layer_4_dingdong[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(maker_bubble_Plane_mesh_layer_4_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_maker_bubble_maker_sprite_dingdong),
	gsSPDisplayList(maker_bubble_Plane_mesh_layer_4_tri_0),
	gsSPDisplayList(mat_revert_maker_bubble_maker_sprite),
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPClearGeometryMode(G_TEXTURE_GEN),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT, 0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT),
	gsSPTexture(65535, 65535, 0, 0, 0),
	gsDPSetEnvColor(255, 255, 255, 255),
	gsDPSetAlphaCompare(G_AC_NONE),
	gsSPEndDisplayList(),
};

Gfx maker_bubble_Plane_mesh_layer_4_wrong[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(maker_bubble_Plane_mesh_layer_4_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_maker_bubble_maker_sprite_wrong),
	gsSPDisplayList(maker_bubble_Plane_mesh_layer_4_tri_0),
	gsSPDisplayList(mat_revert_maker_bubble_maker_sprite),
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPClearGeometryMode(G_TEXTURE_GEN),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT, 0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT),
	gsSPTexture(65535, 65535, 0, 0, 0),
	gsDPSetEnvColor(255, 255, 255, 255),
	gsDPSetAlphaCompare(G_AC_NONE),
	gsSPEndDisplayList(),
};

