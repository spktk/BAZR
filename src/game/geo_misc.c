#include <PR/ultratypes.h>

#include "sm64.h"
#include "geo_misc.h"

#include "area.h"
#include "engine/math_util.h"
#include "level_update.h"
#include "levels/castle_inside/header.h"
#include "levels/ending/header.h"
#include "levels/rr/header.h"
#include "mario.h"
#include "mario_actions_cutscene.h"
#include "memory.h"
#include "object_list_processor.h"
#include "rendering_graph_node.h"
#include "save_file.h"
#include "segment2.h"

#include "text_strings.h"

/**
 * @file geo_misc.c
 * This file contains miscellaneous geo_asm scripts.
 *
 * In particular, it builds:
 *   - the light that shows the player where to look for Tower of the Wing Cap,
 *   - the flying carpets seen in Rainbow Ride, and
 *   - the end screen displaying Peach's delicious cake.
 */

#define NUM_FLYING_CARPET_VERTICES 21
extern const s16 flying_carpet_static_vertex_data[NUM_FLYING_CARPET_VERTICES];

static s16 sCurAreaTimer = 1;
static s16 sPrevAreaTimer = 0;
static s16 sFlyingCarpetRippleTimer = 0;

s8 gFlyingCarpetState;


#define NUM_STARS_REQUIRED_FOR_WING_CAP_LIGHT 10
/**
 * Create a display list for the light in the castle lobby that shows the
 * player where to look to enter Tower of the Wing Cap.
 */
Gfx *geo_exec_inside_castle_light(s32 callContext, struct GraphNode *node, UNUSED Mat4 mtx) {
    Gfx *displayListHead = NULL;
    Gfx *displayList = NULL;

    if (callContext == GEO_CONTEXT_RENDER) {
        s32 flags = save_file_get_flags();
        if (TRUE) {
            displayList = alloc_display_list(2 * sizeof(*displayList));

            if (displayList == NULL) {
                return NULL;
            } else {
                displayListHead = displayList;
            }

            struct GraphNodeGenerated *generatedNode = (struct GraphNodeGenerated *) node;
            SET_GRAPH_NODE_LAYER(generatedNode->fnNode.node.flags, LAYER_TRANSPARENT);

            gSPDisplayList(displayListHead++, dl_castle_lobby_wing_cap_light);
            gSPEndDisplayList(displayListHead);
        }
    }

    return displayList;
}
#undef NUM_STARS_REQUIRED_FOR_WING_CAP_LIGHT

/**
 * Update static timer variables that control the flying carpets' ripple effect.
 */
Gfx *geo_exec_flying_carpet_timer_update(s32 callContext, UNUSED struct GraphNode *node, UNUSED Mat4 mtx) {
    if (callContext != GEO_CONTEXT_RENDER) {
        sFlyingCarpetRippleTimer = 0;
        sPrevAreaTimer = gAreaUpdateCounter - 1;
        sCurAreaTimer = gAreaUpdateCounter;
        gFlyingCarpetState = FLYING_CARPET_IDLE;
    } else {
        sPrevAreaTimer = sCurAreaTimer;
        sCurAreaTimer = gAreaUpdateCounter;
        if (sPrevAreaTimer != sCurAreaTimer) {
            sFlyingCarpetRippleTimer += 0x400;
        }
    }

    return NULL;
}

/**
 * Create a display list for a flying carpet with dynamic ripples.
 */
