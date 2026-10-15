#include <ultra64.h>
#include "sm64.h"
#include "surface_terrains.h"
#include "geo_commands.h"

#include "make_const_nonconst.h"

#include "bubble/model.inc.c"

#include "walk_smoke/model.inc.c"

#include "burn_smoke/model.inc.c"

#include "small_water_splash/model.inc.c"

#include "water_wave/model.inc.c"

#include "sparkle/model.inc.c"

#include "water_splash/model.inc.c"

#include "white_particle_small/model.inc.c"

#include "sparkle_animation/model.inc.c"

#ifdef S2DEX_TEXT_ENGINE
#include "src/s2d_engine/s2d_config.h"
#include FONT_C_FILE
#endif


#include "card_static/model.inc.c"
#include "ttyd/model.inc.c"
#include "lips/model.inc.c"
#include "maker_sprite/model.inc.c"
#include "maker_bubble/model.inc.c"

#include "card_static/anims/data.inc.c"
#include "card_static/anims/table.inc.c"
#include "vertical_black_bars/model.inc.c"
#include "yoshi_tongue_end/model.inc.c"
#include "yoshi_tongue_middle/model.inc.c"