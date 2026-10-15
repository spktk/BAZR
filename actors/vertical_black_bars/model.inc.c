Vtx vertical_black_bars_vertical_black_bars_mesh_vtx_cull[8] = {
	{{ {-56, -4, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-56, -4, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-56, 243, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-56, 243, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {376, -4, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {376, -4, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {376, 243, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {376, 243, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx vertical_black_bars_vertical_black_bars_mesh_vtx_0[8] = {
	{{ {319, -4, 0}, 0, {512, 1024}, {255, 255, 255, 255} }},
	{{ {376, -4, 0}, 0, {1024, 1024}, {255, 255, 255, 255} }},
	{{ {376, 243, 0}, 0, {1024, 0}, {255, 255, 255, 255} }},
	{{ {319, 243, 0}, 0, {512, 0}, {255, 255, 255, 255} }},
	{{ {-56, -4, 0}, 0, {0, 1024}, {255, 255, 255, 255} }},
	{{ {0, -4, 0}, 0, {256, 1024}, {255, 255, 255, 255} }},
	{{ {0, 243, 0}, 0, {256, 0}, {255, 255, 255, 255} }},
	{{ {-56, 243, 0}, 0, {0, 0}, {255, 255, 255, 255} }},
};

Gfx vertical_black_bars_vertical_black_bars_mesh_tri_0[] = {
	gsSPVertex(vertical_black_bars_vertical_black_bars_mesh_vtx_0 + 0, 8, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
	gsSPEndDisplayList(),
};

Gfx mat_vertical_black_bars_solid_black[] = {
	gsSPGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH, 0),
	gsDPPipeSync(),
	gsDPSetCombineLERP(0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1),
	gsDPSetAlphaDither(G_AD_NOISE),
	gsDPSetTextureFilter(G_TF_POINT),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsSPEndDisplayList(),
};

Gfx mat_revert_vertical_black_bars_solid_black[] = {
	gsSPGeometryMode(0, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH),
	gsDPPipeSync(),
	gsDPSetAlphaDither(G_AD_DISABLE),
	gsDPSetTextureFilter(G_TF_BILERP),
	gsSPEndDisplayList(),
};

Gfx vertical_black_bars_vertical_black_bars_mesh[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(vertical_black_bars_vertical_black_bars_mesh_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_vertical_black_bars_solid_black),
	gsSPDisplayList(vertical_black_bars_vertical_black_bars_mesh_tri_0),
	gsSPDisplayList(mat_revert_vertical_black_bars_solid_black),
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPClearGeometryMode(G_TEXTURE_GEN),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT, 0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT),
	gsSPTexture(65535, 65535, 0, 0, 0),
	gsSPEndDisplayList(),
};

