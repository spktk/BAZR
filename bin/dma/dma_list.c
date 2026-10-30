#include <ultra64.h>
#include "sm64.h"

#include "make_const_nonconst.h"

//active cards

ALIGNED8 const u8 active_card_face_textures[] = {
#include "textures/cards/emptyslot.rgba16.inc.c" //empty border
,
#include "textures/cards/active_JumpCard.rgba16.inc.c" //ACTIVE_CARD_JUMP
,
#include "textures/cards/active_weakjump.rgba16.inc.c" //ACTIVE_CARD_WEAK_JUMP
,
#include "textures/cards/active_TripleJump.rgba16.inc.c" //ACTIVE_CARD_TRIPLE_JUMP
,
#include "textures/cards/active_specialjump.rgba16.inc.c" //ACTIVE_CARD_SPECIAL_TRIPLE_JUMP
,
#include "textures/cards/active_BetaJump.rgba16.inc.c" //ACTIVE_CARD_BETA_JUMP
,
#include "textures/cards/active_flipma.rgba16.inc.c" //ACTIVE_CARD_BACKFLIP_SIDEFLIP
,
#include "textures/cards/active_punch.rgba16.inc.c" //ACTIVE_CARD_PUNCH
,
#include "textures/cards/active_divekick.rgba16.inc.c" //ACTIVE_CARD_DIVE_KICK
,
#include "textures/cards/active_airjump.rgba16.inc.c" //ACTIVE_CARD_AIR_JUMP
,
#include "textures/cards/active_rocketlaunch.rgba16.inc.c" //ACTIVE_CARD_ROCKET_LAUNCH
,
#include "textures/cards/active_GalaxySpin.rgba16.inc.c" //ACTIVE_CARD_GALAXY_SPIN
,
#include "textures/cards/active_clipforward.rgba16.inc.c" //ACTIVE_CARD_WARP_FORWARD
,
#include "textures/cards/active_crouch.rgba16.inc.c" //ACTIVE_CARD_GROUND_POUND_CROUCH
,
#include "textures/cards/active_longjump.rgba16.inc.c" //ACTIVE_CARD_LONGJUMP
,
#include "textures/cards/active_totsugeki.rgba16.inc.c" //ACTIVE_CARD_TOTSUGEKI
,
#include "textures/cards/active_balloon.rgba16.inc.c" //ACTIVE_CARD_BALLOON
,
#include "textures/cards/active_blj.rgba16.inc.c" //ACTIVE_CARD_BLJ
,
#include "textures/cards/active_throwbomb.rgba16.inc.c" //ACTIVE_CARD_THROW_BOMB
,
#include "textures/cards/active_hereitcomes.rgba16.inc.c" //ACTIVE_CARD_TORNADO
,
#include "textures/cards/active_CrazyBox.rgba16.inc.c" //ACTIVE_CARD_CRAZY_BOX
,
#include "textures/cards/active_shell.rgba16.inc.c" //ACTIVE_CARD_SHELL_SPAWN
,
#include "textures/cards/active_cannon.rgba16.inc.c" //ACTIVE_CARD_CANNON_LAUNCH
,
#include "textures/cards/active_cloud_mario.rgba16.inc.c" //ACTIVE_CARD_CLOUD_FLOWER
,
#include "textures/cards/active_updraft.rgba16.inc.c" //ACTIVE_CARD_UPDRAFT_WIND
,
#include "textures/cards/active_breakdance.rgba16.inc.c" //ACTIVE_CARD_BREAKDANCE
,
#include "textures/cards/active_shoulder_bash.rgba16.inc.c" //ACTIVE_CARD_SHOULDER_BASH
,
#include "textures/cards/active_backwards_knockback.rgba16.inc.c" //ACTIVE_CARD_BACKWARDS_KNOCKBACK
,
#include "textures/cards/active_trip.rgba16.inc.c" //ACTIVE_CARD_TRIP
,
#include "textures/cards/active_stuck_in_ground.rgba16.inc.c" //ACTIVE_CARD_STUCK_IN_GROUND
,
#include "textures/cards/active_health_refill.rgba16.inc.c" //ACTIVE_CARD_HEALTH_REFILL
,
#include "textures/cards/active_wing_cap.rgba16.inc.c" //ACTIVE_CARD_WING_CAP
,
#include "textures/cards/active_minus_one_HP.rgba16.inc.c" //ACTIVE_CARD_LOSE_1_HEALTH
,
#include "textures/cards/active_playing_card.rgba16.inc.c" //ACTIVE_CARD_REAL_CARD
,
#include "textures/cards/active_mystery.rgba16.inc.c" //ACTIVE_CARD_MYSTERY_CARD
,
#include "textures/cards/active_spheal.rgba16.inc.c" //ACTIVE_CARD_SPHEAL
,
#include "textures/cards/active_charizard.rgba16.inc.c" //ACTIVE_CARD_CHARIZARD
,
#include "textures/cards/active_amoonguss.rgba16.inc.c" //ACTIVE_CARD_AMOONGUSS
,
#include "textures/cards/active_explosive_jump.rgba16.inc.c" //ACTIVE_CARD_ROCKET_JUMP_DAMAGE
,
#include "textures/cards/active_random_teleport.rgba16.inc.c" //ACTIVE_CARD_RANDOM_TELEPORT
,
#include "textures/cards/active_plus_10_coins.rgba16.inc.c" //ACTIVE_CARD_10_COINS
,
#include "textures/cards/active_levitate.rgba16.inc.c" //ACTIVE_CARD_L_LEVITATE
,
#include "textures/cards/active_exodia_1.rgba16.inc.c" //ACTIVE_CARD_EXODIA_1
,
#include "textures/cards/active_exodia_2.rgba16.inc.c" //ACTIVE_CARD_EXODIA_2
,
#include "textures/cards/active_exodia_3.rgba16.inc.c" //ACTIVE_CARD_EXODIA_3
,
#include "textures/cards/active_exodia_4.rgba16.inc.c" //ACTIVE_CARD_EXODIA_4
,
#include "textures/cards/active_hmc_arrow_platform.rgba16.inc.c" //ACTIVE_CARD_SPAWN_ARROW_LIFT
,
#include "textures/cards/active_hey_stinky.rgba16.inc.c" //ACTIVE_CARD_HEY_STINKY
,
#include "textures/cards/active_rollout.rgba16.inc.c" //ACTIVE_CARD_FORWARD_ROLLOUT
,
#include "textures/cards/active_repair_hammer.rgba16.inc.c" //ACTIVE_CARD_RESTORE_DURABILITY
,
#include "textures/cards/active_star_launch.rgba16.inc.c" //ACTIVE_CARD_LAUNCH_TOWARD_STAR
,
#include "textures/cards/active_all_caps.rgba16.inc.c" //ACTIVE_CARD_ALL_3_CAPS
,
#include "textures/cards/active_hover.rgba16.inc.c" //ACTIVE_CARD_PEACH_HOVER
,
#include "textures/cards/active_lava_boost.rgba16.inc.c" //ACTIVE_CARD_LAVA_BOOST
,
#include "textures/cards/active_chuckya_friend.rgba16.inc.c" //ACTIVE_CARD_CHUCKYA_FRIEND
,
#include "textures/cards/active_magic_mirror.rgba16.inc.c" //ACTIVE_CARD_
,
#include "textures/cards/active_fire.rgba16.inc.c" //ACTIVE_CARD_THROW_FIREBALL
,
#include "textures/cards/active_superjump.rgba16.inc.c" //ACTIVE_CARD_SUPERJUMP
,
#include "textures/cards/active_button_lock.rgba16.inc.c" //ACTIVE_CARD_BUTTON_LOCK
,
#include "textures/cards/active_metal_cap.rgba16.inc.c" //ACTIVE_CARD_METAL_CAP
,
#include "textures/cards/active_vanish_cap.rgba16.inc.c" //ACTIVE_CARD_VANISH_CAP
,
#include "textures/cards/active_yoshi_tongue.rgba16.inc.c" //ACTIVE_CARD_YOSHI_TONGUE
,
#include "textures/cards/active_smw_spin_jump.rgba16.inc.c" //ACTIVE_CARD_SMW_SPIN_JUMP
,
#include "textures/cards/active_flutter.rgba16.inc.c" //ACTIVE_CARD_FLUTTER
,
#include "textures/cards/active_bullet_bill.rgba16.inc.c" //ACTIVE_CARD_BULLET_BILL
,
};



