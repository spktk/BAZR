// grill_door.inc.c

struct OpenableGrill {
    s16 halfWidth;
    ModelID16 modelID;
    const Collision *collision;
};

struct OpenableGrill gOpenableGrills[] = {
    { 320, MODEL_BOB_BARS_GRILLS, bob_seg7_collision_gate },
    { 410, MODEL_HMC_RED_GRILLS,  hmc_seg7_collision_grill_door }
};

void bhv_openable_cage_door_loop(void) {
    if (o->oAction == OPENABLE_GRILL_DOOR_ACT_CLOSED) {
        if (o->parentObj->oOpenableGrillIsOpen) {
            o->oAction++;
        }
    } else if (o->oAction == OPENABLE_GRILL_DOOR_ACT_OPENING) {
        if (o->oTimer < 64) {
            o->oMoveAngleYaw -= o->oBehParams2ndByte * 0x100;
        } else {
            o->oAction++;
        }
    }
}

void bhv_openable_grill_loop(void) {
    struct Object *grillObj;
    s32 grillIdx;

    switch (o->oAction) {
        case OEPNABLE_GRILL_ACT_SPAWN:
            grillIdx = o->oBehParams2ndByte;

            grillObj = spawn_object_relative(-1, gOpenableGrills[grillIdx].halfWidth, 0, 0, o,
                                             gOpenableGrills[grillIdx].modelID, bhvOpenableCageDoor);
            grillObj->oMoveAngleYaw += 0x8000;
            obj_set_collision_data(grillObj, gOpenableGrills[grillIdx].collision);

            grillObj = spawn_object_relative(1, -gOpenableGrills[grillIdx].halfWidth, 0, 0, o,
                                             gOpenableGrills[grillIdx].modelID, bhvOpenableCageDoor);
            obj_set_collision_data(grillObj, gOpenableGrills[grillIdx].collision);

            o->oAction++;
            break;

        case OEPNABLE_GRILL_IDLE_CLOSED:
            if ((o->oOpenableGrillFloorSwitchObj = cur_obj_nearest_object_with_behavior(bhvFloorSwitchGrills)) != NULL) {
                o->oAction++;
            }
            break;

        case OEPNABLE_GRILL_OPENING:
            grillObj = o->oOpenableGrillFloorSwitchObj;

            if (grillObj->oAction == OPENABLE_GRILL_DOOR_ACT_OPEN) {
                o->oOpenableGrillIsOpen = TRUE;
                cur_obj_play_sound_2(SOUND_GENERAL_CAGE_OPEN);
                o->oAction++;

                // Only play the jingle once
                if (o->oBehParams2ndByte != 0) {
                    play_puzzle_jingle();
                }
            }
            break;

        case OEPNABLE_GRILL_IDLE_OPEN:
            break;
    }
}



//GBK red coin gate

void bhv_gbk_openable_grill_loop(void) {
    struct Object *grillObj;
    s32 grillIdx;

    switch (o->oAction) {
        case 0:
            if ((o->oOpenableGrillFloorSwitchObj = cur_obj_nearest_object_with_behavior(bhvFloorSwitchGrills)) != NULL) {
                o->oAction++;
            }
            break;

        case 1:
            grillObj = o->oOpenableGrillFloorSwitchObj;

            if (grillObj->oAction == OPENABLE_GRILL_DOOR_ACT_OPEN) {
                o->oOpenableGrillIsOpen = TRUE;
                cur_obj_play_sound_2(SOUND_GENERAL_CAGE_OPEN);
                o->oAction++;

                // Only play the jingle once
                if (o->oBehParams2ndByte != 0) {
                    play_puzzle_jingle();
                }
            }
            break;

        case 2:
            //slide up to open
            o->oVelY = approach_f32_asymptotic(o->oVelY, 20.0f, 0.5f);
            o->oPosY += o->oVelY; 

            if(o->oPosY > (4728.0f+500.0f-688.7f)) {
                o->oPosY = (4728.0f+500.0f-688.7f); //lol
                o->oVelY = 0;
                o->oAction++;
                cur_obj_play_sound_2(SOUND_GENERAL_ELEVATOR_WOBBLE_LOWPRIO);
            }
            break;
        
        case 3:
            //idle open forevermore
            break;
    }
}
