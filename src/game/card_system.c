#include "card_system.h"
#include "text_strings.h"
#include "src/game/emutest.h"

//Initialize the deck
Bool8 decksInitialied = FALSE;

//Active Cards

//Passive cards
u8 gCurrPassive = 0;
u8 gPermaPassives[] = {0, 0, 0};
u8 maxPermaPassives = 3;
u8 gCurrNumPermaPassives = 0;
u8 gConstPassive = 0;

//Special Cards

//Shop
Bool8 menuStall;
Bool8 NPCMenu;
u8 luigiShopActive;
u8 vivianShopActive;
u8 vivianMenuType;
Bool8 starterMenuActive = FALSE;

//total number of coins you have in the hub
u16 gTotalCoins = 0;
Bool8 gRunActive = FALSE;

//fuck! why isn't this working properly!
u16 gTotalSpentCoins = 0;
u16 gTotalCollectedCoins = 0;

extern s8 card_deal_timer;
extern u8 current_hand_slot_animating;
extern u8 animate_draw;
extern u8 activeCardsDrawn;

extern u8 slot_0_discard_timer;
extern u8 slot_1_discard_timer;
extern u8 slot_2_discard_timer;
extern u8 slot_3_discard_timer;

extern u8 remaining_deck_size;

u8 gCardDelay;
u8 gPizzaTimeActive = FALSE;

void card_handler(void) {
    u8 remainingCards = 0;
    // Initialize decks if not already done
    if (!decksInitialied) {
        init_all_decks();
    }

    if (gCurrLevelNum != LEVEL_HUBWORLD){
        //only try and draw a new card if the previous animation's done playing
        if(card_deal_timer <= 0 && gCardDelay == 0) {
            // process PlayerHand slots
            remainingCards = find_deck_size(PlayerDeck, DECK_MAX);
            remaining_deck_size = remainingCards;

            for (u8 i = 0; i < HAND_MAX - 1; i++) {
                if (PlayerHand[i].card_type == TYPE_EMPTY) {

                    draw_a_card(i);
                    
                    //only animate drawing a card if there's cards left in the deck

                    card_deal_timer = CARD_DEAL_ANIM_LENGTH;

                    if(remainingCards > 0) {
                        animate_draw = TRUE;
                    }

                    remainingCards = find_deck_size(PlayerDeck, DECK_MAX); // Update remaining cards after drawing
                    remaining_deck_size = remainingCards;
                    break; //break out of the loop since we found an empty slot. subsequent loops will find any other empties
                    
                }
            }
        }
        else {
            if(gCardDelay > 0) {
                gCardDelay--;//wait 15 frames from level load to start drawing cards
            }
            
        }
    } else {
        gHudDisplay.flags &= ~HUD_DISPLAY_FLAG_CARDS;
    }

    // Discard cards once they run out of uses (and after the button is released if they have the held flag)
    if(PlayerHand[0].card_type != TYPE_EMPTY && PlayerHand[0].card_type != TYPE_DEPLETED && PlayerHand[0].min_uses == 0 && (((PlayerHand[0].card_flags & FLAG_CARD_HELD && !(gMarioState->input & INPUT_B_DOWN))) || !(PlayerHand[0].card_flags & FLAG_CARD_HELD))) {
        PlayerHand[0] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
    }
    if(PlayerHand[1].card_type != TYPE_EMPTY && PlayerHand[1].card_type != TYPE_DEPLETED && PlayerHand[1].min_uses == 0 && (((PlayerHand[1].card_flags & FLAG_CARD_HELD && !(gMarioState->input & INPUT_A_DOWN))) || !(PlayerHand[1].card_flags & FLAG_CARD_HELD))) {
        PlayerHand[1] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
    }
    if(PlayerHand[2].card_type != TYPE_EMPTY && PlayerHand[2].card_type != TYPE_DEPLETED && PlayerHand[2].min_uses == 0 && (((PlayerHand[2].card_flags & FLAG_CARD_HELD && !(gMarioState->input & INPUT_Z_DOWN))) || !(PlayerHand[2].card_flags & FLAG_CARD_HELD))) {
        PlayerHand[2] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
    }
    if(PlayerHand[3].card_type != TYPE_EMPTY && PlayerHand[3].card_type != TYPE_DEPLETED && PlayerHand[3].min_uses == 0 && (((PlayerHand[3].card_flags & FLAG_CARD_HELD && !(gMarioState->input & INPUT_R_DOWN))) || !(PlayerHand[3].card_flags & FLAG_CARD_HELD))) {
        PlayerHand[3] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
    }
    if(PlayerHand[SLOT_PASSIVE].min_uses == 0) {
        PlayerHand[SLOT_PASSIVE] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
    }


    //kill mario if he's out of cards
    if (gCurrLevelNum != LEVEL_HUBWORLD) {
        if ((find_deck_size(PlayerDeck, DECK_MAX) == 0) && is_player_hand_empty()) {
            //only do this until mario's dead
            if(gMarioState->health != 0) {
                gMarioState->hurtCounter += 1; //kill mario, but not instantly, in case your last jump can get you a star
            }
        }
    }


    switch (gEventState){
        case 5:
            NPCMenu = TRUE;
           luigiShopActive = 1;
            break;
        case 10:
            NPCMenu = TRUE;
            starterMenuActive = TRUE;
            break;
        case 20:
            NPCMenu = TRUE;
            vivianShopActive = 1;
            break;
        case 253:
            obj_set_model(gMarioObject, MODEL_NONE);
            break;
        case 254:
            obj_set_model(gMarioObject, MODEL_MARIO);
            break;
    }
}

void init_all_decks(void) {
    init_deck(PlayerDeck, DECK_MAX);
    init_deck(MasterDeck, DECK_MAX);
    init_deck(PlayerHand, HAND_MAX);

    discard_passive(gCurrPassive);
    gCurrPassive = 0;
    
    gPermaPassives[0] = 0;
    gPermaPassives[1] = 0;
    gPermaPassives[2] = 0;
    gCurrNumPermaPassives = 0;
    decksInitialied = TRUE;
}

void reset_player_deck_to_master(void) {
    u8 size = find_deck_size(MasterDeck, DECK_MAX);
    u8 *texture_location_in_ram;

    init_deck(PlayerDeck, DECK_MAX);
    init_deck(PlayerHand, HAND_MAX);
    activeCardsDrawn = 0;
    current_hand_slot_animating = 0xFF;
    animate_draw = FALSE;
    card_deal_timer = 0;

    slot_0_discard_timer = 0;
    slot_1_discard_timer = 0;
    slot_2_discard_timer = 0;
    slot_3_discard_timer = 0;

    

    for (u8 j = 0; j < 4; j++) {
        switch (j){
            case 0:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_0_rgba16);
                break;
            case 1:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_1_rgba16);
                break;
            case 2:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_2_rgba16);
                break;
            case 3:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_3_rgba16);
                break;
            case 4:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_4_rgba16);
                break;
        }
            dma_read(texture_location_in_ram, ((0)*(11520))+active_card_face_textures, ((0)*(11520))+active_card_face_textures+(11520));
    }
    for (u8 i = 0; i < size; i++) {
        PlayerDeck[i] = MasterDeck[i];
    }
    shuffle(PlayerDeck, TRUE);
    gHudDisplay.flags |= HUD_DISPLAY_FLAG_CARDS;
}

void init_deck(Card *deck, size_t max) {
        for (size_t i = 0; i < max; i++) {
            deck[i] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
        }
}

//returns a monetary value for an action card, based on its base price, the minimum uses for this card, and the current uses it has
//each additional use past the minimum adds 25% to the base price
s16 determine_card_value(s16 base_price, u8 min_uses, u8 curr_uses) {
    return base_price + ((f32)(curr_uses - min_uses) * (f32)base_price * 0.25f);
}


extern void shuffle_reroll_bag(void);
extern Card montyMoleCards[6];
extern Card CardPickupDeck[14];

void choose_starter_deck(u8 id) {
    Card *deck = Starter_Decks[id]; //this array is 0 indexed, 0 is mario deck
    u8 *texture_location_in_ram;
    gLoadedCostume = id; //this array is 0 indexed, 0 is mario model
    u8 size = find_deck_size(deck, DECK_MAX);
    u8 masterDeckIndex = 0;
    struct Object *obj;
    gRunActive = FALSE;
    save_file_reset_run(); //reset the save file for everything
    save_file_set_deck(id);
    init_all_decks();

    //set starting lives. Green Demon Deck starts you with 15 lives, instead of the normal 3.
    if(id == STARTER_DEMON) {
        gMarioState->numLives = 30;
    } else if (id == STARTER_IRON) {
        gMarioState->numLives = 0;
    } else {
        gMarioState->numLives = 3;
        
    }

    gHudDisplay.lives = gMarioState->numLives;
    save_file_set_lives(gMarioState->numLives);


    //set starting coins
    if(id == STARTER_GOLD) {
        gMarioState->numCoins = 0;
        gTotalCoins = 300; //start with 300 bucks
        gHudDisplay.coins = gTotalCoins;
    }
    else if(id == STARTER_TEST) {
        gMarioState->numCoins = 0;
        gTotalCoins = 300; //start with 300 bucks
        gHudDisplay.coins = gTotalCoins;
    } 
    else {
        gMarioState->numCoins = 0;
        gTotalCoins = 0; //start with 0 coins
        gHudDisplay.coins = gTotalCoins;
    }

    gTotalCollectedCoins = 0;
    gTotalSpentCoins = 0;

    save_file_update_total_coins(); //update the coin count


    //reset the other hud values
    gMarioState->numStars = 0;
    gHudDisplay.stars = 0;

    montyMoleCards[0] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0}; //clear the first card in monty's deck, triggering him to refresh his stock
    CardPickupDeck[0] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0}; //clear the first card in the card pickup deck, triggering a refresh
    memset(LuigiShop, 0, sizeof(LuigiShop)); //clear all the cards in luigi's deck, triggering him to refresh his stock

    populate_luigi_shop(); //make luigi repopulate his shop
    

    save_file_set_painting_id(random_u16() % NUM_LEVELS);
    
    obj = cur_obj_nearest_object_with_behavior(bhvRerollButton);

    if(obj != NULL) {
        obj->oAction = 4; //force the button to do a painting reroll
    }

    
    discard_passive(gCurrPassive);
    gCurrPassive = 0;
    gPermaPassives[0] = 0;
    gPermaPassives[1] = 0;
    gPermaPassives[2] = 0;

    gRunActive = TRUE; //let the game begin!
    save_file_set_flags(SAVE_FLAG_RUN_IN_PROGRESS);
    
    
    //load deck back texture
    texture_location_in_ram = segmented_to_virtual(card_static_MarioDeck_rgba16);
    dma_read(texture_location_in_ram, ((id)*(11520))+deck_face_textures, ((id)*(11520))+deck_face_textures+(11520));

    for (u8 i = 0; i < size; i++) {
        // add_to_deck(PlayerDeck, deck[i]);
        if (deck[i].card_type == TYPE_PASSIVE && check_perma_passives(id, deck[i])){
            if (gCurrNumPermaPassives < maxPermaPassives){
                gPermaPassives[gCurrNumPermaPassives] = deck[i].enum_id;
                gCurrNumPermaPassives++;
            }
        } else {
            add_to_deck(MasterDeck, deck[i], DECK_MAX); //player deck is copied from the master deck, and you can only choose a deck in the hubworld. no need to populate both right now
            if(MasterDeck[masterDeckIndex].card_type == TYPE_ACTIVE) {
                MasterDeck[masterDeckIndex].max_uses = decide_fixed_uses(Active_Cards[MasterDeck[masterDeckIndex].enum_id]);
                MasterDeck[masterDeckIndex].min_uses = MasterDeck[masterDeckIndex].max_uses;
                MasterDeck[masterDeckIndex].base_price = determine_card_value(Active_Cards[MasterDeck[masterDeckIndex].enum_id].base_price, Active_Cards[MasterDeck[masterDeckIndex].enum_id].min_uses, MasterDeck[masterDeckIndex].max_uses);
            }
            else if(MasterDeck[masterDeckIndex].card_type == TYPE_PASSIVE) {
                MasterDeck[masterDeckIndex].max_uses = decide_fixed_uses(Passive_Cards[MasterDeck[masterDeckIndex].enum_id]);
                MasterDeck[masterDeckIndex].min_uses = MasterDeck[masterDeckIndex].max_uses;
                MasterDeck[masterDeckIndex].base_price = determine_card_value(Passive_Cards[MasterDeck[masterDeckIndex].enum_id].base_price, Passive_Cards[MasterDeck[masterDeckIndex].enum_id].min_uses, MasterDeck[masterDeckIndex].max_uses);
            }
            else if(MasterDeck[masterDeckIndex].card_type == TYPE_SPECIAL) {
                MasterDeck[masterDeckIndex].max_uses = decide_fixed_uses(Special_Cards[MasterDeck[masterDeckIndex].enum_id]);
                MasterDeck[masterDeckIndex].min_uses = MasterDeck[masterDeckIndex].max_uses;
                MasterDeck[masterDeckIndex].base_price = determine_card_value(Special_Cards[MasterDeck[masterDeckIndex].enum_id].base_price, Special_Cards[MasterDeck[masterDeckIndex].enum_id].min_uses, MasterDeck[masterDeckIndex].max_uses);
            }
            
            
            MasterDeck[masterDeckIndex].card_flags |= FLAG_CARD_GENERATED;
            masterDeckIndex++;
        }
        
    }

    //generate all the card pickups now.
    //this is the first card pickup, generate all the pickups required.
    for (u8 i = 0; i < 14; i++)
    {
        CardPickupDeck[i] = generate_card(TYPE_ACTIVE, 20, 101, FALSE);
    }

    //save all the decks
    save_file_save_deck(0); //save the masterdeck after first generating it
    save_file_save_deck(1); 
    save_file_save_deck(2); 
    save_file_save_deck(3); 
    
    save_file_save_laminated_passives();
}

u8 find_deck_size(Card *deck, u8 maxDeckSize) {
    size_t n = 0;

    // Determine the number of valid entries (non-empty)
    while (n < maxDeckSize && !isEmpty(deck[n])) {
        n++;
    }

    return n;
}

int isEmpty(Card card) {
    return card.card_type == TYPE_EMPTY;
}

//only checks the active cards, since you may or may not still have a passive
Bool8 is_player_hand_empty(void) {
    for (u8 i = 0; i < 4; i++) {
        if ((PlayerHand[i].card_type != TYPE_DEPLETED) && (PlayerHand[i].card_type != TYPE_EMPTY)) {
            return FALSE;
        }
    }
    return TRUE;
}

u8 count_player_hand_cards(void) {
    u8 count;
    for (u8 i = 0; i < 4; i++) {
        if ((PlayerHand[i].card_type != TYPE_DEPLETED) && (PlayerHand[i].card_type != TYPE_EMPTY)) {
            count++;
        }
    }
    return count;
}

//"rigged" shuffles

//ABC deck (finds a button lock card and moves it to be the second active card)
void rigged_shuffle_abc(size_t length) {
    u8 found_card_index = 0xFF;
    u8 index_of_first_active = 0xFF;

    

    for (u8 i = 0; i < length; i++)
    {
        if(ShuffleDeck[i].card_type == TYPE_ACTIVE && ShuffleDeck[i].enum_id != ACTIVE_CARD_BUTTON_LOCK && index_of_first_active == 0xFF) {
            index_of_first_active = i;
        }
        if(ShuffleDeck[i].card_type == TYPE_ACTIVE && ShuffleDeck[i].enum_id == ACTIVE_CARD_BUTTON_LOCK && found_card_index == 0xFF) {
            found_card_index = i;
        }

        if((index_of_first_active != 0xFF) && (found_card_index != 0xFF)) {
            //found both relevant cards
            ShuffleDeck[length] = ShuffleDeck[index_of_first_active + 1]; //temporarily store that card at the end
            ShuffleDeck[index_of_first_active + 1] = ShuffleDeck[found_card_index];
            ShuffleDeck[found_card_index] = ShuffleDeck[length];
            return; //we're done here.   
        }
    }
}

