Vtx background_blackBG_mesh_vtx_cull[8] = {
	{{ {-66, 0, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-66, 0, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-66, 240, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-66, 240, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {387, 0, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {387, 0, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {387, 240, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {387, 240, 0}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx background_blackBG_mesh_vtx_0[5] = {
	{{ {387, 0, 0}, 0, {176, 103}, {0, 0, 127, 162} }},
	{{ {-66, 240, 0}, 0, {-16, -16}, {0, 0, 127, 162} }},
	{{ {-66, 0, 0}, 0, {-16, 1008}, {0, 0, 127, 162} }},
	{{ {387, 0, 0}, 0, {816, 103}, {0, 0, 127, 162} }},
	{{ {387, 240, 0}, 0, {1008, -16}, {0, 0, 127, 162} }},
};

Gfx background_blackBG_mesh_tri_0[] = {
	gsSPVertex(background_blackBG_mesh_vtx_0 + 0, 5, 0),
	gsSP2Triangles(0, 1, 2, 0, 3, 4, 1, 0),
	gsSPEndDisplayList(),
};

Gfx mat_background_f3dlite_material_006_layer1[] = {
	gsDPPipeSync(),
	gsDPSetCombineLERP(ENVIRONMENT, 0, 0, 0, 0, 0, 0, ENVIRONMENT, ENVIRONMENT, 0, 0, 0, 0, 0, 0, ENVIRONMENT),
	gsDPSetAlphaDither(G_AD_NOISE),
	gsDPSetDepthSource(G_ZS_PRIM),
	gsDPSetPrimDepth(0, 0),
	gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsSPEndDisplayList(),
};

Gfx mat_revert_background_f3dlite_material_006_layer1[] = {
	gsDPPipeSync(),
	gsDPSetAlphaDither(G_AD_DISABLE),
	gsDPSetDepthSource(G_ZS_PIXEL),
	gsDPSetPrimDepth(0, 0),
	gsDPSetRenderMode(G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2),
	gsSPEndDisplayList(),
};

Gfx background_blackBG_mesh[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(background_blackBG_mesh_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_background_f3dlite_material_006_layer1),
	gsSPDisplayList(background_blackBG_mesh_tri_0),
	gsSPDisplayList(mat_revert_background_f3dlite_material_006_layer1),
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPClearGeometryMode(G_TEXTURE_GEN),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT, 0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT),
	gsSPTexture(65535, 65535, 0, 0, 0),
	gsSPEndDisplayList(),
};