Gfx *geo_exec_flying_carpet_create(s32 callContext, struct GraphNode *node, UNUSED Mat4 mtx) {
    s16 n, row, col, x, y, z, tx, ty;
    Vtx *verts;
    struct GraphNodeGenerated *generatedNode = (struct GraphNodeGenerated *) node;

    s16 *vertexData = segmented_to_virtual(&flying_carpet_static_vertex_data);
    Gfx *displayList = NULL;
    Gfx *displayListHead = NULL;
    struct Object *curGraphNodeObject;

    if (callContext == GEO_CONTEXT_RENDER) {
        verts = alloc_display_list(NUM_FLYING_CARPET_VERTICES * sizeof(*verts));
        displayList = alloc_display_list(7 * sizeof(*displayList));
        displayListHead = displayList;

        if (verts == NULL || displayList == NULL) {
            return NULL;
        }

        SET_GRAPH_NODE_LAYER(generatedNode->fnNode.node.flags, LAYER_OPAQUE);

        for (n = 0; n <= 20; n++) {
            row = n / 3;
            col = n % 3;

            x = vertexData[n * 4 + 0];
            y = round_float(sins(sFlyingCarpetRippleTimer + (row << 12) + (col << 14)) * 20.0f);
            z = vertexData[n * 4 + 1];
            tx = vertexData[n * 4 + 2];
            ty = vertexData[n * 4 + 3];

            make_vertex(verts, n, x, y, z, tx, ty, 0, 127, 0, 255);
        }

        gSPDisplayList(displayListHead++, dl_flying_carpet_begin);

        // The forward half.
        gSPVertex(displayListHead++, verts, 12, 0);
        gSPDisplayList(displayListHead++, dl_flying_carpet_model_half);

        // The back half.
        gSPVertex(displayListHead++, verts + 9, 12, 0);
        gSPDisplayList(displayListHead++, dl_flying_carpet_model_half);

        gSPDisplayList(displayListHead++, dl_flying_carpet_end);
        gSPEndDisplayList(displayListHead);

        curGraphNodeObject = (struct Object *) gCurGraphNodeObject;
        if (gMarioObject->platform == curGraphNodeObject) {
            gFlyingCarpetState = FLYING_CARPET_MOVING_WITH_MARIO;
        } else if (curGraphNodeObject->oForwardVel != 0.0f) {
            gFlyingCarpetState = FLYING_CARPET_MOVING_WITHOUT_MARIO;
        } else {
            gFlyingCarpetState = FLYING_CARPET_IDLE;
        }
    }

    return displayList;
}

#define MAX_STRING_WIDTH 16
#define CHAR_WIDTH_SPACE (f32)(gDialogCharWidths[DIALOG_CHAR_SPACE])
#define CHAR_WIDTH_DEFAULT (f32)(gDialogCharWidths[str[strPos]])

//decal
const Gfx dl_ia_text_world_begin[] = {
    gsDPPipeSync(),
    gsSPClearGeometryMode(G_LIGHTING),
    gsDPSetCombineMode(G_CC_FADEA, G_CC_FADEA),
    gsDPSetEnvColor(255, 255, 255, 255),
    gsDPSetRenderMode(G_RM_ZB_XLU_DECAL, G_RM_ZB_XLU_DECAL2),
    gsDPSetTextureFilter(G_TF_POINT),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};

const Gfx dl_ia_text_world_end[] = {
    gsDPPipeSync(),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_OFF),
    gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
    gsDPSetEnvColor(255, 255, 255, 255),
    gsSPSetGeometryMode(G_LIGHTING | G_SHADING_SMOOTH),
    // gsDPSetRenderMode(G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsSPEndDisplayList(),
};

//z-buffered cutout
const Gfx dl_ia_text_world_cutout_begin[] = {
    gsDPPipeSync(),
    gsSPClearGeometryMode(G_LIGHTING),
    gsDPSetCombineMode(G_CC_FADEA, G_CC_FADEA),
    gsDPSetEnvColor(255, 255, 255, 255),
    gsDPSetRenderMode(G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2),
    gsDPSetTextureFilter(G_TF_POINT),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};



extern u8 gDialogCharWidths[256];