//pizza deck, (finds the pizza time passive special card and moves it to the first slot)
void rigged_shuffle_pizza(size_t length) {
    for (u8 i = 0; i < length; i++)
    {
        if(ShuffleDeck[i].card_type == TYPE_SPECIAL && ShuffleDeck[i].enum_id == SPECIAL_PIZZA_TIME) {
            ShuffleDeck[length] = ShuffleDeck[i]; //store the pizza time at the end
            ShuffleDeck[i] = ShuffleDeck[0]; //move the first card to where pizza time was
            ShuffleDeck[0] = ShuffleDeck[length]; //put pizza time at the start
            return;
        }
    }
}

void rigged_shuffle_iron(size_t length) {
    for (u8 i = 0; i < length; i++)
    {
        if(ShuffleDeck[i].card_type == TYPE_SPECIAL && ShuffleDeck[i].enum_id == SPECIAL_1_HEALTH) {
            ShuffleDeck[length] = ShuffleDeck[i]; //store the pizza time at the end
            ShuffleDeck[i] = ShuffleDeck[0]; //move the first card to where pizza time was
            ShuffleDeck[0] = ShuffleDeck[length]; //put pizza time at the start
            return;
        }
    }
}

void shuffle(Card *deck, Bool8 doRiggedShuffle) {
    size_t n = find_deck_size(deck, DECK_MAX);
    if (n == 0) return;

    if (n > DECK_MAX) return; // Ensure the deck size does not exceed the buffer size

    size_t shuffled_index = 0;

    while (n > 0) {
        // Generate a random index in the range [0, n-1]
        size_t j = random_u16() % n;

        // Move the selected card to the buffer
        ShuffleDeck[shuffled_index++] = deck[j];

        // Move the last card to the current position of the selected card
        deck[j] = deck[n - 1];

        // Reduce the size of the original deck
        n--;
    }


    if(doRiggedShuffle) {
        //rigged shuffles
        if(gLoadedCostume == STARTER_ABC) {
            rigged_shuffle_abc(shuffled_index);    
        }
        
        if(gLoadedCostume == STARTER_PIZZA || gLoadedCostume == STARTER_WARIO) {
            rigged_shuffle_pizza(shuffled_index);
        }

        if(gLoadedCostume == STARTER_IRON) {
            rigged_shuffle_iron(shuffled_index);
        }
    }


    


    // Copy the shuffled buffer back to the original deck
    for (size_t i = 0; i < shuffled_index; i++) {
        deck[i] = ShuffleDeck[i];
    }
    memset(ShuffleDeck, 0, sizeof(ShuffleDeck));
}



//returns a card, with a base price between price and maxPrice. RespectRare chooses whether rare cards should have a reduced rate of appearance (actually doesn't change anything)
Card generate_card(u8 cardSelectionType, s16 price, s16 maxPrice, u8 respectRare) {
    Card valid_cards[ACTIVE_CARD_MAX + PASSIVE_MAX + SPECIAL_MAX];
    int valid_count = 0;

    // Collect valid active cards
    if (cardSelectionType == TYPE_ACTIVE || cardSelectionType == TYPE_RANDOM) {
        for (u8 i = 1; i < ACTIVE_CARD_MAX; i++) {
            if ((Active_Cards[i].base_price >= price) && (Active_Cards[i].base_price <= maxPrice) && (Active_Cards[i].card_type != TYPE_UNIMPLEMENTED)) {
                if((Active_Cards[i].card_flags & FLAG_CARD_RARE) && ((random_u16() % 2) == 0)) {
                    continue; //rare cards have a 50% chance of not being generated when they'd otherwise be
                }
                if((Active_Cards[i].card_flags & FLAG_CARD_EMU_ONLY) && (gEmulator & EMU_CONSOLE)) {
                    continue; //emulator only cards won't be generated if playing on console
                }
                valid_cards[valid_count++] = (Card){
                    TYPE_ACTIVE,
                    i,
                    Active_Cards[i].min_uses,
                    Active_Cards[i].max_uses,
                    Active_Cards[i].card_flags,
                    Active_Cards[i].base_price};
            }
        }
    }

    // Collect valid passive cards
    if (cardSelectionType == TYPE_PASSIVE || cardSelectionType == TYPE_RANDOM) {
        for (u8 i = 1; i < PASSIVE_MAX; i++) {
            if ((Passive_Cards[i].base_price >= price) && (Passive_Cards[i].base_price <= maxPrice) && (Passive_Cards[i].card_type != TYPE_UNIMPLEMENTED)) {
                if((Passive_Cards[i].card_flags & FLAG_CARD_RARE) && ((random_u16() % 2) == 0)) {
                    continue; //rare cards have a 50% chance of not being generated when they'd otherwise be
                }
                if((Passive_Cards[i].card_flags & FLAG_CARD_EMU_ONLY) && (gEmulator & EMU_CONSOLE)) {
                    continue;
                }
                valid_cards[valid_count++] = (Card){
                    TYPE_PASSIVE,
                    i,
                    Passive_Cards[i].min_uses,
                    Passive_Cards[i].max_uses,
                    Passive_Cards[i].card_flags,
                    Passive_Cards[i].base_price};
            }
        }
    }

    // Collect valid special cards
    if (cardSelectionType == TYPE_SPECIAL || cardSelectionType == TYPE_RANDOM) {
        for (u8 i = 1; i < SPECIAL_MAX; i++) {
            if ((Special_Cards[i].base_price >= price) && (Special_Cards[i].base_price <= maxPrice) && (Special_Cards[i].card_type != TYPE_UNIMPLEMENTED)) {
                if((Special_Cards[i].card_flags & FLAG_CARD_RARE) && ((random_u16() % 2) == 0)) {
                    continue; //rare cards have a 50% chance of not being generated when they'd otherwise be
                }
                if((Special_Cards[i].card_flags & FLAG_CARD_EMU_ONLY) && (gEmulator & EMU_CONSOLE)) {
                    continue;
                }
                valid_cards[valid_count++] = (Card){
                    TYPE_SPECIAL,
                    i,
                    0,
                    0,
                    Special_Cards[i].card_flags,
                    Special_Cards[i].base_price};
            }
        }
    }

    // randomly select a card from the valid list
    if (valid_count > 0) {
        int index = random_u16() % valid_count;
        Card selected_card = valid_cards[index];

        // Now generate uses for the selected card if it is active or passive
        if (selected_card.card_type == TYPE_ACTIVE) {
            selected_card.max_uses = decide_uses(Active_Cards[selected_card.enum_id]);
            selected_card.min_uses = selected_card.max_uses;
        } else if (selected_card.card_type == TYPE_PASSIVE) {
            selected_card.max_uses = decide_uses(Passive_Cards[selected_card.enum_id]);
            selected_card.min_uses = selected_card.max_uses;
        }

        return selected_card;
    } else {
        // Handle the case where no valid cards were found
        return (Card){TYPE_EMPTY, 0, 0, 0, 0};
    }
}

void handle_passive_card_timer(void){
    static u8 secondTimer = 30;
    u8 numseconds = PlayerHand[SLOT_PASSIVE].max_uses;
    if (gCurrPassive != NULL){
        if (PlayerHand[SLOT_PASSIVE].max_uses > 0){
            secondTimer--;
            if (secondTimer == 0){
                PlayerHand[SLOT_PASSIVE].max_uses--;
                secondTimer = 30;
            }
        }
    }
}



void draw_a_card(u8 slot) {
    Card drawnCard = PlayerDeck[0];
    u8 *texture_location_in_ram;
    u8 deckSize = find_deck_size(PlayerDeck, DECK_MAX);
    // Shift all cards up
    for (u8 i = 0; i < deckSize - 1; i++) {
        PlayerDeck[i] = PlayerDeck[i + 1];
    }
    PlayerDeck[find_deck_size(PlayerDeck, DECK_MAX) - 1] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
    // Assign card to hand or handle special cases
    switch (drawnCard.card_type) {
        case TYPE_ACTIVE:
            if (slot < HAND_MAX){
                PlayerHand[slot] = drawnCard;
                PlayerHand[slot].card_flags &= ~FLAG_CARD_GENERATED; //set the generated card flag to 0 while the card is animating, set it back once card has been drawn.
                current_hand_slot_animating = slot; //set the current animating slot
                //load the texture into slot 5 (the drawing animation card)
                play_sound(SOUND_MENU_CARD_2, gGlobalSoundSource); //drawing a card from the deck
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_5_rgba16);
                dma_read(texture_location_in_ram, ((drawnCard.enum_id)*(11520))+active_card_face_textures, ((drawnCard.enum_id)*(11520))+active_card_face_textures+(11520));
            }
            break;
            
        case TYPE_PASSIVE:
            if(gCurrPassive != 0) {
                //discarding a passive card that was already there
                discard_passive(gCurrPassive);
            }
            gCurrPassive = drawnCard.enum_id;
            PlayerHand[SLOT_PASSIVE] = drawnCard;
            current_hand_slot_animating = SLOT_PASSIVE;

            //load the texture into slot 5 (the drawing animation card)
            play_sound(SOUND_MENU_CARD_2, gGlobalSoundSource); //drawing a card from the deck
            texture_location_in_ram = segmented_to_virtual(card_static_CardFace_5_rgba16);
            dma_read(texture_location_in_ram, ((drawnCard.enum_id)*(11520))+passive_card_face_textures, ((drawnCard.enum_id)*(11520))+passive_card_face_textures+(11520));
            break;

        case TYPE_SPECIAL:
            play_sound(SOUND_MENU_CARD_2, gGlobalSoundSource); //drawing a card from the deck
            handle_special_cards(drawnCard);
            current_hand_slot_animating = 6; //6 means it's a special card being drawn
            texture_location_in_ram = segmented_to_virtual(card_static_CardFace_5_rgba16);
            dma_read(texture_location_in_ram, ((drawnCard.enum_id)*(11520))+special_card_face_textures, ((drawnCard.enum_id)*(11520))+special_card_face_textures+(11520));
            break;

        case TYPE_EMPTY:
            PlayerHand[slot] = drawnCard;
            PlayerHand[slot].card_type = TYPE_DEPLETED;
            current_hand_slot_animating = slot;
            break;
        default:
            
            break;
    }
}

void add_to_deck(Card *deck, Card card, u8 maxDeckSize) {
    size_t i = 0;

    // Find the first empty slot in the deck
    while (i < maxDeckSize && !isEmpty(deck[i])) {
        i++;
    }

    // If the deck is full, return
    if (i == maxDeckSize && !isEmpty(deck[i])) {
        return;
    }

    // Add the card to the deck
    deck[i] = card;

    save_file_save_deck(0); //update the saved masterdeck after adding a card
}


//used for starter decks to get a fixed uses for cards
u8 decide_fixed_uses(Card card) {
    return (card.max_uses + card.min_uses) / 2;
}

u8 decide_uses(Card card) {
    return (random_u16() % (card.max_uses - card.min_uses + 1)) + card.min_uses;
}

void remove_from_deck(Card *deck, Card card) {
    size_t i = 0;

    // Find the card in the deck
    while (i < DECK_MAX && deck[i].enum_id != card.enum_id) {
        i++;
    }

    // If the card is not in the deck, return
    if (i == DECK_MAX) {
        return;
    }

    // Remove the card from the deck
    deck[i] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};

    if(&deck == &MasterDeck) {
        save_file_save_deck(0); //update the saved masterdeck after adding a card to masterdeck
    }
}

//shop functions

#define NUM_SLOTS 7
#define VISIBLE_SLOTS 5
//unused
#define NUM_STARTER_DECKS 25

StarterDeck starterDecks[] = {
    {DIALOG_202, STARTER_NULL, TRUE, TRUE},
    {DIALOG_202, STARTER_NULL, TRUE, FALSE},
    {DIALOG_202, STARTER_NULL, TRUE, TRUE},
    //the buffer
    {DIALOG_237, STARTER_MARIO, TRUE, FALSE},
    {DIALOG_238, STARTER_LUIGI, TRUE, TRUE},
    {DIALOG_239, STARTER_TOAD, TRUE, FALSE},
    {DIALOG_240, STARTER_PEACH, TRUE, TRUE},
    {DIALOG_342, STARTER_YOSHI, TRUE, TRUE},
    {DIALOG_241, STARTER_BABY, TRUE, FALSE},
    {DIALOG_242, STARTER_FALLOUT, TRUE, FALSE},
    {DIALOG_243, STARTER_PIZZA, TRUE, FALSE},
    {DIALOG_244, STARTER_MAY, TRUE, FALSE},
    {DIALOG_245, STARTER_SKELETON, TRUE, FALSE},
    {DIALOG_343, STARTER_SONIC, TRUE, TRUE},
    {DIALOG_246, STARTER_ABC, TRUE, FALSE},
    {DIALOG_247, STARTER_DEMON, TRUE, FALSE},
    {DIALOG_248, STARTER_SIMPLE, TRUE, TRUE},
    {DIALOG_249, STARTER_WALKIES, TRUE, FALSE},
    {DIALOG_253, STARTER_GOLD, TRUE, FALSE},
    {DIALOG_348, STARTER_IRON, TRUE, FALSE},
    {DIALOG_254, STARTER_BOWSER, TRUE, FALSE},
    {DIALOG_347, STARTER_BOMB, TRUE, FALSE},
    {DIALOG_346, STARTER_WARIO, TRUE, FALSE},
    {DIALOG_250, STARTER_TAS, TRUE, FALSE},
    {DIALOG_344, STARTER_GLASS, TRUE, FALSE},
    {DIALOG_345, STARTER_DIZZY, TRUE, FALSE},
    {DIALOG_251, STARTER_CHAOS, TRUE, FALSE},
    //{DIALOG_205, STARTER_TEST, TRUE, FALSE},
    {DIALOG_202, STARTER_NULL, TRUE, FALSE},
    //the buffer
    {DIALOG_202, STARTER_NULL, TRUE, FALSE},
    {DIALOG_202, STARTER_NULL, TRUE, FALSE},
    {DIALOG_202, STARTER_NULL, TRUE, FALSE},
};

ColorRGBA slotColors[NUM_SLOTS];    // Calculated opacities for all slots
float scrollOffset = 0.0f;
u8 deckMenuState = 0;
StarterDeck deckBuffer[NUM_SLOTS];
Bool8 isMoving = FALSE;
int moveFrameCounter = 0;
s8 moveDirection = 0; //1 if up, -1 if down.
float textBlockY = 120.0f;
u8 opacityPattern[] = {0, 84, 168, 255, 168, 84, 0}; //fixed global value, placed in the same area as the others
int deckOffset = 0;
u8 selectedStarter;
u8 titleAlpha;
u8 Text_Choose_Your_Deck[] = { TEXT_CHOOSE_YOUR_DECK };
u8 Text_Mario_Description[] = { TEXT_MARIO_DESCRIPTION };
u8 Text_Luigi_Description[] = { TEXT_LUIGI_DESCRIPTION };
u8 Text_Toad_Description[] = { TEXT_TOAD_DESCRIPTION };
u8 Text_Peach_Description[] = { TEXT_PEACH_DESCRIPTION };
u8 Text_Yoshi_Description[] = { TEXT_YOSHI_DESCRIPTION };
u8 Text_Sonic_Description[] = { TEXT_SONIC_DESCRIPTION };
u8 Text_Baby_Description[] = { TEXT_BABY_DESCRIPTION };
u8 Text_Fallout_Description[] = { TEXT_FALLOUT_DESCRIPTION };
u8 Text_Pizza_Description[] = { TEXT_PIZZA_DESCRIPTION };
u8 Text_May_Description[] = { TEXT_MAY_DESCRIPTION };
u8 Text_Skeleton_Description[] = { TEXT_SKELETON_DESCRIPTION };
u8 Text_Abc_Description[] = { TEXT_ABC_DESCRIPTION };
u8 Text_Demon_Description[] = { TEXT_DEMON_DESCRIPTION };
u8 Text_Simple_Description[] = { TEXT_SIMPLE_DESCRIPTION };
u8 Text_Walkies_Description[] = { TEXT_WALKIES_DESCRIPTION };
u8 Text_Tas_Description[] = { TEXT_TAS_DESCRIPTION };
u8 Text_Chaos_Description[] = { TEXT_CHAOS_DESCRIPTION };
u8 Text_Golden_Description[] = { TEXT_GOLDEN_DESCRIPTION };
u8 Text_Bowser_Description[] = { TEXT_BOWSER_DESCRIPTION };
u8 Text_Glass_Description[] = { TEXT_GLASS_DESCRIPTION };
u8 Text_Dizzy_Description[] = {TEXT_DIZZY_DESCRIPTION};
u8 Text_Wario_Description[] = {TEXT_WARIO_DESCRIPTION};
u8 Text_Bomb_Description[] = {TEXT_BOMB_DESCRIPTION};
u8 Text_Iron_Description[] = {TEXT_IRON_DESCRIPTION};

