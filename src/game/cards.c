#include "card_system.h"
//all the cards are defined here into 3 types, active, passive, and special

Card PlayerDeck[DECK_MAX];
Card MasterDeck[DECK_MAX];
Card PlayerHand[HAND_MAX];

Card ShuffleDeck[DECK_MAX + 1];

Card LuigiShop[SHOP_MAX];

//card type, card id, min uses, max uses, flags, base price

//Active Cards
const Card Active_Cards[ACTIVE_CARD_MAX] = {
    [ACTIVE_CARD_NONE] =                {TYPE_EMPTY, ACTIVE_CARD_NONE, 0, 0, 0, 0},
    [ACTIVE_CARD_JUMP] =                {TYPE_ACTIVE, ACTIVE_CARD_JUMP, 2, 6, FLAG_CARD_GROUNDED | FLAG_CARD_HELD, 25},
    [ACTIVE_CARD_WEAK_JUMP] =           {TYPE_ACTIVE, ACTIVE_CARD_WEAK_JUMP, 3, 7, FLAG_CARD_GROUNDED | FLAG_CARD_HELD, 15},
    [ACTIVE_CARD_TRIPLE_JUMP] =         {TYPE_ACTIVE, ACTIVE_CARD_TRIPLE_JUMP, 1, 3, FLAG_CARD_GROUNDED | FLAG_CARD_HELD, 35},
    [ACTIVE_CARD_SPECIAL_TRIPLE_JUMP] = {TYPE_ACTIVE, ACTIVE_CARD_SPECIAL_TRIPLE_JUMP, 1, 3, FLAG_CARD_GROUNDED | FLAG_CARD_HELD, 35},
    [ACTIVE_CARD_BETA_JUMP] =           {TYPE_ACTIVE, ACTIVE_CARD_BETA_JUMP, 2, 4, FLAG_CARD_GROUNDED | FLAG_CARD_HELD, 45},
    [ACTIVE_CARD_BACKFLIP_SIDEFLIP] =   {TYPE_ACTIVE, ACTIVE_CARD_BACKFLIP_SIDEFLIP, 1, 4, FLAG_CARD_GROUNDED | FLAG_CARD_HELD, 30},
    [ACTIVE_CARD_PUNCH] =               {TYPE_ACTIVE, ACTIVE_CARD_PUNCH, 3, 6, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 25},
    [ACTIVE_CARD_DIVE_KICK] =           {TYPE_ACTIVE, ACTIVE_CARD_DIVE_KICK, 5, 10, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 30},
    [ACTIVE_CARD_AIR_JUMP] =            {TYPE_ACTIVE, ACTIVE_CARD_AIR_JUMP, 1, 5, FLAG_CARD_AIR | FLAG_CARD_HELD, 35},
    [ACTIVE_CARD_ROCKET_LAUNCH] =       {TYPE_ACTIVE, ACTIVE_CARD_ROCKET_LAUNCH, 1, 3, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 50},
    [ACTIVE_CARD_GALAXY_SPIN] =         {TYPE_ACTIVE, ACTIVE_CARD_GALAXY_SPIN, 5, 10, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 38},
    [ACTIVE_CARD_WARP_FORWARD] =        {TYPE_ACTIVE, ACTIVE_CARD_WARP_FORWARD, 1, 5, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 28},
    [ACTIVE_CARD_GROUND_POUND_CROUCH] = {TYPE_ACTIVE, ACTIVE_CARD_GROUND_POUND_CROUCH, 1, 8, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_HELD), 22},
    [ACTIVE_CARD_LONGJUMP] =            {TYPE_ACTIVE, ACTIVE_CARD_LONGJUMP, 1, 5, FLAG_CARD_GROUNDED | FLAG_CARD_HELD, 36},
    [ACTIVE_CARD_TOTSUGEKI] =           {TYPE_ACTIVE, ACTIVE_CARD_TOTSUGEKI, 1, 5, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_HELD), 46},
    [ACTIVE_CARD_BALLOON] =             {TYPE_ACTIVE, ACTIVE_CARD_BALLOON, 1, 3, FLAG_CARD_AIR | FLAG_CARD_HELD, 42},
    [ACTIVE_CARD_BLJ] =                 {TYPE_ACTIVE, ACTIVE_CARD_BLJ, 1, 3, (FLAG_CARD_GROUNDED | FLAG_CARD_HELD), 50},
    [ACTIVE_CARD_THROW_BOMB] =          {TYPE_ACTIVE, ACTIVE_CARD_THROW_BOMB, 1, 4, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 20},
    [ACTIVE_CARD_SPAWN_TORNADO] =       {TYPE_ACTIVE, ACTIVE_CARD_SPAWN_TORNADO, 1, 1, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_RARE), 60},
    [ACTIVE_CARD_CRAZY_BOX] =           {TYPE_ACTIVE, ACTIVE_CARD_CRAZY_BOX, 1, 3, FLAG_CARD_GROUNDED, 32},
    [ACTIVE_CARD_SHELL_SPAWN] =         {TYPE_ACTIVE, ACTIVE_CARD_SHELL_SPAWN, 1, 5, FLAG_CARD_GROUNDED, 55},
    [ACTIVE_CARD_CANNON_LAUNCH] =       {TYPE_ACTIVE, ACTIVE_CARD_CANNON_LAUNCH, 1, 2, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_RARE), 100},
    [ACTIVE_CARD_CLOUD_FLOWER] =        {TYPE_ACTIVE, ACTIVE_CARD_CLOUD_FLOWER, 2, 5, FLAG_CARD_AIR, 50},
    [ACTIVE_CARD_UPDRAFT_WIND] =        {TYPE_ACTIVE, ACTIVE_CARD_UPDRAFT_WIND, 1, 2, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_HELD), 60},
    [ACTIVE_CARD_BREAKDANCE] =          {TYPE_ACTIVE, ACTIVE_CARD_BREAKDANCE, 1, 6, FLAG_CARD_GROUNDED, 20},
    [ACTIVE_CARD_SHOULDER_BASH] =       {TYPE_ACTIVE, ACTIVE_CARD_SHOULDER_BASH, 2, 6, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_HELD), 46},
    [ACTIVE_CARD_BACKWARDS_KNOCKBACK] = {TYPE_ACTIVE, ACTIVE_CARD_BACKWARDS_KNOCKBACK, 1, 3, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 10},
    [ACTIVE_CARD_TRIP] =                {TYPE_ACTIVE, ACTIVE_CARD_TRIP, 4, 8, FLAG_CARD_GROUNDED, 10},
    [ACTIVE_CARD_STUCK_IN_GROUND] =     {TYPE_ACTIVE, ACTIVE_CARD_STUCK_IN_GROUND, 1, 3, (FLAG_CARD_GROUNDED | FLAG_CARD_HELD), 26},
    [ACTIVE_CARD_HEALTH_REFILL] =       {TYPE_ACTIVE, ACTIVE_CARD_HEALTH_REFILL, 1, 3, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 30},
    [ACTIVE_CARD_WING_CAP] =            {TYPE_ACTIVE, ACTIVE_CARD_WING_CAP, 1, 3, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 80},
    [ACTIVE_CARD_LOSE_1_HEALTH] =       {TYPE_ACTIVE, ACTIVE_CARD_LOSE_1_HEALTH, 1, 8, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), -15},
    [ACTIVE_CARD_REAL_CARD] =           {TYPE_ACTIVE, ACTIVE_CARD_REAL_CARD, 1, 8, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), -5},
    [ACTIVE_CARD_MYSTERY_CARD] =        {TYPE_ACTIVE, ACTIVE_CARD_MYSTERY_CARD, 1, 3, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 18},
    [ACTIVE_CARD_SPHEAL] =              {TYPE_UNIMPLEMENTED, ACTIVE_CARD_SPHEAL, 1, 2, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_RARE), 30}, //determine better price once card implemented
    [ACTIVE_CARD_CHARIZARD] =           {TYPE_UNIMPLEMENTED, ACTIVE_CARD_CHARIZARD, 1, 2, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_RARE), 30}, //determine better price once card implemented
    [ACTIVE_CARD_AMOONGUSS] =           {TYPE_UNIMPLEMENTED, ACTIVE_CARD_AMOONGUSS, 1, 2, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_RARE), 30}, //determine better price once card implemented
    [ACTIVE_CARD_ROCKET_JUMP_DAMAGE] =  {TYPE_ACTIVE, ACTIVE_CARD_ROCKET_JUMP_DAMAGE, 5, 10, FLAG_CARD_GROUNDED, 20},
    [ACTIVE_CARD_RANDOM_TELEPORT] =     {TYPE_ACTIVE, ACTIVE_CARD_RANDOM_TELEPORT, 1, 1, FLAG_CARD_GROUNDED, 32},
    [ACTIVE_CARD_10_COINS] =            {TYPE_ACTIVE, ACTIVE_CARD_10_COINS, 1, 3, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 51},
    [ACTIVE_CARD_L_LEVITATE] =          {TYPE_ACTIVE, ACTIVE_CARD_L_LEVITATE, 1, 1, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_HELD | FLAG_CARD_RARE), 150},
    [ACTIVE_CARD_EXODIA_1] =            {TYPE_ACTIVE, ACTIVE_CARD_EXODIA_1, 1, 1, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_RARE), 25},
    [ACTIVE_CARD_EXODIA_2] =            {TYPE_ACTIVE, ACTIVE_CARD_EXODIA_2, 1, 1, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_RARE), 25},
    [ACTIVE_CARD_EXODIA_3] =            {TYPE_ACTIVE, ACTIVE_CARD_EXODIA_3, 1, 1, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_RARE), 25},
    [ACTIVE_CARD_EXODIA_4] =            {TYPE_ACTIVE, ACTIVE_CARD_EXODIA_4, 1, 1, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_RARE), 25},
    [ACTIVE_CARD_SPAWN_ARROW_LIFT] =    {TYPE_ACTIVE, ACTIVE_CARD_SPAWN_ARROW_LIFT, 1, 1, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_RARE), 75},
    [ACTIVE_CARD_HEY_STINKY] =          {TYPE_ACTIVE, ACTIVE_CARD_HEY_STINKY, 5, 15, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_RARE), -15},
    [ACTIVE_CARD_FORWARD_ROLLOUT] =     {TYPE_ACTIVE, ACTIVE_CARD_FORWARD_ROLLOUT, 4, 10, FLAG_CARD_GROUNDED, 10},
    [ACTIVE_CARD_RESTORE_DURABILITY] =  {TYPE_ACTIVE, ACTIVE_CARD_RESTORE_DURABILITY, 1, 1, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 45},
    [ACTIVE_CARD_LAUNCH_TOWARD_STAR] =  {TYPE_UNIMPLEMENTED, ACTIVE_CARD_LAUNCH_TOWARD_STAR, 2, 4, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 30}, //Launch toward star is bad rn so unless we unnerf it keep it unimplemented
    [ACTIVE_CARD_ALL_3_CAPS] =          {TYPE_ACTIVE, ACTIVE_CARD_ALL_3_CAPS, 1, 3, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 60},
    [ACTIVE_CARD_PEACH_HOVER] =         {TYPE_ACTIVE, ACTIVE_CARD_PEACH_HOVER, 2, 5, (FLAG_CARD_AIR | FLAG_CARD_HELD), 35},
    [ACTIVE_CARD_LAVA_BOOST] =          {TYPE_ACTIVE, ACTIVE_CARD_LAVA_BOOST, 3, 8, FLAG_CARD_GROUNDED, 10},
    [ACTIVE_CARD_CHUCKYA_FRIEND] =      {TYPE_ACTIVE, ACTIVE_CARD_CHUCKYA_FRIEND, 1, 1, (FLAG_CARD_GROUNDED | FLAG_CARD_RARE), 30},
    [ACTIVE_CARD_MAGIC_MIRROR] =        {TYPE_ACTIVE, ACTIVE_CARD_MAGIC_MIRROR, 1, 1, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR | FLAG_CARD_RARE), 25},
    [ACTIVE_CARD_THROW_FIREBALL] =      {TYPE_ACTIVE, ACTIVE_CARD_THROW_FIREBALL, 3, 8, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 22},
    [ACTIVE_CARD_SUPERJUMP] =           {TYPE_ACTIVE, ACTIVE_CARD_SUPERJUMP, 1, 1, (FLAG_CARD_GROUNDED | FLAG_CARD_HELD), 60},
    [ACTIVE_CARD_BUTTON_LOCK] =         {TYPE_ACTIVE, ACTIVE_CARD_BUTTON_LOCK, 1, 1, FLAG_CARD_RARE, -50},
    [ACTIVE_CARD_METAL_CAP] =           {TYPE_ACTIVE, ACTIVE_CARD_METAL_CAP, 1, 3, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 50},
    [ACTIVE_CARD_VANISH_CAP] =          {TYPE_ACTIVE, ACTIVE_CARD_VANISH_CAP, 1, 3, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 32},
    [ACTIVE_CARD_YOSHI_TONGUE] =        {TYPE_ACTIVE, ACTIVE_CARD_YOSHI_TONGUE, 3, 6, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 40},
    [ACTIVE_CARD_SMW_SPIN_JUMP] =       {TYPE_ACTIVE, ACTIVE_CARD_SMW_SPIN_JUMP, 2, 7, (FLAG_CARD_GROUNDED), 25},
    [ACTIVE_CARD_FLUTTER] =             {TYPE_ACTIVE, ACTIVE_CARD_FLUTTER, 3, 6, (FLAG_CARD_AIR | FLAG_CARD_HELD), 40},
    [ACTIVE_CARD_BULLET_BILL] =         {TYPE_ACTIVE, ACTIVE_CARD_BULLET_BILL, 1, 4, (FLAG_CARD_GROUNDED | FLAG_CARD_AIR), 35},
};