Gfx *create_dl_translation_matrix_edit(s8 pushOp, f32 x, f32 y, f32 z, Gfx *displayListHead) {
    Mtx *matrix = (Mtx *) alloc_display_list(sizeof(Mtx));

    if (matrix == NULL) {
        return;
    }

    guTranslate(matrix, x, y, z);

    if (pushOp == MENU_MTX_PUSH) {
        gSPMatrix(displayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    }

    if (pushOp == MENU_MTX_NOPUSH) {
        gSPMatrix(displayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
    }

    return displayListHead;
}


Gfx *render_generic_char_edit(u8 c, Gfx *displayListHead) {
    void **fontLUT = segmented_to_virtual(main_font_lut);
    void *packedTexture = segmented_to_virtual(fontLUT[c]);

    gDPPipeSync(displayListHead++);
    gDPSetTextureImage(displayListHead++, G_IM_FMT_IA, G_IM_SIZ_16b, 1, VIRTUAL_TO_PHYSICAL(packedTexture));

    gSPDisplayList(displayListHead++, dl_ia_text_tex_settings);
    return displayListHead;
}

u8 gCurrPaintingWarp = LEVEL_JOLLYROGERBAYREMIX;

u8 bowserText[] = { TEXT_LEVEL_NAME_BOWSER };
/**
 * Create a display list for a text in the world.
 */
Gfx *geo_exec_hubworld_text_levelname(s32 callContext, struct GraphNode *node, UNUSED Mat4 mtx) {
    struct GraphNodeGenerated *generatedNode = (struct GraphNodeGenerated *) node;

    Gfx *displayList = NULL;
    Gfx *displayListHead = NULL;
    struct Object *curGraphNodeObject;
    
    u8 **levelNameTbl;
    u8 starFlags;
    u8 *currLevelName;
    u8 **actNameTbl;

    if(gCurrPaintingWarp != LEVEL_BITDW) {
        levelNameTbl = segmented_to_virtual(seg2_course_name_table);
        starFlags = save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[gCurrPaintingWarp - 1]));
        currLevelName = segmented_to_virtual(levelNameTbl[COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[gCurrPaintingWarp - 1])]);
        actNameTbl = segmented_to_virtual(seg2_act_name_table);
    }
    else {
        //bowser gauntlet
        levelNameTbl = segmented_to_virtual(seg2_course_name_table);
        starFlags = 0;
        currLevelName = bowserText;
        actNameTbl = segmented_to_virtual(seg2_act_name_table);
    }

    s16 lvlNameX;
    u16 dl_calls = 0;
    s32 strPos = 3; //start at 3 to skip the number




    Mtx *matrix = (Mtx *) alloc_display_list(sizeof(Mtx));
    if (matrix == NULL) {
        return;
    }


    if (callContext == GEO_CONTEXT_RENDER) {

        //count the displaylist calls
        while (currLevelName[strPos] != DIALOG_CHAR_TERMINATOR) {
            switch (currLevelName[strPos]) {
                case DIALOG_CHAR_SPACE:
                    dl_calls += 1; //print a space
                    break;
                default:
                    dl_calls += 4; //print a regular char
                    break;
            }

            strPos++;
        }
        strPos = 3;
        dl_calls += 7; //7 commands + the loop

        //allocate space for displaylist commands
        displayList = alloc_display_list(dl_calls * sizeof(*displayList));
        displayListHead = displayList;

        if (displayList == NULL) {
            return NULL;
        }

        SET_GRAPH_NODE_LAYER(generatedNode->fnNode.node.flags, LAYER_TRANSPARENT);


        guScale(matrix, 7.0f, 7.0f, 7.0f);
        gSPMatrix(displayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gSPDisplayList(displayListHead++, dl_ia_text_world_cutout_begin);
        gDPSetEnvColor(displayListHead++, 222, 222, 222, 255); //nearly white text
        
        lvlNameX = get_str_x_pos_from_center(67, currLevelName + 3, 10.0f); //TODO: figure out where the center is for this
        displayListHead = create_dl_translation_matrix_edit(MENU_MTX_NOPUSH, lvlNameX, 0.0f, 0.0f, displayListHead);

        while (currLevelName[strPos] != DIALOG_CHAR_TERMINATOR) {
            switch (currLevelName[strPos]) {
                case DIALOG_CHAR_SPACE:
                    displayListHead = create_dl_translation_matrix_edit(MENU_MTX_NOPUSH, CHAR_WIDTH_SPACE, 0.0f, 0.0f, displayListHead);
                    break;
                default:
                    //print a regular char
                    displayListHead = render_generic_char_edit(currLevelName[strPos], displayListHead);
                    displayListHead = create_dl_translation_matrix_edit(MENU_MTX_NOPUSH, (f32)(gDialogCharWidths[currLevelName[strPos]]), 0.0f, 0.0f, displayListHead);
                    break;
            }

            strPos++;
        }

        gSPPopMatrix(displayListHead++, G_MTX_MODELVIEW);
        gSPDisplayList(displayListHead++, dl_ia_text_world_end);
        
        gSPEndDisplayList(displayListHead);

    }

    return displayList;
}