u8 Text_Total_Wins[] = { TEXT_TOTAL_WINS };
u8 Text_Total_Losses[] = { TEXT_TOTAL_LOSSES };

u8 Text_Luigi_Toad_Peach_Unlock[] = { TEXT_LUIGI_TOAD_PEACH_UNLOCK };
u8 Text_Sonic_Unlock[] = { TEXT_SONIC_UNLOCK };
u8 Text_Baby_Unlock[] = { TEXT_BABY_UNLOCK };
u8 Text_Fallout_Pizza_May_Unlock[] = { TEXT_FALLOUT_PIZZA_MAY_UNLOCK };
u8 Text_Skeleton_Unlock[] = { TEXT_SKELETON_UNLOCK };
u8 Text_Abc_Unlock[] = { TEXT_ABC_UNLOCK };
u8 Text_Demon_Unlock[] = { TEXT_DEMON_UNLOCK };
u8 Text_Walkies_Unlock[] = { TEXT_WALKIES_UNLOCK };
u8 Text_Tas_Unlock[] = { TEXT_TAS_UNLOCK };
u8 Text_Chaos_Unlock[] = { TEXT_CHAOS_UNLOCK };
u8 Text_Simple_Unlock[] = { TEXT_SIMPLE_UNLOCK };
u8 Text_Golden_Unlock[] = { TEXT_GOLDEN_UNLOCK };
u8 Text_Bowser_Unlock[] = { TEXT_BOWSER_UNLOCK };
u8 Text_Unknown_Unlock[] = { TEXT_UNKNOWN_UNLOCK };
u8 Text_Glass_Unlock[] = { TEXT_GLASS_UNLOCK };
u8 Text_Wario_Unlock[] = { TEXT_WARIO_UNLOCK };
u8 Text_Bomb_Unlock[] = { TEXT_BOMB_UNLOCK };
u8 Text_Iron_Unlock[] = { TEXT_IRON_UNLOCK };
u8 descAlpha;
u8 card1opacity;
u8 card2opacity;
u8 cardsOpacity[7];

#define MAX_DECK_TEXT_LENGTH 50

u8* starterText[7];
u8* description;
static u8 starterTextBuffers[7][MAX_DECK_TEXT_LENGTH];

#define NUM_STARTER_DECK_ENTRIES (s32)(sizeof(starterDecks) / sizeof(starterDecks[0]))

//finds a deck's entry in the menu list by its enum id (list order doesn't match enum order)
static StarterDeck *get_starter_deck(s8 enumID) {
    for (int i = 0; i < NUM_STARTER_DECK_ENTRIES; i++) {
        if (starterDecks[i].enumID == (u8)enumID) {
            return &starterDecks[i];
        }
    }
    return NULL;
}

//puts the dev deck in the first empty entry after the real decks (razzbazz cheat)
void add_dev_deck_to_starter_list(void) {
    if (get_starter_deck(STARTER_TEST) != NULL) {
        return;
    }
    //skip the leading buffer
    for (int i = 3; i < NUM_STARTER_DECK_ENTRIES; i++) {
        if (starterDecks[i].enumID == (u8)STARTER_NULL) {
            starterDecks[i] = (StarterDeck){DIALOG_303, STARTER_TEST, TRUE, FALSE};
            return;
        }
    }
}

//updates the starter deck unlocks and wins from the savefile
void update_starter_deck_unlocks(u32 flags, u32 winCount, u32 lossCount) {
    
    //Mario deck
    get_starter_deck(STARTER_MARIO)->unlocked = TRUE;
    get_starter_deck(STARTER_MARIO)->beaten = (flags & DECK_SAVE_FLAG_WON_MARIO) ? TRUE : FALSE;
    
    //Luigi deck
    get_starter_deck(STARTER_LUIGI)->unlocked = get_starter_deck(STARTER_MARIO)->beaten ? TRUE : FALSE; //unlocked if mario deck was beaten
    get_starter_deck(STARTER_LUIGI)->beaten = (flags & DECK_SAVE_FLAG_WON_LUIGI) ? TRUE : FALSE;

    //Toad deck
    get_starter_deck(STARTER_TOAD)->unlocked = get_starter_deck(STARTER_MARIO)->beaten ? TRUE : FALSE; //unlocked if mario deck was beaten
    get_starter_deck(STARTER_TOAD)->beaten = (flags & DECK_SAVE_FLAG_WON_TOAD) ? TRUE : FALSE;

    //Peach Deck
    get_starter_deck(STARTER_PEACH)->unlocked = get_starter_deck(STARTER_MARIO)->beaten ? TRUE : FALSE; //unlocked if mario deck was beaten
    get_starter_deck(STARTER_PEACH)->beaten = (flags & DECK_SAVE_FLAG_WON_PEACH) ? TRUE : FALSE;

    //Yoshi Deck
    get_starter_deck(STARTER_YOSHI)->unlocked = get_starter_deck(STARTER_MARIO)->beaten ? TRUE : FALSE; //unlocked if mario deck was beaten
    get_starter_deck(STARTER_YOSHI)->beaten = (flags & DECK_SAVE_FLAG_WON_YOSHI) ? TRUE : FALSE;

    //Baby Deck
    get_starter_deck(STARTER_BABY)->unlocked = (winCount >= 10) || (lossCount >= 10); //unlocked after ten wins or losses
    get_starter_deck(STARTER_BABY)->beaten = (flags & DECK_SAVE_FLAG_WON_BABY) ? TRUE : FALSE;

    //Fallout Deck
    get_starter_deck(STARTER_FALLOUT)->unlocked = winCount >= 3; //unlocked after 3 wins
    get_starter_deck(STARTER_FALLOUT)->beaten = (flags & DECK_SAVE_FLAG_WON_FALLOUT) ? TRUE : FALSE;

    //Pizza Deck
    get_starter_deck(STARTER_PIZZA)->unlocked = winCount >= 3; //unlocked after 3 wins
    get_starter_deck(STARTER_PIZZA)->beaten = (flags & DECK_SAVE_FLAG_WON_PIZZA) ? TRUE : FALSE;

    //May Deck
    get_starter_deck(STARTER_MAY)->unlocked = winCount >= 3; //unlocked after 3 wins
    get_starter_deck(STARTER_MAY)->beaten = (flags & DECK_SAVE_FLAG_WON_MAY) ? TRUE : FALSE;

    //Skeleton Deck
    get_starter_deck(STARTER_SKELETON)->unlocked = winCount >= 5; //unlocked after 5 wins
    get_starter_deck(STARTER_SKELETON)->beaten = (flags & DECK_SAVE_FLAG_WON_SKELETON) ? TRUE : FALSE;

    //ABC Deck
    get_starter_deck(STARTER_ABC)->unlocked = winCount >= 6; //unlocked after 6 wins
    get_starter_deck(STARTER_ABC)->beaten = (flags & DECK_SAVE_FLAG_WON_ABC) ? TRUE : FALSE;

    //Demon Deck
    get_starter_deck(STARTER_DEMON)->unlocked = winCount >= 7; //unlocked after 7 wins
    get_starter_deck(STARTER_DEMON)->beaten = (flags & DECK_SAVE_FLAG_WON_DEMON) ? TRUE : FALSE;

    //Simple Deck
    get_starter_deck(STARTER_SIMPLE)->unlocked = (flags & DECK_SAVE_FLAG_WON_DEMON) ? TRUE : FALSE; //unlocked after winning green demon
    get_starter_deck(STARTER_SIMPLE)->beaten = (flags & DECK_SAVE_FLAG_WON_SIMPLE) ? TRUE : FALSE;

    //Sonic Deck
    get_starter_deck(STARTER_SONIC)->unlocked = (flags & DECK_SAVE_FLAG_WON_TOAD) ? TRUE : FALSE; //unlocked after winning toad
    get_starter_deck(STARTER_SONIC)->beaten = (flags & DECK_SAVE_FLAG_WON_SONIC) ? TRUE : FALSE;

    //Walkies Deck
    get_starter_deck(STARTER_WALKIES)->unlocked = winCount >= 8; //unlocked after 8 wins
    get_starter_deck(STARTER_WALKIES)->beaten = (flags & DECK_SAVE_FLAG_WON_WALKIES) ? TRUE : FALSE;

    //Golden Deck
    get_starter_deck(STARTER_GOLD)->unlocked = (save_file_get_flags() & SAVE_FLAG_GOT_999_COINS) ? TRUE : FALSE; //unlocked after having gotten 500 coins
    get_starter_deck(STARTER_GOLD)->beaten = (flags & DECK_SAVE_FLAG_WON_GOLD) ? TRUE : FALSE;

    //Iron Deck
    get_starter_deck(STARTER_IRON)->unlocked = (save_file_get_flags() & SAVE_FLAG_PERFECT_RUN) ? TRUE : FALSE; //unlocked after having gotten 500 coins
    get_starter_deck(STARTER_IRON)->beaten = (flags & DECK_SAVE_FLAG_WON_IRON) ? TRUE : FALSE;

    //Bowser Deck
    get_starter_deck(STARTER_BOWSER)->unlocked = (flags & DECK_SAVE_FLAG_WON_PEACH) ? TRUE : FALSE; //unlocked after winning peach deck
    get_starter_deck(STARTER_BOWSER)->beaten = (flags & DECK_SAVE_FLAG_WON_BOWSER) ? TRUE : FALSE;

    //TAS Deck
    get_starter_deck(STARTER_TAS)->unlocked = winCount >= 9; //unlocked after 9 wins
    get_starter_deck(STARTER_TAS)->beaten = (flags & DECK_SAVE_FLAG_WON_TAS) ? TRUE : FALSE;

    //Glass Deck
    get_starter_deck(STARTER_GLASS)->unlocked = winCount >= 10;
    get_starter_deck(STARTER_GLASS)->beaten = (flags & DECK_SAVE_FLAG_WON_GLASS) ? TRUE : FALSE;

    //Dizzy Deck
    get_starter_deck(STARTER_DIZZY)->unlocked = winCount >= 10;
    get_starter_deck(STARTER_DIZZY)->beaten = (flags & DECK_SAVE_FLAG_WON_DIZZY) ? TRUE : FALSE;

    //Wario Deck
    get_starter_deck(STARTER_WARIO)->unlocked = (flags & DECK_SAVE_FLAG_WON_PIZZA) ? TRUE : FALSE; //unlocked after winning pizza deck
    get_starter_deck(STARTER_WARIO)->beaten = (flags & DECK_SAVE_FLAG_WON_WARIO) ? TRUE : FALSE;

    //King Bob-omb Deck
    get_starter_deck(STARTER_BOMB)->unlocked = ((save_file_get_flags() & SAVE_FLAG_BEAT_BB) && (save_file_get_flags() & SAVE_FLAG_BEAT_ER) && (save_file_get_flags() & SAVE_FLAG_BEAT_KB) && (save_file_get_flags() & SAVE_FLAG_BEAT_KW) && (save_file_get_flags() & SAVE_FLAG_BEAT_WG)) ? TRUE : FALSE; //unlocked after beating all 5 bosses at least once
    get_starter_deck(STARTER_BOMB)->beaten = (flags & DECK_SAVE_FLAG_WON_BOMB) ? TRUE : FALSE;

    //Chaos Deck
    get_starter_deck(STARTER_CHAOS)->unlocked = 
        get_starter_deck(STARTER_MARIO)->beaten
        && get_starter_deck(STARTER_LUIGI)->beaten
        && get_starter_deck(STARTER_TOAD)->beaten
        && get_starter_deck(STARTER_PEACH)->beaten
        && get_starter_deck(STARTER_YOSHI)->beaten
        && get_starter_deck(STARTER_SONIC)->beaten
        && get_starter_deck(STARTER_BABY)->beaten
        && get_starter_deck(STARTER_FALLOUT)->beaten
        && get_starter_deck(STARTER_PIZZA)->beaten
        && get_starter_deck(STARTER_MAY)->beaten
        && get_starter_deck(STARTER_SKELETON)->beaten
        && get_starter_deck(STARTER_ABC)->beaten
        && get_starter_deck(STARTER_DEMON)->beaten
        && get_starter_deck(STARTER_SIMPLE)->beaten
        && get_starter_deck(STARTER_WALKIES)->beaten
        && get_starter_deck(STARTER_GOLD)->beaten
        && get_starter_deck(STARTER_BOWSER)->beaten
        && get_starter_deck(STARTER_TAS)->beaten
        && get_starter_deck(STARTER_GLASS)->beaten
        && get_starter_deck(STARTER_DIZZY)->beaten
        && get_starter_deck(STARTER_WARIO)->beaten
        && get_starter_deck(STARTER_BOMB)->beaten
        && get_starter_deck(STARTER_IRON)->beaten; //unlocked after winning all other decks
    
    get_starter_deck(STARTER_CHAOS)->beaten = (flags & DECK_SAVE_FLAG_WON_CHAOS) ? TRUE : FALSE;
}

