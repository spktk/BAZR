#ifndef CARD_SYSTEM_H
#define CARD_SYSTEM_H


#include "sm64.h"
#include "area.h"
#include "audio/data.h"
#include "audio/external.h"
#include "behavior_actions.h"
#include "behavior_data.h"
#include "camera.h"
#include "engine/graph_node.h"
#include "engine/math_util.h"
#include "engine/surface_collision.h"
#include "game_init.h"
#include "interaction.h"
#include "level_table.h"
#include "level_update.h"
#include "main.h"
#include "mario.h"
#include "mario_actions_airborne.h"
#include "mario_actions_automatic.h"
#include "mario_actions_moving.h"
#include "mario_actions_object.h"
#include "mario_actions_stationary.h"
#include "mario_actions_submerged.h"
#include "mario_misc.h"
#include "mario_step.h"
#include "memory.h"
#include "object_fields.h"
#include "object_helpers.h"
#include "object_list_processor.h"
#include "print.h"
#include "save_file.h"
#include "sound_init.h"
#include "rumble_init.h"
#include "segment2.h"
#include "segment7.h"
#include "dialog_ids.h"
#include "course_table.h"
#include "eu_translation.h"
#include "gfx_dimensions.h"
#include "seq_ids.h"
#include "src/audio/load.h"
#include "types.h"
#include "spawn_object.h"
#include "ingame_menu.h"
#include "sm64.h"
#include "event.h"
#include "levels/hubworld/card/header.h"
#include "levels/hubworld/card_2/header.h"
#include "levels/hubworld/card_3/header.h"
#include "levels/hubworld/card_4/header.h"
#include "levels/hubworld/card_5/header.h"
#include "levels/hubworld/card_6/header.h"
#include "levels/hubworld/card_7/header.h"
#include "levels/hubworld/card_8/header.h"
#include "levels/hubworld/card_9/header.h"
#include "levels/hubworld/background/header.h"

extern Bool8 renderHud;
extern ALIGNED8 u8 deck_face_textures[];
extern ALIGNED8 u8 burnt_card_texture[];
extern u8 horizontalIndex;

extern u16 gTotalCoins;
extern Bool8 gRunActive;

extern u16 gTotalSpentCoins;
extern u16 gTotalCollectedCoins;

#define DECK_MAX 50
#define HAND_MAX 5
#define SHOP_MAX 6

#define CARD_DEAL_ANIM_LENGTH 30
#define CARD_DISCARD_ANIM_LENGTH 8

#define NUM_LEVELS 14

typedef struct {
    u8 card_type;
    u8 enum_id;
    u8 min_uses;
    u8 max_uses;
    u8 card_flags;
    s16 base_price;
} Card;

enum CardType {
    TYPE_EMPTY,
    TYPE_ACTIVE,
    TYPE_PASSIVE,
    TYPE_SPECIAL,
    TYPE_RANDOM,
    TYPE_DEPLETED,
    TYPE_UNIMPLEMENTED,
};

enum CardFlags {
    FLAG_CARD_NONE                             = (0 <<  0), // 0x0000
    FLAG_CARD_TIMED                            = (1 <<  0), // 0x0001
    FLAG_CARD_GROUNDED                         = (1 <<  1), // 0x0002
    FLAG_CARD_AIR                              = (1 <<  2), // 0x0004
    FLAG_CARD_HELD                             = (1 <<  3), // 0x0008
    FLAG_CARD_GENERATED                        = (1 <<  4), // 0x0010
    FLAG_CARD_RARE                             = (1 <<  5), // 0x0020
    FLAG_CARD_ULTRA_RARE                       = (1 <<  6), // 0x0040
    FLAG_CARD_EMU_ONLY                         = (1 <<  7), // 0x0080
};

enum CardSLots {
    SLOT_A,
    SLOT_B,
    SLOT_R,
    SLOT_Z,
    SLOT_PASSIVE,
};

enum DeckList {
    PLAYER_DECK,
    PLAYER_HAND,
};