//for printing par times beneath the act names
extern u16 parTimes[];
extern void int_to_str_padded_3(s32 num, u8 *dst);

//u8 timeStr[] = { TEXT_TIME_SPENT_TEMPLATE }; //pass it this
u8 format_number_as_time(u16 num, u8 *dst) {
    u16 timerValFrames = num;
    u16 timerMins = timerValFrames / (30 * 60);
    u16 timerSecs = (timerValFrames - (timerMins * 1800)) / 30;
    u16 timerFracSecs = ((timerValFrames - (timerMins * 1800) - (timerSecs * 30)) & 0xFFFF) / 3;

    u8 minsStr[4];
    u8 secsStr[4];
    u8 millisStr[4];

    int_to_str_padded_3(timerMins, minsStr); //4 bytes
    int_to_str_padded_3(timerSecs, secsStr); //4 bytes
    int_to_str_padded_3(timerFracSecs, millisStr); //4 bytes

    u8 timeOffset = 0;

    //dst will be a string that's TEXT_TIME_SPENT_TEMPLATE by default. if not then you are using the function wrong

    dst[0] = minsStr[0];
    if(minsStr[0] == 0) {
        timeOffset++;
    }

    dst[1] = minsStr[1];
    if(minsStr[1] == 0) {
        timeOffset++;
    }

    dst[2] = minsStr[2];

    dst[4] = secsStr[1];
    dst[5] = secsStr[2];

    dst[7] = millisStr[0];
    dst[8] = millisStr[1];
    dst[9] = millisStr[2];
    
    return timeOffset; //use this as an offset into the string to skip the zeroes
}

extern u8 gCurrPaintingID;