//Passive cards

const Card Passive_Cards[PASSIVE_MAX] = {
    [PASSIVE_NONE] =                    {TYPE_EMPTY, PASSIVE_NONE, 0, 0, 0, 0},
    [PASSIVE_WALLKICK] =                {TYPE_PASSIVE, PASSIVE_WALLKICK, 1, 1, FLAG_CARD_NONE, 30},
    [PASSIVE_GREEN_DEMON] =             {TYPE_PASSIVE, PASSIVE_GREEN_DEMON, 1, 1, FLAG_CARD_RARE, -100},
    [PASSIVE_COIN_MAGNET] =             {TYPE_PASSIVE, PASSIVE_COIN_MAGNET, 1, 1, FLAG_CARD_NONE, 72},
    [PASSIVE_STAR_MAGNET] =             {TYPE_PASSIVE, PASSIVE_STAR_MAGNET, 1, 1, FLAG_CARD_NONE, 100},
    [PASSIVE_HEALTH_DRAIN] =            {TYPE_PASSIVE, PASSIVE_HEALTH_DRAIN, 1, 1, FLAG_CARD_NONE, -20},
    [PASSIVE_HEALTH_REGEN] =            {TYPE_PASSIVE, PASSIVE_HEALTH_REGEN, 1, 1, FLAG_CARD_NONE, 25},
    [PASSIVE_SPEED_UP] =                {TYPE_PASSIVE, PASSIVE_SPEED_UP, 1, 1, FLAG_CARD_NONE, 50},
    [PASSIVE_LUIGI_PHYSICS] =           {TYPE_PASSIVE, PASSIVE_LUIGI_PHYSICS, 1, 1, FLAG_CARD_NONE, 25},
    [PASSIVE_GOOMBA_ARMY] =             {TYPE_PASSIVE, PASSIVE_GOOMBA_ARMY, 1, 1, FLAG_CARD_NONE, -10},
    [PASSIVE_BOMB_RAIN] =               {TYPE_PASSIVE, PASSIVE_BOMB_RAIN, 1, 1, FLAG_CARD_NONE, -10},
    [PASSIVE_MAKER_SPAM] =              {TYPE_PASSIVE, PASSIVE_MAKER_SPAM, 1, 1, FLAG_CARD_NONE, -10},
    [PASSIVE_HIGH_GRAVITY] =            {TYPE_PASSIVE, PASSIVE_HIGH_GRAVITY, 1, 1, FLAG_CARD_NONE, -15},
    [PASSIVE_LOW_GRAVITY] =             {TYPE_PASSIVE, PASSIVE_LOW_GRAVITY, 1, 1, FLAG_CARD_RARE, 50},
    [PASSIVE_SPEED_DOWN] =              {TYPE_PASSIVE, PASSIVE_SPEED_DOWN, 1, 1, FLAG_CARD_NONE, -15},
    [PASSIVE_INVISIBLE] =               {TYPE_PASSIVE, PASSIVE_INVISIBLE, 1, 1, FLAG_CARD_NONE, -20},
    [PASSIVE_RNG_MANIP] =               {TYPE_PASSIVE, PASSIVE_RNG_MANIP, 10, 10, FLAG_CARD_NONE, 20},
    [PASSIVE_XBOX] =                    {TYPE_PASSIVE, PASSIVE_XBOX, 1, 1, FLAG_CARD_NONE, -20},
    [PASSIVE_BUTTERY] =                 {TYPE_PASSIVE, PASSIVE_BUTTERY, 1, 1, FLAG_CARD_NONE, -15},
    [PASSIVE_REVERSE_CONTROLS] =        {TYPE_PASSIVE, PASSIVE_REVERSE_CONTROLS, 1, 1, FLAG_CARD_NONE, -30},
    [PASSIVE_RELEASIO] =                {TYPE_PASSIVE, PASSIVE_RELEASIO, 1, 1, FLAG_CARD_RARE, -30},
    [PASSIVE_DS_DPAD] =                 {TYPE_PASSIVE, PASSIVE_DS_DPAD, 1, 1, FLAG_CARD_NONE, -20},
    [PASSIVE_SQUISHED] =                {TYPE_PASSIVE, PASSIVE_SQUISHED, 1, 1, FLAG_CARD_NONE, -50},
    [PASSIVE_2X_COINS] =                {TYPE_PASSIVE, PASSIVE_2X_COINS, 1, 1, FLAG_CARD_RARE, 100},
    [PASSIVE_BLURRY_FRAMEBUFFER] =      {TYPE_PASSIVE, PASSIVE_BLURRY_FRAMEBUFFER, 1, 1, FLAG_CARD_EMU_ONLY, -50},
    [PASSIVE_SINE_MOVESPEED] =          {TYPE_PASSIVE, PASSIVE_SINE_MOVESPEED, 1, 1, FLAG_CARD_NONE, -50},
    [PASSIVE_BLACK_BARS] =              {TYPE_PASSIVE, PASSIVE_BLACK_BARS, 1, 1, FLAG_CARD_EMU_ONLY, -25},
    [PASSIVE_QUAKE_PRO] =               {TYPE_PASSIVE, PASSIVE_QUAKE_PRO, 1, 1, FLAG_CARD_NONE, -10},
    [PASSIVE_GLUE_MAN] =                {TYPE_PASSIVE, PASSIVE_GLUE_MAN, 1, 1, FLAG_CARD_NONE, 50},
    [PASSIVE_HOVERBOOTS] =              {TYPE_PASSIVE, PASSIVE_HOVERBOOTS, 1, 1, FLAG_CARD_RARE, 55},
    [PASSIVE_NO_FALL_DAMAGE] =          {TYPE_PASSIVE, PASSIVE_NO_FALL_DAMAGE, 1, 1, FLAG_CARD_NONE, 15},
    [PASSIVE_WALKIES] =                 {TYPE_PASSIVE, PASSIVE_WALKIES, 1, 1, FLAG_CARD_NONE, -25},
    [PASSIVE_ADVERTISING] =             {TYPE_UNIMPLEMENTED, PASSIVE_ADVERTISING, 1, 1, FLAG_CARD_NONE, -20}, //determine better price once card implemented
    [PASSIVE_SHOW_HITBOXES] =           {TYPE_PASSIVE, PASSIVE_SHOW_HITBOXES, 1, 1, FLAG_CARD_NONE, -10},
    [PASSIVE_EXODIA_5] =                {TYPE_PASSIVE, PASSIVE_EXODIA_5, 1, 1, FLAG_CARD_RARE, 25},
    [PASSIVE_HATLESS] =                 {TYPE_PASSIVE, PASSIVE_HATLESS, 1, 1, FLAG_CARD_NONE, -16},
    [PASSIVE_BRITTLE] =                 {TYPE_PASSIVE, PASSIVE_BRITTLE, 1, 1, FLAG_CARD_NONE, -20},
    [PASSIVE_DELICATE] =                {TYPE_PASSIVE, PASSIVE_DELICATE, 1, 1, FLAG_CARD_NONE, -32},
    [PASSIVE_SONIC_RINGS] =             {TYPE_PASSIVE, PASSIVE_SONIC_RINGS, 1, 1, FLAG_CARD_NONE, -32},
    [PASSIVE_PORTRAIT_MODE] =           {TYPE_PASSIVE, PASSIVE_PORTRAIT_MODE, 1, 1, FLAG_CARD_NONE, -20},
    [PASSIVE_MIRROR_MODE] =             {TYPE_PASSIVE, PASSIVE_MIRROR_MODE, 1, 1, FLAG_CARD_EMU_ONLY, -35},
    [PASSIVE_DIZZY] =                   {TYPE_PASSIVE, PASSIVE_DIZZY, 1, 1, FLAG_CARD_NONE, -40},
    [PASSIVE_YOSHI_SHOES] =             {TYPE_PASSIVE, PASSIVE_YOSHI_SHOES, 1, 1, FLAG_CARD_NONE, 32},
    [PASSIVE_BOMB_JACKET] =             {TYPE_PASSIVE, PASSIVE_BOMB_JACKET, 1, 1, FLAG_CARD_NONE, 25},
    [PASSIVE_NO_HEAL] =                 {TYPE_PASSIVE, PASSIVE_NO_HEAL, 1, 1, FLAG_CARD_NONE, -50},
};

