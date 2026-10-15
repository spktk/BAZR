// cannon.inc.c

void bhv_cannon_closed_init(void) {
    if(cur_obj_has_behavior(bhvCannonClosedInert)) {
        o->oAnimState = 1; //set inert cannon lids to the corect geo switch state
    }
    else {
        o->oAnimState = 0;
    }
}

void cannon_door_act_opening(void) {
    struct Object *obj;
    if (o->oTimer == 0) {
        cur_obj_play_sound_2(SOUND_GENERAL_CANNON_UP);
        cur_obj_play_sound_2(SOUND_GENERAL2_ROTATING_BLOCK_CLICK); //clunk when starting to move
    }

    if (o->oTimer < 30) {
        o->oVelY = -8.0f;
        o->oPosY += o->oVelY;
        o->oVelX = 0.0f;
    }
    else if (o->oTimer < 34) {
        o->oVelY = 0;
    }
    else if (o->oTimer == 34) {
        cur_obj_play_sound_2(SOUND_GENERAL2_ROTATING_BLOCK_CLICK); //clunk when reaching the bottom
        obj = spawn_object(o, MODEL_CARD, bhvCardPickup);

        obj->oPosX = o->oPosX;
        obj->oPosY = o->oPosY + 15;
        obj->oPosZ = o->oPosZ;

        obj->oHomeX = o->oHomeX;
        obj->oHomeY = o->oHomeY;
        obj->oHomeZ = o->oHomeZ;

        obj->oAction = 3;
    }
    else if (o->oTimer < 64) {
        
        o->oVelY = 8.0f;
        o->oPosY += o->oVelY;
    }
    else if (o->oTimer == 80) {
        o->oAnimState = 1; //inert texture
        o->oAction = CANNON_TRAP_DOOR_ACT_CLOSED; //never open again
        cur_obj_play_sound_2(SOUND_GENERAL2_ROTATING_BLOCK_CLICK); //clunk when getting back to the top
        return;
    }
}

void bhv_cannon_closed_loop(void) {
    switch (o->oAction) {
        case CANNON_TRAP_DOOR_ACT_CLOSED:
            o->oVelX = 0.0f;
            o->oVelY = 0.0f;
            o->oDrawingDistance = 4000.0f;
            break;

        case CANNON_TRAP_DOOR_ACT_CAM_ZOOM:
            if (o->oTimer == 60) {
                o->oAction = CANNON_TRAP_DOOR_ACT_OPENING;
            }
            o->oDrawingDistance = 20000.0f;
            break;

        case CANNON_TRAP_DOOR_ACT_OPENING:
            cannon_door_act_opening();
            break;

        case 3:
            //if the card has been collected, don't open
            if(save_file_get_course_card_collected()) {
                o->oAction = CANNON_TRAP_DOOR_ACT_CLOSED; //stay closed
            }
            else {
                o->oAction = CANNON_TRAP_DOOR_ACT_CAM_ZOOM; //start openingg    
            }
            
            break;
    }
}