ALIGNED8 const u8 passive_card_face_textures[] = {
#include "textures/cards/emptyslot.rgba16.inc.c" //empty border
,
#include "textures/cards/passive_wallkicks.rgba16.inc.c" //PASSIVE_WALLKICK
,
#include "textures/cards/passive_GreenDemon.rgba16.inc.c" //PASSIVE_GREEN_DEMON
,
#include "textures/cards/passive_CoinMagnet.rgba16.inc.c" //PASSIVE_COIN_MAGNET
,
#include "textures/cards/passive_StarMagnet.rgba16.inc.c" //PASSIVE_STAR_MAGNET
,
#include "textures/cards/passive_healthdrain.rgba16.inc.c" //PASSIVE_HEALTH_DRAIN
,
#include "textures/cards/passive_healthregen.rgba16.inc.c" //PASSIVE_HEALTH_REGEN
,
#include "textures/cards/passive_speedup.rgba16.inc.c" //PASSIVE_SPEED_UP
,
#include "textures/cards/passive_luigi.rgba16.inc.c" //PASSIVE_LUIGI_PHYSICS
,
#include "textures/cards/passive_goombaarmy.rgba16.inc.c" //PASSIVE_GOOMBA_ARMY
,
#include "textures/cards/passive_rainingbombs.rgba16.inc.c" //PASSIVE_BOMB_RAIN
,
#include "textures/cards/passive_mariomakerspam.rgba16.inc.c" //PASSIVE_MAKER_SPAM
,
#include "textures/cards/passive_increasedgravity.rgba16.inc.c" //PASSIVE_HIGH_GRAVITY
,
#include "textures/cards/passive_moongravity.rgba16.inc.c" //PASSIVE_LOW_GRAVITY
,
#include "textures/cards/passive_speeddown.rgba16.inc.c" //PASSIVE_SPEED_DOWN
,
#include "textures/cards/passive_InvisibleMario.rgba16.inc.c" //PASSIVE_INVISIBLE
,
#include "textures/cards/passive_rngmanip.rgba16.inc.c" //PASSIVE_RNG_MANIP
,
#include "textures/cards/passive_button_swap.rgba16.inc.c"
,
#include "textures/cards/passive_butter_body.rgba16.inc.c"
,
#include "textures/cards/passive_reverse_controls.rgba16.inc.c"
,
#include "textures/cards/passive_releasio.rgba16.inc.c"
,
#include "textures/cards/passive_dpad.rgba16.inc.c" //Add ice slizer twirl above if we add it
,
#include "textures/cards/passive_squished.rgba16.inc.c" //PASSIVE_SQUISHED
,
#include "textures/cards/passive_double_coins.rgba16.inc.c" //PASSIVE_2X_COINS
,
#include "textures/cards/passive_no_glasses.rgba16.inc.c" //PASSIVE_BLURRY_FRAMEBUFFER
,
#include "textures/cards/passive_sine_wave.rgba16.inc.c" //PASSIVE_SINE_MOVESPEED
,
#include "textures/cards/passive_cinematic.rgba16.inc.c" //PASSIVE_BLACK_BARS
,
#include "textures/cards/passive_quake_pro.rgba16.inc.c" //PASSIVE_QUAKE_PRO
,
#include "textures/cards/passive_glue_man.rgba16.inc.c" //PASSIVE_GLUE_MAN
,
#include "textures/cards/passive_hoverboots.rgba16.inc.c" //PASSIVE_HOVERBOOTS
,
#include "textures/cards/passive_no_fall_damage.rgba16.inc.c" //PASSIVE_NO_FALL_DAMAGE
,
#include "textures/cards/passive_walkies.rgba16.inc.c" //PASSIVE_WALKIES
,
#include "textures/cards/passive_advertising.rgba16.inc.c" //PASSIVE_ADVERTISING
,
#include "textures/cards/passive_debug.rgba16.inc.c" //PASSIVE_SHOW_HITBOXES
,
#include "textures/cards/passive_exodia_5.rgba16.inc.c" //PASSIVE_EXODIA_5
,
#include "textures/cards/passive_no_hat.rgba16.inc.c" //PASSIVE_HATLESS
,
#include "textures/cards/passive_brittle.rgba16.inc.c" //PASSIVE_BRITTLE
,
#include "textures/cards/passive_delicate.rgba16.inc.c" //PASSIVE_DELICATE
,
#include "textures/cards/passive_sonic_rings.rgba16.inc.c" //PASSIVE_SONIC_RINGS
,
#include "textures/cards/passive_portrait_mode.rgba16.inc.c" //PASSIVE_PORTRAIT_MODE
,
#include "textures/cards/passive_mirror_mode.rgba16.inc.c" //PASSIVE_MIRROR_MODE
,
#include "textures/cards/passive_dizzy.rgba16.inc.c" //PASSIVE_DIZZY
,
#include "textures/cards/passive_yoshi_shoes.rgba16.inc.c" //PASSIVE_YOSHI_SHOES
,
#include "textures/cards/passive_bomb_jacket.rgba16.inc.c" //PASSIVE_BOMB_JACKET
,
#include "textures/cards/passive_no_heal.rgba16.inc.c" //PASSIVE_NO_HEAL
,
};
//more passive textures to come


