

//10 frames of moving upwards and scaling up to full size
//80 frames of laughing
//5 frames of fading away before despawn

void bhv_maker_spam_init(void) {
    u32 i;
    struct Object *particle;
    
    switch(random_u16() % 8) {
        case 0:
            //laughing
            create_sound_spawner(SOUND_MM2_LAUGH);
            for (i = 0; i < 3; i++) {
                particle = spawn_object(o, MODEL_LIPS, bhvLaughParticle);
                particle->oVelX = random_f32_around_zero(200.0f);
                particle->oVelY = random_f32_around_zero(200.0f) + 300.0f;
                particle->oVelZ = random_f32_around_zero(200.0f);
                particle->oAnimState = random_u16() % 4;
                particle->oTimer = random_u16() % 4; //add a little random offset to the timer
            }
            break;
        case 1:
            //baby
            create_sound_spawner(SOUND_MM2_BABY);
            particle = spawn_object(o, MODEL_MAKER_SPRITE, bhvMakerSpriteParticle);
            particle->oAnimState = 0; //Baby face
            particle->oPosY += 80.0f;
            break;
        case 2:
            //pig
            create_sound_spawner(SOUND_MM2_PIGFART);
            particle = spawn_object(o, MODEL_MAKER_SPRITE, bhvMakerSpriteParticle);
            particle->oAnimState = 1; //pig
            particle->oAction = 3;
            particle->oVelY = 25.0f;
            particle->oPosY += 50.0f;
            break;
        case 3:
            //ding dong
            create_sound_spawner(SOUND_MM2_DINGDONG);
            particle = spawn_object(o, MODEL_MAKER_BUBBLE, bhvMakerBubbleParticle);
            particle->oAnimState = 0; //dingdong
            break;
        case 4:
            //wrong
            create_sound_spawner(SOUND_MM2_INCORRECT_BUZZER);
            particle = spawn_object(o, MODEL_MAKER_BUBBLE, bhvMakerBubbleParticle);
            particle->oAnimState = 1; //wrong
            break;
        case 5:
            //yay
            create_sound_spawner(SOUND_MM2_YAY);
            for (i = 0; i < 3; i++) {
                particle = spawn_object(o, MODEL_MAKER_SPRITE, bhvMakerSpriteParticle);
                particle->oPosX += random_f32_around_zero(250.0f);
                particle->oPosY += random_f32_around_zero(100.0f) + 150.0f;
                particle->oPosZ += random_f32_around_zero(250.0f);
                particle->oAnimState = 2; //musicnote

                particle->oChuckyaSubActionTimer = random_f32_around_zero(5.0f) - 6; //random range from -11 to -1
                particle->oAction = 5;
                particle->oVelY = 25.0f;
                particle->oPosY += 50.0f;
            }
            break;
        case 6:
            //aww
            create_sound_spawner(SOUND_MM2_AWW);
            for (i = 0; i < 3; i++) {
                particle = spawn_object(o, MODEL_MAKER_SPRITE, bhvMakerSpriteParticle);
                particle->oPosX += sins(DEGREES(120) * i) * 180.0f;
                particle->oPosY += 180.0f;
                particle->oPosZ += coss(DEGREES(120) * i) * 180.0f;
                particle->oAnimState = 3; //darkswirl
            }
            break;
        case 7:
            //scream
            create_sound_spawner(SOUND_MM2_SCREAM);
            cur_obj_shake_screen(SHAKE_POS_SMALL);
        default:
            break;

    }
        

    
    
}

void bhv_maker_bubble_init(void) {
    o->header.gfx.scale[0] = 1.0f;
    o->header.gfx.scale[1] = 0.1f;
    o->oPosY += 150.0f;
}

//the little speech bubbles (ding-dong and wrong effects)
void bhv_maker_bubble_update(void) {
    switch(o->oAction)
    {
        case 0:
            o->header.gfx.scale[1] += 0.25f;
            o->oPosY += 30.0f;
            if(o->oTimer == 3) {
                o->header.gfx.scale[0] = 1.0f;
                o->header.gfx.scale[1] = 1.0f;
                o->oAction++;
            }
            break;
        case 1:
            if(o->oTimer == 33) {
                o->oAction++;
            }
            break;
        case 2:
            o->header.gfx.scale[0] -= 0.1f;
            o->header.gfx.scale[1] -= 0.1f;
            if(o->header.gfx.scale[0] < 0) {
                o->header.gfx.scale[0] = 0;
                o->header.gfx.scale[1] = 0;
            }
            break;
    }
}