typedef struct {
  u16 nameID;       // The dialog ID for the name
  u8 enumID;        // Enum ID for the starter deck  
  Bool8 unlocked;
  Bool8 beaten;
} StarterDeck;

enum StarterDecks {
    STARTER_NULL = -1,
    STARTER_MARIO,
    STARTER_LUIGI,
    STARTER_TOAD,
    STARTER_PEACH,
    STARTER_BABY,
    STARTER_FALLOUT,
    STARTER_PIZZA,
    STARTER_MAY,
    STARTER_SKELETON,
    STARTER_ABC,
    STARTER_DEMON,
    STARTER_SIMPLE,
    STARTER_WALKIES,
    STARTER_GOLD,
    STARTER_BOWSER,
    STARTER_TAS,
    STARTER_CHAOS,
    STARTER_YOSHI,
    STARTER_SONIC,
    STARTER_GLASS,
    STARTER_DIZZY,
    STARTER_WARIO,
    STARTER_BOMB,
    STARTER_IRON,
    STARTER_TEST,
    STARTER_COUNT,

};

enum ActiveCardIDS {
    ACTIVE_CARD_NONE,
    ACTIVE_CARD_JUMP,
    ACTIVE_CARD_WEAK_JUMP,
    ACTIVE_CARD_TRIPLE_JUMP,
    ACTIVE_CARD_SPECIAL_TRIPLE_JUMP,
    ACTIVE_CARD_BETA_JUMP,
    ACTIVE_CARD_BACKFLIP_SIDEFLIP,
    ACTIVE_CARD_PUNCH,
    ACTIVE_CARD_DIVE_KICK,
    ACTIVE_CARD_AIR_JUMP,
    ACTIVE_CARD_ROCKET_LAUNCH,
    ACTIVE_CARD_GALAXY_SPIN,
    ACTIVE_CARD_WARP_FORWARD,
    ACTIVE_CARD_GROUND_POUND_CROUCH,
    ACTIVE_CARD_LONGJUMP,
    ACTIVE_CARD_TOTSUGEKI,
    ACTIVE_CARD_BALLOON,
    ACTIVE_CARD_BLJ,
    ACTIVE_CARD_THROW_BOMB,
    ACTIVE_CARD_SPAWN_TORNADO,
    ACTIVE_CARD_CRAZY_BOX,
    ACTIVE_CARD_SHELL_SPAWN,
    ACTIVE_CARD_CANNON_LAUNCH,
    ACTIVE_CARD_CLOUD_FLOWER,
    ACTIVE_CARD_UPDRAFT_WIND,
    ACTIVE_CARD_BREAKDANCE,
    ACTIVE_CARD_SHOULDER_BASH,
    ACTIVE_CARD_BACKWARDS_KNOCKBACK,
    ACTIVE_CARD_TRIP,
    ACTIVE_CARD_STUCK_IN_GROUND,
    ACTIVE_CARD_HEALTH_REFILL,
    ACTIVE_CARD_WING_CAP,
    ACTIVE_CARD_LOSE_1_HEALTH,
    ACTIVE_CARD_REAL_CARD,
    ACTIVE_CARD_MYSTERY_CARD,
    ACTIVE_CARD_SPHEAL,
    ACTIVE_CARD_CHARIZARD,
    ACTIVE_CARD_AMOONGUSS,
    ACTIVE_CARD_ROCKET_JUMP_DAMAGE,
    ACTIVE_CARD_RANDOM_TELEPORT,
    ACTIVE_CARD_10_COINS,
    ACTIVE_CARD_L_LEVITATE,
    ACTIVE_CARD_EXODIA_1,
    ACTIVE_CARD_EXODIA_2,
    ACTIVE_CARD_EXODIA_3,
    ACTIVE_CARD_EXODIA_4,
    ACTIVE_CARD_SPAWN_ARROW_LIFT,
    ACTIVE_CARD_HEY_STINKY,
    ACTIVE_CARD_FORWARD_ROLLOUT,
    ACTIVE_CARD_RESTORE_DURABILITY,
    ACTIVE_CARD_LAUNCH_TOWARD_STAR,
    ACTIVE_CARD_ALL_3_CAPS,
    ACTIVE_CARD_PEACH_HOVER,
    ACTIVE_CARD_LAVA_BOOST,
    ACTIVE_CARD_CHUCKYA_FRIEND,
    ACTIVE_CARD_MAGIC_MIRROR,
    ACTIVE_CARD_THROW_FIREBALL,
    ACTIVE_CARD_SUPERJUMP,
    ACTIVE_CARD_BUTTON_LOCK,
    ACTIVE_CARD_METAL_CAP,
    ACTIVE_CARD_VANISH_CAP,
    ACTIVE_CARD_YOSHI_TONGUE,
    ACTIVE_CARD_SMW_SPIN_JUMP,
    ACTIVE_CARD_FLUTTER,
    ACTIVE_CARD_BULLET_BILL,
    ACTIVE_CARD_MAX
};