Gfx *geo_exec_hubworld_text_actnames(s32 callContext, struct GraphNode *node, UNUSED Mat4 mtx) {
    struct GraphNodeGenerated *generatedNode = (struct GraphNodeGenerated *) node;

    Gfx *displayList = NULL;
    Gfx *displayListHead = NULL;
    struct Object *curGraphNodeObject;
    
    u8 sSelectedActIndex = 0;

    //no acts in the bowser gauntlet
    if(gCurrPaintingWarp == LEVEL_BITDW) {
        return;
    }

    u8 **levelNameTbl = segmented_to_virtual(seg2_course_name_table);
    u8 **actNameTbl = segmented_to_virtual(seg2_act_name_table);
    u8 starFlags = save_file_get_star_flags(0, COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[gCurrPaintingWarp - 1]));
    u8 *str = segmented_to_virtual(actNameTbl[COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[gCurrPaintingWarp - 1]) * 6 + sSelectedActIndex]);
    
    
    s16 actNameX;
    u16 dl_calls = 0;
    s32 strPos = 0; 
    u8 lineNum = 1;

    u8 timeOffset = 0;
    
    u8 timeStr[] = { TEXT_TIME_SPENT_TEMPLATE };

    Mtx *matrix = (Mtx *) alloc_display_list(sizeof(Mtx));
    if (matrix == NULL) {
        return;
    }


    if (callContext == GEO_CONTEXT_RENDER) {

        //count the displaylist calls
        while (lineNum < 7) {
            switch (str[strPos]) {
                case DIALOG_CHAR_SPACE:
                    dl_calls += 1; //print a space
                    break;
                case DIALOG_CHAR_TERMINATOR:
                    dl_calls += 3; //newline/terminator
                    lineNum++;
                    str = segmented_to_virtual(actNameTbl[COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[gCurrPaintingWarp - 1]) * 6 + (lineNum - 1)]);
                    strPos = -1;
                    break;
                case 0:
                    //skip over 0 chars
                    break;
                default:
                    dl_calls += 4; //print a regular char
                    break;
            }

            strPos++;
        }

        strPos = 0;
        lineNum = 1;
        str = segmented_to_virtual(actNameTbl[COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[gCurrPaintingWarp - 1]) * 6 + (lineNum - 1)]);
        dl_calls += 8; //7 commands + the loop
        dl_calls += 212;  //50 more dl calls for the par times
        dl_calls += 8; //7 commands + the loop
        

        //allocate space for displaylist commands
        displayList = alloc_display_list(dl_calls * sizeof(*displayList));
        displayListHead = displayList;

        if (displayList == NULL) {
            return NULL;
        }

        SET_GRAPH_NODE_LAYER(generatedNode->fnNode.node.flags, LAYER_TRANSPARENT);


        guScale(matrix, 3.0f, 3.0f, 3.0f);
        gSPMatrix(displayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gSPDisplayList(displayListHead++, dl_ia_text_world_cutout_begin);

        if (starFlags & (1 << (lineNum - 1))) {
            gDPSetEnvColor(displayListHead++, 70, 70, 90, 255); //dark blue/grey text
        }
        else {
            gDPSetEnvColor(displayListHead++, 222, 222, 222, 255); //nearly white text
        }
        
        
        actNameX = get_str_x_pos_from_center(85, str, 3.0f);
        displayListHead = create_dl_translation_matrix_edit(MENU_MTX_PUSH, actNameX, -18.0f, 0.0f, displayListHead);

        //do 6 lines, then stop (act names)
        while (lineNum < 7) {
            switch (str[strPos]) {
                case DIALOG_CHAR_SPACE:
                    displayListHead = create_dl_translation_matrix_edit(MENU_MTX_NOPUSH, CHAR_WIDTH_SPACE, 0.0f, 0.0f, displayListHead);
                    break;
                case DIALOG_CHAR_TERMINATOR:
                    gSPPopMatrix(displayListHead++, G_MTX_MODELVIEW);
                    
                    lineNum++;
                    str = segmented_to_virtual(actNameTbl[COURSE_NUM_TO_INDEX(gLevelToCourseNumTable[gCurrPaintingWarp - 1]) * 6 + (lineNum - 1)]);
                    actNameX = get_str_x_pos_from_center(85, str, 3.0f); //center the act names
                    strPos = -1;
                    displayListHead = create_dl_translation_matrix_edit(MENU_MTX_PUSH, actNameX, 0 - ((lineNum-1) * 33) - 18, 0.0f, displayListHead);
                    if (starFlags & (1 << (lineNum - 1))) {
                        gDPSetEnvColor(displayListHead++, 70, 70, 90, 255); //dark blue/grey text
                    }
                    else {
                        gDPSetEnvColor(displayListHead++, 222, 222, 222, 255); //nearly white text
                    }
                    break;
                case 0:
                    //none of these act names should have a 0 in them
                    break;
                default:
                    //print a regular char
                    displayListHead = render_generic_char_edit(str[strPos], displayListHead);
                    displayListHead = create_dl_translation_matrix_edit(MENU_MTX_NOPUSH, (f32)(gDialogCharWidths[str[strPos]]), 0.0f, 0.0f, displayListHead);
                    break;
            }
            strPos++;
        }

        strPos = 0;
        lineNum = 1;
        
        
        if (starFlags & (1 << (lineNum - 1))) {
            gDPSetEnvColor(displayListHead++, 70, 70, 90, 255); //dark blue/grey text
        }
        else {
            gDPSetEnvColor(displayListHead++, 222, 222, 222, 255); //nearly white text
        }

        gSPPopMatrix(displayListHead++, G_MTX_MODELVIEW);
        timeOffset = format_number_as_time(parTimes[(gCurrPaintingID * 6) + lineNum - 1], timeStr); //the par time for current act this line is for
        actNameX = get_str_x_pos_from_center(85, timeStr + timeOffset, 3.0f);

        displayListHead = create_dl_translation_matrix_edit(MENU_MTX_PUSH, actNameX, -18.0f - 14.f, 0.0f, displayListHead);

        //this will do 8 chars per act

        // do 6 lines, then stop (par times)
        while (lineNum < 7) {
            switch (timeStr[strPos + timeOffset]) {
                case DIALOG_CHAR_SPACE:
                    displayListHead = create_dl_translation_matrix_edit(MENU_MTX_NOPUSH, CHAR_WIDTH_SPACE, 0.0f, 0.0f, displayListHead);
                    break;
                case DIALOG_CHAR_TERMINATOR:
                    gSPPopMatrix(displayListHead++, G_MTX_MODELVIEW);
                    
                    lineNum++;
                    
                    actNameX = get_str_x_pos_from_center(85, timeStr + timeOffset, 3.0f); //center the act names
                    strPos = -1;
                    timeOffset = format_number_as_time(parTimes[(gCurrPaintingID * 6) + lineNum - 1], timeStr); //set up the string for the next print

                    displayListHead = create_dl_translation_matrix_edit(MENU_MTX_PUSH, actNameX, 0 - ((lineNum-1) * 33) - 18 - 14, 0.0f, displayListHead); //extra little below
                    if (starFlags & (1 << (lineNum - 1))) {
                        gDPSetEnvColor(displayListHead++, 70, 70, 90, 255); //dark blue/grey text
                    }
                    else {
                        gDPSetEnvColor(displayListHead++, 222, 222, 222, 255); //nearly white text
                    }
                    break;
                default:
                    //print a regular char
                    displayListHead = render_generic_char_edit(timeStr[strPos + timeOffset], displayListHead);
                    displayListHead = create_dl_translation_matrix_edit(MENU_MTX_NOPUSH, (f32)(gDialogCharWidths[timeStr[strPos + timeOffset]]), 0.0f, 0.0f, displayListHead);
                    break;
            }
            strPos++;
        }

        //now we're done, wrap it up.
        


        gSPPopMatrix(displayListHead++, G_MTX_MODELVIEW);
        gSPPopMatrix(displayListHead++, G_MTX_MODELVIEW);
        gSPDisplayList(displayListHead++, dl_ia_text_world_end);
        
        gSPEndDisplayList(displayListHead);

    }

    return displayList;
}