//Special Cards
const Card Special_Cards[SPECIAL_MAX] = {
    [SPECIAL_NONE] =                    {TYPE_EMPTY, SPECIAL_NONE, 0, 0, FLAG_CARD_NONE, 0},
    [SPECIAL_1_HEALTH] =                {TYPE_SPECIAL, SPECIAL_1_HEALTH, 0, 0, FLAG_CARD_NONE, -25},
    [SPECIAL_UNO_SHUFFLE] =             {TYPE_SPECIAL, SPECIAL_UNO_SHUFFLE, 0, 0, FLAG_CARD_NONE, -15},
    [SPECIAL_REPAIR_ALL_CARDS] =        {TYPE_SPECIAL, SPECIAL_REPAIR_ALL_CARDS, 0, 0, FLAG_CARD_NONE, 40},
    [SPECIAL_TEXTBOX] =                 {TYPE_SPECIAL, SPECIAL_TEXTBOX, 0, 0, FLAG_CARD_NONE, -5},
    [SPECIAL_WHEEL_SPIN] =              {TYPE_UNIMPLEMENTED, SPECIAL_WHEEL_SPIN, 0, 0, FLAG_CARD_RARE, 20}, //determine better price once card implemented
    [SPECIAL_URGH] =                    {TYPE_SPECIAL, SPECIAL_URGH, 0, 0, FLAG_CARD_NONE, -20},
    [SPECIAL_TRIVIA] =                  {TYPE_UNIMPLEMENTED, SPECIAL_TRIVIA, 0, 0, FLAG_CARD_NONE, 15}, //determine better price once card implemented
    [SPECIAL_BATTLE_BUS] =              {TYPE_SPECIAL, SPECIAL_BATTLE_BUS, 0, 0, FLAG_CARD_RARE, 50}, //determine better price once card implemented
    [SPECIAL_MAD_PIANO] =               {TYPE_SPECIAL, SPECIAL_MAD_PIANO, 0, 0, FLAG_CARD_NONE, -30}, 
    [SPECIAL_CRASH_SCREEN] =            {TYPE_SPECIAL, SPECIAL_CRASH_SCREEN, 0, 0, FLAG_CARD_NONE, -15},
    [SPECIAL_ALT_INSTRUMENTS] =         {TYPE_SPECIAL, SPECIAL_ALT_INSTRUMENTS, 0, 0, FLAG_CARD_RARE, 1},
    [SPECIAL_PIZZA_TIME] =              {TYPE_SPECIAL, SPECIAL_PIZZA_TIME, 0, 0, FLAG_CARD_RARE, -20},
    [SPECIAL_SNOWMAN_FIRING_SQUAD] =    {TYPE_SPECIAL, SPECIAL_SNOWMAN_FIRING_SQUAD, 0, 0, FLAG_CARD_NONE, -30}, //determine better price once card implemented
    [SPECIAL_3_CHUCKYA] =               {TYPE_SPECIAL, SPECIAL_3_CHUCKYA, 0, 0, FLAG_CARD_NONE, -30},
    [SPECIAL_PITFALL] =                 {TYPE_SPECIAL, SPECIAL_PITFALL, 0, 0, FLAG_CARD_NONE, -20},
};

/* Starter Decks */

const Card *Starter_Decks[] = {
    [STARTER_TEST] = &Starter_Test,
    [STARTER_MARIO] = &Starter_Mario,
    [STARTER_LUIGI] = &Starter_Luigi,
    [STARTER_TOAD] = &Starter_Toad,
    [STARTER_PEACH] = &Starter_Peach,
    [STARTER_BABY] = &Starter_Baby,
    [STARTER_FALLOUT] = &Starter_Fallout,
    [STARTER_PIZZA]= &Starter_Pizza,
    [STARTER_MAY] = &Starter_May,
    [STARTER_SKELETON] = &Starter_Skeleton,
    [STARTER_ABC] = &Starter_ABC,
    [STARTER_DEMON] = &Starter_Demon,
    [STARTER_SIMPLE] = &Starter_Simpleflips,
    [STARTER_WALKIES] = &Starter_Walkies,
    [STARTER_TAS] = &Starter_TAS,
    [STARTER_GOLD] = &Starter_Gold,
    [STARTER_BOWSER] = &Starter_Bowser,
    [STARTER_CHAOS] = &Starter_Chaos,
    [STARTER_YOSHI] = &Starter_Yoshi,
    [STARTER_SONIC] = &Starter_Sonic,
    [STARTER_GLASS] = &Starter_Glass,
    [STARTER_DIZZY] = &Starter_Dizzy,
    [STARTER_WARIO] = &Starter_Wario,
    [STARTER_BOMB] = &Starter_Bomb,
    [STARTER_IRON] = &Starter_Iron,
};

//Dev Deck
Card Starter_Test[] = {
    Active_Cards[ACTIVE_CARD_YOSHI_TONGUE],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_SMW_SPIN_JUMP],
    Active_Cards[ACTIVE_CARD_BULLET_BILL],
    Active_Cards[ACTIVE_CARD_BULLET_BILL],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Passive_Cards[PASSIVE_NO_HEAL],
    Active_Cards[ACTIVE_CARD_NONE],
};


Card Starter_Mario[11] = {
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_BREAKDANCE],
    Active_Cards[ACTIVE_CARD_BACKFLIP_SIDEFLIP],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Passive_Cards[PASSIVE_WALLKICK],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Luigi[12] = {
    Passive_Cards[PASSIVE_LUIGI_PHYSICS],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_BETA_JUMP],
    Active_Cards[ACTIVE_CARD_BETA_JUMP],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_VANISH_CAP],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Toad[13] = {
    Passive_Cards[PASSIVE_SPEED_UP],
    Passive_Cards[PASSIVE_HIGH_GRAVITY],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_BACKFLIP_SIDEFLIP],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_BREAKDANCE],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Peach[11] = {
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_SPECIAL_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_SPECIAL_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_PEACH_HOVER],
    Active_Cards[ACTIVE_CARD_PEACH_HOVER],
    Passive_Cards[PASSIVE_HEALTH_REGEN],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Yoshi[12] = {
    Passive_Cards[PASSIVE_YOSHI_SHOES],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_FLUTTER],
    Active_Cards[ACTIVE_CARD_FLUTTER],
    Active_Cards[ACTIVE_CARD_YOSHI_TONGUE],
    Active_Cards[ACTIVE_CARD_YOSHI_TONGUE],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_SPECIAL_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_SPECIAL_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Baby[11] = {
    Passive_Cards[PASSIVE_STAR_MAGNET],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_ROCKET_LAUNCH],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_HEALTH_REFILL],
    Active_Cards[ACTIVE_CARD_WING_CAP],
    Active_Cards[ACTIVE_CARD_AIR_JUMP],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_NONE],
};