//razzbazz version, doesn't update unlocks, just beaten flags
void update_starter_deck_unlocks_razzbazz(u32 flags, u32 winCount, u32 lossCount) {
    //Mario deck
    get_starter_deck(STARTER_MARIO)->unlocked = TRUE;
    get_starter_deck(STARTER_MARIO)->beaten = (flags & DECK_SAVE_FLAG_WON_MARIO) ? TRUE : FALSE;
    
    //Luigi deck
    get_starter_deck(STARTER_LUIGI)->unlocked = TRUE;
    get_starter_deck(STARTER_LUIGI)->beaten = (flags & DECK_SAVE_FLAG_WON_LUIGI) ? TRUE : FALSE;

    //Toad deck
    get_starter_deck(STARTER_TOAD)->unlocked = TRUE;
    get_starter_deck(STARTER_TOAD)->beaten = (flags & DECK_SAVE_FLAG_WON_TOAD) ? TRUE : FALSE;

    //Peach Deck
    get_starter_deck(STARTER_PEACH)->unlocked = TRUE;
    get_starter_deck(STARTER_PEACH)->beaten = (flags & DECK_SAVE_FLAG_WON_PEACH) ? TRUE : FALSE;

    //Yoshi Deck
    get_starter_deck(STARTER_YOSHI)->unlocked = TRUE;
    get_starter_deck(STARTER_YOSHI)->beaten = (flags & DECK_SAVE_FLAG_WON_YOSHI) ? TRUE : FALSE;

    //Sonic Deck
    get_starter_deck(STARTER_SONIC)->unlocked = TRUE;
    get_starter_deck(STARTER_SONIC)->beaten = (flags & DECK_SAVE_FLAG_WON_SONIC) ? TRUE : FALSE;

    //Baby Deck
    get_starter_deck(STARTER_BABY)->unlocked = TRUE;
    get_starter_deck(STARTER_BABY)->beaten = (flags & DECK_SAVE_FLAG_WON_BABY) ? TRUE : FALSE;

    //Fallout Deck
    get_starter_deck(STARTER_FALLOUT)->unlocked = TRUE;
    get_starter_deck(STARTER_FALLOUT)->beaten = (flags & DECK_SAVE_FLAG_WON_FALLOUT) ? TRUE : FALSE;

    //Pizza Deck
    get_starter_deck(STARTER_PIZZA)->unlocked = TRUE;
    get_starter_deck(STARTER_PIZZA)->beaten = (flags & DECK_SAVE_FLAG_WON_PIZZA) ? TRUE : FALSE;

    //May Deck
    get_starter_deck(STARTER_MAY)->unlocked = TRUE;
    get_starter_deck(STARTER_MAY)->beaten = (flags & DECK_SAVE_FLAG_WON_MAY) ? TRUE : FALSE;

    //Skeleton Deck
    get_starter_deck(STARTER_SKELETON)->unlocked = TRUE;
    get_starter_deck(STARTER_SKELETON)->beaten = (flags & DECK_SAVE_FLAG_WON_SKELETON) ? TRUE : FALSE;

    //ABC Deck
    get_starter_deck(STARTER_ABC)->unlocked = TRUE;
    get_starter_deck(STARTER_ABC)->beaten = (flags & DECK_SAVE_FLAG_WON_ABC) ? TRUE : FALSE;

    //Demon Deck
    get_starter_deck(STARTER_DEMON)->unlocked = TRUE;
    get_starter_deck(STARTER_DEMON)->beaten = (flags & DECK_SAVE_FLAG_WON_DEMON) ? TRUE : FALSE;

    //Simple Deck
    get_starter_deck(STARTER_SIMPLE)->unlocked = TRUE;
    get_starter_deck(STARTER_SIMPLE)->beaten = (flags & DECK_SAVE_FLAG_WON_SIMPLE) ? TRUE : FALSE;

    //Walkies Deck
    get_starter_deck(STARTER_WALKIES)->unlocked = TRUE;
    get_starter_deck(STARTER_WALKIES)->beaten = (flags & DECK_SAVE_FLAG_WON_WALKIES) ? TRUE : FALSE;

    //Golden Deck
    get_starter_deck(STARTER_GOLD)->unlocked = TRUE;
    get_starter_deck(STARTER_GOLD)->beaten = (flags & DECK_SAVE_FLAG_WON_GOLD) ? TRUE : FALSE;

    //Iron Deck
    get_starter_deck(STARTER_IRON)->unlocked = TRUE;
    get_starter_deck(STARTER_IRON)->beaten = (flags & DECK_SAVE_FLAG_WON_IRON) ? TRUE : FALSE;

    //Bowser Deck
    get_starter_deck(STARTER_BOWSER)->unlocked = TRUE;
    get_starter_deck(STARTER_BOWSER)->beaten = (flags & DECK_SAVE_FLAG_WON_BOWSER) ? TRUE : FALSE;

    //TAS Deck
    get_starter_deck(STARTER_TAS)->unlocked = TRUE;
    get_starter_deck(STARTER_TAS)->beaten = (flags & DECK_SAVE_FLAG_WON_TAS) ? TRUE : FALSE;

     //Glass Deck
    get_starter_deck(STARTER_GLASS)->unlocked = TRUE;
    get_starter_deck(STARTER_GLASS)->beaten = (flags & DECK_SAVE_FLAG_WON_GLASS) ? TRUE : FALSE;

    //Dizzy Deck
    get_starter_deck(STARTER_DIZZY)->unlocked = TRUE;
    get_starter_deck(STARTER_DIZZY)->beaten = (flags & DECK_SAVE_FLAG_WON_DIZZY) ? TRUE : FALSE;
    
    //Wario Deck
    get_starter_deck(STARTER_WARIO)->unlocked = TRUE;
    get_starter_deck(STARTER_WARIO)->beaten = (flags & DECK_SAVE_FLAG_WON_WARIO) ? TRUE : FALSE;

    //King Bob-omb Deck
    get_starter_deck(STARTER_BOMB)->unlocked = TRUE;
    get_starter_deck(STARTER_BOMB)->beaten = (flags & DECK_SAVE_FLAG_WON_BOMB) ? TRUE : FALSE;

    //Chaos Deck
    get_starter_deck(STARTER_CHAOS)->unlocked = TRUE;
    get_starter_deck(STARTER_CHAOS)->beaten = (flags & DECK_SAVE_FLAG_WON_CHAOS) ? TRUE : FALSE;
}



u8 unlockAllDecksCheat = FALSE;

void init_starter_deck_menu() {
    switch (deckMenuState){
        case 0:
            renderHud = FALSE;
            gMarioState->controller = &gControllers[5];
            deckOffset = 0;
            dma_read(segmented_to_virtual(card_deck_Mario_rgba16_rgba16), segmented_to_virtual(deck_face_textures), segmented_to_virtual(deck_face_textures)+11520);
            dma_read(segmented_to_virtual(card_2_deck_Mario_rgba16_rgba16), segmented_to_virtual(deck_face_textures), segmented_to_virtual(deck_face_textures)+11520);

            play_sound(SOUND_MENU_MESSAGE_NEXT_PAGE, &gGlobalSoundSource);

            //check for all decks unlocked cheat
            if(!unlockAllDecksCheat) {
                update_starter_deck_unlocks(save_file_get_normal_mode_decks_beaten(), save_file_get_win_count(), save_file_get_loss_count());
            }
            else {
                update_starter_deck_unlocks_razzbazz(save_file_get_normal_mode_decks_beaten(), save_file_get_win_count(), save_file_get_loss_count());
            }


            deckMenuState = 1;
            for (int i = 0; i < NUM_SLOTS; i++) {
                starterText[i] = starterTextBuffers[i];
                deckBuffer[i] = starterDecks[i];
                int deckIndex = i + deckOffset;
                if (deckIndex >= 0) {
                    deckBuffer[i] = starterDecks[deckIndex];
                } else {
                    deckBuffer[i].nameID = DIALOG_202;
                }

                // Set final colors based on the updated deckBuffer and unlocked status
                if (!deckBuffer[i].unlocked) {
                    slotColors[i][0] = 0xFF;
                    slotColors[i][1] = 0x00;
                    slotColors[i][2] = 0x00;
                } else if (i == 3) {
                    slotColors[i][0] = 0xFF;
                    slotColors[i][1] = 0xD7;
                    slotColors[i][2] = 0x00;
                } else {
                    slotColors[i][0] = 0xFF;
                    slotColors[i][1] = 0xFF;
                    slotColors[i][2] = 0xFF;
                }
            }
            break;
        case 1:
            for (int i = 0; i < NUM_SLOTS; i++) {
                slotColors[i][3] = approach_s16_symmetric(slotColors[i][3], opacityPattern[i], 15);
            }  
            card1opacity = approach_s16_symmetric(card1opacity, 255, 15);
            if (slotColors[3][3] == 255){
                deckMenuState = 2;
            }
            break;
        }
    
}

int update_starter_deck_menu_scroll() {
    handle_card_transition(moveDirection);
    int centerIndex = 3;
    int scrollSpeed = 2;
    if (!isMoving) {
        if (moveFrameCounter == 0){
            dma_update_menu_card(card_2_deck_Mario_rgba16_rgba16, 3);
            dma_update_menu_card(card_deck_Mario_rgba16_rgba16, 3);
        }
        moveFrameCounter = 1;
        
        if (gPlayer1Controller->buttonPressed & A_BUTTON) {
            if (deckBuffer[centerIndex].unlocked){
                selectedStarter = deckBuffer[centerIndex].enumID;
                if (selectedStarter >= STARTER_COUNT){
                    selectedStarter = STARTER_MARIO;
                }
                deckMenuState = 3;
            } else {
                play_sound(SOUND_MENU_CAMERA_BUZZ, &gGlobalSoundSource);
            }
        }
        else if (gPlayer1Controller->buttonPressed & B_BUTTON) {
            //leave without choosing a starter
            deckMenuState = 4;
        }


        if (gPlayer1Controller->rawStickY < -10) {
            moveDirection = 1;
        } else if (gPlayer1Controller->rawStickY > 10) {
            moveDirection = -1;
        } else {
            moveDirection = 0;
        }

        if (moveDirection != 0) {
            int nextDeckOffset = deckOffset + moveDirection;
            int nextCenterIndex = centerIndex + nextDeckOffset; // Index of what would be the *new* center

            // Check if the *new* center element is NOT DIALOG_202
            if (nextCenterIndex >= 0 && starterDecks[nextCenterIndex].nameID != DIALOG_202) {
                isMoving = TRUE;
                moveFrameCounter = 8;
            }
        }
    }

    if (isMoving) {
        //print_text_fmt_int(20,60, "md %d", moveDirection);
        scrollOffset += 2 * moveDirection;
        moveFrameCounter--;
        textBlockY += moveDirection * scrollSpeed;
        if (moveFrameCounter == 6){
            play_sound(SOUND_MENU_CARD_1, &gGlobalSoundSource);
            if (moveDirection == 1){
                dma_update_menu_card(card_2_deck_Mario_rgba16_rgba16, (3 + moveDirection));
                
            } else if (moveDirection == -1){
                dma_update_menu_card(card_deck_Mario_rgba16_rgba16, (3 + moveDirection));
            }
        }

        for (int i = 0; i < NUM_SLOTS; i++) {
            int nextEffectiveIndex = i - moveDirection;

            if (nextEffectiveIndex >= 0 && nextEffectiveIndex < NUM_SLOTS) {
                slotColors[i][3] = approach_s16_symmetric(slotColors[i][3], opacityPattern[nextEffectiveIndex], 11);

                // Only update colors if the CURRENT slot is unlocked
                int deckIndex = i + deckOffset;
                if (deckIndex >= 0 && starterDecks[deckIndex].unlocked) {
                    // 1. If the slot is moving INTO the center, lerp to gold.
                    if (nextEffectiveIndex == centerIndex) {
                        int rateR = 32 * absf(slotColors[i][0] - 0xFF) / 255;
                        int rateG = 32 * absf(slotColors[i][1] - 0xD7) / 255;
                        int rateB = 32 * absf(slotColors[i][2] - 0x00) / 255;
                        if (rateR < 1) rateR = 1;
                        if (rateG < 1) rateG = 1;
                        if (rateB < 1) rateB = 1;
                        slotColors[i][0] = approach_s16_symmetric(slotColors[i][0], 0xFF, rateR);
                        slotColors[i][1] = approach_s16_symmetric(slotColors[i][1], 0xD7, rateG);
                        slotColors[i][2] = approach_s16_symmetric(slotColors[i][2], 0x00, rateB);
                    }
                    // 2. If not locked and moving TO an adjacent slot, lerp to white.
                    else if ((moveDirection == 1 && nextEffectiveIndex == centerIndex + 1) || (moveDirection == -1 && nextEffectiveIndex == centerIndex - 1)) {
                        int rateR = 32 * abs(slotColors[i][0] - 0xFF) / 255;
                        int rateG = 32 * abs(slotColors[i][1] - 0xFF) / 255;
                        int rateB = 32 * abs(slotColors[i][2] - 0xFF) / 255;
                        if (rateR < 1) rateR = 1;
                        if (rateG < 1) rateG = 1;
                        if (rateB < 1) rateB = 1;
                        slotColors[i][0] = approach_s16_symmetric(slotColors[i][0], 0xFF, rateR);
                        slotColors[i][1] = approach_s16_symmetric(slotColors[i][1], 0xFF, rateG);
                        slotColors[i][2] = approach_s16_symmetric(slotColors[i][2], 0xFF, rateB);
                    }
                    // 3. Otherwise (unlocked and not involved in the immediate center transition), lerp to white.
                    else {
                        int rateR = 32 * abs(slotColors[i][0] - 0xFF) / 255;
                        int rateG = 32 * abs(slotColors[i][1] - 0xFF) / 255;
                        int rateB = 32 * abs(slotColors[i][2] - 0xFF) / 255;
                        if (rateR < 1) rateR = 1;
                        if (rateG < 1) rateG = 1;
                        if (rateB < 1) rateB = 1;
                        slotColors[i][0] = approach_s16_symmetric(slotColors[i][0], 0xFF, rateR);
                        slotColors[i][1] = approach_s16_symmetric(slotColors[i][1], 0xFF, rateG);
                        slotColors[i][2] = approach_s16_symmetric(slotColors[i][2], 0xFF, rateB);
                    }
                }
            } else {
                slotColors[i][3] = approach_s16_symmetric(slotColors[i][3], 0, 11);
            }
        }
    }

    if (moveFrameCounter == 0) {
        isMoving = FALSE;
        textBlockY = 120.0f;
        deckOffset += moveDirection;
        scrollOffset = 0;

        for (int i = 0; i < NUM_SLOTS; i++) {
            int deckIndex = i + deckOffset;
            if (deckIndex >= 0) {
                deckBuffer[i] = starterDecks[deckIndex];
                dma_update_menu_card(card_deck_Mario_rgba16_rgba16, 3);
                dma_update_menu_card(card_2_deck_Mario_rgba16_rgba16, 3);
            } else {
                deckBuffer[i].nameID = DIALOG_202;
            }

            // Set final colors based on the updated deckBuffer and unlocked status
            if (!deckBuffer[i].unlocked) {
                slotColors[i][0] = 0xFF;
                slotColors[i][1] = 0x00;
                slotColors[i][2] = 0x00;
            } else if (i == centerIndex) {
                slotColors[i][0] = 0xFF;
                slotColors[i][1] = 0xD7;
                slotColors[i][2] = 0x00;
            } else if (i == centerIndex - 1 || i == centerIndex + 1) {
                slotColors[i][0] = 0xFF;
                slotColors[i][1] = 0xFF;
                slotColors[i][2] = 0xFF;
            } else {
                slotColors[i][0] = 0xFF;
                slotColors[i][1] = 0xFF;
                slotColors[i][2] = 0xFF;
            }
            slotColors[i][3] = opacityPattern[i];
        }
    }
}

