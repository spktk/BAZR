#ifndef JOLLYROGERBAYREMIX_HEADER_H
#define JOLLYROGERBAYREMIX_HEADER_H

#include "types.h"
#include "game/moving_texture.h"




extern const LevelScript level_JollyRogerBayRemix_entry[];


#include "levels/JollyRogerBayRemix/header.inc.h"
#include "levels/JollyRogerBayRemix/boat/header.h"

#include "levels/JollyRogerBayRemix/boat/collision_header.h"

extern const GeoLayout jrbr_geo_000948[];
extern const Collision jrbr_seg7_collision_floating_platform[];

//falling pillar and base
extern const Collision jrbr_seg7_collision_pillar_base[];
extern const GeoLayout jrbr_geo_000900[];
extern const GeoLayout jrbr_geo_000918[];

extern const Collision boat_collision[];

extern const Gfx jrbr_seg7_dl_0700AFB0[];
extern const Gfx jrbr_seg7_dl_0700AE48[];

extern const Trajectory *const jrbr_trajectory_lump[];


#include "levels/JollyRogerBayRemix/boat/geo_header.h"

#include "levels/JollyRogerBayRemix/barrel/collision_header.h"

#include "levels/JollyRogerBayRemix/barrel/geo_header.h"

#include "levels/JollyRogerBayRemix/tilting_platform/collision_header.h"

#include "levels/JollyRogerBayRemix/tilting_platform/geo_header.h"

#include "levels/JollyRogerBayRemix/StarLump/geo_header.h"

#endif