Card Starter_Fallout[11] = {
    Active_Cards[ACTIVE_CARD_WEAK_JUMP],
    Active_Cards[ACTIVE_CARD_WEAK_JUMP],
    Active_Cards[ACTIVE_CARD_WEAK_JUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_THROW_BOMB],
    Active_Cards[ACTIVE_CARD_THROW_FIREBALL],
    Active_Cards[ACTIVE_CARD_THROW_BOMB],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_METAL_CAP],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Pizza[12] = {
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_SHOULDER_BASH],
    Active_Cards[ACTIVE_CARD_SHOULDER_BASH],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_BREAKDANCE],
    Active_Cards[ACTIVE_CARD_SUPERJUMP],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Special_Cards[SPECIAL_PIZZA_TIME],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_May[11] = {
    Active_Cards[ACTIVE_CARD_TOTSUGEKI],
    Active_Cards[ACTIVE_CARD_TOTSUGEKI],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_AIR_JUMP],
    Active_Cards[ACTIVE_CARD_AIR_JUMP],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Skeleton[12] = {
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_BREAKDANCE],
    Active_Cards[ACTIVE_CARD_BACKFLIP_SIDEFLIP],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_VANISH_CAP],
    Passive_Cards[PASSIVE_HEALTH_DRAIN],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_ABC[11] = {
    Active_Cards[ACTIVE_CARD_BUTTON_LOCK],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_BREAKDANCE],
    Active_Cards[ACTIVE_CARD_BACKFLIP_SIDEFLIP],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Demon[13] = {
    Passive_Cards[PASSIVE_GREEN_DEMON],
    Passive_Cards[PASSIVE_COIN_MAGNET],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_BACKFLIP_SIDEFLIP],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Passive_Cards[PASSIVE_WALLKICK],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Simpleflips[14] = {
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_BACKFLIP_SIDEFLIP],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_BLJ],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_SHELL_SPAWN],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_TRIP],
    Passive_Cards[PASSIVE_WALKIES],
    Passive_Cards[PASSIVE_WALLKICK],
    Passive_Cards[PASSIVE_MAKER_SPAM],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Walkies[12] = {
    Passive_Cards[PASSIVE_WALKIES],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_BETA_JUMP],
    Active_Cards[ACTIVE_CARD_BACKFLIP_SIDEFLIP],
    Passive_Cards[PASSIVE_WALLKICK],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_TAS[11] = {
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Passive_Cards[PASSIVE_RNG_MANIP],
    Active_Cards[ACTIVE_CARD_BLJ],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_WARP_FORWARD],
    Passive_Cards[PASSIVE_SPEED_UP],
    Passive_Cards[PASSIVE_WALLKICK],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Gold[2] = {
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Iron[12] = {
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_BREAKDANCE],
    Active_Cards[ACTIVE_CARD_BACKFLIP_SIDEFLIP],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Passive_Cards[PASSIVE_NO_HEAL],
    Special_Cards[SPECIAL_1_HEALTH],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Bowser[15] = {
    Passive_Cards[PASSIVE_SPEED_DOWN],
    Passive_Cards[PASSIVE_HIGH_GRAVITY],
    Passive_Cards[PASSIVE_2X_COINS],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_THROW_FIREBALL],
    Active_Cards[ACTIVE_CARD_THROW_BOMB],
    Active_Cards[ACTIVE_CARD_CANNON_LAUNCH],
    Active_Cards[ACTIVE_CARD_CHUCKYA_FRIEND],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Passive_Cards[PASSIVE_GOOMBA_ARMY],
    Passive_Cards[PASSIVE_BOMB_RAIN],
    Special_Cards[SPECIAL_URGH],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Wario[13]= {
    Passive_Cards[PASSIVE_HIGH_GRAVITY],
    Passive_Cards[PASSIVE_SPEED_DOWN],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_SHOULDER_BASH],
    Active_Cards[ACTIVE_CARD_SHOULDER_BASH],
    Active_Cards[ACTIVE_CARD_METAL_CAP],
    Active_Cards[ACTIVE_CARD_BACKFLIP_SIDEFLIP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Special_Cards[SPECIAL_PIZZA_TIME],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Sonic[14] = {
    Passive_Cards[PASSIVE_SONIC_RINGS],
    Passive_Cards[PASSIVE_SPEED_UP],
    Passive_Cards[PASSIVE_SPEED_UP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_FORWARD_ROLLOUT],
    Active_Cards[ACTIVE_CARD_FORWARD_ROLLOUT],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_BREAKDANCE],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Glass[13] = {
    Passive_Cards[PASSIVE_BRITTLE],
    Passive_Cards[PASSIVE_DELICATE],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_BACKFLIP_SIDEFLIP],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Passive_Cards[PASSIVE_WALLKICK],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Dizzy[15] = {
    Passive_Cards[PASSIVE_DIZZY],
    Passive_Cards[PASSIVE_SINE_MOVESPEED],
    Passive_Cards[PASSIVE_XBOX],
    Passive_Cards[PASSIVE_REVERSE_CONTROLS],
    Passive_Cards[PASSIVE_DS_DPAD],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_BACKFLIP_SIDEFLIP],
    Active_Cards[ACTIVE_CARD_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_LONGJUMP],
    Active_Cards[ACTIVE_CARD_PUNCH],
    Active_Cards[ACTIVE_CARD_DIVE_KICK],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_NONE],
};

Card Starter_Bomb[12] = {
    Active_Cards[ACTIVE_CARD_THROW_BOMB],
    Active_Cards[ACTIVE_CARD_THROW_BOMB],
    Active_Cards[ACTIVE_CARD_GROUND_POUND_CROUCH],
    Active_Cards[ACTIVE_CARD_ROCKET_JUMP_DAMAGE],
    Active_Cards[ACTIVE_CARD_ROCKET_JUMP_DAMAGE],
    Active_Cards[ACTIVE_CARD_BULLET_BILL],
    Active_Cards[ACTIVE_CARD_CANNON_LAUNCH],
    Active_Cards[ACTIVE_CARD_WEAK_JUMP],
    Active_Cards[ACTIVE_CARD_WEAK_JUMP],
    Passive_Cards[PASSIVE_BOMB_RAIN],
    Passive_Cards[PASSIVE_BOMB_JACKET],
    Active_Cards[ACTIVE_CARD_NONE],
};

//this is 50 fucking cards...
Card Starter_Chaos[] = {
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_JUMP],
    Active_Cards[ACTIVE_CARD_SPECIAL_TRIPLE_JUMP],
    Active_Cards[ACTIVE_CARD_ROCKET_LAUNCH],
    Active_Cards[ACTIVE_CARD_WARP_FORWARD],
    Active_Cards[ACTIVE_CARD_BLJ],
    Active_Cards[ACTIVE_CARD_THROW_BOMB],
    Active_Cards[ACTIVE_CARD_SPAWN_TORNADO],
    Active_Cards[ACTIVE_CARD_CRAZY_BOX],
    Active_Cards[ACTIVE_CARD_SHELL_SPAWN],
    Active_Cards[ACTIVE_CARD_CANNON_LAUNCH],
    Active_Cards[ACTIVE_CARD_BACKWARDS_KNOCKBACK],
    Active_Cards[ACTIVE_CARD_TRIP],
    Active_Cards[ACTIVE_CARD_STUCK_IN_GROUND],
    Active_Cards[ACTIVE_CARD_LOSE_1_HEALTH],
    Active_Cards[ACTIVE_CARD_REAL_CARD],
    Active_Cards[ACTIVE_CARD_MYSTERY_CARD],
    Active_Cards[ACTIVE_CARD_ROCKET_JUMP_DAMAGE],
    Active_Cards[ACTIVE_CARD_RANDOM_TELEPORT],
    Active_Cards[ACTIVE_CARD_EXODIA_1],
    Active_Cards[ACTIVE_CARD_HEY_STINKY],
    Active_Cards[ACTIVE_CARD_LAVA_BOOST],
    Active_Cards[ACTIVE_CARD_CHUCKYA_FRIEND],
    Passive_Cards[PASSIVE_GREEN_DEMON],
    Passive_Cards[PASSIVE_HEALTH_DRAIN],
    Passive_Cards[PASSIVE_GOOMBA_ARMY],
    Passive_Cards[PASSIVE_BOMB_RAIN],
    Passive_Cards[PASSIVE_INVISIBLE],
    Passive_Cards[PASSIVE_XBOX],
    Passive_Cards[PASSIVE_REVERSE_CONTROLS],
    Passive_Cards[PASSIVE_RELEASIO],
    Passive_Cards[PASSIVE_DS_DPAD],
    Passive_Cards[PASSIVE_SQUISHED],
    Passive_Cards[PASSIVE_BRITTLE],
    Passive_Cards[PASSIVE_SINE_MOVESPEED],
    Passive_Cards[PASSIVE_DELICATE],
    Passive_Cards[PASSIVE_QUAKE_PRO],
    Passive_Cards[PASSIVE_WALKIES],
    Special_Cards[SPECIAL_1_HEALTH],
    Special_Cards[SPECIAL_UNO_SHUFFLE],
    Special_Cards[SPECIAL_TEXTBOX],
    Special_Cards[SPECIAL_URGH],
    Special_Cards[SPECIAL_URGH],
    Special_Cards[SPECIAL_BATTLE_BUS],
    Special_Cards[SPECIAL_MAD_PIANO],
    Special_Cards[SPECIAL_CRASH_SCREEN],
    Special_Cards[SPECIAL_ALT_INSTRUMENTS],
    Special_Cards[SPECIAL_SNOWMAN_FIRING_SQUAD],
    Special_Cards[SPECIAL_3_CHUCKYA],
    Special_Cards[SPECIAL_PITFALL],
    // Active_Cards[ACTIVE_CARD_NONE],
};

#include "include/text_strings.h"

/* Card Names */

u8 text_card_none[] = { 0xFF };

