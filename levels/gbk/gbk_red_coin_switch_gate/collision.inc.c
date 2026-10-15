const Collision gbk_red_coin_switch_gate_collision[] = {
	COL_INIT(),
	COL_VERTEX_INIT(4),
	COL_VERTEX(0, -300, -295),
	COL_VERTEX(0, -300, 295),
	COL_VERTEX(0, 300, -295),
	COL_VERTEX(0, 300, 295),
	COL_TRI_INIT(SURFACE_VANISH_CAP_WALLS, 2),
	COL_TRI(0, 1, 2),
	COL_TRI(3, 2, 1),
	COL_TRI_STOP(),
	COL_END()
};
