void scroll_hubworld_dl_Cylinder_002_mesh_layer_5_vtx_0() {
	int i = 0;
	int count = 18;
	int height = 32 * 0x20;

	static int currentY = 0;
	int deltaY;
	Vtx *vertices = segmented_to_virtual(hubworld_dl_Cylinder_002_mesh_layer_5_vtx_0);

	deltaY = (int)(0.5 * 0x20) % height;

	if (absi(currentY) > height) {
		deltaY -= (int)(absi(currentY) / height) * height * signum_positive(deltaY);
	}

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[1] += deltaY;
	}
	currentY += deltaY;
}

void scroll_hubworld_dl_WaterSpout_mesh_layer_5_vtx_0() {
	int i = 0;
	int count = 49;
	int height = 64 * 0x20;

	static int currentY = 0;
	int deltaY;
	Vtx *vertices = segmented_to_virtual(hubworld_dl_WaterSpout_mesh_layer_5_vtx_0);

	deltaY = (int)(3.0 * 0x20) % height;

	if (absi(currentY) > height) {
		deltaY -= (int)(absi(currentY) / height) * height * signum_positive(deltaY);
	}

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[1] += deltaY;
	}
	currentY += deltaY;
}

void scroll_gfx_mat_hubworld_dl_waterfall_layer5() {
	Gfx *mat = segmented_to_virtual(mat_hubworld_dl_waterfall_layer5);

	shift_t(mat, 20, PACK_TILESIZE(0, 4));

};

void scroll_hubworld() {
	scroll_hubworld_dl_Cylinder_002_mesh_layer_5_vtx_0();
	scroll_hubworld_dl_WaterSpout_mesh_layer_5_vtx_0();
	scroll_gfx_mat_hubworld_dl_waterfall_layer5();
};