u8 text_card_active_jump[] = { TEXT_CARD_ACTIVE_JUMP };
u8 text_card_active_weak_jump[] = { TEXT_CARD_ACTIVE_WEAK_JUMP };
u8 text_card_active_triple_jump[] = { TEXT_CARD_ACTIVE_TRIPLE_JUMP };
u8 text_card_active_special_triple_jump[] = { TEXT_CARD_ACTIVE_SPECIAL_TRIPLE_JUMP };
u8 text_card_active_beta_jump[] = { TEXT_CARD_ACTIVE_BETA_JUMP };
u8 text_card_active_backflip_sideflip[] = { TEXT_CARD_ACTIVE_BACKFLIP_SIDEFLIP };
u8 text_card_active_punch[] = { TEXT_CARD_ACTIVE_PUNCH };
u8 text_card_active_dive_kick[] = { TEXT_CARD_ACTIVE_DIVE_KICK };
u8 text_card_active_air_jump[] = { TEXT_CARD_ACTIVE_AIR_JUMP };
u8 text_card_active_rocket_launch[] = { TEXT_CARD_ACTIVE_ROCKET_LAUNCH };
u8 text_card_active_galaxy_spin[] = { TEXT_CARD_ACTIVE_GALAXY_SPIN };
u8 text_card_active_warp_forward[] = { TEXT_CARD_ACTIVE_WARP_FORWARD };
u8 text_card_active_ground_pound_crouch[] = { TEXT_CARD_ACTIVE_GROUND_POUND_CROUCH };
u8 text_card_active_longjump[] = { TEXT_CARD_ACTIVE_LONGJUMP };
u8 text_card_active_totsugeki[] = { TEXT_CARD_ACTIVE_TOTSUGEKI };
u8 text_card_active_balloon[] = { TEXT_CARD_ACTIVE_BALLOON };
u8 text_card_active_blj[] = { TEXT_CARD_ACTIVE_BLJ };
u8 text_card_active_throw_bomb[] = { TEXT_CARD_ACTIVE_THROW_BOMB };
u8 text_card_active_spawn_tornado[] = { TEXT_CARD_ACTIVE_SPAWN_TORNADO };
u8 text_card_active_crazy_box[] = { TEXT_CARD_ACTIVE_CRAZY_BOX };
u8 text_card_active_shell_spawn[] = { TEXT_CARD_ACTIVE_SHELL_SPAWN };
u8 text_card_active_cannon_launch[] = { TEXT_CARD_ACTIVE_CANNON_LAUNCH };
u8 text_card_active_cloud_flower[] = { TEXT_CARD_ACTIVE_CLOUD_FLOWER };
u8 text_card_active_updraft_wind[] = { TEXT_CARD_ACTIVE_UPDRAFT_WIND };
u8 text_card_active_breakdance[] = { TEXT_CARD_ACTIVE_BREAKDANCE };
u8 text_card_active_shoulder_bash[] = { TEXT_CARD_ACTIVE_SHOULDER_BASH };
u8 text_card_active_backwards_knockback[] = { TEXT_CARD_ACTIVE_BACKWARDS_KNOCKBACK };
u8 text_card_active_trip[] = { TEXT_CARD_ACTIVE_TRIP };
u8 text_card_active_stuck_in_ground[] = { TEXT_CARD_ACTIVE_STUCK_IN_GROUND };
u8 text_card_active_health_refill[] = { TEXT_CARD_ACTIVE_HEALTH_REFILL };
u8 text_card_active_wing_cap[] = { TEXT_CARD_ACTIVE_WING_CAP };
u8 text_card_active_lose_1_health[] = { TEXT_CARD_ACTIVE_LOSE_1_HEALTH };
u8 text_card_active_real_card[] = { TEXT_CARD_ACTIVE_REAL_CARD };
u8 text_card_active_mystery_card[] = { TEXT_CARD_ACTIVE_MYSTERY_CARD };
u8 text_card_active_spheal[] = { TEXT_CARD_ACTIVE_SPHEAL };
u8 text_card_active_charizard[] = { TEXT_CARD_ACTIVE_CHARIZARD };
u8 text_card_active_amoonguss[] = { TEXT_CARD_ACTIVE_AMOONGUSS };
u8 text_card_active_rocket_jump_damage[] = { TEXT_CARD_ACTIVE_ROCKET_JUMP_DAMAGE };
u8 text_card_active_random_teleport[] = { TEXT_CARD_ACTIVE_RANDOM_TELEPORT };
u8 text_card_active_10_coins[] = { TEXT_CARD_ACTIVE_10_COINS };
u8 text_card_active_l_levitate[] = { TEXT_CARD_ACTIVE_L_LEVITATE };
u8 text_card_active_exodia_1[] = { TEXT_CARD_ACTIVE_EXODIA_1 };
u8 text_card_active_exodia_2[] = { TEXT_CARD_ACTIVE_EXODIA_2 };
u8 text_card_active_exodia_3[] = { TEXT_CARD_ACTIVE_EXODIA_3 };
u8 text_card_active_exodia_4[] = { TEXT_CARD_ACTIVE_EXODIA_4 };
u8 text_card_active_spawn_arrow_lift[] = { TEXT_CARD_ACTIVE_SPAWN_ARROW_LIFT };
u8 text_card_active_hey_stinky[] = { TEXT_CARD_ACTIVE_HEY_STINKY };
u8 text_card_active_forward_rollout[] = { TEXT_CARD_ACTIVE_FORWARD_ROLLOUT };
u8 text_card_active_restore_durability[] = { TEXT_CARD_ACTIVE_RESTORE_DURABILITY };
u8 text_card_active_launch_toward_star[] = { TEXT_CARD_ACTIVE_LAUNCH_TOWARD_STAR };
u8 text_card_active_all_3_caps[] = { TEXT_CARD_ACTIVE_ALL_3_CAPS };
u8 text_card_active_peach_hover[] = { TEXT_CARD_ACTIVE_PEACH_HOVER };
u8 text_card_active_lava_boost[] = { TEXT_CARD_ACTIVE_LAVA_BOOST };
u8 text_card_active_chuckya_friend[] = { TEXT_CARD_ACTIVE_CHUCKYA_FRIEND };
u8 text_card_active_magic_mirror[] = { TEXT_CARD_ACTIVE_MAGIC_MIRROR };
u8 text_card_active_throw_fireball[] = { TEXT_CARD_ACTIVE_THROW_FIREBALL };
u8 text_card_active_superjump[] = { TEXT_CARD_ACTIVE_SUPERJUMP };
u8 text_card_active_button_lock[] = { TEXT_CARD_ACTIVE_BUTTON_LOCK };
u8 text_card_active_metal_cap[] = { TEXT_CARD_ACTIVE_METAL_CAP };
u8 text_card_active_vanish_cap[] = { TEXT_CARD_ACTIVE_VANISH_CAP };
u8 text_card_active_yoshi_tongue[] = { TEXT_CARD_ACTIVE_YOSHI_TONGUE };
u8 text_card_active_SMW_spin_jump[] = { TEXT_CARD_ACTIVE_SMW_SPIN_JUMP };
u8 text_card_active_flutter[] = { TEXT_CARD_ACTIVE_FLUTTER };
u8 text_card_active_bullet_bill[] = { TEXT_CARD_ACTIVE_BULLET_BILL };


u8 text_card_passive_wallkick[] = { TEXT_CARD_PASSIVE_WALLKICK };
u8 text_card_passive_green_demon[] = { TEXT_CARD_PASSIVE_GREEN_DEMON };
u8 text_card_passive_coin_magnet[] = { TEXT_CARD_PASSIVE_COIN_MAGNET };
u8 text_card_passive_star_magnet[] = { TEXT_CARD_PASSIVE_STAR_MAGNET };
u8 text_card_passive_health_drain[] = { TEXT_CARD_PASSIVE_HEALTH_DRAIN };
u8 text_card_passive_health_regen[] = { TEXT_CARD_PASSIVE_HEALTH_REGEN };
u8 text_card_passive_speed_up[] = { TEXT_CARD_PASSIVE_SPEED_UP };
u8 text_card_passive_luigi_physics[] = { TEXT_CARD_PASSIVE_LUIGI_PHYSICS };
u8 text_card_passive_goomba_army[] = { TEXT_CARD_PASSIVE_GOOMBA_ARMY };
u8 text_card_passive_bomb_rain[] = { TEXT_CARD_PASSIVE_BOMB_RAIN };
u8 text_card_passive_maker_spam[] = { TEXT_CARD_PASSIVE_MAKER_SPAM };
u8 text_card_passive_high_gravity[] = { TEXT_CARD_PASSIVE_HIGH_GRAVITY };
u8 text_card_passive_low_gravity[] = { TEXT_CARD_PASSIVE_LOW_GRAVITY };
u8 text_card_passive_speed_down[] = { TEXT_CARD_PASSIVE_SPEED_DOWN };
u8 text_card_passive_invisible[] = { TEXT_CARD_PASSIVE_INVISIBLE };
u8 text_card_passive_rng_manip[] = { TEXT_CARD_PASSIVE_RNG_MANIP };
u8 text_card_passive_xbox[] = { TEXT_CARD_PASSIVE_XBOX };
u8 text_card_passive_buttery[] = { TEXT_CARD_PASSIVE_BUTTERY };
u8 text_card_passive_reverse_controls[] = { TEXT_CARD_PASSIVE_REVERSE_CONTROLS };
u8 text_card_passive_releasio[] = { TEXT_CARD_PASSIVE_RELEASIO };
u8 text_card_passive_twirl[] = { TEXT_CARD_PASSIVE_TWIRL };
u8 text_card_passive_ds_dpad[] = { TEXT_CARD_PASSIVE_DS_DPAD };
u8 text_card_passive_squished[] = { TEXT_CARD_PASSIVE_SQUISHED };
u8 text_card_passive_2x_coins[] = { TEXT_CARD_PASSIVE_2X_COINS };
u8 text_card_passive_blurry_framebufer[] = { TEXT_CARD_PASSIVE_BLURRY_FRAMEBUFER };
u8 text_card_passive_sine_movespeed[] = { TEXT_CARD_PASSIVE_SINE_MOVESPEED };
u8 text_card_passive_black_bars[] = { TEXT_CARD_PASSIVE_BLACK_BARS };
u8 text_card_passive_quake_pro[] = { TEXT_CARD_PASSIVE_QUAKE_PRO };
u8 text_card_passive_glue_man[] = { TEXT_CARD_PASSIVE_GLUE_MAN };
u8 text_card_passive_hover_boots[] = { TEXT_CARD_PASSIVE_HOVER_BOOTS };
u8 text_card_passive_no_fall_damage[] = { TEXT_CARD_PASSIVE_NO_FALL_DAMAGE };
u8 text_card_passive_walkies[] = { TEXT_CARD_PASSIVE_WALKIES };
u8 text_card_passive_advertising[] = { TEXT_CARD_PASSIVE_ADVERTISING };
u8 text_card_passive_show_hitboxes[] = { TEXT_CARD_PASSIVE_SHOW_HITBOXES };
u8 text_card_passive_exodia_5[] = { TEXT_CARD_PASSIVE_EXODIA_5 };
u8 text_card_passive_hatless[] = { TEXT_CARD_PASSIVE_HATLESS };
u8 text_card_passive_brittle[] = { TEXT_CARD_PASSIVE_BRITTLE };
u8 text_card_passive_delicate[] = { TEXT_CARD_PASSIVE_DELICATE };
u8 text_card_passive_sonic_rings[] = { TEXT_CARD_PASSIVE_SONIC_RINGS };
u8 text_card_passive_portrait_mode[] = { TEXT_CARD_PASSIVE_PORTRAIT_MODE };
u8 text_card_passive_mirror_mode[] = { TEXT_CARD_PASSIVE_MIRROR_MODE };
u8 text_card_passive_dizzy[] = { TEXT_CARD_PASSIVE_DIZZY };
u8 text_card_passive_yoshi_shoes[] = { TEXT_CARD_PASSIVE_YOSHI_SHOES };
u8 text_card_passive_bomb_jacket[] = {TEXT_CARD_PASSIVE_BOMB_JACKET};
u8 text_card_passive_no_heal[] = { TEXT_CARD_PASSIVE_NO_HEAL };


