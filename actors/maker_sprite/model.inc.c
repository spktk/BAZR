Gfx maker_sprite_pigfart_rgba16_aligner[] = {gsSPEndDisplayList()};

u8 maker_sprite_pigfart_rgba16[] = {
	#include "actors/maker_sprite/pigfart.rgba16.inc.c"
};

u8 maker_sprite_babyface_rgba16[] = {
	#include "actors/maker_sprite/babyface.rgba16.inc.c"
};

u8 maker_sprite_musicnote_rgba16[] = {
	#include "actors/maker_sprite/musicnote.rgba16.inc.c"
};

u8 maker_sprite_darkswirl_rgba16[] = {
	#include "actors/maker_sprite/darkswirl.rgba16.inc.c"
};

Vtx maker_sprite_Plane_mesh_layer_4_vtx_cull[8] = {
	{{ {-50, -50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-50, 50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-50, 50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-50, -50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {50, -50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {50, 50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {50, 50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {50, -50, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx maker_sprite_Plane_mesh_layer_4_vtx_0[4] = {
	{{ {-50, -50, 0}, 0, {0, 512}, {255, 255, 255, 255} }},
	{{ {50, -50, 0}, 0, {512, 512}, {255, 255, 255, 255} }},
	{{ {50, 50, 0}, 0, {512, 0}, {255, 255, 255, 255} }},
	{{ {-50, 50, 0}, 0, {0, 0}, {255, 255, 255, 255} }},
};

Gfx maker_sprite_Plane_mesh_layer_4_tri_0[] = {
	gsSPVertex(maker_sprite_Plane_mesh_layer_4_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};


Gfx mat_maker_sprite_maker_sprite_pig[] = {
	gsSPGeometryMode(G_SHADE | G_LIGHTING | G_SHADING_SMOOTH, 0),
	gsDPPipeSync(),
	gsDPSetCombineLERP(0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0),
	gsDPSetAlphaDither(G_AD_NOISE),
	gsDPSetTextureFilter(G_TF_POINT),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 1, maker_sprite_pigfart_rgba16),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 255, 512),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 0, 0, 0, G_TX_CLAMP | G_TX_NOMIRROR, 4, 0, G_TX_CLAMP | G_TX_NOMIRROR, 4, 0),
	gsDPSetTileSize(0, 0, 0, 60, 60),
	gsSPEndDisplayList(),
};

Gfx mat_maker_sprite_maker_sprite_baby[] = {
	gsSPGeometryMode(G_SHADE | G_LIGHTING | G_SHADING_SMOOTH, 0),
	gsDPPipeSync(),
	gsDPSetCombineLERP(0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0),
	gsDPSetAlphaDither(G_AD_NOISE),
	gsDPSetTextureFilter(G_TF_POINT),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 1, maker_sprite_babyface_rgba16),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 255, 512),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 0, 0, 0, G_TX_CLAMP | G_TX_NOMIRROR, 4, 0, G_TX_CLAMP | G_TX_NOMIRROR, 4, 0),
	gsDPSetTileSize(0, 0, 0, 60, 60),
	gsSPEndDisplayList(),
};

Gfx mat_maker_sprite_maker_sprite_musicnote[] = {
	gsSPGeometryMode(G_SHADE | G_LIGHTING | G_SHADING_SMOOTH, 0),
	gsDPPipeSync(),
	gsDPSetCombineLERP(0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0),
	gsDPSetAlphaDither(G_AD_NOISE),
	gsDPSetTextureFilter(G_TF_POINT),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 1, maker_sprite_musicnote_rgba16),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 255, 512),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 0, 0, 0, G_TX_CLAMP | G_TX_NOMIRROR, 4, 0, G_TX_CLAMP | G_TX_NOMIRROR, 4, 0),
	gsDPSetTileSize(0, 0, 0, 60, 60),
	gsSPEndDisplayList(),
};

Gfx mat_maker_sprite_maker_sprite_darkswirl[] = {
	gsSPGeometryMode(G_SHADE | G_LIGHTING | G_SHADING_SMOOTH, 0),
	gsDPPipeSync(),
	gsDPSetCombineLERP(0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0),
	gsDPSetAlphaDither(G_AD_NOISE),
	gsDPSetTextureFilter(G_TF_POINT),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 1, maker_sprite_darkswirl_rgba16),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 255, 512),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 0, 0, 0, G_TX_CLAMP | G_TX_NOMIRROR, 4, 0, G_TX_CLAMP | G_TX_NOMIRROR, 4, 0),
	gsDPSetTileSize(0, 0, 0, 60, 60),
	gsSPEndDisplayList(),
};

Gfx mat_revert_maker_sprite_maker_sprite[] = {
	gsSPGeometryMode(0, G_SHADE | G_LIGHTING | G_SHADING_SMOOTH),
	gsDPPipeSync(),
	gsDPSetAlphaDither(G_AD_DISABLE),
	gsDPSetTextureFilter(G_TF_BILERP),
	gsSPEndDisplayList(),
};

Gfx maker_sprite_Plane_mesh_layer_4_pig[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(maker_sprite_Plane_mesh_layer_4_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_maker_sprite_maker_sprite_pig),
	gsSPDisplayList(maker_sprite_Plane_mesh_layer_4_tri_0),
	gsSPDisplayList(mat_revert_maker_sprite_maker_sprite),
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPClearGeometryMode(G_TEXTURE_GEN),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT, 0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT),
	gsSPTexture(65535, 65535, 0, 0, 0),
	gsDPSetEnvColor(255, 255, 255, 255),
	gsDPSetAlphaCompare(G_AC_NONE),
	gsSPEndDisplayList(),
};

Gfx maker_sprite_Plane_mesh_layer_4_baby[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(maker_sprite_Plane_mesh_layer_4_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_maker_sprite_maker_sprite_baby),
	gsSPDisplayList(maker_sprite_Plane_mesh_layer_4_tri_0),
	gsSPDisplayList(mat_revert_maker_sprite_maker_sprite),
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPClearGeometryMode(G_TEXTURE_GEN),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT, 0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT),
	gsSPTexture(65535, 65535, 0, 0, 0),
	gsDPSetEnvColor(255, 255, 255, 255),
	gsDPSetAlphaCompare(G_AC_NONE),
	gsSPEndDisplayList(),
};

Gfx maker_sprite_Plane_mesh_layer_4_musicnote[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(maker_sprite_Plane_mesh_layer_4_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_maker_sprite_maker_sprite_musicnote),
	gsSPDisplayList(maker_sprite_Plane_mesh_layer_4_tri_0),
	gsSPDisplayList(mat_revert_maker_sprite_maker_sprite),
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPClearGeometryMode(G_TEXTURE_GEN),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT, 0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT),
	gsSPTexture(65535, 65535, 0, 0, 0),
	gsDPSetEnvColor(255, 255, 255, 255),
	gsDPSetAlphaCompare(G_AC_NONE),
	gsSPEndDisplayList(),
};

Gfx maker_sprite_Plane_mesh_layer_4_darkswirl[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(maker_sprite_Plane_mesh_layer_4_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_maker_sprite_maker_sprite_darkswirl),
	gsSPDisplayList(maker_sprite_Plane_mesh_layer_4_tri_0),
	gsSPDisplayList(mat_revert_maker_sprite_maker_sprite),
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPClearGeometryMode(G_TEXTURE_GEN),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT, 0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT),
	gsSPTexture(65535, 65535, 0, 0, 0),
	gsDPSetEnvColor(255, 255, 255, 255),
	gsDPSetAlphaCompare(G_AC_NONE),
	gsSPEndDisplayList(),
};