void bhv_maker_sprite_init(void) {
    o->header.gfx.scale[0] = 0.1f;
    o->header.gfx.scale[1] = 0.1f;
    o->oGravity = 2.5f;
}

//maker sprite update function (pig fart, baby face, music notes, purple swirls)
void bhv_maker_sprite_update(void) {
    struct Surface *sObjFloor;
    f32 floorY;
    switch(o->oAction)
    {
        case 0:
            o->header.gfx.scale[0] += 0.15f;
            o->header.gfx.scale[1] += 0.15f;
            if(o->oTimer == 10) {
                o->header.gfx.scale[0] = 1.5f;
                o->header.gfx.scale[1] = 1.5f;
                o->oAction++;
            }
            break;
        case 1:
            if(o->oTimer == 15) {
                o->oAction++;
            }
            break;
        case 2:
            o->header.gfx.scale[0] -= 0.1f;
            o->header.gfx.scale[1] -= 0.1f;
            if(o->header.gfx.scale[0] < 0) {
                o->header.gfx.scale[0] = 0;
                o->header.gfx.scale[1] = 0;
            }
            break;
        case 3:
            //physics bounce, for pig and music notes
            o->header.gfx.scale[0] = 1.0f;
            o->header.gfx.scale[1] = 1.0f;
            floorY = find_floor(o->oPosX, o->oPosY, o->oPosZ, &sObjFloor);
            o->oGravity = 2.5f;
            o->oFloor       = sObjFloor;
            o->oFloorHeight = floorY;
            o->oAction++;
            //intentional fallthrough
        case 4:
            o->oPosY += o->oVelY;
            o->oVelY -= o->oGravity;
            if((o->oPosY - 25.0f) < o->oFloorHeight)
            {
                o->oPosY = o->oFloorHeight + 25.0f;
                o->oVelY *= -0.6; //bounce off floor
            }
            break;
        case 5:
            if(o->oChuckyaSubActionTimer++ >= 0) {
                o->header.gfx.scale[0] = (f32)o->oChuckyaSubActionTimer * 0.1f;
                o->header.gfx.scale[1] = (f32)o->oChuckyaSubActionTimer * 0.1f;
                o->oPosY += o->oVelY;
                o->oVelY -= o->oGravity;
                if(o->header.gfx.scale[0] >= 1.0f) {
                    floorY = find_floor(o->oPosX, o->oPosY, o->oPosZ, &sObjFloor);
                    o->oFloor       = sObjFloor;
                    o->oFloorHeight = floorY;
                    o->oAction = 4;
                }
            }
            break;

    }
}


void bhv_laughing_lips_init(void) {
    o->header.gfx.scale[0] = 0.1f;
    o->header.gfx.scale[1] = 0.1f;
}

void bhv_laughing_lips_update(void) {
    switch (o->oAction)
    {
    case 0:
        o->header.gfx.scale[0] += 0.1f;
        o->header.gfx.scale[1] += 0.1f;

        o->oPosX = gMarioState->pos[0] + approach_f32_asymptotic(o->oPosX, o->oVelX, 0.1f);
        o->oPosY = gMarioState->pos[1] + approach_f32_asymptotic(o->oPosY, o->oVelY, 0.1f);
        o->oPosZ = gMarioState->pos[2] + approach_f32_asymptotic(o->oPosZ, o->oVelZ, 0.1f);
        if(o->oTimer == 9) {
            o->oAction++;
        }
        break;
    case 1:

        //wobble

        o->oPosX = gMarioState->pos[0] + o->oVelX;
        o->oPosY = gMarioState->pos[1] + o->oVelY;
        o->oPosZ = gMarioState->pos[2] + o->oVelZ;

        o->header.gfx.scale[0] = sins(o->oTimer * 0x4000) * 0.3f + 1.0f;
        o->header.gfx.scale[1] = coss(o->oTimer * 0x4000) * 0.3f + 1.0f;
        if(o->oTimer == 79) {
            o->oAction++;
        }
        break;
    case 2:
        o->header.gfx.scale[0] = sins(o->oTimer * 0x4000) * 0.3f + 1.0f - (0.1f * o->oTimer);
        o->header.gfx.scale[1] = coss(o->oTimer * 0x4000) * 0.3f + 1.0f - (0.1f * o->oTimer);
        //and then it despawns on its own
    }

}