u8 text_card_special_1_health[] = { TEXT_CARD_SPECIAL_1_HEALTH };
u8 text_card_special_uno_shuffle[] = { TEXT_CARD_SPECIAL_UNO_SHUFFLE };
u8 text_card_special_repair_all_cards[] = { TEXT_CARD_SPECIAL_REPAIR_ALL_CARDS };
u8 text_card_special_textbox[] = { TEXT_CARD_SPECIAL_TEXTBOX };
u8 text_card_special_wheel_spin[] = { TEXT_CARD_SPECIAL_WHEEL_SPIN };
u8 text_card_special_urgh[] = { TEXT_CARD_SPECIAL_URGH };
u8 text_card_special_trivia[] = { TEXT_CARD_SPECIAL_TRIVIA };
u8 text_card_special_battle_bus[] = { TEXT_CARD_SPECIAL_BATTLE_BUS };
u8 text_card_special_mad_piano[] = { TEXT_CARD_SPECIAL_MAD_PIANO };
u8 text_card_special_foxy_jumpscare[] = { TEXT_CARD_SPECIAL_FOXY_JUMPSCARE };
u8 text_card_special_crash_screen[] = { TEXT_CARD_SPECIAL_CRASH_SCREEN };
u8 text_card_special_alt_instruments[] = { TEXT_CARD_SPECIAL_ALT_INSTRUMENTS };
u8 text_card_special_pizza_time[] = { TEXT_CARD_SPECIAL_PIZZA_TIME };
u8 text_card_special_snowman_firing_squad[] = { TEXT_CARD_SPECIAL_SNOWMAN_FIRING_SQUAD };
u8 text_card_special_3_chuckya[] = { TEXT_CARD_SPECIAL_3_CHUCKYA };
u8 text_card_special_pitfall[] = { TEXT_CARD_SPECIAL_PITFALL };


u8 *active_card_name_table[] = {
    &text_card_none,
    &text_card_active_jump,
    &text_card_active_weak_jump,
    &text_card_active_triple_jump,
    &text_card_active_special_triple_jump,
    &text_card_active_beta_jump,
    &text_card_active_backflip_sideflip,
    &text_card_active_punch,
    &text_card_active_dive_kick,
    &text_card_active_air_jump,
    &text_card_active_rocket_launch,
    &text_card_active_galaxy_spin,
    &text_card_active_warp_forward,
    &text_card_active_ground_pound_crouch,
    &text_card_active_longjump,
    &text_card_active_totsugeki,
    &text_card_active_balloon,
    &text_card_active_blj,
    &text_card_active_throw_bomb,
    &text_card_active_spawn_tornado,
    &text_card_active_crazy_box,
    &text_card_active_shell_spawn,
    &text_card_active_cannon_launch,
    &text_card_active_cloud_flower,
    &text_card_active_updraft_wind,
    &text_card_active_breakdance,
    &text_card_active_shoulder_bash,
    &text_card_active_backwards_knockback,
    &text_card_active_trip,
    &text_card_active_stuck_in_ground,
    &text_card_active_health_refill,
    &text_card_active_wing_cap,
    &text_card_active_lose_1_health,
    &text_card_active_real_card,
    &text_card_active_mystery_card,
    &text_card_active_spheal,
    &text_card_active_charizard,
    &text_card_active_amoonguss,
    &text_card_active_rocket_jump_damage,
    &text_card_active_random_teleport,
    &text_card_active_10_coins,
    &text_card_active_l_levitate,
    &text_card_active_exodia_1,
    &text_card_active_exodia_2,
    &text_card_active_exodia_3,
    &text_card_active_exodia_4,
    &text_card_active_spawn_arrow_lift,
    &text_card_active_hey_stinky,
    &text_card_active_forward_rollout,
    &text_card_active_restore_durability,
    &text_card_active_launch_toward_star,
    &text_card_active_all_3_caps,
    &text_card_active_peach_hover,
    &text_card_active_lava_boost,
    &text_card_active_chuckya_friend,
    &text_card_active_magic_mirror,
    &text_card_active_throw_fireball,
    &text_card_active_superjump,
    &text_card_active_button_lock,
    &text_card_active_metal_cap,
    &text_card_active_vanish_cap,
    &text_card_active_yoshi_tongue,
    &text_card_active_SMW_spin_jump,
    &text_card_active_flutter,
    &text_card_active_bullet_bill,
};

u8 *passive_card_name_table[] = {
    &text_card_none,
    &text_card_passive_wallkick,
    &text_card_passive_green_demon,
    &text_card_passive_coin_magnet,
    &text_card_passive_star_magnet,
    &text_card_passive_health_drain,
    &text_card_passive_health_regen,
    &text_card_passive_speed_up,
    &text_card_passive_luigi_physics,
    &text_card_passive_goomba_army,
    &text_card_passive_bomb_rain,
    &text_card_passive_maker_spam,
    &text_card_passive_high_gravity,
    &text_card_passive_low_gravity,
    &text_card_passive_speed_down,
    &text_card_passive_invisible,
    &text_card_passive_rng_manip,
    &text_card_passive_xbox,
    &text_card_passive_buttery,
    &text_card_passive_reverse_controls,
    &text_card_passive_releasio,
    &text_card_passive_ds_dpad,
    &text_card_passive_squished,
    &text_card_passive_2x_coins,
    &text_card_passive_blurry_framebufer,
    &text_card_passive_sine_movespeed,
    &text_card_passive_black_bars,
    &text_card_passive_quake_pro,
    &text_card_passive_glue_man,
    &text_card_passive_hover_boots,
    &text_card_passive_no_fall_damage,
    &text_card_passive_walkies,
    &text_card_passive_advertising,
    &text_card_passive_show_hitboxes,
    &text_card_passive_exodia_5,
    &text_card_passive_hatless,
    &text_card_passive_brittle,
    &text_card_passive_delicate,
    &text_card_passive_sonic_rings,
    &text_card_passive_portrait_mode,
    &text_card_passive_mirror_mode,
    &text_card_passive_dizzy,
    &text_card_passive_yoshi_shoes,
    &text_card_passive_bomb_jacket,
    &text_card_passive_no_heal,
};

u8 *special_card_name_table[] = {
    &text_card_none,
    &text_card_special_1_health,
    &text_card_special_uno_shuffle,
    &text_card_special_repair_all_cards,
    &text_card_special_textbox,
    &text_card_special_wheel_spin,
    &text_card_special_urgh,
    &text_card_special_trivia,
    &text_card_special_battle_bus,
    &text_card_special_mad_piano,
    &text_card_special_crash_screen,
    &text_card_special_alt_instruments,
    &text_card_special_pizza_time,
    &text_card_special_snowman_firing_squad,
    &text_card_special_3_chuckya,
    &text_card_special_pitfall,
};


/* Card Descriptions */

u8 text_card_desc_none[] = {TEXT_CARD_DESC_NONE};

u8 text_card_desc_active_jump[] = { TEXT_CARD_DESC_ACTIVE_JUMP };
u8 text_card_desc_active_weak_jump[] = { TEXT_CARD_DESC_ACTIVE_WEAK_JUMP };
u8 text_card_desc_active_triple_jump[] = { TEXT_CARD_DESC_ACTIVE_TRIPLE_JUMP };
u8 text_card_desc_active_special_triple_jump[] = { TEXT_CARD_DESC_ACTIVE_SPECIAL_TRIPLE_JUMP };
u8 text_card_desc_active_beta_jump[] = { TEXT_CARD_DESC_ACTIVE_BETA_JUMP };
u8 text_card_desc_active_backflip_sideflip[] = { TEXT_CARD_DESC_ACTIVE_BACKFLIP_SIDEFLIP };
u8 text_card_desc_active_punch[] = { TEXT_CARD_DESC_ACTIVE_PUNCH };
u8 text_card_desc_active_dive_kick[] = { TEXT_CARD_DESC_ACTIVE_DIVE_KICK };
u8 text_card_desc_active_air_jump[] = { TEXT_CARD_DESC_ACTIVE_AIR_JUMP };
u8 text_card_desc_active_rocket_launch[] = { TEXT_CARD_DESC_ACTIVE_ROCKET_LAUNCH };
u8 text_card_desc_active_galaxy_spin[] = { TEXT_CARD_DESC_ACTIVE_GALAXY_SPIN };
u8 text_card_desc_active_warp_forward[] = { TEXT_CARD_DESC_ACTIVE_WARP_FORWARD };
u8 text_card_desc_active_ground_pound_crouch[] = { TEXT_CARD_DESC_ACTIVE_GROUND_POUND_CROUCH };
u8 text_card_desc_active_longjump[] = { TEXT_CARD_DESC_ACTIVE_LONGJUMP };
u8 text_card_desc_active_totsugeki[] = { TEXT_CARD_DESC_ACTIVE_TOTSUGEKI };
u8 text_card_desc_active_balloon[] = { TEXT_CARD_DESC_ACTIVE_BALLOON };
u8 text_card_desc_active_blj[] = { TEXT_CARD_DESC_ACTIVE_BLJ };
u8 text_card_desc_active_throw_bomb[] = { TEXT_CARD_DESC_ACTIVE_THROW_BOMB };
u8 text_card_desc_active_spawn_tornado[] = { TEXT_CARD_DESC_ACTIVE_SPAWN_TORNADO };
u8 text_card_desc_active_crazy_box[] = { TEXT_CARD_DESC_ACTIVE_CRAZY_BOX };
u8 text_card_desc_active_shell_spawn[] = { TEXT_CARD_DESC_ACTIVE_SHELL_SPAWN };
u8 text_card_desc_active_cannon_launch[] = { TEXT_CARD_DESC_ACTIVE_CANNON_LAUNCH };
u8 text_card_desc_active_cloud_flower[] = { TEXT_CARD_DESC_ACTIVE_CLOUD_FLOWER };
u8 text_card_desc_active_updraft_wind[] = { TEXT_CARD_DESC_ACTIVE_UPDRAFT_WIND };
u8 text_card_desc_active_breakdance[] = { TEXT_CARD_DESC_ACTIVE_BREAKDANCE };
u8 text_card_desc_active_shoulder_bash[] = { TEXT_CARD_DESC_ACTIVE_SHOULDER_BASH };
u8 text_card_desc_active_backwards_knockback[] = { TEXT_CARD_DESC_ACTIVE_BACKWARDS_KNOCKBACK };
u8 text_card_desc_active_trip[] = { TEXT_CARD_DESC_ACTIVE_TRIP };
u8 text_card_desc_active_stuck_in_ground[] = { TEXT_CARD_DESC_ACTIVE_STUCK_IN_GROUND };
u8 text_card_desc_active_health_refill[] = { TEXT_CARD_DESC_ACTIVE_HEALTH_REFILL };
u8 text_card_desc_active_wing_cap[] = { TEXT_CARD_DESC_ACTIVE_WING_CAP };
u8 text_card_desc_active_lose_1_health[] = { TEXT_CARD_DESC_ACTIVE_LOSE_1_HEALTH };
u8 text_card_desc_active_real_card[] = { TEXT_CARD_DESC_ACTIVE_REAL_CARD };
u8 text_card_desc_active_mystery_card[] = { TEXT_CARD_DESC_ACTIVE_MYSTERY_CARD };
u8 text_card_desc_active_spheal[] = { TEXT_CARD_DESC_ACTIVE_SPHEAL };
u8 text_card_desc_active_charizard[] = { TEXT_CARD_DESC_ACTIVE_CHARIZARD };
u8 text_card_desc_active_amoonguss[] = { TEXT_CARD_DESC_ACTIVE_AMOONGUSS };
u8 text_card_desc_active_rocket_jump_damage[] = { TEXT_CARD_DESC_ACTIVE_ROCKET_JUMP_DAMAGE };
u8 text_card_desc_active_random_teleport[] = { TEXT_CARD_DESC_ACTIVE_RANDOM_TELEPORT };
u8 text_card_desc_active_10_coins[] = { TEXT_CARD_DESC_ACTIVE_10_COINS };
u8 text_card_desc_active_l_levitate[] = { TEXT_CARD_DESC_ACTIVE_L_LEVITATE };
u8 text_card_desc_active_exodia[] = { TEXT_CARD_DESC_ACTIVE_EXODIA };
u8 text_card_desc_active_spawn_arrow_lift[] = { TEXT_CARD_DESC_ACTIVE_SPAWN_ARROW_LIFT };
u8 text_card_desc_active_hey_stinky[] = { TEXT_CARD_DESC_ACTIVE_HEY_STINKY };
u8 text_card_desc_active_forward_rollout[] = { TEXT_CARD_DESC_ACTIVE_FORWARD_ROLLOUT };
u8 text_card_desc_active_restore_durability[] = { TEXT_CARD_DESC_ACTIVE_RESTORE_DURABILITY };
u8 text_card_desc_active_launch_toward_star[] = { TEXT_CARD_DESC_ACTIVE_LAUNCH_TOWARD_STAR };
u8 text_card_desc_active_all_3_caps[] = { TEXT_CARD_DESC_ACTIVE_ALL_3_CAPS };
u8 text_card_desc_active_peach_hover[] = { TEXT_CARD_DESC_ACTIVE_PEACH_HOVER };
u8 text_card_desc_active_lava_boost[] = { TEXT_CARD_DESC_ACTIVE_LAVA_BOOST };
u8 text_card_desc_active_chuckya_friend[] = { TEXT_CARD_DESC_ACTIVE_CHUCKYA_FRIEND };
u8 text_card_desc_active_magic_mirror[] = { TEXT_CARD_DESC_ACTIVE_MAGIC_MIRROR };
u8 text_card_desc_active_throw_fireball[] = { TEXT_CARD_DESC_ACTIVE_THROW_FIREBALL };
u8 text_card_desc_active_superjump[] = { TEXT_CARD_DESC_ACTIVE_SUPERJUMP };
u8 text_card_desc_active_button_lock[] = { TEXT_CARD_DESC_ACTIVE_BUTTON_LOCK };
u8 text_card_desc_active_metal_cap[] = { TEXT_CARD_DESC_ACTIVE_METAL_CAP };
u8 text_card_desc_active_vanish_cap[] = { TEXT_CARD_DESC_ACTIVE_VANISH_CAP };
u8 text_card_desc_active_yoshi_tongue[] = { TEXT_CARD_DESC_ACTIVE_YOSHI_TONGUE };
u8 text_card_desc_active_SMW_spin_jump[] = { TEXT_CARD_DESC_ACTIVE_SMW_SPIN_JUMP };
u8 text_card_desc_active_flutter[] = { TEXT_CARD_DESC_ACTIVE_FLUTTER };
u8 text_card_desc_active_bullet_bill[] = { TEXT_CARD_DESC_ACTIVE_BULLET_BILL };