enum PassiveCardIDS {
    PASSIVE_NONE,
    PASSIVE_WALLKICK,
    PASSIVE_GREEN_DEMON,
    PASSIVE_COIN_MAGNET,
    PASSIVE_STAR_MAGNET,
    PASSIVE_HEALTH_DRAIN,
    PASSIVE_HEALTH_REGEN,
    PASSIVE_SPEED_UP,
    PASSIVE_LUIGI_PHYSICS,
    PASSIVE_GOOMBA_ARMY,
    PASSIVE_BOMB_RAIN,
    PASSIVE_MAKER_SPAM,
    PASSIVE_HIGH_GRAVITY,
    PASSIVE_LOW_GRAVITY,
    PASSIVE_SPEED_DOWN,
    PASSIVE_INVISIBLE,
    PASSIVE_RNG_MANIP,
    PASSIVE_XBOX,
    PASSIVE_BUTTERY,
    PASSIVE_REVERSE_CONTROLS,
    PASSIVE_RELEASIO,
    //PASSIVE_TWIRL,
    PASSIVE_DS_DPAD,
    PASSIVE_SQUISHED,
    PASSIVE_2X_COINS,
    PASSIVE_BLURRY_FRAMEBUFFER,
    PASSIVE_SINE_MOVESPEED,
    PASSIVE_BLACK_BARS,
    PASSIVE_QUAKE_PRO,
    PASSIVE_GLUE_MAN,
    PASSIVE_HOVERBOOTS,
    PASSIVE_NO_FALL_DAMAGE,
    PASSIVE_WALKIES,
    PASSIVE_ADVERTISING,
    PASSIVE_SHOW_HITBOXES,
    PASSIVE_EXODIA_5,
    PASSIVE_HATLESS,
    PASSIVE_BRITTLE,
    PASSIVE_DELICATE,
    PASSIVE_SONIC_RINGS,
    PASSIVE_PORTRAIT_MODE,
    PASSIVE_MIRROR_MODE,
    PASSIVE_DIZZY,
    PASSIVE_YOSHI_SHOES,
    PASSIVE_BOMB_JACKET,
    PASSIVE_NO_HEAL,
    PASSIVE_MAX
};

enum SpecialCardIDS {
    SPECIAL_NONE,
    SPECIAL_1_HEALTH,
    SPECIAL_UNO_SHUFFLE,
    SPECIAL_REPAIR_ALL_CARDS,
    SPECIAL_TEXTBOX,
    SPECIAL_WHEEL_SPIN,
    SPECIAL_URGH,
    SPECIAL_TRIVIA,
    SPECIAL_BATTLE_BUS,
    SPECIAL_MAD_PIANO,
    //SPECIAL_FOXY_JUMPSCARE,
    SPECIAL_CRASH_SCREEN,
    SPECIAL_ALT_INSTRUMENTS,
    SPECIAL_PIZZA_TIME,
    SPECIAL_SNOWMAN_FIRING_SQUAD,
    SPECIAL_3_CHUCKYA,
    SPECIAL_PITFALL,
    SPECIAL_MAX
};