//converts the number n into a base ten string representing it
void format_integer_base_ten(s32 n, char *dest) {
    u32 powBase;
    s32 numDigits = 0;
    s32 i;
    s32 len = 0;
    s8 digit;
    s8 negative = FALSE;
    u8 base = 10;

    if (n != 0) {
        // Increments the number of digits until length is long enough.
        while (TRUE) {
            powBase = int_pow(base, numDigits);

            if (powBase > (u32) n) {
                break;
            }

            numDigits++;
        }
        // Transfer the digits into the proper base.
        for (i = numDigits - 1; i >= 0; i--) {
            powBase = int_pow(base, i);
            digit = n / powBase;

            // FIXME: Why doesn't [] match?
            if (digit < 10) {
                *(dest + len + numDigits - 1 - i) = digit;// + '0';
            } else {
                *(dest + len + numDigits - 1 - i) = digit;// + '7';
            }

            n -= digit * powBase;
        }
    } else { // n is zero.
        numDigits = 1;
        dest[len] = '0';
    }
    dest[numDigits] = 0xFF; //cap off the string with an end char

}

extern u16 gCurrRerollCost;
u8 coinString[] = { TEXT_REROLL_COST };
/**
 * Create a display list for a text in the world.
 */
Gfx *geo_exec_hubworld_text_reroll_cost(s32 callContext, struct GraphNode *node, UNUSED Mat4 mtx) {
    struct GraphNodeGenerated *generatedNode = (struct GraphNodeGenerated *) node;

    Gfx *displayList = NULL;
    Gfx *displayListHead = NULL;
    struct Object *curGraphNodeObject;

    u8 *str = coinString;

    s16 lvlNameX;
    u16 dl_calls = 0;
    s32 strPos = 0;

    u16 rerollPrice = gCurrRerollCost;

    Mtx *matrix = (Mtx *) alloc_display_list(sizeof(Mtx));
    if (matrix == NULL) {
        return;
    }


    if (callContext == GEO_CONTEXT_RENDER) {
        format_integer_base_ten(rerollPrice, str+1); //offset the string start by one so it skips the dollar sign

        //count the displaylist calls
        while (str[strPos] != DIALOG_CHAR_TERMINATOR) {
            switch (str[strPos]) {
                case DIALOG_CHAR_SPACE:
                    dl_calls += 1; //print a space
                    break;
                default:
                    dl_calls += 4; //print a regular char
                    break;
            }

            strPos++;
        }
        strPos = 0;
        dl_calls += 7; //7 commands + the loop

        //allocate space for displaylist commands
        displayList = alloc_display_list(dl_calls * sizeof(*displayList));
        displayListHead = displayList;

        if (displayList == NULL) {
            return NULL;
        }

        SET_GRAPH_NODE_LAYER(generatedNode->fnNode.node.flags, LAYER_ALPHA_DECAL);


        guScale(matrix, 6.0f, 6.0f, 6.0f);
        gSPMatrix(displayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gSPDisplayList(displayListHead++, dl_ia_text_world_begin); 
        gDPSetEnvColor(displayListHead++, 222, 222, 222, 255); //white text
        
        lvlNameX = get_str_x_pos_from_center(0, str, 10.0f); 
        displayListHead = create_dl_translation_matrix_edit(MENU_MTX_NOPUSH, lvlNameX, 0.0f, 0.0f, displayListHead);

        while (str[strPos] != DIALOG_CHAR_TERMINATOR) {
            switch (str[strPos]) {
                case DIALOG_CHAR_SPACE:
                    displayListHead = create_dl_translation_matrix_edit(MENU_MTX_NOPUSH, CHAR_WIDTH_SPACE, 0.0f, 0.0f, displayListHead);
                    break;
                default:
                    //print a regular char
                    displayListHead = render_generic_char_edit(str[strPos], displayListHead);
                    displayListHead = create_dl_translation_matrix_edit(MENU_MTX_NOPUSH, (f32)(gDialogCharWidths[str[strPos]]), 0.0f, 0.0f, displayListHead);
                    break;
            }

            strPos++;
        }


        gSPPopMatrix(displayListHead++, G_MTX_MODELVIEW);
        gSPDisplayList(displayListHead++, dl_ia_text_world_end);
        
        gSPEndDisplayList(displayListHead);

    }

    return displayList;
}

/**
 * Create a display list for the end screen with Peach's delicious cake.
 */
Gfx *geo_exec_cake_end_screen(s32 callContext, struct GraphNode *node, UNUSED Mat4 mtx) {
    struct GraphNodeGenerated *generatedNode = (struct GraphNodeGenerated *) node;
    Gfx *displayList = NULL;
    Gfx *displayListHead = NULL;

    if (callContext == GEO_CONTEXT_RENDER) {
        displayList = alloc_display_list(3 * sizeof(*displayList));
        displayListHead = displayList;

        SET_GRAPH_NODE_LAYER(generatedNode->fnNode.node.flags, LAYER_OPAQUE);
#if MULTILANG
        gSPDisplayList(displayListHead++, dl_cake_end_screen);
#else
        gSPDisplayList(displayListHead++, dl_proj_mtx_fullscreen);
#endif
#if MULTILANG
#ifdef EU_CUSTOM_CAKE_FIX
    gSPDisplayList(displayListHead++, dl_cake_end_screen_eu_fix);
#else
    switch (eu_get_language()) {
            case LANGUAGE_ENGLISH:
                gSPDisplayList(displayListHead++, dl_cake_end_screen_eu_english);
                break;
            case LANGUAGE_FRENCH:
                gSPDisplayList(displayListHead++, dl_cake_end_screen_eu_french );
                break;
            case LANGUAGE_GERMAN:
                gSPDisplayList(displayListHead++, dl_cake_end_screen_eu_german );
                break;
        }
#endif
#else
        gSPDisplayList(displayListHead++, dl_cake_end_screen);
#endif
        gSPEndDisplayList(displayListHead);
    }

    return displayList;
}