u8 text_card_desc_passive_wallkick[] = { TEXT_CARD_DESC_PASSIVE_WALLKICK };
u8 text_card_desc_passive_green_demon[] = { TEXT_CARD_DESC_PASSIVE_GREEN_DEMON };
u8 text_card_desc_passive_coin_magnet[] = { TEXT_CARD_DESC_PASSIVE_COIN_MAGNET };
u8 text_card_desc_passive_star_magnet[] = { TEXT_CARD_DESC_PASSIVE_STAR_MAGNET };
u8 text_card_desc_passive_health_drain[] = { TEXT_CARD_DESC_PASSIVE_HEALTH_DRAIN };
u8 text_card_desc_passive_health_regen[] = { TEXT_CARD_DESC_PASSIVE_HEALTH_REGEN };
u8 text_card_desc_passive_speed_up[] = { TEXT_CARD_DESC_PASSIVE_SPEED_UP };
u8 text_card_desc_passive_luigi_physics[] = { TEXT_CARD_DESC_PASSIVE_LUIGI_PHYSICS };
u8 text_card_desc_passive_goomba_army[] = { TEXT_CARD_DESC_PASSIVE_GOOMBA_ARMY };
u8 text_card_desc_passive_bomb_rain[] = { TEXT_CARD_DESC_PASSIVE_BOMB_RAIN };
u8 text_card_desc_passive_maker_spam[] = { TEXT_CARD_DESC_PASSIVE_MAKER_SPAM };
u8 text_card_desc_passive_high_gravity[] = { TEXT_CARD_DESC_PASSIVE_HIGH_GRAVITY };
u8 text_card_desc_passive_low_gravity[] = { TEXT_CARD_DESC_PASSIVE_LOW_GRAVITY };
u8 text_card_desc_passive_speed_down[] = { TEXT_CARD_DESC_PASSIVE_SPEED_DOWN };
u8 text_card_desc_passive_invisible[] = { TEXT_CARD_DESC_PASSIVE_INVISIBLE };
u8 text_card_desc_passive_rng_manip[] = { TEXT_CARD_DESC_PASSIVE_RNG_MANIP };
u8 text_card_desc_passive_xbox[] = { TEXT_CARD_DESC_PASSIVE_XBOX };
u8 text_card_desc_passive_buttery[] = { TEXT_CARD_DESC_PASSIVE_BUTTERY };
u8 text_card_desc_passive_reverse_controls[] = { TEXT_CARD_DESC_PASSIVE_REVERSE_CONTROLS };
u8 text_card_desc_passive_releasio[] = { TEXT_CARD_DESC_PASSIVE_RELEASIO };
u8 text_card_desc_passive_twirl[] = { TEXT_CARD_DESC_PASSIVE_TWIRL };
u8 text_card_desc_passive_ds_dpad[] = { TEXT_CARD_DESC_PASSIVE_DS_DPAD };
u8 text_card_desc_passive_squished[] = { TEXT_CARD_DESC_PASSIVE_SQUISHED };
u8 text_card_desc_passive_2x_coins[] = { TEXT_CARD_DESC_PASSIVE_2X_COINS };
u8 text_card_desc_passive_blurry_framebufer[] = { TEXT_CARD_DESC_PASSIVE_BLURRY_FRAMEBUFER };
u8 text_card_desc_passive_sine_movespeed[] = { TEXT_CARD_DESC_PASSIVE_SINE_MOVESPEED };
u8 text_card_desc_passive_black_bars[] = { TEXT_CARD_DESC_PASSIVE_BLACK_BARS };
u8 text_card_desc_passive_quake_pro[] = { TEXT_CARD_DESC_PASSIVE_QUAKE_PRO };
u8 text_card_desc_passive_glue_man[] = { TEXT_CARD_DESC_PASSIVE_GLUE_MAN };
u8 text_card_desc_passive_hover_boots[] = { TEXT_CARD_DESC_PASSIVE_HOVER_BOOTS };
u8 text_card_desc_passive_no_fall_damage[] = { TEXT_CARD_DESC_PASSIVE_NO_FALL_DAMAGE };
u8 text_card_desc_passive_walkies[] = { TEXT_CARD_DESC_PASSIVE_WALKIES };
u8 text_card_desc_passive_advertising[] = { TEXT_CARD_DESC_PASSIVE_ADVERTISING };
u8 text_card_desc_passive_show_hitboxes[] = { TEXT_CARD_DESC_PASSIVE_SHOW_HITBOXES };
u8 text_card_desc_passive_hatless[] = { TEXT_CARD_DESC_PASSIVE_HATLESS };
u8 text_card_desc_passive_brittle[] = { TEXT_CARD_DESC_PASSIVE_BRITTLE };
u8 text_card_desc_passive_delicate[] = { TEXT_CARD_DESC_PASSIVE_DELICATE };
u8 text_card_desc_passive_sonic_rings[] = { TEXT_CARD_DESC_PASSIVE_SONIC_RINGS };
u8 text_card_desc_passive_portrait_mode[] = { TEXT_CARD_DESC_PASSIVE_PORTRAIT_MODE };
u8 text_card_desc_passive_mirror_mode[] = { TEXT_CARD_DESC_PASSIVE_MIRROR_MODE };
u8 text_card_desc_passive_dizzy[] = { TEXT_CARD_DESC_PASSIVE_DIZZY };
u8 text_card_desc_passive_yoshi_shoes[] = { TEXT_CARD_DESC_PASSIVE_YOSHI_SHOES };
u8 text_card_desc_passive_bomb_jacket[] = { TEXT_CARD_DESC_PASSIVE_BOMB_JACKET};
u8 text_card_desc_passive_no_heal[] = { TEXT_CARD_DESC_PASSIVE_NO_HEAL };