void render_starter_deck_menu(s16 screenX, s16 screenY) {
    // gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    create_dl_ortho_matrix();
    gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, card1opacity / 2);
    gSPDisplayList(gDisplayListHead++, &background_blackBG_mesh);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    
    u8** dialogTable = segmented_to_virtual(seg2_dialog_table);
    s16 yPos = screenY;

    for (int i = 0; i < 7; i++) {
        float textBlockY = screenY;

        if (deckBuffer[i].nameID != DIALOG_202) {
            s32 firstDialogId;

            if (!deckBuffer[i].unlocked) {
                firstDialogId = DIALOG_203;
            } else if (!deckBuffer[i].beaten) {
                firstDialogId = DIALOG_204;
            } else {
                firstDialogId = DIALOG_205;
            }

            // Concatenate the strings into the corresponding buffer
            u8* concatenatedString;
            if (deckBuffer[i].unlocked) {
                concatenatedString = dialog_concatenate_two_static_fixed(i, firstDialogId, deckBuffer[i].nameID);
            } else {
                concatenatedString = dialog_concatenate_two_static_fixed(i, firstDialogId, DIALOG_252);
            }

            if (concatenatedString != NULL) {
                create_dl_translation_matrix(G_MTX_PUSH, screenX, textBlockY + (i * -16.0f) + scrollOffset, 0);
                gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
                gDPSetEnvColor(gDisplayListHead++, slotColors[i][0], slotColors[i][1], slotColors[i][2], slotColors[i][3]);
                //print_text_fmt_int(60, 120 + (16 * -i), "op %d", slotColors[i][3]);

                print_generic_string(0, 0, concatenatedString); // Use the returned pointer
                gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
            }

            textBlockY += 16.0f;
        }
    }
    create_dl_translation_matrix(MENU_MTX_PUSH, 85, 185, 5);
    create_dl_scale_matrix(MENU_MTX_PUSH, 2, 2, 2);
    gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, card1opacity);
    print_generic_string(1, -1, Text_Choose_Your_Deck);
    gDPSetEnvColor(gDisplayListHead++, 0xFF, 0xD7, 0x00, card1opacity);
    print_generic_string(0, 0, Text_Choose_Your_Deck);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    create_dl_translation_matrix(MENU_MTX_PUSH, 20, 75, 0);
    gDPSetEnvColor(gDisplayListHead++, 0xFF, 0xff, 0xff, card1opacity);
    switch (deckBuffer[3].enumID) {
        case STARTER_MARIO:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Mario_Description);
            } else {
                print_generic_string(0, 0, "Unlock Mario's Deck to view this description.");
            }
            break;
        case STARTER_LUIGI:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Luigi_Description);
            } else {
                print_generic_string(0, 0, Text_Luigi_Toad_Peach_Unlock);
            }
            break;
        case STARTER_TOAD:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Toad_Description);
            } else {
                print_generic_string(0, 0, Text_Luigi_Toad_Peach_Unlock);
            }
            break;
        case STARTER_PEACH:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Peach_Description);
            } else {
                print_generic_string(0, 0, Text_Luigi_Toad_Peach_Unlock);
            }
            break;
        case STARTER_YOSHI:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Yoshi_Description);
            } else {
                print_generic_string(0, 0, Text_Luigi_Toad_Peach_Unlock);
            }
            break;
        case STARTER_SONIC:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Sonic_Description);
            } else {
                if (starterDecks[5].unlocked){
                    print_generic_string(0, 0, Text_Sonic_Unlock);
                } else {
                    print_generic_string(0, 0, Text_Unknown_Unlock);
                }
            }
            break;
        case STARTER_BABY:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Baby_Description);
            } else {
                print_generic_string(0, 0, Text_Baby_Unlock);
            }
            break;
        case STARTER_FALLOUT:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Fallout_Description);
            } else {
                print_generic_string(0, 0, Text_Fallout_Pizza_May_Unlock);
            }
            break;
        case STARTER_PIZZA:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Pizza_Description);
            } else {
                print_generic_string(0, 0, Text_Fallout_Pizza_May_Unlock);
            }
            break;
        case STARTER_MAY:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_May_Description);
            } else {
                print_generic_string(0, 0, Text_Fallout_Pizza_May_Unlock);
            }
            break;
        case STARTER_SKELETON:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Skeleton_Description);
            } else {
                print_generic_string(0, 0, Text_Skeleton_Unlock);
            }
            break;
        case STARTER_ABC:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Abc_Description);
            } else {
                print_generic_string(0, 0, Text_Abc_Unlock);
            }
            break;
        case STARTER_DEMON:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Demon_Description);
            } else {
                print_generic_string(0, 0, Text_Demon_Unlock);
            }
            break;
        case STARTER_SIMPLE:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Simple_Description);
            } else {
                if (starterDecks[15].unlocked){
                    print_generic_string(0, 0, Text_Simple_Unlock);
                } else {
                    print_generic_string(0, 0, Text_Unknown_Unlock);
                }
            }
            break;
        case STARTER_WALKIES:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Walkies_Description);
            } else {
                print_generic_string(0, 0, Text_Walkies_Unlock);
            }
            break;
        case STARTER_TAS:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Tas_Description);
            } else {
                print_generic_string(0, 0, Text_Tas_Unlock);
            }
            break;
        case STARTER_CHAOS:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Chaos_Description);
            } else {
                print_generic_string(0, 0, Text_Chaos_Unlock);
            }
            break;
        case STARTER_GOLD:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Golden_Description);
            } else {
                print_generic_string(0, 0, Text_Golden_Unlock);
            }
            break;
        case STARTER_IRON:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Iron_Description);
            } else {
                print_generic_string(0, 0, Text_Iron_Unlock);
            }
            break;
        case STARTER_BOWSER:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Bowser_Description);
            } else {
                if (starterDecks[6].unlocked){
                    print_generic_string(0, 0, Text_Bowser_Unlock);
                } else {
                    print_generic_string(0, 0, Text_Unknown_Unlock);
                }
            }
            break;
        case STARTER_GLASS:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Glass_Description);
            } else {
                print_generic_string(0, 0, Text_Glass_Unlock);
            }
            break;
        case STARTER_DIZZY:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Dizzy_Description);
            } else {
                print_generic_string(0, 0, Text_Glass_Unlock);
            }
            break;
        case STARTER_WARIO:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Wario_Description);
            } else {
                if (starterDecks[10].unlocked){
                    print_generic_string(0, 0, Text_Wario_Unlock);
                } else {
                    print_generic_string(0, 0, Text_Unknown_Unlock);
                }
            }
            break;
        case STARTER_BOMB:
            if (deckBuffer[3].unlocked) {
                print_generic_string(0, 0, Text_Bomb_Description);
            } else {
                print_generic_string(0, 0, Text_Bomb_Unlock);
            }
            break;
        default:
            break;
    }
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    u8 strVal[8];
    print_generic_string(20, 50, Text_Total_Wins);
    int_to_str(save_file_get_win_count(), strVal);
    print_generic_string(77, 50, strVal);
    print_generic_string(20, 35, Text_Total_Losses);
    int_to_str(save_file_get_loss_count(), strVal);
    print_generic_string(85, 35, strVal);

    create_dl_translation_matrix(MENU_MTX_PUSH, 60, 105, 5);
    create_dl_scale_matrix(MENU_MTX_PUSH, 1, 1, 1);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, card1opacity);
    gSPDisplayList(gDisplayListHead++, &card_textbox_mesh);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
}

s16 cardX;
void handle_card_transition(s8 moveDirection) {
    if (moveDirection == 1) {
        if (moveFrameCounter == 8 || moveFrameCounter == 7) {
            card2opacity = 0;
            cardX = -50; 
        } else if (moveFrameCounter > 1) {
            if (cardX < 60) {
                cardX += 18;
            } else {
                cardX = 60;
            }
            if (card2opacity < 255) {
                card2opacity += 37;
            } else {
                card2opacity = 255;
            }
        } else {
          card2opacity = 0;
          cardX = 60;
        }

    } else if (moveDirection == -1) {
        if (moveFrameCounter == 8 || moveFrameCounter == 7) {
          card2opacity = 255;
          cardX = 60;  
        } else if (moveFrameCounter > 1){
            if (cardX > -50) { 
                cardX -= 16;
            } else {
                cardX = -50;
            }
            if (card2opacity > 0) {
                card2opacity -= 37;
            } else {
                card2opacity = 0; 
            }
        } else {
            card2opacity = 0;
            cardX = -50;
        }
    } else {
        card2opacity = 255;
        cardX = 60;
    }
    create_dl_translation_matrix(MENU_MTX_PUSH, cardX, 105, 0);
    create_dl_scale_matrix(MENU_MTX_PUSH, 1, 1, 1);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, card2opacity);
    gSPDisplayList(gDisplayListHead++, &card_2_textbox_mesh);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    //print_text_fmt_int(20,40,"frm %d", moveFrameCounter);
}



u8* dialog_concatenate_two_static_fixed(int slot, s32 dialog_id1, s32 dialog_id2) {
    u8 **dialogTable = segmented_to_virtual(seg2_dialog_table);
    u8 *dialog1_str = NULL;
    u8 *dialog2_str = NULL;

    if (slot < 0 || slot >= 7) {
        return NULL; // Invalid slot
    }

    // Retrieve the first dialog string
    if (dialog_id1 >= 0) {
        struct DialogEntry *srcDialog1 = segmented_to_virtual(dialogTable[dialog_id1]);
        if (srcDialog1 != NULL) {
            dialog1_str = segmented_to_virtual(srcDialog1->str);
        }
    }

    // Retrieve the second dialog string
    if (dialog_id2 >= 0) {
        struct DialogEntry *srcDialog2 = segmented_to_virtual(dialogTable[dialog_id2]);
        if (srcDialog2 != NULL) {
            dialog2_str = segmented_to_virtual(srcDialog2->str);
        }
    }

    // Calculate the lengths
    u16 len1 = 0;
    if (dialog1_str != NULL) {
        len1 = dialog_strlen((const char *)dialog1_str);
    }

    u16 len2 = 0;
    if (dialog2_str != NULL) {
        len2 = dialog_strlen((const char *)dialog2_str);
    }

    u16 total_length = len1 + len2 + 1; // Add 1 for the null terminator

    if (total_length > MAX_DECK_TEXT_LENGTH) {
        return NULL; // Indicate failure due to overflow
    }

    u8* targetBuffer = starterTextBuffers[slot];
    u16 current_offset = 0;

    // Copy the first dialog string
    if (dialog1_str != NULL) {
        memcpy(targetBuffer + current_offset, dialog1_str, len1 * sizeof(u8));
        current_offset += len1;
    }

    // Copy the second dialog string
    if (dialog2_str != NULL) {
        memcpy(targetBuffer + current_offset, dialog2_str, len2 * sizeof(u8));
        current_offset += len2;
    }

    // Add the null terminator
    targetBuffer[current_offset] = DIALOG_CHAR_TERMINATOR;

    return starterText[slot]; // Return the pointer from starterText
}

void fade_starter_menu_out() {
    switch (deckMenuState) {
        case 3:
            // renderHud = TRUE;
            gMarioState->controller = &gControllers[0];

            for (int i = 0; i < NUM_SLOTS; i++) {
                slotColors[i][3] = approach_s16_symmetric(slotColors[i][3], 0, 15);
            }  
            card1opacity = approach_s16_symmetric(card1opacity, 0, 15);

            //play a bunch of card flip sounds while choosing a new deck
            if(gGlobalTimer % 4 == 0) {
                if(random_u16() % 2 == 0) {
                    play_sound(SOUND_MENU_CARD_1, &gGlobalSoundSource); 
                }
                else {
                    play_sound(SOUND_MENU_CARD_2, &gGlobalSoundSource);
                }
            }

            if (slotColors[3][3] == 0){
                
                choose_starter_deck(selectedStarter);
                
                play_sound(SOUND_MENU_STAR_SOUND_LETS_A_GO, &gGlobalSoundSource); //let's a go!

                populate_luigi_shop();
                if (NPCMenu == TRUE){
                    init_event(EVENT_LUIGI);
                }
                deckMenuState = 0;
                starterMenuActive = FALSE;
            }
            break;
    }
    
}

//leave starter menu without choosing
void exit_starter_menu(void) {
    gMarioState->controller = &gControllers[0];

    for (int i = 0; i < NUM_SLOTS; i++) {
        slotColors[i][3] = approach_s16_symmetric(slotColors[i][3], 0, 15);
    }  
    card1opacity = approach_s16_symmetric(card1opacity, 0, 15);

    if (slotColors[3][3] == 0) {
        play_sound(SOUND_MENU_MESSAGE_NEXT_PAGE, &gGlobalSoundSource); //menu back sound
        if (NPCMenu == TRUE){
            if(gRunActive) {
                init_event(EVENT_LUIGI);
            }
            else {
                init_event(EVENT_LUIGI_RUN_NOT_STARTED);
            }
            
        }
        deckMenuState = 0;
        starterMenuActive = FALSE;
    }
    
}

void dma_update_menu_card(u8 texture, int index) {
    u32 tmem = 11520;
    u8* dest = segmented_to_virtual(texture); //card_deck_Mario_rgba16_rgba16

    u8* romStart;
    if (deckBuffer[index].unlocked){
        romStart = segmented_to_virtual(deck_face_textures) + (deckBuffer[index].enumID * tmem); 
    } else {
        romStart = segmented_to_virtual(active_card_face_textures) + (34 * tmem); 
    }
    u8* romEnd = romStart + tmem;

    dma_read(dest, romStart, romEnd);
}


void handle_starter_deck(){ 
    if (deckMenuState < 2){
        init_starter_deck_menu();
    }
    render_starter_deck_menu(130, 180); 
    if (deckMenuState == 2){
        update_starter_deck_menu_scroll();    
    }
    if (deckMenuState == 3) {
        fade_starter_menu_out(); //this is for having chosen a deck
    }
    if (deckMenuState == 4) {
        exit_starter_menu(); //this is if you backed out
    }
}

u8 horizontalIndex;
u8 *horizontalCards[9] = {
    &card_textbox_mesh,
    &card_2_textbox_mesh,
    &card_3_textbox_mesh,
    &card_4_textbox_mesh,
    &card_5_textbox_mesh,
    &card_6_textbox_mesh,
    &card_7_textbox_mesh,
    &card_8_textbox_mesh,
    &card_9_textbox_mesh,
};

void handle_luigi_shop(){
    if (luigiShopActive < 3){
        init_luigi_shop();
    }
    render_horizontal_cards(LuigiShop, SHOP_MAX); //pass argument here
    handle_luigi_shop_input(LuigiShop);

    if (luigiShopActive == 4){
        fade_horizontal_cards_out();
    }
}

u8 cardWidth = 62;
void init_luigi_shop(void){
    switch (luigiShopActive){
        case 1:
            card1opacity = 255;
            horizontalIndex = 0;
            memset(ShuffleDeck, 0, sizeof(ShuffleDeck));
            //dma_update_starter_menu_card(card_2_deck_Mario_rgba16_rgba16);
            play_sound(SOUND_MENU_MESSAGE_NEXT_PAGE, &gGlobalSoundSource);
            dma_update_horizontal_cards(LuigiShop);
            cardWidth = 0;
            luigiShopActive = 2;
            break;

        case 2:
            if (cardWidth < 62) {
                cardWidth +=4;
                if(gGlobalTimer % 4 == 0) {
                    play_sound(SOUND_MENU_CARD_1, &gGlobalSoundSource); //play a bunch of card flip sounds
                }
                
            } else {
                cardWidth = 62;
                luigiShopActive = 3;
                menuStall = FALSE;
            }
            break;
    }
}

void handle_luigi_shop_input(Card *deck){
    u8 deckSize = find_deck_size(MasterDeck, DECK_MAX);

    if (gPlayer1Controller->buttonPressed & A_BUTTON){
        if ((deck[horizontalIndex].card_type != TYPE_DEPLETED) && (deck[horizontalIndex].base_price <= gTotalCoins) && (deckSize < DECK_MAX)) {
            add_to_deck(MasterDeck, deck[horizontalIndex], DECK_MAX);
            gTotalCoins -= deck[horizontalIndex].base_price;

            if(deck[horizontalIndex].base_price < 0) {
                gTotalCollectedCoins += (-1 * deck[horizontalIndex].base_price);
            }
            else {
                gTotalSpentCoins += deck[horizontalIndex].base_price;
            }
            


            gMarioState->numCoins = 0; //make sure the coins count down
            save_file_update_total_coins();
            deck[horizontalIndex] = (Card){TYPE_DEPLETED, 0, 0, 0, 0, 0};
            dma_update_horizontal_cards(deck);
        }
        else {
            //couldn't afford it or it was already purchased (or you had too many cards)
            play_sound(SOUND_MENU_CAMERA_BUZZ, &gGlobalSoundSource);
        }
    }
    else if (gPlayer1Controller->buttonPressed & B_BUTTON){
        //close the shop menu
        luigiShopActive = 4;
    }
}
//62 is the optimal card spacing

