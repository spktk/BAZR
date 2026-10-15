void scroll_JollyRogerBayRemix_dl_BaseLevelGeometry_mesh_layer_5_vtx_0() {
	int i = 0;
	int count = 4;
	int width = 32 * 0x20;

	static int currentX = 0;
	int deltaX;
	Vtx *vertices = segmented_to_virtual(JollyRogerBayRemix_dl_BaseLevelGeometry_mesh_layer_5_vtx_0);

	deltaX = (int)(0.25000011920928955 * 0x20) % width;

	if (absi(currentX) > width) {
		deltaX -= (int)(absi(currentX) / width) * width * signum_positive(deltaX);
	}

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] += deltaX;
	}
	currentX += deltaX;
}

void scroll_JollyRogerBayRemix_dl_Cube_mesh_layer_5_vtx_0() {
	int i = 0;
	int count = 8;
	int width = 32 * 0x20;

	static int currentX = 0;
	int deltaX;
	Vtx *vertices = segmented_to_virtual(JollyRogerBayRemix_dl_Cube_mesh_layer_5_vtx_0);

	deltaX = (int)(0.25000011920928955 * 0x20) % width;

	if (absi(currentX) > width) {
		deltaX -= (int)(absi(currentX) / width) * width * signum_positive(deltaX);
	}

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] += deltaX;
	}
	currentX += deltaX;
}

void scroll_JollyRogerBayRemix() {
	scroll_JollyRogerBayRemix_dl_BaseLevelGeometry_mesh_layer_5_vtx_0();
	scroll_JollyRogerBayRemix_dl_Cube_mesh_layer_5_vtx_0();
};