ALIGNED8 const u8 special_card_face_textures[] = {
#include "textures/cards/emptyslot.rgba16.inc.c" //SPECIAL_NONE
,
#include "textures/cards/special_Heartbreak.rgba16.inc.c" //SPECIAL_1_HEALTH
,
#include "textures/cards/special_shuffle.rgba16.inc.c" //SPECIAL_UNO_SHUFFLE
,
#include "textures/cards/special_repair.rgba16.inc.c" //SPECIAL_REPAIR_ALL_CARDS
,
#include "textures/cards/special_textbox.rgba16.inc.c" //SPECIAL_TEXTBOX
,
#include "textures/cards/special_spinthewheel.rgba16.inc.c" //SPECIAL_WHEEL_SPIN
,
#include "textures/cards/special_urgh.rgba16.inc.c" //SPECIAL_URGH
,
#include "textures/cards/special_trivia.rgba16.inc.c" //SPECIAL_TRIVIA
,
#include "textures/cards/special_battlebus.rgba16.inc.c" //SPECIAL_BATTLE_BUS
,
#include "textures/cards/special_mad_piano.rgba16.inc.c"
,
#include "textures/cards/special_fake_crash.rgba16.inc.c"
,
#include "textures/cards/special_mario_choir.rgba16.inc.c"
,
#include "textures/cards/special_pizza_time.rgba16.inc.c"
,
#include "textures/cards/special_firing_squad.rgba16.inc.c"
,
#include "textures/cards/special_chuckya_foes.rgba16.inc.c"
,
#include "textures/cards/special_pitfall.rgba16.inc.c"
,
};