void render_horizontal_cards(Card *deck, u8 maxLength) {
    static s16 currentOffsetX = 0;
    static s8 movementDirection = 0;
    static u8 centerYOffset = 25;
    static u8 sideYOffset = 0;
    static Bool8 isTransitioning = FALSE;
    static u8 movingCardIndex = 0;
    static s16 displayPrice;
    static u16 frame;
    static u8 priceFrame;
    char textBytes[16];

    u8 deckSize = find_deck_size(MasterDeck, DECK_MAX);

    if (deck[horizontalIndex].card_type != TYPE_DEPLETED) {
        priceFrame++;
        s16 priceDifference = abs(displayPrice - deck[horizontalIndex].base_price);
        s16 priceRate;

        if (priceDifference > 0) {
            priceRate = MAX(1, priceDifference / 10);
        } else {
            priceRate = 1; 
        }

        // Temporarily store the current display price
        s16 prevDisplayPrice = displayPrice;

        // Update the display price
        displayPrice = approach_s16_symmetric(displayPrice, deck[horizontalIndex].base_price, priceRate);
        if (priceFrame == 20){
            displayPrice = deck[horizontalIndex].base_price;
            priceFrame = 0;
        }

    }

    // Handle input for movement
    s8 nextHorizontalIndex = horizontalIndex;
    if (!isTransitioning && menuStall == FALSE) {
        frame = 0;
        if (gPlayer1Controller->rawStickX > 30) {
            nextHorizontalIndex++;
        } else if (gPlayer1Controller->rawStickX < -30) {
            nextHorizontalIndex--;
        }
    }

    // Check if the next index is out of bounds or invalid
    if ((nextHorizontalIndex < 0) || (nextHorizontalIndex >= maxLength) || (deck[nextHorizontalIndex].card_type == TYPE_EMPTY)) {
        movementDirection = 0;
    } else {
        // Handle movement input
        if (gPlayer1Controller->rawStickX > 30 && movementDirection == 0) {
            movementDirection = 1;
            priceFrame = 0;
            play_sound(SOUND_MENU_CARD_2, gGlobalSoundSource);
            isTransitioning = TRUE;
            movingCardIndex = 5; // card to the right
        } else if (gPlayer1Controller->rawStickX < -30 && movementDirection == 0) {
            movementDirection = -1;
            priceFrame = 0;
            play_sound(SOUND_MENU_CARD_2, gGlobalSoundSource);
            isTransitioning = TRUE;
            movingCardIndex = 3; // card to the left
        }
    }

    // Move the menu horizontally and Y offsets only during a transition
    if (isTransitioning){
        currentOffsetX -= movementDirection * 9;
        frame++;


        //Smoothly transition Y positions
        if (movingCardIndex != 0){   
            if (sideYOffset < 20){
             sideYOffset += 7;
            } else {
                sideYOffset = 20;
            }

            if (centerYOffset > 0){
                centerYOffset -= frame / 2;
            } else {
                centerYOffset = 0;
            }
        }


        // Check if movement completes a full cardWidth
        if (abs(currentOffsetX) >= cardWidth) {
            s8 nextHorizontalIndex = horizontalIndex + movementDirection;

            if (nextHorizontalIndex >= 0 && nextHorizontalIndex < 100) {
                currentOffsetX = 0;
                horizontalIndex = nextHorizontalIndex;
                dma_update_horizontal_cards(deck);

                movementDirection = 0;
                isTransitioning = FALSE;
                movingCardIndex = 0; // Reset the moving card index after the move
                centerYOffset = 25; // Reset center offset to upward
                sideYOffset = 0; // Reset side offset to flat
            }
            else {
                currentOffsetX = 0;
                movementDirection = 0;
                isTransitioning = FALSE;
                movingCardIndex = 0;
            }
        }
    }

    for (u8 i = 0; i < 9; i++) {
        s8 deckOffset = horizontalIndex + i - 4;
        if (deckOffset < 0 || deckOffset >= 100 || deck[deckOffset].card_type == TYPE_EMPTY) {
            continue;
        }

        f32 yOffset = 0;
        if (i == 4) {
            yOffset = centerYOffset;
        }
        else if (i == movingCardIndex && isTransitioning == TRUE) {
            yOffset = sideYOffset;
        }

        //draw card durabilities
        create_dl_translation_matrix(G_MTX_PUSH, 0, 80, 0);
        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, card1opacity);
        create_dl_translation_matrix(G_MTX_PUSH, (-112 + (cardWidth * i) + currentOffsetX), yOffset, 0);
        gSPDisplayList(gDisplayListHead++, horizontalCards[i]);
        
        if (deck[deckOffset].card_type == TYPE_ACTIVE) {
            u8 currentUses = deck[deckOffset].max_uses;
            u8 maxPossibleUses = Active_Cards[deck[deckOffset].enum_id].max_uses;
            if (maxPossibleUses == 1 || currentUses == maxPossibleUses) {
                print_set_envcolour(247, 198, 0, 255); // Gold
            } else {
                float ratio = (float)currentUses / maxPossibleUses;
                u8 redValue = (u8)(247 * (1.0f - ratio));
                u8 goldValue = (u8)(198 * ratio);
                print_set_envcolour(247, goldValue, 0, 255);
            }
            sprintf(textBytes, "<SIZE_200>%d", deck[deckOffset].max_uses);
            // Calculate x position based on card position
            s16 textX;
            if (deck[deckOffset].max_uses > 9){
                textX = 19 + (-112 + (cardWidth * i) + currentOffsetX);
            } else {
                textX = 20 + (-112 + (cardWidth * i) + currentOffsetX);
            }
            print_small_text(textX, 146 - yOffset, textBytes, PRINT_TEXT_ALIGN_CENTRE, PRINT_ALL, FONT_OUTLINE);
        }
        
        gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
        gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

        if (deck[horizontalIndex].card_type == TYPE_DEPLETED){
            if (luigiShopActive != 0){
                print_text(130,80,"Sold!");
            } else if (vivianMenuType == TYPE_ACTIVE){
                print_text(130,80,"Max!");
            } else if (vivianMenuType == TYPE_SPECIAL){
                print_text(130,80,"Burnt!");
            }
        }
        else if((luigiShopActive != 0) && (deckSize >= DECK_MAX)) {
            //too many cards to buy more from luigi
            print_text(130,80,"Full!");
        }
        else if (deck[horizontalIndex].base_price != 0){
            print_text_fmt_int(134,80,"$%d", displayPrice); //134 if we return to regular x
        }
        else if (luigiShopActive != 0){
                print_text(130,80,"Free!");
            } else if (vivianMenuType == TYPE_ACTIVE){
                print_text(133,80,"Max!");
            } else if (vivianMenuType == TYPE_SPECIAL){
                print_text(128,80,"Burnt!");
            }

        print_text(GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(22), 209, "$"); // 'Coin' glyph
        print_text(GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(38), 209 , "*"); // 'X' glyph
        print_text_fmt_int(GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(54), 209, "%d", gHudDisplay.coins); //draw the coins as if it were part of the normal hud

        gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, card1opacity);
        
        if (deck[horizontalIndex].card_type == TYPE_ACTIVE) {
            print_generic_string(get_str_x_pos_from_center(161, active_card_name_table[deck[horizontalIndex].enum_id], 10.0f), 174, active_card_name_table[deck[horizontalIndex].enum_id]);
            gDPSetEnvColor(gDisplayListHead++, 0xFF, 0xD7, 0x00, card1opacity);
            print_generic_string(get_str_x_pos_from_center(160, active_card_name_table[deck[horizontalIndex].enum_id], 10.0f), 175, active_card_name_table[deck[horizontalIndex].enum_id]);
        } 
        else if (deck[horizontalIndex].card_type == TYPE_PASSIVE) {
            print_generic_string(get_str_x_pos_from_center(161, passive_card_name_table[deck[horizontalIndex].enum_id], 10.0f), 174, passive_card_name_table[deck[horizontalIndex].enum_id]);
            gDPSetEnvColor(gDisplayListHead++, 0xFF, 0xD7, 0x00, card1opacity);
            print_generic_string(get_str_x_pos_from_center(160, passive_card_name_table[deck[horizontalIndex].enum_id], 10.0f), 175, passive_card_name_table[deck[horizontalIndex].enum_id]);
        }
        else if (deck[horizontalIndex].card_type == TYPE_SPECIAL) {
            print_generic_string(get_str_x_pos_from_center(161, special_card_name_table[deck[horizontalIndex].enum_id], 10.0f), 174, special_card_name_table[deck[horizontalIndex].enum_id]);
            gDPSetEnvColor(gDisplayListHead++, 0xFF, 0xD7, 0x00, card1opacity);
            print_generic_string(get_str_x_pos_from_center(160, special_card_name_table[deck[horizontalIndex].enum_id], 10.0f), 175, special_card_name_table[deck[horizontalIndex].enum_id]);
        } 
        else {
            //print_text(130,80,"Empty");
        }
        gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    
    }
}

void fade_horizontal_cards_out() {
    switch (luigiShopActive){
        case 4:
            card1opacity = approach_s16_symmetric(card1opacity, 0, 36);
            if (card1opacity == 0){
                save_file_save_deck(1); //save luigi's new deck to the savefile
                luigiShopActive = 0;
                init_event(EVENT_LUIGI);
        }
        break;
    }
}




void dma_update_horizontal_cards(Card *deck) {
    u32 tmem = 11520;
    u8 *romStart;
    u8 *romEnd;
    u8 dest;

    for (u8 i = 0; i < 9; i++) {
        // Calculate the corresponding deck index based on provided deck
        s8 deckOffset = horizontalIndex + i - 4; // Offset ensures the center card aligns with slot 

        // Set ROM start and end for the current card's texture
        if (deck[deckOffset].card_type == TYPE_ACTIVE){
            romStart = segmented_to_virtual(active_card_face_textures) + (deck[deckOffset].enum_id * tmem);
        } else if (deck[deckOffset].card_type == TYPE_PASSIVE){
            romStart = segmented_to_virtual(passive_card_face_textures) + (deck[deckOffset].enum_id * tmem);
        } else if (deck[deckOffset].card_type == TYPE_SPECIAL){
            romStart = segmented_to_virtual(special_card_face_textures) + (deck[deckOffset].enum_id * tmem);
        } else if (deck[deckOffset].card_type == TYPE_DEPLETED){
            if (luigiShopActive != 0){
            romStart = segmented_to_virtual(deck_face_textures) + (tmem * gLoadedCostume); //load the correct card back for the deck you're playing
            }
            if (vivianShopActive != 0){
            romStart = segmented_to_virtual(burnt_card_texture);
            }
        }
        romEnd = romStart + tmem;

        // Perform DMA to update the texture in TMEM
        switch (i) {
            case 0:
                dma_read(segmented_to_virtual(card_deck_Mario_rgba16_rgba16), romStart, romEnd);
                break;
            case 1:
                dma_read(segmented_to_virtual(card_2_deck_Mario_rgba16_rgba16), romStart, romEnd);
                break;
            case 2:
                dma_read(segmented_to_virtual(card_3_deck_Mario_rgba16_rgba16), romStart, romEnd);
                break;
            case 3:
                dma_read(segmented_to_virtual(card_4_deck_Mario_rgba16_rgba16), romStart, romEnd);
                break;
            case 4:
                dma_read(segmented_to_virtual(card_5_deck_Mario_rgba16_rgba16), romStart, romEnd);
                break;
            case 5:
                dma_read(segmented_to_virtual(card_6_deck_Mario_rgba16_rgba16), romStart, romEnd);
                break;
            case 6:
                dma_read(segmented_to_virtual(card_7_deck_Mario_rgba16_rgba16), romStart, romEnd);
                break;
            case 7:
                dma_read(segmented_to_virtual(card_8_deck_Mario_rgba16_rgba16), romStart, romEnd);
                break;
            case 8:
                dma_read(segmented_to_virtual(card_9_deck_Mario_rgba16_rgba16), romStart, romEnd);
                break;
            default:
                print_text_fmt_int(10, 30 + i * 10, "Invalid slot: %d", i);
                break;
        }
    }
}

void populate_luigi_shop(void){
    memset(LuigiShop, 0, sizeof(LuigiShop));
    //if the first card in the shop is empty, generate a new stock. otherwise, just use the one that's already there.
    if(LuigiShop[0].card_type == TYPE_EMPTY) {

        LuigiShop[0] = generate_card(TYPE_RANDOM, 0, 30, TRUE);

        LuigiShop[1] = generate_card(TYPE_RANDOM, 25, 75, TRUE);
        
        
        LuigiShop[2] = generate_card(TYPE_RANDOM, 0, 35, TRUE);
        if (((LuigiShop[2].enum_id == LuigiShop[0].enum_id) && (LuigiShop[2].card_type == LuigiShop[0].card_type)) || ((LuigiShop[2].enum_id == LuigiShop[1].enum_id) && (LuigiShop[2].card_type == LuigiShop[1].card_type)))
        {
            LuigiShop[2] = generate_card(TYPE_RANDOM, 0, 35, TRUE); //generate it again if it's a dupe
        }
        
        LuigiShop[4] = generate_card(TYPE_RANDOM, 15, 45, TRUE);

        //start offering higher value cards with higher starcounts
        if (gMarioState->numStars > 10) {
            // 10+ stars
            LuigiShop[3] = generate_card(TYPE_RANDOM, 35, 100, TRUE);
            LuigiShop[5] = generate_card(TYPE_RANDOM, -150, 25, TRUE);
        }
        else if(gMarioState->numStars > 5) {
            // 5-10 stars
            LuigiShop[3] = generate_card(TYPE_RANDOM, 35, 80, TRUE);
            LuigiShop[5] = generate_card(TYPE_RANDOM, -50, 25, TRUE);
        }
        else {
            // 0-5 stars
            LuigiShop[3] = generate_card(TYPE_RANDOM, 30, 60, TRUE);
            LuigiShop[5] = generate_card(TYPE_RANDOM, 0, 25, TRUE);
        }
        

        for (u8 i = 0; i < 8; i++){
            LuigiShop[i].card_flags |= FLAG_CARD_GENERATED;
            if (LuigiShop[i].card_type == TYPE_ACTIVE){
                LuigiShop[i].base_price = determine_card_value(Active_Cards[LuigiShop[i].enum_id].base_price, Active_Cards[LuigiShop[i].enum_id].min_uses, LuigiShop[i].max_uses);
            } else if (LuigiShop[i].card_type == TYPE_PASSIVE){
                LuigiShop[i].base_price = determine_card_value(Passive_Cards[LuigiShop[i].enum_id].base_price, Passive_Cards[LuigiShop[i].enum_id].min_uses, LuigiShop[i].max_uses);
            } else if (LuigiShop[i].card_type == TYPE_SPECIAL){
                LuigiShop[i].base_price = determine_card_value(Special_Cards[LuigiShop[i].enum_id].base_price, Special_Cards[LuigiShop[i].enum_id].min_uses, LuigiShop[i].max_uses);
            }
        }
        save_file_save_deck(1); //save luigi's deck (shop inventory)
    }
}

void init_vivian_menu(void){
    
    switch (vivianShopActive){
        case 1:
            card1opacity = 255;
            horizontalIndex = 0;
            //dma_update_starter_menu_card(card_2_deck_Mario_rgba16_rgba16);
            dma_update_horizontal_cards(ShuffleDeck);
            cardWidth = 0;
            vivianShopActive = 2;
            play_sound(SOUND_MENU_MESSAGE_NEXT_PAGE, &gGlobalSoundSource);
            break;
        case 2:
            if (cardWidth < 62){
                cardWidth +=4;
                if(gGlobalTimer % 4 == 0) {
                    play_sound(SOUND_MENU_CARD_1, &gGlobalSoundSource); //play a bunch of card flip sounds
                }
            }
            else {
                cardWidth = 62;
                vivianShopActive = 3;
                menuStall = FALSE;
            }
            break;
    }
}

void fade_vivian_cards_out() {
    switch (vivianShopActive){
        case 4:
        //renderHud = TRUE;
        //gMarioState->controller = &gControllers[0];
        card1opacity = approach_s16_symmetric(card1opacity, 0, 36);
        if (card1opacity == 0){
            vivianShopActive = 0;
            memset(ShuffleDeck, 0, sizeof(ShuffleDeck));
            save_file_save_deck(0); //update the saved masterdeck after leaving vivian's shop
            init_event(EVENT_VIVIAN);
            play_sound(SOUND_MENU_MESSAGE_NEXT_PAGE, &gGlobalSoundSource);
        }
        break;
    }
    
}

