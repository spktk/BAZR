#include "geo_header.h"
//butt
void scroll_mario_chaos_000_offset_mesh_layer_1_vtx_0() {
	int i = 0;
	int count = 53;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;


	Vtx *vertices = segmented_to_virtual(mario_chaos_000_offset_mesh_layer_1_vtx_0);

	deltaX = sins((time) * 32 * 0x20) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}

void scroll_mario_chaos_000_offset_001_mesh_layer_1_vtx_0() {
	Vtx *vertices = segmented_to_virtual(mario_chaos_000_offset_001_mesh_layer_1_vtx_0);

	int i = 0;
	int count = 87;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;

	deltaX = sins((time) * 32 * 0x20) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}

void scroll_mario_chaos_000_offset_001_mesh_layer_1_vtx_1() {
	Vtx *vertices = segmented_to_virtual(mario_chaos_000_offset_001_mesh_layer_1_vtx_1);

	int i = 0;
	int count = 23;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;

	deltaX = sins((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}

void scroll_mario_chaos_000_displaylist_mesh_layer_1_vtx_4() {
	Vtx *vertices = segmented_to_virtual(mario_chaos_000_displaylist_mesh_layer_1_vtx_4);

	int i = 0;
	int count = 30;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;

	deltaX = sins((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}

void scroll_mario_chaos_000_offset_003_mesh_layer_1_vtx_0() {
	Vtx *vertices = segmented_to_virtual(mario_chaos_000_offset_003_mesh_layer_1_vtx_0);

	int i = 0;
	int count = 20;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;

	deltaX = sins((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}

void scroll_mario_chaos_000_offset_004_mesh_layer_1_vtx_0() {
	Vtx *vertices = segmented_to_virtual(mario_chaos_000_offset_004_mesh_layer_1_vtx_0);

	int i = 0;
	int count = 16;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;

	deltaX = sins((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}

void scroll_mario_chaos_000_offset_006_mesh_layer_1_vtx_0() {
	Vtx *vertices = segmented_to_virtual(mario_chaos_000_offset_006_mesh_layer_1_vtx_0);

	int i = 0;
	int count = 20;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;

	deltaX = sins((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}

void scroll_mario_chaos_000_offset_007_mesh_layer_1_vtx_0() {
	Vtx *vertices = segmented_to_virtual(mario_chaos_000_offset_007_mesh_layer_1_vtx_0);

	int i = 0;
	int count = 16;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;

	deltaX = sins((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}

void scroll_mario_chaos_005_switch_option_left_hand_cap_mesh_layer_1_vtx_0() {
	Vtx *vertices = segmented_to_virtual(mario_chaos_005_switch_option_left_hand_cap_mesh_layer_1_vtx_0);

	int i = 0;
	int count = 28;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;

	deltaX = sins((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}

void scroll_mario_chaos_006_switch_option_left_hand_wing_cap_mesh_layer_1_vtx_0() {
	Vtx *vertices = segmented_to_virtual(mario_chaos_006_switch_option_left_hand_wing_cap_mesh_layer_1_vtx_0);

	int i = 0;
	int count = 28;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;

	deltaX = sins((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20 + 0x7FFF) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}

void scroll_mario_chaos_000_offset_009_mesh_layer_1_vtx_0() {
	Vtx *vertices = segmented_to_virtual(mario_chaos_000_offset_009_mesh_layer_1_vtx_0);

	int i = 0;
	int count = 17;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;

	deltaX = sins((time) * 32 * 0x20) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}

void scroll_mario_chaos_000_offset_010_mesh_layer_1_vtx_0() {
	Vtx *vertices = segmented_to_virtual(mario_chaos_000_offset_010_mesh_layer_1_vtx_0);

	int i = 0;
	int count = 12;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;

	deltaX = sins((time) * 32 * 0x20) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}

void scroll_mario_chaos_000_offset_012_mesh_layer_1_vtx_0() {
	Vtx *vertices = segmented_to_virtual(mario_chaos_000_offset_012_mesh_layer_1_vtx_0);

	int i = 0;
	int count = 17;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;

	deltaX = sins((time) * 32 * 0x20) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}

void scroll_mario_chaos_000_offset_013_mesh_layer_1_vtx_0() {
	Vtx *vertices = segmented_to_virtual(mario_chaos_000_offset_013_mesh_layer_1_vtx_0);

	int i = 0;
	int count = 12;
	int width = 32 * 0x20;
	int height = 32 * 0x20;

	int deltaX;
	int deltaY;
	static int time;

	deltaX = sins((time) * 32 * 0x20) * (400) + 512;
	deltaY = coss((time) * 32 * 0x20) * (400) + 512;

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] = deltaX;
		vertices[i].n.tc[1] = deltaY;
	}

	time += 1;
}
#include "src/game/card_system.h"
void scroll_actor_geo_mario_chaos() {
	if (gLoadedCostume == STARTER_CHAOS){
		scroll_mario_chaos_000_offset_mesh_layer_1_vtx_0();
		scroll_mario_chaos_000_offset_001_mesh_layer_1_vtx_0();
		scroll_mario_chaos_000_offset_001_mesh_layer_1_vtx_1();
		scroll_mario_chaos_000_displaylist_mesh_layer_1_vtx_4();
		scroll_mario_chaos_000_offset_003_mesh_layer_1_vtx_0();
		scroll_mario_chaos_000_offset_004_mesh_layer_1_vtx_0();
		scroll_mario_chaos_000_offset_006_mesh_layer_1_vtx_0();
		scroll_mario_chaos_000_offset_007_mesh_layer_1_vtx_0();
		scroll_mario_chaos_005_switch_option_left_hand_cap_mesh_layer_1_vtx_0();
		scroll_mario_chaos_006_switch_option_left_hand_wing_cap_mesh_layer_1_vtx_0();
		scroll_mario_chaos_000_offset_009_mesh_layer_1_vtx_0();
		scroll_mario_chaos_000_offset_010_mesh_layer_1_vtx_0();
		scroll_mario_chaos_000_offset_012_mesh_layer_1_vtx_0();
		scroll_mario_chaos_000_offset_013_mesh_layer_1_vtx_0();
	}
};