#define TOTAL_CARD_COUNT ACTIVE_CARD_MAX + PASSIVE_MAX + SPECIAL_MAX - 3


extern Card PlayerDeck[DECK_MAX];
extern Card MasterDeck[DECK_MAX];
extern Card PlayerHand[HAND_MAX];

extern Card ShuffleDeck[DECK_MAX + 1];

extern Card LuigiShop[SHOP_MAX];

extern const Card Active_Cards[ACTIVE_CARD_MAX];
extern const Card Passive_Cards[PASSIVE_MAX];
extern const Card Special_Cards[SPECIAL_MAX];

extern const Card *Starter_Decks[];
extern Card Starter_Test[];
extern Card Starter_Mario[11];
extern Card Starter_Luigi[12];
extern Card Starter_Toad[13];
extern Card Starter_Peach[11];
extern Card Starter_Yoshi[12];
extern Card Starter_Baby[11];
extern Card Starter_Fallout[11];
extern Card Starter_Pizza[12];
extern Card Starter_May[11];
extern Card Starter_Skeleton[12];
extern Card Starter_ABC[11];
extern Card Starter_Demon[13];
extern Card Starter_Simpleflips[14];
extern Card Starter_Walkies[12];
extern Card Starter_TAS[11];
extern Card Starter_Gold[];
extern Card Starter_Bowser[15];
extern Card Starter_Sonic[14];
extern Card Starter_Glass[13];
extern Card Starter_Chaos[];
extern Card Starter_Dizzy[15];
extern Card Starter_Wario[13];
extern Card Starter_Bomb[12];
extern Card Starter_Iron[12];

extern u8 *active_card_name_table[];
extern u8 *passive_card_name_table[];
extern u8 *special_card_name_table[];

extern u8 *deck_name_table[];

extern u8 *active_card_desc_table[];
extern u8 *passive_card_desc_table[];
extern u8 *special_card_desc_table[];


extern ALIGNED8 u8 active_card_face_textures[];
extern ALIGNED8 u8 passive_card_face_textures[];
extern ALIGNED8 u8 special_card_face_textures[];

extern Texture card_static_MarioDeck_rgba16[];

extern Texture card_static_CardFace_0_rgba16[];
extern Texture card_static_CardFace_1_rgba16[];
extern Texture card_static_CardFace_2_rgba16[];
extern Texture card_static_CardFace_3_rgba16[];
extern Texture card_static_CardFace_4_rgba16[];
extern Texture card_static_CardFace_5_rgba16[];
extern Texture card_static_CardFace_6_rgba16[];
extern Texture card_static_CardFace_7_rgba16[];

extern Bool8 starterMenuActive;
extern u8 luigiShopActive;
extern u8 vivianShopActive;
void debug_force_add_to_hand(void);
void find_and_print_enum(Card *deck);
void debug_force_add_to_hand(void);
void add_to_deck(Card *deck, Card card, u8 maxDeckSize);

u8 decide_fixed_uses(Card card);
u8 decide_uses(Card card);

u8 find_deck_size(Card *deck, u8 maxDeckSize);
Bool8 is_player_hand_empty(void);
u8 count_player_hand_cards(void);

u8 handle_shop_selection(void);
u8* dialog_concatenate_two_static_fixed(int slot, s32 dialog_id1, s32 dialog_id2);
Bool8 check_for_passive(int passiveCard);
u8 check_for_passive_count(int passiveCard);
Bool8 check_perma_passives(u8 id, Card cardToCheck);
void handle_passive_cards(void);
void handle_special_cards(Card card);
Card generate_card(u8 cardSelectionType, s16 price, s16 maxPrice, u8 respectRare);
void choose_starter_deck(u8 id);
void add_dev_deck_to_starter_list(void);

s16 determine_card_value(s16 base_price, u8 min_uses, u8 curr_uses);

extern u8 gPermaPassives[];
extern u8 gCurrNumPermaPassives;

extern u8 gConstPassive;
extern u8 gCurrPassive;

extern u8 gCardDelay;
extern u8 gPizzaTimeActive;

#endif // CARD_SYSTEM_H