void masterdeck_fix_gaps(void) {
    u8 writeIndex = 0;
    u8 readIndex = 0;
    
    // Move valid cards up
    while (readIndex < DECK_MAX) {
        if (MasterDeck[readIndex].card_type != TYPE_EMPTY) {
            if (writeIndex != readIndex) {
                MasterDeck[writeIndex] = MasterDeck[readIndex];
            }
            writeIndex++;
        }
        readIndex++;
    }
    
    // Fill remaining slots with empty cards
    while (writeIndex < DECK_MAX) {
        MasterDeck[writeIndex] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
        writeIndex++;
    }
}
u8 activeCount = 0;
void handle_vivian_input(Card *deck){
    if (deck[horizontalIndex].card_type != TYPE_DEPLETED) {
        if (gPlayer1Controller->buttonPressed & A_BUTTON){
            if (deck[horizontalIndex].base_price <= gTotalCoins){
                switch (vivianMenuType){
                    case TYPE_SPECIAL: //burn
                        gTotalCoins -= deck[horizontalIndex].base_price;
                        gTotalSpentCoins += deck[horizontalIndex].base_price;
                        save_file_update_total_coins();

                        if (deck[horizontalIndex].card_type == TYPE_ACTIVE){
                            activeCount--;
                            if (activeCount <= 1){
                                vivianShopActive = 4;
                                MasterDeck[ShuffleDeck[horizontalIndex].min_uses] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
                                deck[horizontalIndex] = (Card){TYPE_DEPLETED, 0, 0, 0, 0, 0};
                                masterdeck_fix_gaps();
                            }
                        }
                        MasterDeck[ShuffleDeck[horizontalIndex].min_uses] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
                        deck[horizontalIndex] = (Card){TYPE_DEPLETED, 0, 0, 0, 0, 0};
                        play_sound(SOUND_AIR_BOWSER_SPIT_FIRE, &gGlobalSoundSource);
                        dma_update_horizontal_cards(deck);
                        break;
                    case TYPE_ACTIVE:
                        if (deck[horizontalIndex].max_uses < Active_Cards[deck[horizontalIndex].enum_id].max_uses){
                            gTotalCoins -= deck[horizontalIndex].base_price;
                            gTotalSpentCoins += deck[horizontalIndex].base_price;
                            save_file_update_total_coins();

                            deck[horizontalIndex].max_uses += 1;
                            if (deck[horizontalIndex].max_uses == Active_Cards[deck[horizontalIndex].enum_id].max_uses){
                                deck[horizontalIndex].base_price = 0;
                            }
                            else {
                                deck[horizontalIndex].base_price = ((abs(Active_Cards[deck[horizontalIndex].enum_id].base_price) / Active_Cards[deck[horizontalIndex].enum_id].max_uses) + 5);
                            }
                            MasterDeck[ShuffleDeck[horizontalIndex].min_uses].min_uses += 1;
                            MasterDeck[ShuffleDeck[horizontalIndex].min_uses].max_uses += 1;
                            play_sound(SOUND_GENERAL_COIN, &gGlobalSoundSource);
                            dma_update_horizontal_cards(deck);
                            
                        }
                        break;
                    case TYPE_PASSIVE:
                        if((gPermaPassives[0] != deck[horizontalIndex].enum_id) && (gPermaPassives[1] != deck[horizontalIndex].enum_id) && (gPermaPassives[2] != deck[horizontalIndex].enum_id) && (deck[horizontalIndex].enum_id != PASSIVE_EXODIA_5)) {
                            menuStall = TRUE;

                            gTotalCoins -= deck[horizontalIndex].base_price;
                            gTotalSpentCoins += deck[horizontalIndex].base_price;
                            save_file_update_total_coins();

                            gPermaPassives[gCurrNumPermaPassives] = deck[horizontalIndex].enum_id;
                            gCurrNumPermaPassives++;
                            save_file_save_laminated_passives();
                            MasterDeck[ShuffleDeck[horizontalIndex].min_uses] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
                            play_sound(SOUND_GENERAL_COIN, &gGlobalSoundSource);
                            vivianShopActive = 4;
                            masterdeck_fix_gaps();
                        }
                        else {
                            play_sound(SOUND_MENU_CAMERA_BUZZ, &gGlobalSoundSource); //not enough coins for that
                        }
                        break;
                }
                gMarioState->numCoins = 0; //make sure the coins count down
            }
            else {
                play_sound(SOUND_MENU_CAMERA_BUZZ, &gGlobalSoundSource); //not enough coins for that
            }
        }
    }
    if (gPlayer1Controller->buttonPressed & B_BUTTON){
        vivianShopActive = 4;
        masterdeck_fix_gaps();
    }
}

void handle_vivian_shop(void){
    if (vivianShopActive < 3){
        init_vivian_menu();
    }
    
    
    
    render_horizontal_cards(ShuffleDeck, DECK_MAX);
    handle_vivian_input(ShuffleDeck);
    
    if (vivianShopActive == 4){
        fade_vivian_cards_out();
    }
}



//debug functions

void debug_force_add_to_hand(void) {
    if (gPlayer1Controller->buttonPressed & L_TRIG){
    init_all_decks();
    add_to_deck(&PlayerHand, Passive_Cards[PASSIVE_COIN_MAGNET], DECK_MAX);
    }
}

void find_and_print_enum(Card *deck) {
    int found = 0; // Track if the enum value is found

    for (size_t i = 0; i < DECK_MAX; i++) {
        if (deck[i].enum_id == PASSIVE_COIN_MAGNET) {
            print_text(20,20,"Found card");
            found = 1;
        }
    }

    if (!found) {
        print_text(20,20,"No ");
    }
}

void debug_print_if_in_hand(u8 slot) { 
    switch (slot){
        case SLOT_A:
            if (PlayerHand[SLOT_A].card_type == TYPE_EMPTY){
                print_text(20,20,"Empty");
            } else {
                print_text(20,20,"A Card");
            }
            break;
        case SLOT_B:
            if (PlayerHand[SLOT_B].card_type == TYPE_EMPTY){
                print_text(20,20,"Empty");
            } else {
                print_text(20,20,"B Card");
            }
            break;
        case SLOT_R:
            if (PlayerHand[SLOT_R].card_type == TYPE_EMPTY){
                print_text(20,20,"Empty");
            } else {
                print_text(20,20,"R Card");
            }
            break;
        case SLOT_Z:
            if (PlayerHand[SLOT_Z].card_type == TYPE_EMPTY){
                print_text(20,20,"Empty");
            } else {
                print_text(20,20,"Z Card");
            }
            break;
        case SLOT_PASSIVE:
            if (PlayerHand[SLOT_PASSIVE].card_type == TYPE_EMPTY){
                print_text(20,20,"Empty");
            } else {
                print_text(20,20,"Passive Card");
            }
            break;
    }
}

void debug_print_deck_contents(Card *deck) {
    u8 size = find_deck_size(deck, DECK_MAX);
    for (u8 i = 0; i < size; i++) {
        print_text_fmt_int(200, 64+16*i, "tp %d", deck[i].card_type);
        print_text_fmt_int(250, 64+16*i, "id %d", deck[i].enum_id);
        if (deck[i].card_type != (TYPE_EMPTY)){
        print_text_fmt_int(174, 64+16*i, "s%d", i);
        }

        //print_text_fmt_int(10, 16*i, "tp %d", PlayerDeck[i].card_type);
        //print_text_fmt_int(60, 16*i, "id %d", PlayerDeck[i].enum_id);

        // print_text_fmt_int(200, 16*i, "tp %d", PlayerDeck[i].card_type);
        // print_text_fmt_int(250, 16*i, "id %d", PlayerDeck[i].enum_id);
    }
}

Bool8 check_for_passive(int passiveCard){
    
    if (gCurrLevelNum == LEVEL_HUBWORLD){
        return FALSE;
    }

    if (gCurrPassive == passiveCard){
        return TRUE;
    }

    u8 i;
    for(i = 0; i < maxPermaPassives; i++){
        if (gPermaPassives[i] == passiveCard) {
            return TRUE;
        }
    }

    return FALSE;
}

u8 check_for_passive_count(int passiveCard){
    u8 count = 0;

    if (gCurrLevelNum == LEVEL_HUBWORLD){
        return 0;
    }

    if (gCurrPassive == passiveCard){
        count++;
    }

    u8 i;
    for(i = 0; i < maxPermaPassives; i++){
        if (gPermaPassives[i] == passiveCard) {
            count++;
        }
    }

    return count;
}

Bool8 check_perma_passives(u8 id, Card cardToCheck){
    
    switch(id){
        case STARTER_TEST:
            if (cardToCheck.enum_id == PASSIVE_SPEED_UP){
                return TRUE;
            }
            break;
        case STARTER_LUIGI:
            if (cardToCheck.enum_id == PASSIVE_LUIGI_PHYSICS){
                return TRUE;
            }
            break;
        case STARTER_TOAD:
            if (cardToCheck.enum_id == PASSIVE_HIGH_GRAVITY || cardToCheck.enum_id == PASSIVE_SPEED_UP){
                return TRUE;
            }
            break;
        case STARTER_SONIC:
            if (cardToCheck.enum_id == PASSIVE_SONIC_RINGS || cardToCheck.enum_id == PASSIVE_SPEED_UP){
                return TRUE;
            }
            break;
        case STARTER_YOSHI:
            if (cardToCheck.enum_id == PASSIVE_YOSHI_SHOES) {
                return TRUE;
            }
            break;
        case STARTER_BABY:
            if (cardToCheck.enum_id == PASSIVE_STAR_MAGNET){
                return TRUE;
            }
            break;
        case STARTER_SKELETON:
            if (cardToCheck.enum_id == PASSIVE_HEALTH_DRAIN){
                return TRUE;
            }
            break;
        case STARTER_DEMON:
            if (cardToCheck.enum_id == PASSIVE_GREEN_DEMON || cardToCheck.enum_id == PASSIVE_COIN_MAGNET){
                return TRUE;
            }
            break;
        case STARTER_WALKIES:
            if (cardToCheck.enum_id == PASSIVE_WALKIES){
                return TRUE;
            }
            break;
        case STARTER_BOWSER:
            if (cardToCheck.enum_id == PASSIVE_SPEED_DOWN || cardToCheck.enum_id == PASSIVE_HIGH_GRAVITY || cardToCheck.enum_id == PASSIVE_2X_COINS){
                return TRUE;
            }
            break; 
        case STARTER_GLASS:
            if (cardToCheck.enum_id == PASSIVE_BRITTLE || cardToCheck.enum_id == PASSIVE_DELICATE) {
                return TRUE;
            }
            break;
        case STARTER_DIZZY:
            if (cardToCheck.enum_id == PASSIVE_DIZZY || cardToCheck.enum_id == PASSIVE_SINE_MOVESPEED) {
                return TRUE;
            }
            break;
        case STARTER_WARIO:
            if (cardToCheck.enum_id == PASSIVE_SPEED_DOWN || cardToCheck.enum_id == PASSIVE_HIGH_GRAVITY) {
                return TRUE;
            }
            break;
        case STARTER_BOMB:
            if (cardToCheck.enum_id == PASSIVE_BOMB_RAIN || cardToCheck.enum_id == PASSIVE_BOMB_JACKET) {
                return TRUE;
            }
            break;   
        case STARTER_IRON:
            if (cardToCheck.enum_id == PASSIVE_NO_HEAL) {
                return TRUE;
            }       
            break;    
    }

    return FALSE;
}


///Handle passives that otherwise can't be handled elsewhere. Called in Mario's update behavior function
void handle_passive_cards(void){
    
    int passiveToCheck;
    struct Object *obj;

    if (gCurrLevelNum == LEVEL_HUBWORLD){
        // discard_passive(gCurrPassive);
        // discard_passive(gPermaPassives[0]);
        // discard_passive(gPermaPassives[1]);
        // discard_passive(gPermaPassives[2]);
        return;
    }

    for(u8 i = 0; i <= maxPermaPassives; i++){
        if (i != maxPermaPassives){
            passiveToCheck = gPermaPassives[i];
        } else {
            passiveToCheck = gCurrPassive;
        }

        switch(passiveToCheck){
            case PASSIVE_GREEN_DEMON:
                if (gMarioState->health != 0 && find_object_with_behaviors_bparam(bhvGreenDemon, 0, 0) == NULL){
                    obj = spawn_object(gMarioState->marioObj, MODEL_1UP, bhvGreenDemon);
                    obj->oPosY += 320.0f;
                }
                break;
            
            case PASSIVE_GOOMBA_ARMY:
                if (gAreaUpdateCounter % 300 == 0){
                    for (u8 i = 0; i < 3; i++){
                        obj = try_to_spawn_object(300.0f, 1.0f, gMarioState->marioObj, MODEL_GOOMBA, bhvUnimportantGoomba);
                        
                        if (obj != NULL){    
                            obj->oPosX = gMarioState->pos[0] + (coss(gMarioState->faceAngle[1] + (i * degrees_to_angle(120))) * 600.f);
                            obj->oPosZ = gMarioState->pos[2] + (sins(gMarioState->faceAngle[1] + (i * degrees_to_angle(120))) * 600.f);
                            //goomba->oPosY = find_floor(goomba->oPosX, goomba->oPosY, goomba->oPosZ, &floor);
                        }
                    }
                }
                break;
            
            case PASSIVE_HEALTH_DRAIN:
                if (gMarioState->health > 0x0000){
                    gMarioState->health -= 0x0001;
                }

                break;
            
            case PASSIVE_HEALTH_REGEN:
                if(!(check_for_passive(PASSIVE_NO_HEAL))){
                    if (gMarioState->health > 0x0000 && gMarioState->health < 0x0880){
                        gMarioState->health += 0x0001;
                    }
                }
                break;
                
            case PASSIVE_SQUISHED:
                gMarioState->squishTimer = 30;
                break;
            
            case PASSIVE_BOMB_RAIN:
                //only try to spawn bombs if the object pool isn't close to full
                if ((gAreaUpdateCounter % 20 == 0) && (gPrevFrameObjectCount < (OBJECT_POOL_CAPACITY - 20))){
                    obj = try_to_spawn_object(1500.0f, 1.0f, gMarioState->marioObj, MODEL_BLACK_BOBOMB, bhvRainBobomb);
                    
                    if (obj != NULL){  
                        if (gMarioState->forwardVel > 18){
                            obj->oPosX = gMarioState->pos[0] + random_f32_around_zero(2000.0f);
                            obj->oPosZ = gMarioState->pos[2] + random_f32_around_zero(2000.0f);
                        } else {
                            obj->oPosX = gMarioState->pos[0] + random_f32_around_zero(800.0f);
                            obj->oPosZ = gMarioState->pos[2] + random_f32_around_zero(800.0f);
                        }
                        
                        //goomba->oPosY = find_floor(goomba->oPosX, goomba->oPosY, goomba->oPosZ, &floor);
                    }
                }
                break;
            
            case PASSIVE_HATLESS:
                gMarioState->flags &= ~MARIO_CAP_ON_HEAD & ~MARIO_CAP_IN_HAND; //no hat for you
                break;
            
            case PASSIVE_QUAKE_PRO:
                camera_approach_f32_symmetric_bool(&sFOVState.fov, 110.f, 8.0f);
                break;
            
            case PASSIVE_HOVERBOOTS:
                gMarioState->quicksandDepth = sins(gGlobalTimer * 0x400) * -10 - 15; //just a little hover
                break;
            
            case PASSIVE_BLACK_BARS:
                gBorderHeight = 40;
                gBorderWidth = 40;
                break;
            
            case PASSIVE_BLURRY_FRAMEBUFFER:
                gBorderWidth = 40;
                break;

            case PASSIVE_PORTRAIT_MODE:
                gBorderWidth = 80;
                break;
            
            case PASSIVE_MIRROR_MODE:
                gBorderWidth = 40;
                break;

        }
    }
}


//handles ending a passive effect when its card gets discarded
void discard_passive(u8 passiveID) {
    struct Object *obj;
    switch (passiveID)
    {
    case PASSIVE_NONE:
        //if there's no passive, then do nothing.
        break;
    case PASSIVE_GREEN_DEMON:
        /* despawn the green demon if there is one*/
        obj = find_object_with_behaviors_bparam(bhvGreenDemon, 0, 0);
        if(obj != NULL) {
            mark_obj_for_deletion(obj);
        }
        break;
    
    case PASSIVE_BLACK_BARS:
        /* set the black bars back to whatever they're supposed to be */
        if (!(gEmulator & EMU_CONSOLE)) {
            gBorderHeight = BORDER_HEIGHT_EMULATOR;
        } else {
            gBorderHeight = BORDER_HEIGHT_CONSOLE;
        }
        gBorderWidth = 0;
        break;
    
    case PASSIVE_BLURRY_FRAMEBUFFER:
        gBorderWidth = 0;
        break;
    
    case PASSIVE_PORTRAIT_MODE:
        gBorderWidth = 0;
        break;
    
    case PASSIVE_MIRROR_MODE:
        gBorderWidth = 0;
        break;
    

    case PASSIVE_HATLESS:
        /* Put mario's hat back on his head */
        gMarioState->flags |= MARIO_CAP_ON_HEAD;
        gMarioState->flags &= ~MARIO_CAP_IN_HAND;
        break;
    
    case PASSIVE_INVISIBLE:
        /* Make Mario visible once more (as long as he's not actually fading in)*/
        if((gMarioState->action != ACT_BEING_REMOVED_FROM_VOID) && (gMarioState->action != ACT_BEING_REMOVED_FROM_WATER) && (gMarioState->action != ACT_SAFEPOS_FADE_IN)) {
            gMarioState->fadeWarpOpacity = 255;
            gMarioState->flags &= ~MARIO_TELEPORTING;
        }
        break;
    }
}
            


extern void set_instrument(struct SequenceChannel *seqChannel, u8 instId);

extern u16 sRenderedFramebuffer;
extern RGBA16 gFramebuffers[3][SCREEN_WIDTH * SCREEN_HEIGHT];
extern struct SequenceQueueItem sBackgroundMusicQueue[6];