//these textures should be in order (with bowser painting being the last one)
ALIGNED8 const u8 selectable_painting_textures[] = {
#include "actors/amp/painting_bob_top.rgba16.inc.c"
,
#include "actors/amp/painting_bob_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_ccm_top.rgba16.inc.c"
,
#include "actors/amp/painting_ccm_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_wf_top.rgba16.inc.c"
,
#include "actors/amp/painting_wf_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_ttm_top.rgba16.inc.c"
,
#include "actors/amp/painting_ttm_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_jrb_top.rgba16.inc.c"
,
#include "actors/amp/painting_jrb_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_wdw_top.rgba16.inc.c"
,
#include "actors/amp/painting_wdw_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_lll_top.rgba16.inc.c"
,
#include "actors/amp/painting_lll_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_ttc_top.rgba16.inc.c"
,
#include "actors/amp/painting_ttc_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_rr_top.rgba16.inc.c"
,
#include "actors/amp/painting_rr_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_bbh_top.rgba16.inc.c"
,
#include "actors/amp/painting_bbh_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_ssl_top.rgba16.inc.c"
,
#include "actors/amp/painting_ssl_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_sl_top.rgba16.inc.c"
,
#include "actors/amp/painting_sl_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_hmc_top.rgba16.inc.c"
,
#include "actors/amp/painting_hmc_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_thi_top.rgba16.inc.c"
,
#include "actors/amp/painting_thi_bottom.rgba16.inc.c"
,
#include "actors/amp/painting_bowser_top.rgba16.inc.c"
,
#include "actors/amp/painting_bowser_bottom.rgba16.inc.c"
,
};

ALIGNED8 const u8 deck_face_textures[] = {
#include "textures/cards/deck_Mario.rgba16.inc.c"
,
#include "textures/cards/deck_luigi.rgba16.inc.c"
,
#include "textures/cards/deck_toad.rgba16.inc.c"
,
#include "textures/cards/deck_peach.rgba16.inc.c"
,
#include "textures/cards/deck_baby.rgba16.inc.c"
,
#include "textures/cards/deck_Fallout.rgba16.inc.c"
,
#include "textures/cards/deck_pizza.rgba16.inc.c"
,
#include "textures/cards/deck_may.rgba16.inc.c"
,
#include "textures/cards/deck_skeleton.rgba16.inc.c"
,
#include "textures/cards/deck_abc.rgba16.inc.c"
,
#include "textures/cards/deck_demon.rgba16.inc.c"
,
#include "textures/cards/deck_simple.rgba16.inc.c"
,
#include "textures/cards/deck_walkies.rgba16.inc.c"
,
#include "textures/cards/deck_golden.rgba16.inc.c" 
,
#include "textures/cards/deck_bowser.rgba16.inc.c" 
,
#include "textures/cards/deck_tasbot.rgba16.inc.c"
,
#include "textures/cards/deck_chaos.rgba16.inc.c"
,
#include "textures/cards/deck_yoshi.rgba16.inc.c"
,
#include "textures/cards/deck_sonic.rgba16.inc.c"
,
#include "textures/cards/deck_glass.rgba16.inc.c"
,
#include "textures/cards/deck_dizzy.rgba16.inc.c"
,
#include "textures/cards/deck_wario.rgba16.inc.c"
,
#include "textures/cards/deck_bomb.rgba16.inc.c"
,
#include "textures/cards/deck_iron.rgba16.inc.c"
,
#include "textures/cards/active_mystery.rgba16.inc.c" 
,
};

ALIGNED8 const u8 burnt_card_texture[] = {
#include "textures/cards/burnt_card.rgba16.inc.c" //empty border
};