u8 text_card_desc_special_1_health[] = { TEXT_CARD_DESC_SPECIAL_1_HEALTH };
u8 text_card_desc_special_uno_shuffle[] = { TEXT_CARD_DESC_SPECIAL_UNO_SHUFFLE };
u8 text_card_desc_special_repair_all_cards[] = { TEXT_CARD_DESC_SPECIAL_REPAIR_ALL_CARDS };
u8 text_card_desc_special_textbox[] = { TEXT_CARD_DESC_SPECIAL_TEXTBOX };
u8 text_card_desc_special_wheel_spin[] = { TEXT_CARD_DESC_SPECIAL_WHEEL_SPIN };
u8 text_card_desc_special_urgh[] = { TEXT_CARD_DESC_SPECIAL_URGH };
u8 text_card_desc_special_trivia[] = { TEXT_CARD_DESC_SPECIAL_TRIVIA };
u8 text_card_desc_special_battle_bus[] = { TEXT_CARD_DESC_SPECIAL_BATTLE_BUS };
u8 text_card_desc_special_mad_piano[] = { TEXT_CARD_DESC_SPECIAL_MAD_PIANO };
u8 text_card_desc_special_foxy_jumpscare[] = { TEXT_CARD_DESC_SPECIAL_FOXY_JUMPSCARE };
u8 text_card_desc_special_crash_screen[] = { TEXT_CARD_DESC_SPECIAL_CRASH_SCREEN };
u8 text_card_desc_special_alt_instruments[] = { TEXT_CARD_DESC_SPECIAL_ALT_INSTRUMENTS };
u8 text_card_desc_special_pizza_time[] = { TEXT_CARD_DESC_SPECIAL_PIZZA_TIME };
u8 text_card_desc_special_snowman_firing_squad[] = { TEXT_CARD_DESC_SPECIAL_SNOWMAN_FIRING_SQUAD };
u8 text_card_desc_special_3_chuckya[] = { TEXT_CARD_DESC_SPECIAL_3_CHUCKYA };
u8 text_card_desc_special_pitfall[] = { TEXT_CARD_DESC_SPECIAL_PITFALL };


u8 *active_card_desc_table[] = {
    &text_card_desc_none,
    &text_card_desc_active_jump,
    &text_card_desc_active_weak_jump,
    &text_card_desc_active_triple_jump,
    &text_card_desc_active_special_triple_jump,
    &text_card_desc_active_beta_jump,
    &text_card_desc_active_backflip_sideflip,
    &text_card_desc_active_punch,
    &text_card_desc_active_dive_kick,
    &text_card_desc_active_air_jump,
    &text_card_desc_active_rocket_launch,
    &text_card_desc_active_galaxy_spin,
    &text_card_desc_active_warp_forward,
    &text_card_desc_active_ground_pound_crouch,
    &text_card_desc_active_longjump,
    &text_card_desc_active_totsugeki,
    &text_card_desc_active_balloon,
    &text_card_desc_active_blj,
    &text_card_desc_active_throw_bomb,
    &text_card_desc_active_spawn_tornado,
    &text_card_desc_active_crazy_box,
    &text_card_desc_active_shell_spawn,
    &text_card_desc_active_cannon_launch,
    &text_card_desc_active_cloud_flower,
    &text_card_desc_active_updraft_wind,
    &text_card_desc_active_breakdance,
    &text_card_desc_active_shoulder_bash,
    &text_card_desc_active_backwards_knockback,
    &text_card_desc_active_trip,
    &text_card_desc_active_stuck_in_ground,
    &text_card_desc_active_health_refill,
    &text_card_desc_active_wing_cap,
    &text_card_desc_active_lose_1_health,
    &text_card_desc_active_real_card,
    &text_card_desc_active_mystery_card,
    &text_card_desc_active_spheal,
    &text_card_desc_active_charizard,
    &text_card_desc_active_amoonguss,
    &text_card_desc_active_rocket_jump_damage,
    &text_card_desc_active_random_teleport,
    &text_card_desc_active_10_coins,
    &text_card_desc_active_l_levitate,
    &text_card_desc_active_exodia,
    &text_card_desc_active_exodia,
    &text_card_desc_active_exodia,
    &text_card_desc_active_exodia,
    &text_card_desc_active_spawn_arrow_lift,
    &text_card_desc_active_hey_stinky,
    &text_card_desc_active_forward_rollout,
    &text_card_desc_active_restore_durability,
    &text_card_desc_active_launch_toward_star,
    &text_card_desc_active_all_3_caps,
    &text_card_desc_active_peach_hover,
    &text_card_desc_active_lava_boost,
    &text_card_desc_active_chuckya_friend,
    &text_card_desc_active_magic_mirror,
    &text_card_desc_active_throw_fireball,
    &text_card_desc_active_superjump,
    &text_card_desc_active_button_lock,
    &text_card_desc_active_metal_cap,
    &text_card_desc_active_vanish_cap,
    &text_card_desc_active_yoshi_tongue,
    &text_card_desc_active_SMW_spin_jump,
    &text_card_desc_active_flutter,
    &text_card_desc_active_bullet_bill,
};

u8 *passive_card_desc_table[] = {
    &text_card_none,
    &text_card_desc_passive_wallkick,
    &text_card_desc_passive_green_demon,
    &text_card_desc_passive_coin_magnet,
    &text_card_desc_passive_star_magnet,
    &text_card_desc_passive_health_drain,
    &text_card_desc_passive_health_regen,
    &text_card_desc_passive_speed_up,
    &text_card_desc_passive_luigi_physics,
    &text_card_desc_passive_goomba_army,
    &text_card_desc_passive_bomb_rain,
    &text_card_desc_passive_maker_spam,
    &text_card_desc_passive_high_gravity,
    &text_card_desc_passive_low_gravity,
    &text_card_desc_passive_speed_down,
    &text_card_desc_passive_invisible,
    &text_card_desc_passive_rng_manip,
    &text_card_desc_passive_xbox,
    &text_card_desc_passive_buttery,
    &text_card_desc_passive_reverse_controls,
    &text_card_desc_passive_releasio,
    &text_card_desc_passive_ds_dpad,
    &text_card_desc_passive_squished,
    &text_card_desc_passive_2x_coins,
    &text_card_desc_passive_blurry_framebufer,
    &text_card_desc_passive_sine_movespeed,
    &text_card_desc_passive_black_bars,
    &text_card_desc_passive_quake_pro,
    &text_card_desc_passive_glue_man,
    &text_card_desc_passive_hover_boots,
    &text_card_desc_passive_no_fall_damage,
    &text_card_desc_passive_walkies,
    &text_card_desc_passive_advertising,
    &text_card_desc_passive_show_hitboxes,
    &text_card_desc_active_exodia,
    &text_card_desc_passive_hatless,
    &text_card_desc_passive_brittle,
    &text_card_desc_passive_delicate,
    &text_card_desc_passive_sonic_rings,
    &text_card_desc_passive_portrait_mode,
    &text_card_desc_passive_mirror_mode,
    &text_card_desc_passive_dizzy,
    &text_card_desc_passive_yoshi_shoes,
    &text_card_desc_passive_bomb_jacket,
    &text_card_desc_passive_no_heal,
};

u8 *special_card_desc_table[] = {
    &text_card_none,
    &text_card_desc_special_1_health,
    &text_card_desc_special_uno_shuffle,
    &text_card_desc_special_repair_all_cards,
    &text_card_desc_special_textbox,
    &text_card_desc_special_wheel_spin,
    &text_card_desc_special_urgh,
    &text_card_desc_special_trivia,
    &text_card_desc_special_battle_bus,
    &text_card_desc_special_mad_piano,
    &text_card_desc_special_crash_screen,
    &text_card_desc_special_alt_instruments,
    &text_card_desc_special_pizza_time,
    &text_card_desc_special_snowman_firing_squad,
    &text_card_desc_special_3_chuckya,
    &text_card_desc_special_pitfall,
};



/* Deck Names */

u8 text_deck_name_mario[] = {TEXT_HUD_DECK_MARIO};
u8 text_deck_name_luigi[] = {TEXT_HUD_DECK_LUIGI};
u8 text_deck_name_toad[] = {TEXT_HUD_DECK_TOAD};
u8 text_deck_name_peach[] = {TEXT_HUD_DECK_PEACH};
u8 text_deck_name_yoshi[] = {TEXT_HUD_DECK_YOSHI};
u8 text_deck_name_sonic[] = {TEXT_HUD_DECK_SONIC};
u8 text_deck_name_baby[] = {TEXT_HUD_DECK_BABY};
u8 text_deck_name_fallout[] = {TEXT_HUD_DECK_FALLOUT};
u8 text_deck_name_pizza[] = {TEXT_HUD_DECK_PIZZA};
u8 text_deck_name_may[] = {TEXT_HUD_DECK_MAY};
u8 text_deck_name_skeleton[] = {TEXT_HUD_DECK_SKELETON};
u8 text_deck_name_abc[] = {TEXT_HUD_DECK_ABC};
u8 text_deck_name_demon[] = {TEXT_HUD_DECK_DEMON};
u8 text_deck_name_simple[] = {TEXT_HUD_DECK_SIMPLE};
u8 text_deck_name_walkies[] = {TEXT_HUD_DECK_WALKIES};
u8 text_deck_name_golden[] = {TEXT_HUD_DECK_GOLDEN};
u8 text_deck_name_bowser[] = {TEXT_HUD_DECK_BOWSER};
u8 text_deck_name_tas[] = {TEXT_HUD_DECK_TAS};
u8 text_deck_name_chaos[] = {TEXT_HUD_DECK_CHAOS};
u8 text_deck_name_glass[] = {TEXT_HUD_DECK_GLASS};
u8 text_deck_name_dizzy[] = {TEXT_HUD_DECK_DIZZY};
u8 text_deck_name_wario[] = {TEXT_HUD_DECK_WARIO};
u8 text_deck_name_bomb[] = {TEXT_HUD_DECK_BOMB};
u8 text_deck_name_iron[] = {TEXT_HUD_DECK_IRON};
u8 text_deck_name_multiple[] = {TEXT_HUD_MULTIPLE_DECKS};


u8 *deck_name_table[] = {
    &text_deck_name_mario,
    &text_deck_name_luigi,
    &text_deck_name_toad,
    &text_deck_name_peach,
    &text_deck_name_baby,
    &text_deck_name_fallout,
    &text_deck_name_pizza,
    &text_deck_name_may,
    &text_deck_name_skeleton,
    &text_deck_name_abc,
    &text_deck_name_demon,
    &text_deck_name_simple,
    &text_deck_name_walkies,
    &text_deck_name_golden,
    &text_deck_name_bowser,
    &text_deck_name_tas,
    &text_deck_name_chaos,
    &text_deck_name_yoshi,
    &text_deck_name_sonic,
    &text_deck_name_glass,
    &text_deck_name_dizzy,
    &text_deck_name_wario,
    &text_deck_name_bomb,
    &text_deck_name_iron,
    &text_deck_name_multiple, //multiple decks
};