char *gFakeCauseDesc[18] = {
    "Interrupt",
    "TLB modification",
    "TLB exception on load",
    "TLB exception on store",
    "Address error on load",
    "Address error on store",
    "Bus error on inst.",
    "Bus error on data",
    "Failed Assert: See Assert Page",
    "Breakpoint exception",
    "Reserved instruction",
    "Coprocessor unusable",
    "Arithmetic overflow",
    "Trap exception",
    "Virtual coherency on inst.",
    "Floating point exception",
    "Watchpoint exception",
    "Virtual coherency on data",
};

//function names that the fake crash can be attributed to
char *gFakeFunctionName[10] = {
    "draw crash screen",
    "draw a card",
    "bhv tilting inverted pyramid loop",
    "draw fake crash screen",
    "UNKNOWN",
    "seq channel layer decay release intern",
    "mainsegmentstart",
    "real crash",
    "geo append display list",
    "func 802ad728",
};

void draw_fake_crash_context(s32 cause) {
    crash_screen_draw_rect(25, 8, 270, 12);
    crash_screen_print(30, 10, "Page:00                L/Z: Left   R: Right");
    crash_screen_draw_rect(15, 20, 270, 210);
    crash_screen_print(30, 20, "THREAD:5  (%s)", gFakeCauseDesc[cause]);
    crash_screen_print(30, 30, "PC:8023BED8H   SR:2000FF03H   VA:00000120H");
    osWritebackDCacheAll();
    crash_screen_draw_rect(15, 45, 270, 185);
    
    crash_screen_print(30, 40, "CRASH AT: %s", gFakeFunctionName[(random_u16() % 10)]); //function name that "crashed"
    
    crash_screen_print(30,  50, "AT:00000001H   V0:00000000H   V1:00000000H");
    crash_screen_print(30,  60, "A0:00000000H   A1:10000000H   A2:00000005H");
    crash_screen_print(30,  70, "A3:8027AF88H   T0:8027AF50H   T1:00000002H");
    crash_screen_print(30,  80, "T2:00001A00H   T3:00000202H   T4:00000103H");
    crash_screen_print(30,  90, "T5:E200001CH   T6:8048226CH   T7:00000000H");
    crash_screen_print(30, 100, "S0:00000003H   S1:0000000AH   S2:80280000H");
    crash_screen_print(30, 110, "S3:8027AF50H   S4:80270000H   S5:80270000H");
    crash_screen_print(30, 120, "S6:80270000H   S7:80280000H   T8:FFFFE890H");
    crash_screen_print(30, 130, "T9:00000960H   GP:00000000H   SP:8004FE70H");
    crash_screen_print(30, 140, "S8:8027878CH   RA:80219384H");
    
    crash_screen_print(30, 155, "FPCSR:01000800H");

    osWritebackDCacheAll();
    crash_screen_print( 30, 170, "F00:000003C0D");
    crash_screen_print(120, 170, "F02:4.000E+00");
    crash_screen_print(210, 170, "F04:FFFFE683D");
    crash_screen_print( 30, 180, "F06:00001B8AD");
    crash_screen_print(120, 180, "F08:00000108D");
    crash_screen_print(210, 180, "F10:FFFFE3EBD");
    crash_screen_print( 30, 190, "F12:0000191AD");
    crash_screen_print(120, 190, "F14:0000007BD");
    crash_screen_print(210, 190, "F16:FFFFE67FD");
    crash_screen_print( 30, 200, "F18:-1.797E+02");
    crash_screen_print(120, 200, "F20:0.000E+00");
    crash_screen_print(210, 200, "F22:0.000E+00");
    crash_screen_print( 30, 210, "F24:0.000E+00");
    crash_screen_print(120, 210, "F26:0.000E+00");
    crash_screen_print(210, 210, "F28:0.000E+00");
    crash_screen_print( 30, 220, "F30:0.000E+00");
}


void framebuffer_effect_monochrome(s32 x, s32 y, s32 w, s32 h) {
    u32 *ptr;
    s32 fbNum;
    s32 i, j;
    u32 r, g;

    osWritebackDCacheAll();
    // fbNum = sRenderedFramebuffer;
    fbNum = sRenderingFramebuffer;

    ptr = ((RGBA16 *) gFramebuffers[fbNum]) + 0x3200; //starts at line 40
    for (i = 0; i < h; i+=2) {
        for (j = 0; j < w; j++) {
            //og algorithm
            *ptr = ((*ptr & 0xF801F801)); //r
            *ptr |= (*ptr >> 5) | (*ptr >> 10); //gb

            //alt algorithm (a little slower)
            // r = ((*ptr & 0xE700E700) >> 2);
            // g = r & 0x07C007C0; //mask out the red channel
            // g = g + g + g;
            // *ptr = (g << 5) + r;
            
            // *ptr |= (*ptr >> 5) | (*ptr >> 10) | 1; //gb

            ptr++;
        }
        // ptr += SCREEN_WIDTH - w;
    }
    
}

//just halves the resolution instead of doing a proper blur
void framebuffer_effect_blurry(s32 x, s32 y, s32 w, s32 h) {
    u32 *ptr;
    u32 *ptr2;
    s32 fbNum;
    s32 i, j;

    osWritebackDCacheAll();
    fbNum = sRenderingFramebuffer;

    ptr = ((RGBA16 *) gFramebuffers[fbNum]) + 0; //starts at line 0
    ptr2 = ((RGBA16 *) gFramebuffers[fbNum]) + SCREEN_WIDTH; //start one row down
    for (i = 0; i < h; i+=2) {
        for (j = 0; j < w; j+=2) {

            *ptr = ((*ptr & 0xFFFF0000)); //rgba 0000
            *ptr = *ptr | ((*ptr) >> 16); //copy one pixel to its neighbor

            *ptr2 = *ptr; //copy those two down

            ptr+=1;
            ptr2+=1;
        }
        ptr = ((RGBA16 *) gFramebuffers[fbNum]) + (i * SCREEN_WIDTH); //starts at line 0
        ptr2 = ((RGBA16 *) gFramebuffers[fbNum]) + ((i + 1) * SCREEN_WIDTH); //start one row down
    }
    
}

//mirrors the rendered image horizontally
void framebuffer_effect_mirror(s32 x, s32 y, s32 w, s32 h) {
    u32 *ptr;
    u32 *ptr2;
    s32 fbNum;
    s32 i, j;
    u32 tempPixel;

    osWritebackDCacheAll();
    fbNum = sRenderingFramebuffer;

    ptr = ((RGBA16 *) gFramebuffers[fbNum]) + 0; //starts at line 0
    ptr2 = ((RGBA16 *) gFramebuffers[fbNum]) + SCREEN_WIDTH - 2; //start at the other end of line 0
    for (i = 0; i < h; i++) {
        for (j = 0; j < (w/4); j++) {

            //swap the halfwords for the leftmost two pixels and store them in the tempPixel
            tempPixel = ((*ptr & 0xFFFF0000) >> 16);
            tempPixel |= ((*ptr & 0x0000FFFF) << 16);

            //move and swap the rightmost pixels to the leftmost
            *ptr = ((*ptr2 & 0xFFFF0000) >> 16);
            *ptr |= ((*ptr2 & 0x0000FFFF) << 16);
            
            *ptr2 = tempPixel;
            
            ptr+=1;
            ptr2-=1;
        }
        ptr = ((RGBA16 *) gFramebuffers[fbNum]) + (i * SCREEN_WIDTH);
        ptr2 = ((RGBA16 *) gFramebuffers[fbNum]) + (i * SCREEN_WIDTH) + SCREEN_WIDTH - 2;
    }
}


void handle_special_cards(Card card){
    struct Object *obj;
    struct SequencePlayer *seqPlayer = &gSequencePlayers[0];
    struct SequencePlayer *seqPlayerEnv = &gSequencePlayers[1];
    
    struct SequenceChannel *seqChannel;
    

    switch(card.enum_id){
        case SPECIAL_1_HEALTH:
            gMarioState->health = 0x0100;
            play_sound(SOUND_MARIO_OOOF, gGlobalSoundSource);
            break;
        
        case SPECIAL_3_CHUCKYA:
            for (u8 i = 0; i < 3; i++){
                obj = try_to_spawn_object(300.0f, 1.0f, gMarioState->marioObj, MODEL_CHUCKYA, bhvCardChuckya);

                if (obj != NULL){    
                    obj->oPosX = gMarioState->pos[0] - (coss(gMarioState->faceAngle[1] + (i * degrees_to_angle(120))) * 600.f);
                    obj->oPosZ = gMarioState->pos[2] - (sins(gMarioState->faceAngle[1] + (i * degrees_to_angle(120))) * 600.f);
                    //goomba->oPosY = find_floor(goomba->oPosX, goomba->oPosY, goomba->oPosZ, &floor);
                }

            }

            break;
        
        case SPECIAL_URGH:
            try_to_spawn_object(1000.0f, 1.0f, gMarioState->marioObj, MODEL_CARD_THWOMP, bhvCardThwomp);
            break;

        case SPECIAL_MAD_PIANO:
            obj = try_to_spawn_object(300.0f, 1.0f, gMarioState->marioObj, MODEL_CARD_MAD_PIANO, bhvCardMadPiano);
            if (obj != NULL){    
                obj->oPosX = gMarioState->pos[0] - (sins(gMarioState->faceAngle[1]) * 500.f);
                obj->oPosZ = gMarioState->pos[2] - (coss(gMarioState->faceAngle[1]) * 500.f);
            }
            break;
        
        case SPECIAL_SNOWMAN_FIRING_SQUAD:
            for (u8 i = 0; i < 3; i++){
                obj = try_to_spawn_object(160.0f, 1.0f, gMarioState->marioObj, MODEL_CARD_SNOWMAN, bhvCardSnowman);
                if (obj != NULL){
                    obj->oPosX = gMarioState->pos[0] + (sins(gMarioState->faceAngle[1] - degrees_to_angle(15) + (i * degrees_to_angle(15))) * 500.f);
                    obj->oPosZ = gMarioState->pos[2] + (coss(gMarioState->faceAngle[1] - degrees_to_angle(15) + (i * degrees_to_angle(15))) * 500.f);
                }
            }
            break;
        
        case SPECIAL_ALT_INSTRUMENTS:
            //mario choir
            stop_sounds_in_continuous_banks(); //stop all the instruments now we got new ones
            audio_signal_game_loop_tick();
            play_sound(SOUND_MARIO_HERE_WE_GO, gGlobalSoundSource); //noise the card makes

            for (u8 i = 0; i < CHANNELS_MAX; i++) {
                
                //SEQ_PLAYER_LEVEL
                seqChannel = seqPlayer->channels[i];
                
                //don't change percussion instruments
                if(seqChannel->instrument != 1) {
                    seqChannel->bankId = 0x08; //set the channel's bank to 08_mario
                    set_instrument(seqChannel, (i % 2)); //set all channels' instrument to yah, wah, or hoo
                }
                else {
                    //leave drums alone, but make them a little quieter
                    seqChannel->volumeScale = 0.8f;
                }

                //and do the same for SEQ_PLAYER_ENV
                seqChannel = seqPlayerEnv->channels[i];
                
                //don't change percussion instruments
                if(seqChannel->instrument != 1) {
                    seqChannel->bankId = 0x08; //set the channel's bank to 08_mario
                    set_instrument(seqChannel, (i % 2)); //set all channels' instrument to yah, wah, or hoo
                }
                else {
                    //leave drums alone, but make them a little quieter?
                    seqChannel->volumeScale = 0.8f;
                }
                
                
                
            }
            break;
        
        case SPECIAL_CRASH_SCREEN:
            stop_sounds_in_continuous_banks();
            gSequencePlayers[0].muted = TRUE;
            gSequencePlayers[1].muted = TRUE;
            audio_signal_game_loop_tick();
            crash_screen_sleep(200);
            play_sound(SOUND_MARIO_WAAAOOOW, gGlobalSoundSource);
            audio_signal_game_loop_tick();
            
            
            draw_fake_crash_context(random_u16() % 18); //pick a random cause for the crash
            //todo: draw the actual fake crash screen text
            osWritebackDCacheAll();
            osViBlack(FALSE);
            osViSwapBuffer((RGBA16 *) gFramebuffers[sRenderedFramebuffer]);

            crash_screen_sleep(5000 + ((random_u16() % 1000) - 500)); //add a random offset to the duration
            gSequencePlayers[0].muted = FALSE;
            gSequencePlayers[1].muted = FALSE;
            audio_signal_game_loop_tick();
            play_sound(SOUND_MM2_LAUGH, gGlobalSoundSource); //lol
            break;
        
        case SPECIAL_TEXTBOX:
            level_set_transition(-1, NULL);
            //0 to 169
            create_dialog_box(random_u16() % DIALOG_170);
            break;
        
        case SPECIAL_UNO_SHUFFLE:
            //put the hand at the end of the deck
            //remove the cards from the hand

            add_to_deck(PlayerDeck, PlayerHand[0], DECK_MAX);
            PlayerHand[0] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};

            if (!(gLoadedCostume == STARTER_ABC && PlayerHand[1].enum_id == ACTIVE_CARD_BUTTON_LOCK)) {
                add_to_deck(PlayerDeck, PlayerHand[1], DECK_MAX);
                PlayerHand[1] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
            }
            
            add_to_deck(PlayerDeck, PlayerHand[2], DECK_MAX);
            PlayerHand[2] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};

            add_to_deck(PlayerDeck, PlayerHand[3], DECK_MAX);
            PlayerHand[3] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};

            add_to_deck(PlayerDeck, PlayerHand[SLOT_PASSIVE], DECK_MAX);
            PlayerHand[SLOT_PASSIVE] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0};
            discard_passive(gCurrPassive);
            gCurrPassive = 0; //removed passive card from the hand so reset gCurrPassive

            //shuffle the deck, don't do a rigged shuffle since this is mid-run
            shuffle(PlayerDeck, FALSE);

            play_sound(SOUND_OBJ_MRI_DEATH, gGlobalSoundSource); //noise the card makes
            break;
        
        case SPECIAL_REPAIR_ALL_CARDS:
            for (u8 i = 0; i < 4; i++)
            {
                PlayerHand[i].min_uses = PlayerHand[i].max_uses; 
            }
            break;
        
        case SPECIAL_PITFALL:
            if (gMissionTimerRunning){
                mario_set_forward_vel(gMarioState, 0.0f);
                gMarioState->vel[1] = 0.0f;
                gMarioState->fadeWarpOpacity = 0xFF;
                gMarioState->flags &= ~(MARIO_TELEPORTING);
                // HackerSM64 2.1: This check fixes the ledgegrab downwarp after being pushed off a ledge.
                gMarioState->pos[1] = gMarioState->floorHeight;

                vec3f_copy(gMarioState->marioObj->header.gfx.pos, gMarioState->pos);
                vec3s_set(gMarioState->marioObj->header.gfx.angle, 0, gMarioState->faceAngle[1], 0);
                play_sound(SOUND_MENU_ENTER_HOLE, gGlobalSoundSource); 
                set_mario_action(gMarioState, ACT_HEAD_STUCK_IN_GROUND, 0);
            }
            break;
        
        case SPECIAL_BATTLE_BUS:
            if (gMissionTimerRunning){
                gMarioState->pos[1] = 16000.0f;

                //make sure mario's not teleporting
                gMarioState->fadeWarpOpacity = 0xFF;
                gMarioState->flags &= ~(MARIO_TELEPORTING);

                //make sure mario's made visible
                gMarioState->marioObj->header.gfx.node.flags |= GRAPH_RENDER_ACTIVE;
                gMarioState->statusForCamera->cameraEvent = CAM_EVENT_NONE;

                play_sound(SOUND_MARIO_WAAAOOOW, gGlobalSoundSource);
                set_mario_action(gMarioState, ACT_VERTICAL_WIND, 0);
            }
            break;
        
        case SPECIAL_PIZZA_TIME:
            
            if (gCurrLevelNum == LEVEL_BITDW || gCurrLevelNum == LEVEL_BITFS || gCurrLevelNum == LEVEL_BITS){
                gPizzaTimer = 30 * 60 * 6; //6 minutes
            } else {
                gPizzaTimer = 30 * 60 * 2; //2 minutes
            }
            
            play_pizza_time_fanfare();
            gPizzaTimeActive = TRUE;
            gSequencePlayers[SEQ_PLAYER_LEVEL].tempo *= 1.5f;
            break;
    }

}
