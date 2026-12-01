#include <ultra64.h>

#include "actors/common1.h"
#include "area.h"
#include "audio/external.h"
#include "camera.h"
#include "course_table.h"
#include "dialog_ids.h"
#include "engine/math_util.h"
#include "eu_translation.h"
#include "segment_symbols.h"
#include "game_init.h"
#include "gfx_dimensions.h"
#include "ingame_menu.h"
#include "level_update.h"
#include "levels/castle_grounds/header.h"
#include "memory.h"
#include "print.h"
#include "save_file.h"
#include "segment2.h"
#include "segment7.h"
#include "seq_ids.h"
#include "sm64.h"
#include "text_strings.h"
#include "types.h"
#include "config.h"
#include "puppycam2.h"
#include "main.h"

#include "card_system.h"

#ifdef VERSION_EU
#undef LANGUAGE_FUNCTION
#define LANGUAGE_FUNCTION gInGameLanguage
#endif

u16 gDialogColorFadeTimer;
s8 gLastDialogLineNum;
s32 gDialogVariable;
u16 gDialogTextAlpha;
u16 gPauseBackgroundAlpha;
s16 gCutsceneMsgXOffset;
s16 gCutsceneMsgYOffset;
s8 gRedCoinsCollected;
#if defined(WIDE) && !defined(PUPPYCAM)
u8 textCurrRatio43[] = { TEXT_HUD_CURRENT_RATIO_43 };
u8 textCurrRatio169[] = { TEXT_HUD_CURRENT_RATIO_169 };
u8 textPressL[] = { TEXT_HUD_PRESS_L };
#endif


u8 textPassive[] = { TEXT_PAUSE_PASSIVE };
u8 textActive[] = { TEXT_PAUSE_ACTIVE };
u8 textAll[] = { TEXT_PAUSE_ALL };
u8 textSpecial[] = { TEXT_PAUSE_SPECIAL };
u8 textLakituMario[] = { TEXT_NORMAL_UPCLOSE };
u8 textLakituStop[] = { TEXT_NORMAL_FIXED };
u8 textContinue[] = { TEXT_CONTINUE };
u8 textExitCourse[] = { TEXT_EXIT_COURSE };
u8 textExitCourseOneLife[] = { TEXT_EXIT_COURSE_ONE_LIFE };
u8 textPauseSaveAndQuit[] = { TEXT_PAUSE_SAVE_AND_QUIT };
u8 textButtonB[] = { TEXT_PAUSE_B_BUTTON };
u8 textButtonA[] = { TEXT_PAUSE_A_BUTTON };
u8 textButtonZ[] = { TEXT_PAUSE_Z_BUTTON };
u8 textButtonR[] = { TEXT_PAUSE_R_BUTTON };
u8 textCardLaminated[] = { TEXT_PAUSE_LAMINATED };
u8 textCardLaminatedHubMenu[] = { TEXT_PAUSE_LAMINATED_HUB };
u8 textCardDrawn[] = { TEXT_PAUSE_DRAWN };

u8 textMusicOn[] = { TEXT_PAUSE_BGM_ON };
u8 textMusicOff[] = { TEXT_PAUSE_BGM_OFF };

u8 textComplete[] = { TEXT_DECK_COMPLETE };
u8 textUnlocked[] = { TEXT_DECK_UNLOCKED };

u8 textDeckSize[] = { TEXT_PAUSE_DECK_SIZE };


#if MULTILANG
#define seg2_course_name_table course_name_table_eu_en
#define seg2_act_name_table act_name_table_eu_en
#define seg2_dialog_table dialog_table_eu_en
#endif

s16 gInGameLanguage = LANGUAGE_ENGLISH;
s16 gLoadedLanguage = LANGUAGE_ENGLISH;

void *languageTable[][3] = {
    {&seg2_dialog_table, &seg2_course_name_table, &seg2_act_name_table}, // In EU, this is just mirroring English.
#if MULTILANG
    {&dialog_table_eu_en, &course_name_table_eu_en, &act_name_table_eu_en},
    {&dialog_table_eu_fr, &course_name_table_eu_fr, &act_name_table_eu_fr},
    {&dialog_table_eu_de, &course_name_table_eu_de, &act_name_table_eu_de},
#endif
};

extern u8 gLastCompletedCourseNum;
extern u8 gLastCompletedStarNum;

enum DialogBoxState {
    DIALOG_STATE_OPENING,
    DIALOG_STATE_VERTICAL,
    DIALOG_STATE_HORIZONTAL,
    DIALOG_STATE_CLOSING
};

enum DialogBoxPageState {
    DIALOG_PAGE_STATE_NONE,
    DIALOG_PAGE_STATE_SCROLL,
    DIALOG_PAGE_STATE_END
};

enum DialogBoxType {
    DIALOG_TYPE_ROTATE, // used in NPCs and level messages
    DIALOG_TYPE_ZOOM    // used in signposts and wall signs and etc
};

#define DEFAULT_DIALOG_BOX_ANGLE 90.0f
#define DEFAULT_DIALOG_BOX_SCALE 19.0f

#define TXT_ROW_0_Y 60
#define TXT_ROW_1_Y 40
#define TXT_ROW_2_Y 20
#define TXT_ROW_3_Y 0
#define TXT_ROW_4_Y -20
#define TXT_ROW_5_Y -40

#define TEXT_SHADOW_OFFSET 2


#define MINUTE 60

u8 gDialogCharWidths[256] = { // TODO: Is there a way to auto generate this?
    7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  6,  6,  6,  6,  6,  6,
    6,  6,  5,  6,  6,  5,  8,  8,  6,  6,  6,  6,  6,  5,  6,  6,
    8,  7,  6,  6,  6,  5,  5,  6,  5,  5,  6,  5,  4,  5,  5,  3,
    7,  5,  5,  5,  6,  5,  5,  5,  5,  5,  7,  7,  5,  5,  4,  4,
    8,  6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    8,  8,  8,  8,  7,  7,  6,  7,  7,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  5,  5,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    7,  5, 10,  5,  6,  8,  4,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  5,  7,  7,  6,  6,  8,  0,  8,  8,  6,  6,  8,  0,  0
};

s8 gDialogBoxState = DIALOG_STATE_OPENING;
f32 gDialogBoxOpenTimer = DEFAULT_DIALOG_BOX_ANGLE;
f32 gDialogBoxScale = DEFAULT_DIALOG_BOX_SCALE;
s16 gDialogScrollOffsetY = 0;
s8 gDialogBoxType = DIALOG_TYPE_ROTATE;
s16 gDialogID = DIALOG_NONE;
s16 gLastDialogPageStrPos = 0;
s16 gDialogTextPos = 0;
s8 gDialogLineNum = 1;
s8 gDialogRowNum = 1;
s8 gDialogActiveOrPassive = 1;
s8 gLastDialogResponse = 0;
u8 gMenuHoldKeyIndex = 0;
u8 gMenuHoldKeyTimer = 0;
u8 gMenuHoldKeyIndex2 = 0; //second copies for scrolling horizontal and vertical at once
u8 gMenuHoldKeyTimer2 = 0;
s32 gDialogResponse = DIALOG_RESPONSE_NONE;

u8 gDeckOffset; //how far offset into the deck the cards rendering are. (can desync from row)
u8 gPauseMenuFullyOpen = FALSE;

void create_dl_identity_matrix(void) {
    Mtx *matrix = (Mtx *) alloc_display_list(sizeof(Mtx));

    if (matrix == NULL) {
        return;
    }

#ifndef GBI_FLOATS
    matrix->m[0][0] = 0x00010000;    matrix->m[1][0] = 0x00000000;    matrix->m[2][0] = 0x00000000;    matrix->m[3][0] = 0x00000000;
    matrix->m[0][1] = 0x00000000;    matrix->m[1][1] = 0x00010000;    matrix->m[2][1] = 0x00000000;    matrix->m[3][1] = 0x00000000;
    matrix->m[0][2] = 0x00000001;    matrix->m[1][2] = 0x00000000;    matrix->m[2][2] = 0x00000000;    matrix->m[3][2] = 0x00000000;
    matrix->m[0][3] = 0x00000000;    matrix->m[1][3] = 0x00000001;    matrix->m[2][3] = 0x00000000;    matrix->m[3][3] = 0x00000000;
#else
    guMtxIdent(matrix);
#endif

    gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
}

void create_dl_translation_matrix(s8 pushOp, f32 x, f32 y, f32 z) {
    Mtx *matrix = (Mtx *) alloc_display_list(sizeof(Mtx));

    if (matrix == NULL) {
        return;
    }

    guTranslate(matrix, x, y, z);

    if (pushOp == MENU_MTX_PUSH) {
        gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    }

    if (pushOp == MENU_MTX_NOPUSH) {
        gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
    }
}

void create_dl_rotation_matrix(s8 pushOp, f32 a, f32 x, f32 y, f32 z) {
    Mtx *matrix = (Mtx *) alloc_display_list(sizeof(Mtx));

    if (matrix == NULL) {
        return;
    }

    guRotate(matrix, a, x, y, z);

    if (pushOp == MENU_MTX_PUSH) {
        gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    }

    if (pushOp == MENU_MTX_NOPUSH) {
        gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
    }
}

void create_dl_scale_matrix(s8 pushOp, f32 x, f32 y, f32 z) {
    Mtx *matrix = (Mtx *) alloc_display_list(sizeof(Mtx));

    if (matrix == NULL) {
        return;
    }

    guScale(matrix, x, y, z);

    if (pushOp == MENU_MTX_PUSH) {
        gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    }

    if (pushOp == MENU_MTX_NOPUSH) {
        gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
    }
}

void create_dl_ortho_matrix(void) {
    Mtx *matrix = (Mtx *) alloc_display_list(sizeof(Mtx));

    if (matrix == NULL) {
        return;
    }

    create_dl_identity_matrix();

    guOrtho(matrix, 0.0f, SCREEN_WIDTH, 0.0f, SCREEN_HEIGHT, -10.0f, 10.0f, 1.0f);

    // Should produce G_RDPHALF_1 in Fast3D
    gSPPerspNormalize(gDisplayListHead++, 0xFFFF);

    gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(matrix), G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
}

// Unused
#if FALSE
static u8 *alloc_ia8_text_from_i1(u16 *in, s16 width, s16 height) {
    s32 inPos;
    u16 bitMask;
    u8 *out;
    s16 outPos = 0;

    out = (u8 *) alloc_display_list((u32) width * (u32) height);

    if (out == NULL) {
        return NULL;
    }

    for (inPos = 0; inPos < (width * height) / 16; inPos++) {
        bitMask = 0x8000;

        while (bitMask != 0) {
            if (in[inPos] & bitMask) {
                out[outPos] = 0xFF;
            } else {
                out[outPos] = 0x00;
            }

            bitMask /= 2;
            outPos++;
        }
    }

    return out;
}

void render_generic_char(u8 c) {
    void **fontLUT = segmented_to_virtual(main_font_lut);
    void *packedTexture = segmented_to_virtual(fontLUT[c]);
#if defined(VERSION_JP) || defined(VERSION_SH)
    void *unpackedTexture = alloc_ia8_text_from_i1(packedTexture, 8, 16);
#endif

#ifndef VERSION_EU
    gDPPipeSync(gDisplayListHead++);
#endif
#if defined(VERSION_JP) || defined(VERSION_SH)
    gDPSetTextureImage(gDisplayListHead++, G_IM_FMT_IA, G_IM_SIZ_8b, 1, VIRTUAL_TO_PHYSICAL(unpackedTexture));
#else
    gDPSetTextureImage(gDisplayListHead++, G_IM_FMT_IA, G_IM_SIZ_16b, 1, VIRTUAL_TO_PHYSICAL(packedTexture));
#endif
    gSPDisplayList(gDisplayListHead++, dl_ia_text_tex_settings);
#ifdef VERSION_EU
    gSPTextureRectangleFlip(gDisplayListHead++, gDialogX << 2, (gDialogY - 16) << 2,
                            (gDialogX + 8) << 2, gDialogY << 2, G_TX_RENDERTILE, 8 << 6, 4 << 6, 1 << 10, 1 << 10);
#endif
}
#endif

Texture32 *alloc_ia4_tex_from_i1(Texture *in, s16 width, s16 height) {
    u32 size = (u32) width * (u32) height;
    s32 inPos;
    s16 outPos = 0;
    u8 bitMask;

    Texture *out = (Texture *) alloc_display_list(size);

    if (out == NULL) {
        return NULL;
    }

    for (inPos = 0; inPos < (width * height) / 4; inPos++) {
        bitMask = 0x80;

        while (bitMask != 0) {
            out[outPos] = (in[inPos] & bitMask) ? 0xF0 : 0x00;
            bitMask /= 2;
            out[outPos] = (in[inPos] & bitMask) ? out[outPos] + 0x0F : out[outPos];
            bitMask /= 2;
            outPos++;
        }
    }

    return (Texture32 *)out;
}

void render_generic_char(u8 c) {
    void **fontLUT = segmented_to_virtual(main_font_lut);
    void *packedTexture = segmented_to_virtual(fontLUT[c]);
#if MULTILANG
    void *unpackedTexture = alloc_ia4_tex_from_i1(packedTexture, 8, 8);

    gDPPipeSync(gDisplayListHead++);
    gDPSetTextureImage(gDisplayListHead++, G_IM_FMT_IA, G_IM_SIZ_16b, 1, VIRTUAL_TO_PHYSICAL(unpackedTexture));
#else
    gDPPipeSync(gDisplayListHead++);
    gDPSetTextureImage(gDisplayListHead++, G_IM_FMT_IA, G_IM_SIZ_16b, 1, VIRTUAL_TO_PHYSICAL(packedTexture));
#endif

    gSPDisplayList(gDisplayListHead++, dl_ia_text_tex_settings);
}


struct MultiTextEntry {
    u8 length;
    u8 str[4];
};

#define TEXT_THE_RAW ASCII_TO_DIALOG('t'), ASCII_TO_DIALOG('h'), ASCII_TO_DIALOG('e'), 0x00
#define TEXT_YOU_RAW ASCII_TO_DIALOG('y'), ASCII_TO_DIALOG('o'), ASCII_TO_DIALOG('u'), 0x00

enum MultiStringIDs { STRING_THE, STRING_YOU };

/*
 * Place the multi-text string according to the ID passed. (US, EU)
 * 0: 'the'
 * 1: 'you'
 */
void render_multi_text_string(s8 multiTextID) {
    s8 i;
    struct MultiTextEntry textLengths[2] = {
        { 3, { TEXT_THE_RAW } },
        { 3, { TEXT_YOU_RAW } },
    };

    for (i = 0; i < textLengths[multiTextID].length; i++) {
        render_generic_char(textLengths[multiTextID].str[i]);
        create_dl_translation_matrix(MENU_MTX_NOPUSH, (f32)(gDialogCharWidths[textLengths[multiTextID].str[i]]), 0.0f, 0.0f);
    }
}

#define MAX_STRING_WIDTH 16
#define CHAR_WIDTH_SPACE (f32)(gDialogCharWidths[DIALOG_CHAR_SPACE])
#define CHAR_WIDTH_DEFAULT (f32)(gDialogCharWidths[str[strPos]])

/**
 * Prints a generic white string.
 * In JP/EU a IA1 texture is used but in US a IA4 texture is used.
 */
void print_generic_string(s16 x, s16 y, const u8 *str) {
    s8 mark = DIALOG_MARK_NONE; // unused in EU
    s32 strPos = 0;
    u8 lineNum = 1;

    s16 colorLoop;
    ColorRGBA rgbaColors = { 0x00, 0x00, 0x00, 0x00 };
    u8 customColor = 0;
    u8 diffTmp     = 0;

    create_dl_translation_matrix(MENU_MTX_PUSH, x, y, 0.0f);

    while (str[strPos] != DIALOG_CHAR_TERMINATOR) {
        switch (str[strPos]) {
            case DIALOG_CHAR_COLOR:
                customColor = 1;
                strPos++;
                for (colorLoop = (strPos + 8); strPos < colorLoop; ++strPos) {
                    diffTmp = 0;
                    if ((str[strPos] >= 0x24)
                     && (str[strPos] <= 0x29)) {
                        diffTmp = 0x1A;
                    } else if (str[strPos] >= 0x10) {
                        customColor = 2;
                        strPos = (colorLoop - 8);
                        for (diffTmp = 0; diffTmp < 8; ++diffTmp) {
                            if (str[strPos + diffTmp] != 0x9F) {
                                break;
                            }
                        }
                        if (diffTmp == 8) {
                            strPos += diffTmp;
                        }
                        break;
                    }
                    if (((8 - (colorLoop - strPos)) % 2) == 0) {
                        rgbaColors[(8 - (colorLoop - strPos)) / 2] = (((str[strPos] - diffTmp) & 0x0F) << 4);
                    } else {
                        rgbaColors[(8 - (colorLoop - strPos)) / 2] += ((str[strPos] - diffTmp) & 0x0F);
                    }
                }
                strPos--;
                if (customColor == 1) {
                    gDPSetEnvColor(gDisplayListHead++, rgbaColors[0],
                                                    rgbaColors[1],
                                                    rgbaColors[2],
                                                    rgbaColors[3]);
                } else if (customColor == 2) {
                    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, 255); // TODO: Is it possible to retrieve the original color that was set before print_generic_string was called?
                    customColor = 0;
                }
                break;
            case DIALOG_CHAR_DAKUTEN:
                mark = DIALOG_MARK_DAKUTEN;
                break;
            case DIALOG_CHAR_PERIOD_OR_HANDAKUTEN:
                mark = DIALOG_MARK_HANDAKUTEN;
                break;
            case DIALOG_CHAR_NEWLINE:
                gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
                create_dl_translation_matrix(MENU_MTX_PUSH, x, y - (lineNum * MAX_STRING_WIDTH), 0.0f);
                lineNum++;
                break;
            case DIALOG_CHAR_PERIOD:
                create_dl_translation_matrix(MENU_MTX_PUSH, -2.0f, -5.0f, 0.0f);
                render_generic_char(DIALOG_CHAR_PERIOD_OR_HANDAKUTEN);
                gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
                break;
            case DIALOG_CHAR_SLASH:
                create_dl_translation_matrix(MENU_MTX_NOPUSH, (f32)(gDialogCharWidths[DIALOG_CHAR_SPACE] * 2), 0.0f, 0.0f);
                break;
            case DIALOG_CHAR_MULTI_THE:
                render_multi_text_string(STRING_THE);
                break;
            case DIALOG_CHAR_MULTI_YOU:
                render_multi_text_string(STRING_YOU);
                break;
            case DIALOG_CHAR_SPACE:
                // create_dl_translation_matrix(MENU_MTX_NOPUSH, (f32)(gDialogCharWidths[DIALOG_CHAR_SPACE]), 0.0f, 0.0f);
                create_dl_translation_matrix(MENU_MTX_NOPUSH, CHAR_WIDTH_SPACE, 0.0f, 0.0f);
                break;
            default:
                render_generic_char(str[strPos]);
                if (mark != DIALOG_MARK_NONE) {
                    create_dl_translation_matrix(MENU_MTX_PUSH, 5.0f, 5.0f, 0.0f);
                    render_generic_char(DIALOG_CHAR_MARK_START + mark);
                    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
                    mark = DIALOG_MARK_NONE;
                }

                create_dl_translation_matrix(MENU_MTX_NOPUSH, CHAR_WIDTH_DEFAULT, 0.0f, 0.0f);
                break;
        }

        strPos++;
    }

    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
}


/**
 * Prints a hud string depending of the hud table list defined.
 */
void print_hud_lut_string(s8 hudLUT, s16 x, s16 y, const u8 *str) {
    s32 strPos = 0;
    void **hudLUT1 = segmented_to_virtual(menu_hud_lut); // Japanese Menu HUD Color font
    void **hudLUT2 = segmented_to_virtual(main_hud_lut); // 0-9 A-Z HUD Color Font
    u32 curX = x;
    u32 curY = y;

    u32 xStride; // X separation

    if (hudLUT == HUD_LUT_JPMENU) {
        xStride = 16;
    } else { // HUD_LUT_GLOBAL
        xStride = 12; //? Shindou uses this.
    }

    while (str[strPos] != GLOBAR_CHAR_TERMINATOR) {
        switch (str[strPos]) {
            case GLOBAL_CHAR_SPACE:
                curX += 8;
                break;
            default:
                gDPPipeSync(gDisplayListHead++);

                if (hudLUT == HUD_LUT_JPMENU) {
                    gDPSetTextureImage(gDisplayListHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, hudLUT1[str[strPos]]);
                }

                if (hudLUT == HUD_LUT_GLOBAL) {
                    gDPSetTextureImage(gDisplayListHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, hudLUT2[str[strPos]]);
                }

                gSPDisplayList(gDisplayListHead++, dl_rgba16_load_tex_block);
                gSPTextureRectangle(gDisplayListHead++, curX << 2, curY << 2, (curX + 16) << 2,
                                    (curY + 16) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);

                curX += xStride;
        }
        strPos++;
    }
}


void print_menu_generic_string(s16 x, s16 y, const u8 *str) {
    UNUSED s8 mark = DIALOG_MARK_NONE; // unused in EU
    s32 strPos = 0;
    u32 curX = x;
    u32 curY = y;
    void **fontLUT = segmented_to_virtual(menu_font_lut);

    while (str[strPos] != DIALOG_CHAR_TERMINATOR) {
        switch (str[strPos]) {
            case DIALOG_CHAR_DAKUTEN:
                mark = DIALOG_MARK_DAKUTEN;
                break;
            case DIALOG_CHAR_PERIOD_OR_HANDAKUTEN:
                mark = DIALOG_MARK_HANDAKUTEN;
                break;
            case DIALOG_CHAR_SPACE:
                curX += 4;
                break;
            default:
                gDPSetTextureImage(gDisplayListHead++, G_IM_FMT_IA, G_IM_SIZ_8b, 1, fontLUT[str[strPos]]);
                gDPLoadSync(gDisplayListHead++);
                gDPLoadBlock(gDisplayListHead++, G_TX_LOADTILE, 0, 0, 8 * 8 - 1, CALC_DXT(8, G_IM_SIZ_8b_BYTES));
                gSPTextureRectangle(gDisplayListHead++, curX << 2, curY << 2, (curX + 8) << 2,
                                    (curY + 8) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);

                if (mark != DIALOG_MARK_NONE) {
                    gDPSetTextureImage(gDisplayListHead++, G_IM_FMT_IA, G_IM_SIZ_8b, 1, fontLUT[DIALOG_CHAR_MARK_START + mark]);
                    gDPLoadSync(gDisplayListHead++);
                    gDPLoadBlock(gDisplayListHead++, G_TX_LOADTILE, 0, 0, 8 * 8 - 1, CALC_DXT(8, G_IM_SIZ_8b_BYTES));
                    gSPTextureRectangle(gDisplayListHead++, (curX + 6) << 2, (curY - 7) << 2,
                                        (curX + 6 + 8) << 2, (curY - 7 + 8) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);

                    mark = DIALOG_MARK_NONE;
                }
                curX += gDialogCharWidths[str[strPos]];
        }
        strPos++;
    }
}

void print_credits_string(s16 x, s16 y, const u8 *str) {
    s32 strPos = 0;
    void **fontLUT = segmented_to_virtual(main_credits_font_lut);
    u32 curX = x;
    u32 curY = y;

    gDPSetTile(gDisplayListHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0,
                G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOLOD);
    gDPTileSync(gDisplayListHead++);
    gDPSetTile(gDisplayListHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 2, 0, G_TX_RENDERTILE, 0,
                G_TX_CLAMP, 3, G_TX_NOLOD, G_TX_CLAMP, 3, G_TX_NOLOD);
    gDPSetTileSize(gDisplayListHead++, G_TX_RENDERTILE, 0, 0, (8 - 1) << G_TEXTURE_IMAGE_FRAC, (8 - 1) << G_TEXTURE_IMAGE_FRAC);

    while (str[strPos] != GLOBAR_CHAR_TERMINATOR) {
        switch (str[strPos]) {
            case GLOBAL_CHAR_SPACE:
                curX += 4;
                break;
            default:
                gDPPipeSync(gDisplayListHead++);
                gDPSetTextureImage(gDisplayListHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, fontLUT[str[strPos]]);
                gDPLoadSync(gDisplayListHead++);
                gDPLoadBlock(gDisplayListHead++, G_TX_LOADTILE, 0, 0, 8 * 8 - 1, CALC_DXT(8, G_IM_SIZ_16b_BYTES));
                gSPTextureRectangle(gDisplayListHead++, curX << 2, curY << 2, (curX + 8) << 2,
                                    (curY + 8) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
                curX += 7;
                break;
        }
        strPos++;
    }
}



void handle_menu_scrolling(s8 scrollDirection, s8 *currentIndex, s8 minIndex, s8 maxIndex, u32 sound) {
    u8 index = 0;

    s16 stickX = check_for_passive(PASSIVE_MIRROR_MODE) ? -gPlayer1Controller->rawStickX : gPlayer1Controller->rawStickX;
    

    if (scrollDirection == MENU_SCROLL_VERTICAL) {
        if (gPlayer1Controller->rawStickY >  60) index++;
        if (gPlayer1Controller->rawStickY < -60) index += 2;
    } else if (scrollDirection == MENU_SCROLL_HORIZONTAL) {
        if (stickX >  60) index += 2;
        if (stickX < -60) index++;
    }

    if (((index ^ gMenuHoldKeyIndex) & index) == 2) {
        if (*currentIndex != maxIndex) {
            play_sound(sound, gGlobalSoundSource);
            if(scrollDirection == MENU_SCROLL_VERTICAL && (*currentIndex != 3 && *currentIndex != 5)) {
                //if scrolling vertically, reset the active dialog row num to 1 (unless on the bottom rows)
                gDialogRowNum = 1;
            }
            if(scrollDirection == MENU_SCROLL_VERTICAL && *currentIndex == 5) {
                gDialogRowNum = 2; //line five only has an entry on row 2
            }
            (*currentIndex)++;
            
        }
    }

    if (((index ^ gMenuHoldKeyIndex) & index) == 1) {
        if (*currentIndex != minIndex) {
            play_sound(sound, gGlobalSoundSource);
            if(scrollDirection == MENU_SCROLL_VERTICAL && *currentIndex != 4) {
                //if scrolling vertically, reset the active dialog row num to 1
                gDialogRowNum = 1;
            }
            if(scrollDirection == MENU_SCROLL_VERTICAL && *currentIndex == 5) {
                gDialogRowNum = 2; //line five only has an entry on row 2
            }
            (*currentIndex)--;
            if(scrollDirection == MENU_SCROLL_VERTICAL && *currentIndex == 5) {
                gDialogRowNum = 2; //line five only has an entry on row 2
            }
        }
    }

    if (gMenuHoldKeyTimer == 10) {
        gMenuHoldKeyTimer = 8;
        gMenuHoldKeyIndex = 0;
    } else {
        gMenuHoldKeyTimer++;
        gMenuHoldKeyIndex = index;
    }

    if ((index & 3) == 0) {
        gMenuHoldKeyTimer = 0;
    }
}

//second copy, this is used for scrolling horizontally while the original function scrolls vertically
void handle_menu_scrolling2(s8 scrollDirection, s8 *currentIndex, s8 minIndex, s8 maxIndex, u32 sound) {
    u8 index = 0;

    s16 stickX = check_for_passive(PASSIVE_MIRROR_MODE) ? -gPlayer1Controller->rawStickX : gPlayer1Controller->rawStickX;

    if (scrollDirection == MENU_SCROLL_VERTICAL) {
        if (gPlayer1Controller->rawStickY >  60) index++;
        if (gPlayer1Controller->rawStickY < -60) index += 2;
    } else if (scrollDirection == MENU_SCROLL_HORIZONTAL) {
        if (stickX >  60) index += 2;
        if (stickX < -60) index++;
    }

    if (((index ^ gMenuHoldKeyIndex2) & index) == 2) {
        if (*currentIndex != maxIndex) {
            play_sound(sound, gGlobalSoundSource);
            (*currentIndex)++;
        }
    }

    if (((index ^ gMenuHoldKeyIndex2) & index) == 1) {
        if (*currentIndex != minIndex) {
            play_sound(sound, gGlobalSoundSource);
            (*currentIndex)--;

        }
    }

    if (gMenuHoldKeyTimer2 == 10) {
        gMenuHoldKeyTimer2 = 8;
        gMenuHoldKeyIndex2 = 0;
    } else {
        gMenuHoldKeyTimer2++;
        gMenuHoldKeyIndex2 = index;
    }

    if ((index & 3) == 0) {
        gMenuHoldKeyTimer2 = 0;
    }
}

s32 get_str_x_pos_from_center(s16 centerPos, u8 *str, UNUSED f32 scale) {
    s16 strPos = 0;
    f32 spacesWidth = 0.0f;

    while (str[strPos] != DIALOG_CHAR_TERMINATOR) {
        spacesWidth += gDialogCharWidths[str[strPos]];
        strPos++;
    }
    // return the x position of where the string starts as half the string's
    // length from the position of the provided center.
    return (s16)(centerPos - (s16)(spacesWidth / 2.0f));
}


s32 get_string_width(u8 *str) {
    s16 strPos = 0;
    s16 width = 0;

    while (str[strPos] != DIALOG_CHAR_TERMINATOR) {
        width += gDialogCharWidths[str[strPos]];
        strPos++;
    }
    return width;
}

u8 gHudSymCoin[] = { GLYPH_COIN, GLYPH_SPACE };
u8 gHudSymX[] = { GLYPH_MULTIPLY, GLYPH_SPACE };


void int_to_str(s32 num, u8 *dst) {
    s32 digit[3];

    s8 pos = 0;

    if (num > 999) {
        dst[0] = 0x09;
        dst[1] = 0x09;
        dst[2] = 0x09;
        dst[3] = DIALOG_CHAR_TERMINATOR;
        return;
    }

    digit[0] = (num / 100); //hundreds
    digit[1] = ((num - (digit[0] * 100)) / 10); //tens
    digit[2] = ((num - (digit[0] * 100)) - (digit[1] * 10)); //ones

    if (digit[0] != 0) {
        dst[pos++] = digit[0];
    }

    if ((digit[1] != 0)
     || (digit[0] != 0)) {
        dst[pos++] = digit[1];
    }

    dst[pos++] = digit[2];
    dst[pos] = DIALOG_CHAR_TERMINATOR;
}

void int_to_str_long(s32 num, u8 *dst) {
    s32 digit[4]; //4 digits max

    s8 pos = 0;

    if (num > 9999) {
        dst[0] = 0x09;
        dst[1] = 0x09;
        dst[2] = 0x09;
        dst[3] = 0x09;
        dst[4] = DIALOG_CHAR_TERMINATOR;
        return;
    }

    digit[0] = (num / 1000); //thousands
    digit[1] = ((num - (digit[0] * 1000)) / 100); //hundreds
    digit[2] = (((num - (digit[0] * 1000)) - (digit[1] * 100)) / 10); //tens
    digit[3] = (((num - (digit[0] * 1000)) - (digit[1] * 100) - (digit[2] * 10))); //ones

    if (digit[0] != 0) {
        dst[pos++] = digit[0];
    }

    if ((digit[1] != 0) || (digit[0] != 0)) {
        dst[pos++] = digit[1];
    }

    if ((digit[0] != 0) || (digit[1] != 0) || (digit[2] != 0)) {
        dst[pos++] = digit[2];
    }

    dst[pos++] = digit[3];
    dst[pos] = DIALOG_CHAR_TERMINATOR;
}

//2 digits, padded with 0
void int_to_str_padded_2(s32 num, u8 *dst) {
    s32 digit[2];

    s8 pos = 0;

    if (num > 99) {
        dst[0] = 0x00;
        dst[1] = DIALOG_CHAR_TERMINATOR;
        return;
    }

    digit[0] = (num / 100);
    digit[1] = ((num - (digit[0] * 100)) / 10);

    dst[pos++] = digit[0];
    dst[pos++] = digit[1];

    dst[pos] = DIALOG_CHAR_TERMINATOR;
}

//3 digits, padded with 0
void int_to_str_padded_3(s32 num, u8 *dst) {
    s32 digit[3];

    s8 pos = 0;

    if (num > 999) {
        dst[0] = 0x00;
        dst[1] = DIALOG_CHAR_TERMINATOR;
        return;
    }

    digit[0] = (num / 100);
    digit[1] = ((num - (digit[0] * 100)) / 10);
    digit[2] = ((num - (digit[0] * 100)) - (digit[1] * 10));

    dst[pos++] = digit[0];
    dst[pos++] = digit[1];
    dst[pos++] = digit[2];

    dst[pos] = DIALOG_CHAR_TERMINATOR;
}

s32 get_dialog_id(void) {
    return gDialogID;
}

void create_dialog_box(s16 dialog) {
    if (gDialogID == DIALOG_NONE) {
        gDialogID = dialog;
        gDialogBoxType = DIALOG_TYPE_ROTATE;
    }
}

void create_dialog_box_with_var(s16 dialog, s32 dialogVar) {
    if (gDialogID == DIALOG_NONE) {
        gDialogID = dialog;
        gDialogVariable = dialogVar;
        gDialogBoxType = DIALOG_TYPE_ROTATE;
    }
}

void create_dialog_inverted_box(s16 dialog) {
    if (gDialogID == DIALOG_NONE) {
        gDialogID = dialog;
        gDialogBoxType = DIALOG_TYPE_ZOOM;
    }
}

void create_dialog_box_with_response(s16 dialog) {
    if (gDialogID == DIALOG_NONE) {
        gDialogID = dialog;
        gDialogBoxType = DIALOG_TYPE_ROTATE;
        gLastDialogResponse = 1;
    }
}

void reset_dialog_render_state(void) {
    level_set_transition(0, NULL);

    gDialogBoxScale = 19.0f;
    gDialogBoxOpenTimer = 90.0f;
    gDialogBoxState = DIALOG_STATE_OPENING;
    gDialogID = DIALOG_NONE;
    gDialogTextPos = 0;
    gLastDialogResponse = 0;
    gLastDialogPageStrPos = 0;
    gDialogResponse = DIALOG_RESPONSE_NONE;
}

void render_dialog_box_type(struct DialogEntry *dialog, s8 linesPerBox) {
    create_dl_translation_matrix(MENU_MTX_NOPUSH, dialog->leftOffset, dialog->width, 0);

    switch (gDialogBoxType) {
        case DIALOG_TYPE_ROTATE: // Renders a dialog black box with zoom and rotation
            if ((gDialogBoxState == DIALOG_STATE_OPENING)
             || (gDialogBoxState == DIALOG_STATE_CLOSING)) {
                create_dl_scale_matrix(MENU_MTX_NOPUSH, (1.0f / gDialogBoxScale), (1.0f / gDialogBoxScale), 1.0f);
                // convert the speed into angle
                create_dl_rotation_matrix(MENU_MTX_NOPUSH, (gDialogBoxOpenTimer * 4.0f), 0, 0, 1.0f);
            }
            gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, 150);
            break;
        case DIALOG_TYPE_ZOOM: // Renders a dialog white box with zoom
            if (gDialogBoxState == DIALOG_STATE_OPENING || gDialogBoxState == DIALOG_STATE_CLOSING) {
                create_dl_translation_matrix(MENU_MTX_NOPUSH, (65.0f - (65.0f / gDialogBoxScale)), ((40.0f / gDialogBoxScale) - 40), 0);
                create_dl_scale_matrix(MENU_MTX_NOPUSH, (1.0f / gDialogBoxScale), (1.0f / gDialogBoxScale), 1.0f);
            }
            gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, 150);
            break;
    }

    create_dl_translation_matrix(MENU_MTX_PUSH, -7.0f, 5.0f, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, 1.1f, (((f32) linesPerBox / 5.0f) + 0.1f), 1.0f);

    gSPDisplayList(gDisplayListHead++, dl_draw_text_bg_box);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
}

void change_and_flash_dialog_text_color_lines(s8 colorMode, s8 lineNum, u8 *customColor) {
    u8 colorFade;

    if (colorMode == 1) {
        if (lineNum == 1) {
            gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, 255);
        } else {
            if (lineNum == gDialogLineNum) {
                colorFade = (gSineTable[gDialogColorFadeTimer >> 4] * 50.0f) + 200.0f;
                gDPSetEnvColor(gDisplayListHead++, colorFade, colorFade, colorFade, 255);
            } else {
                gDPSetEnvColor(gDisplayListHead++, 200, 200, 200, 255);
            }
        }
    } else {
        switch (gDialogBoxType) {
            case DIALOG_TYPE_ROTATE:
                if (*customColor == 2) {
                    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, 255);
                    *customColor = 0;
                }
                break;
            case DIALOG_TYPE_ZOOM:
                gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, 255);
                break;
        }
    }
}

#define X_VAL3 0.0f
#define Y_VAL3 16

void handle_dialog_scroll_page_state(s8 lineNum, s8 totalLines, s8 *pageState, s8 *xMatrix, s16 *linePos) {
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    if (lineNum == totalLines) {
        *pageState = DIALOG_PAGE_STATE_SCROLL;
        return;
    }
    create_dl_translation_matrix(MENU_MTX_PUSH, 0.0f, 2 - (lineNum * 16), 0);

    *linePos = 0;
    *xMatrix = 1;
}

void render_star_count_dialog_text(s8 *xMatrix, s16 *linePos) {
    s8 tensDigit = gDialogVariable / 10;
    s8 onesDigit = gDialogVariable - (tensDigit * 10); // remainder

    if (tensDigit != 0) {
        if (*xMatrix != 1) {
            create_dl_translation_matrix(MENU_MTX_NOPUSH, (f32)(gDialogCharWidths[DIALOG_CHAR_SPACE] * *xMatrix), 0, 0);
        }

        render_generic_char(tensDigit);
        create_dl_translation_matrix(MENU_MTX_NOPUSH, (f32) gDialogCharWidths[tensDigit], 0, 0);
        *xMatrix = 1;
        (*linePos)++;
    }

    if (*xMatrix != 1) {
        create_dl_translation_matrix(MENU_MTX_NOPUSH, (f32)(gDialogCharWidths[DIALOG_CHAR_SPACE] * (*xMatrix - 1)), 0, 0);
    }

    render_generic_char(onesDigit);
    create_dl_translation_matrix(MENU_MTX_NOPUSH, (f32) gDialogCharWidths[onesDigit], 0, 0);
    (*linePos)++;
    *xMatrix = 1;
}

void render_multi_text_string_lines(s8 multiTextId, s8 lineNum, s16 *linePos, s8 linesPerBox, s8 xMatrix, s8 lowerBound) {
    s8 i;
    struct MultiTextEntry textLengths[2] = {
        { 3, { TEXT_THE_RAW } },
        { 3, { TEXT_YOU_RAW } },
    };

    if (lineNum >= lowerBound && lineNum <= (lowerBound + linesPerBox)) {
        if (*linePos != 0 || xMatrix != 1) {
            create_dl_translation_matrix(MENU_MTX_NOPUSH, (gDialogCharWidths[DIALOG_CHAR_SPACE] * (xMatrix - 1)), 0, 0);
        }
        for (i = 0; i < textLengths[multiTextId].length; i++) {
            render_generic_char(textLengths[multiTextId].str[i]);
            create_dl_translation_matrix(MENU_MTX_NOPUSH, (gDialogCharWidths[textLengths[multiTextId].str[i]]), 0, 0);
        }
    }
    linePos += textLengths[multiTextId].length;
}

u32 ensure_nonnegative(s16 value) {
    return ((value < 0) ? 0 : value);
}

void handle_dialog_text_and_pages(s8 colorMode, struct DialogEntry *dialog, s8 lowerBound) {
    u8 strChar;
    s16 colorLoop;
    ColorRGBA rgbaColors = { 0x00, 0x00, 0x00, 0x00 };
    u8 customColor = 0;
    u8 diffTmp = 0;
    u8 *str = segmented_to_virtual(dialog->str);
    s8 lineNum = 1;
    s8 totalLines;
    s8 pageState = DIALOG_PAGE_STATE_NONE;
    UNUSED s8 mark = DIALOG_MARK_NONE; // unused in US and EU
    s8 xMatrix = 1;
    s8 linesPerBox = dialog->linesPerBox;
    s16 strIdx;
    s16 linePos = 0;

    if (gDialogBoxState == DIALOG_STATE_HORIZONTAL) {
        // If scrolling, consider the number of lines for both
        // the current page and the page being scrolled to.
        totalLines = linesPerBox * 2 + 1;
    } else {
        totalLines = linesPerBox + 1;
    }

    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    strIdx = gDialogTextPos;

    if (gDialogBoxState == DIALOG_STATE_HORIZONTAL) {
        create_dl_translation_matrix(MENU_MTX_NOPUSH, 0, (f32) gDialogScrollOffsetY, 0);
    }

    create_dl_translation_matrix(MENU_MTX_PUSH, X_VAL3, 2 - lineNum * Y_VAL3, 0);

    while (pageState == DIALOG_PAGE_STATE_NONE) {
        if (customColor == 1) {
            gDPSetEnvColor(gDisplayListHead++, rgbaColors[0], rgbaColors[1], rgbaColors[2], rgbaColors[3]);
        } else {
            change_and_flash_dialog_text_color_lines(colorMode, lineNum, &customColor);
        }
        strChar = str[strIdx];

        switch (strChar) {
            case DIALOG_CHAR_TERMINATOR:
                pageState = DIALOG_PAGE_STATE_END;
                gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
                break;
            case DIALOG_CHAR_COLOR:
                customColor = 1;
                strIdx++;
                for (colorLoop = (strIdx + 8); strIdx < colorLoop; ++strIdx) {
                    diffTmp = 0;
                    if ((str[strIdx] >= 0x24) && (str[strIdx] <= 0x29)) {
                        diffTmp = 0x1A;
                    } else if (str[strIdx] >= 0x10) {
                        customColor = 2;
                        strIdx = (colorLoop - 8);
                        for (diffTmp = 0; diffTmp < 8; ++diffTmp) {
                            if (str[strIdx + diffTmp] != 0x9F) {
                                break;
                            }
                        }
                        if (diffTmp == 8) {
                            strIdx += diffTmp;
                        }
                        break;
                    }
                    if (((8 - (colorLoop - strIdx)) % 2) == 0) {
                        rgbaColors[(8 - (colorLoop - strIdx)) / 2] = (((str[strIdx] - diffTmp) & 0x0F) << 4);
                    } else {
                        rgbaColors[(8 - (colorLoop - strIdx)) / 2] += ((str[strIdx] - diffTmp) & 0x0F);
                    }
                }
                strIdx--;
                break;
            case DIALOG_CHAR_NEWLINE:
                lineNum++;
                handle_dialog_scroll_page_state(lineNum, totalLines, &pageState, &xMatrix, &linePos);
                break;
            case DIALOG_CHAR_DAKUTEN:
                mark = DIALOG_MARK_DAKUTEN;
                break;
            case DIALOG_CHAR_PERIOD_OR_HANDAKUTEN:
                mark = DIALOG_MARK_HANDAKUTEN;
                break;
            case DIALOG_CHAR_SPACE:
                xMatrix++;
                linePos++;
                break;
            case DIALOG_CHAR_SLASH:
                xMatrix += 2;
                linePos += 2;
                break;
            case DIALOG_CHAR_MULTI_THE:
                render_multi_text_string_lines(STRING_THE, lineNum, &linePos, linesPerBox, xMatrix, lowerBound);
                xMatrix = 1;
                break;
            case DIALOG_CHAR_MULTI_YOU:
                render_multi_text_string_lines(STRING_YOU, lineNum, &linePos, linesPerBox, xMatrix, lowerBound);
                xMatrix = 1;
                break;
            case DIALOG_CHAR_STAR_COUNT:
                render_star_count_dialog_text(&xMatrix, &linePos);
                break;
            default: // any other character
                if ((lineNum >= lowerBound) && (lineNum <= (lowerBound + linesPerBox))) {
                    if (linePos || xMatrix != 1) {
                        create_dl_translation_matrix(
                            MENU_MTX_NOPUSH, (f32)(gDialogCharWidths[DIALOG_CHAR_SPACE] * (xMatrix - 1)), 0, 0);
                    }

                    render_generic_char(strChar);
                    create_dl_translation_matrix(MENU_MTX_NOPUSH, (f32)(gDialogCharWidths[strChar]), 0, 0);
                    xMatrix = 1;
                    linePos++;
                }
        }


        strIdx++;
    }

    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);

    if (gDialogBoxState == DIALOG_STATE_VERTICAL) {
        if (pageState == DIALOG_PAGE_STATE_END) {
            gLastDialogPageStrPos = -1;
        } else {
            gLastDialogPageStrPos = strIdx;
        }
    }

    gLastDialogLineNum = lineNum;
}

#define X_VAL4_1 56
#define X_VAL4_2 47
#define Y_VAL4_1  2
#define Y_VAL4_2 16

void render_dialog_triangle_choice(void) {
    if (gDialogBoxState == DIALOG_STATE_VERTICAL) {
        handle_menu_scrolling(MENU_SCROLL_HORIZONTAL, &gDialogLineNum, 1, 2, SOUND_MENU_CHANGE_SELECT);
    }

    create_dl_translation_matrix(MENU_MTX_NOPUSH, (gDialogLineNum * X_VAL4_1) - X_VAL4_2, Y_VAL4_1 - (gLastDialogLineNum * Y_VAL4_2), 0);

    if (gDialogBoxType == DIALOG_TYPE_ROTATE) {
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, 255);
    } else {
        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, 255);
    }

    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
}

#define X_VAL5 118.0f
#define Y_VAL5_1 -16
#define Y_VAL5_2 5
#define X_Y_VAL6 0.8f

void render_dialog_triangle_next(s8 linesPerBox) {
    s32 globalTimer = gGlobalTimer;

    if (globalTimer & 0x8) {
        return;
    }

    create_dl_translation_matrix(MENU_MTX_PUSH, X_VAL5, (linesPerBox * Y_VAL5_1) + Y_VAL5_2, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, X_Y_VAL6, X_Y_VAL6, 1.0f);
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, -DEFAULT_DIALOG_BOX_ANGLE, 0, 0, 1.0f);

    if (gDialogBoxType == DIALOG_TYPE_ROTATE) { // White Text
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, 255);
    } else { // Black Text
        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, 255);
    }

    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
}


void handle_special_dialog_text(s16 dialogID) { // dialog ID tables, in order
    // King Bob-omb (Start), Whomp (Start), King Bob-omb (throw him out), Eyerock (Start), Wiggler (Start)
    s16 dialogBossStart[] = { DIALOG_017, DIALOG_114, DIALOG_128, DIALOG_117, DIALOG_150 };
    // Koopa the Quick (BoB), Koopa the Quick (THI), Penguin Race, Koopa the Quick (GBK)
    s16 dialogRaceSound[] = { DIALOG_005, DIALOG_009, DIALOG_055, DIALOG_274             };
    // Red Switch, Green Switch, Blue Switch, 100 coins star, Bowser Red Coin Star
    s16 dialogStarSound[] = { DIALOG_010, DIALOG_011, DIALOG_012, DIALOG_013, DIALOG_014 };
    // King Bob-omb (Start), Whomp (Defeated), King Bob-omb (Defeated, missing in JP), Eyerock (Defeated), Wiggler (Defeated)
    s16 dialogBossStop[]  = { DIALOG_017, DIALOG_115, DIALOG_116, DIALOG_118, DIALOG_152 };
    s16 i;

    for (i = 0; i < (s16) ARRAY_COUNT(dialogBossStart); i++) {
        if (dialogBossStart[i] == dialogID) {
            seq_player_unlower_volume(SEQ_PLAYER_LEVEL, 60);
            play_music(SEQ_PLAYER_LEVEL, SEQUENCE_ARGS(4, SEQ_EVENT_BOSS), 0);
            return;
        }
    }

    for (i = 0; i < (s16) ARRAY_COUNT(dialogRaceSound); i++) {
        if (dialogRaceSound[i] == dialogID && gDialogLineNum == 1) {
            play_race_fanfare();
            return;
        }
    }

    for (i = 0; i < (s16) ARRAY_COUNT(dialogStarSound); i++) {
        if (dialogStarSound[i] == dialogID && gDialogLineNum == 1) {
            play_sound(SOUND_MENU_STAR_SOUND, gGlobalSoundSource);
            return;
        }
    }

    for (i = 0; i < (s16) ARRAY_COUNT(dialogBossStop); i++) {
        if (dialogBossStop[i] == dialogID) {
            seq_player_fade_out(SEQ_PLAYER_LEVEL, 1);
            return;
        }
    }
}

s16 gMenuMode = MENU_MODE_NONE;

u8 gEndCutsceneStrEn0[] = { TEXT_FILE_MARIO_EXCLAMATION };
u8 gEndCutsceneStrEn1[] = { TEXT_POWER_STARS_RESTORED };
u8 gEndCutsceneStrEn2[] = { TEXT_THANKS_TO_YOU };
u8 gEndCutsceneStrEn3[] = { TEXT_THANK_YOU_MARIO };
u8 gEndCutsceneStrEn4[] = { TEXT_SOMETHING_SPECIAL };
u8 gEndCutsceneStrEn5[] = { TEXT_LISTEN_EVERYBODY };
u8 gEndCutsceneStrEn6[] = { TEXT_LETS_HAVE_CAKE };
u8 gEndCutsceneStrEn7[] = { TEXT_FOR_MARIO };
u8 gEndCutsceneStrEn8[] = { TEXT_FILE_MARIO_QUESTION };

u8 *gEndCutsceneStringsEn[] = {
    gEndCutsceneStrEn0,
    gEndCutsceneStrEn1,
    gEndCutsceneStrEn2,
    gEndCutsceneStrEn3,
    gEndCutsceneStrEn4,
    gEndCutsceneStrEn5,
    gEndCutsceneStrEn6,
    gEndCutsceneStrEn7,
    // This [8] string is actually unused. In the cutscene handler, the developers do not
    // set the 8th one, but use the first string again at the very end, so Peach ends up
    // saying "Mario!" twice. It is likely that she was originally meant to say "Mario?" at
    // the end but the developers changed their mind, possibly because the line recorded
    // sounded more like an exclamation than a question.
    gEndCutsceneStrEn8,
    NULL
};


u16 gCutsceneMsgFade        =  0;
s16 gCutsceneMsgIndex       = -1;
s16 gCutsceneMsgDuration    = -1;
s16 gCutsceneMsgTimer       =  0;
s8  gDialogCameraAngleIndex = CAM_SELECTION_MARIO;
s8  gDialogCourseActNum     =  1;

#define DIAG_VAL1  16
#define DIAG_VAL3 132 // US & EU
#define DIAG_VAL4   5
#define DIAG_VAL2 240 // JP & US

void render_dialog_entries(void) {
    s8 lowerBound = 0;
    void **dialogTable = segmented_to_virtual(languageTable[gInGameLanguage][0]);
    struct DialogEntry *dialog = segmented_to_virtual(dialogTable[gDialogID]);

    // if the dialog entry is invalid, set the ID to DIALOG_NONE.
    if (segmented_to_virtual(NULL) == dialog) {
        gDialogID = DIALOG_NONE;
        return;
    }

    switch (gDialogBoxState) {
        case DIALOG_STATE_OPENING:
            if (gDialogBoxOpenTimer == DEFAULT_DIALOG_BOX_ANGLE) {
                play_dialog_sound(gDialogID);
                play_sound(SOUND_MENU_MESSAGE_APPEAR, gGlobalSoundSource);
            }

            if (gDialogBoxType == DIALOG_TYPE_ROTATE) {
                gDialogBoxOpenTimer -= 7.5f;
                gDialogBoxScale -= 1.5f;
            } else {
                gDialogBoxOpenTimer -= 10.0f;
                gDialogBoxScale -= 2.0f;
            }

            if (gDialogBoxOpenTimer == 0.0f) {
                gDialogBoxState = DIALOG_STATE_VERTICAL;
                gDialogLineNum = 1;
            }
            lowerBound = 1;
            break;

        case DIALOG_STATE_VERTICAL:
            gDialogBoxOpenTimer = 0.0f;

            if (gPlayer1Controller->buttonPressed & (A_BUTTON | B_BUTTON)) {
                if (gLastDialogPageStrPos == -1) {
                    handle_special_dialog_text(gDialogID);
                    gDialogBoxState = DIALOG_STATE_CLOSING;
                } else {
                    gDialogBoxState = DIALOG_STATE_HORIZONTAL;
                    play_sound(SOUND_MENU_MESSAGE_NEXT_PAGE, gGlobalSoundSource);
                }
            }
            lowerBound = 1;
            break;
        case DIALOG_STATE_HORIZONTAL: // scrolling
            gDialogScrollOffsetY += (dialog->linesPerBox * 2);

            if (gDialogScrollOffsetY >= dialog->linesPerBox * DIAG_VAL1) {
                gDialogTextPos = gLastDialogPageStrPos;
                gDialogBoxState = DIALOG_STATE_VERTICAL;
                gDialogScrollOffsetY = 0;
            }
            lowerBound = (gDialogScrollOffsetY / DIAG_VAL1) + 1;
            break;

        case DIALOG_STATE_CLOSING:
            if (gDialogBoxOpenTimer == 20.0f) {
                level_set_transition(0, NULL);
                play_sound(SOUND_MENU_MESSAGE_DISAPPEAR, gGlobalSoundSource);

                gDialogResponse = gDialogLineNum;
            }

            gDialogBoxOpenTimer = gDialogBoxOpenTimer + 10.0f;
            gDialogBoxScale = gDialogBoxScale + 2.0f;

            if (gDialogBoxOpenTimer == DEFAULT_DIALOG_BOX_ANGLE) {
                gDialogBoxState = DIALOG_STATE_OPENING;
                gDialogID = DIALOG_NONE;
                gDialogTextPos = 0;
                gLastDialogResponse = 0;
                gLastDialogPageStrPos = 0;
                gDialogResponse = DIALOG_RESPONSE_NONE;
            }
            lowerBound = 1;
            break;
    }

    render_dialog_box_type(dialog, dialog->linesPerBox);

    gDPSetScissor(gDisplayListHead++, G_SC_NON_INTERLACE,
                  // Horizontal scissoring isn't really required and can potentially mess up widescreen enhancements.
#ifdef WIDESCREEN
                  0,
#else
                  ensure_nonnegative(dialog->leftOffset),
#endif
                  ensure_nonnegative(DIAG_VAL2 - dialog->width),
#ifdef WIDESCREEN
                  SCREEN_WIDTH,
#else
                  ensure_nonnegative(DIAG_VAL3 + dialog->leftOffset),
#endif
                  ensure_nonnegative(240 + ((dialog->linesPerBox * 80) / DIAG_VAL4) - dialog->width));
    handle_dialog_text_and_pages(0, dialog, lowerBound);

    if (gLastDialogPageStrPos == -1 && gLastDialogResponse == 1) {
        render_dialog_triangle_choice();
    }
    gDPSetScissor(gDisplayListHead++, G_SC_NON_INTERLACE, 2, 2, SCREEN_WIDTH - gBorderHeight / 2, SCREEN_HEIGHT - gBorderHeight / 2);
    if (gLastDialogPageStrPos != -1 && gDialogBoxState == DIALOG_STATE_VERTICAL) {
        render_dialog_triangle_next(dialog->linesPerBox);
    }
}

// Calls a gMenuMode value defined by render_menus_and_dialogs cases
void set_menu_mode(s16 mode) {
    if (gMenuMode == MENU_MODE_NONE) {
        gMenuMode = mode;
    }
}

void reset_cutscene_msg_fade(void) {
    gCutsceneMsgFade = 0;
}

void dl_rgba16_begin_cutscene_msg_fade(void) {
    gSPDisplayList(gDisplayListHead++, dl_rgba16_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gCutsceneMsgFade);
}

void dl_rgba16_stop_cutscene_msg_fade(void) {
    gSPDisplayList(gDisplayListHead++, dl_rgba16_text_end);

    if (gCutsceneMsgFade < 250) {
        gCutsceneMsgFade += 25;
    } else {
        gCutsceneMsgFade = 255;
    }
}

u32 ascii_to_credits_char(u8 c) {
    if (c >= 'A' && c <= 'Z') return (c - ('A' - 0xA));
    if (c >= 'a' && c <= 'z') return (c - ('a' - 0xA)); // remap lower to upper case
    if (c == ' ') return GLOBAL_CHAR_SPACE;
    if (c == '.') return 0x24;
    if (c == '3') return ASCII_TO_DIALOG('3');
    if (c == '4') return ASCII_TO_DIALOG('4');
    if (c == '6') return ASCII_TO_DIALOG('6');

    return GLOBAL_CHAR_SPACE;
}

void print_credits_str_ascii(s16 x, s16 y, const char *str) {
    s32 pos = 0;
    u8 c = str[pos];
    u8 creditStr[100];

    while (c != 0) {
        creditStr[pos++] = ascii_to_credits_char(c);
        c = str[pos];
    }

    creditStr[pos] = GLOBAR_CHAR_TERMINATOR;

    print_credits_string(x, y, creditStr);
}

void set_cutscene_message(s16 xOffset, s16 yOffset, s16 msgIndex, s16 msgDuration) {
    // is message done printing?
    if (gCutsceneMsgIndex == -1) {
        gCutsceneMsgIndex = msgIndex;
        gCutsceneMsgDuration = msgDuration;
        gCutsceneMsgTimer = 0;
        gCutsceneMsgXOffset = xOffset;
        gCutsceneMsgYOffset = yOffset;
        gCutsceneMsgFade = 0;
    }
}

void do_cutscene_handler(void) {
    // is a cutscene playing? do not perform this handler's actions if so.
    if (gCutsceneMsgIndex == -1) {
        return;
    }
    
    create_dl_ortho_matrix();

    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gCutsceneMsgFade);

    // get the x coordinate of where the cutscene string starts.
    s16 x = get_str_x_pos_from_center(gCutsceneMsgXOffset, gEndCutsceneStringsEn[gCutsceneMsgIndex], 10.0f);
    print_generic_string(x, 240 - gCutsceneMsgYOffset, gEndCutsceneStringsEn[gCutsceneMsgIndex]);

    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);

    // if the timing variable is less than 5, increment
    // the fade until we are at full opacity.
    if (gCutsceneMsgTimer < 5) {
        gCutsceneMsgFade += 50;
    }

    // if the cutscene frame length + the fade-in counter is
    // less than the timer, it means we have exceeded the
    // time that the message is supposed to remain on
    // screen. if (message_duration = 50) and (msg_timer = 55)
    // then after the first 5 frames, the message will remain
    // on screen for another 50 frames until it starts fading.
    if (gCutsceneMsgDuration + 5 < gCutsceneMsgTimer) {
        gCutsceneMsgFade -= 50;
    }

    // like the first check, it takes 5 frames to fade out, so
    // perform a + 10 to account for the earlier check (10-5=5).
    if (gCutsceneMsgDuration + 10 < gCutsceneMsgTimer) {
        gCutsceneMsgIndex = -1;
        gCutsceneMsgFade = 0;
        gCutsceneMsgTimer = 0;
        return;
    }

    gCutsceneMsgTimer++;
}

#define PEACH_MESSAGE_TIMER 250

#define STR_X  38
#define STR_Y 142

// "Dear Mario" message handler
void print_peach_letter_message(void) {
    void **dialogTable = segmented_to_virtual(seg2_dialog_table);
    struct DialogEntry *dialog = segmented_to_virtual(dialogTable[gDialogID]);

    u8 *str = segmented_to_virtual(dialog->str);

    create_dl_translation_matrix(MENU_MTX_PUSH, 97.0f, 118.0f, 0);

    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gCutsceneMsgFade);
    gSPDisplayList(gDisplayListHead++, castle_grounds_seg7_dl_0700EA58);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 20, 20, 20, gCutsceneMsgFade);

    print_generic_string(STR_X, STR_Y, str);

    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, 255);
    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);
    gDPSetEnvColor(gDisplayListHead++, 200, 80, 120, gCutsceneMsgFade);
    gSPDisplayList(gDisplayListHead++, castle_grounds_seg7_us_dl_0700F2E8);


    // at the start/end of message, reset the fade.
    if (gCutsceneMsgTimer == 0) {
        gCutsceneMsgFade = 0;
    }

    // we're less than 20 increments, so increase the fade.
    if (gCutsceneMsgTimer < 20) {
        gCutsceneMsgFade += 10;
    }

    // we're after PEACH_MESSAGE_TIMER increments, so decrease the fade.
    if (gCutsceneMsgTimer > PEACH_MESSAGE_TIMER) {
        gCutsceneMsgFade -= 10;
    }

    // 20 increments after the start of the decrease, we're
    // back where we are, so reset everything at the end.
    if (gCutsceneMsgTimer > (PEACH_MESSAGE_TIMER + 20)) {
        gCutsceneMsgIndex = -1;
        gCutsceneMsgFade = 0; //! uselessly reset since the next execution will just set it to 0 again.
        gDialogID = DIALOG_NONE;
        gCutsceneMsgTimer = 0;
        return; // return to avoid incrementing the timer
    }

    gCutsceneMsgTimer++;
}

/**
 * Renders the cannon reticle when Mario is inside a cannon.
 * Formed by four triangles.
 */
void render_hud_cannon_reticle(void) {
    create_dl_translation_matrix(MENU_MTX_PUSH, 160.0f, 120.0f, 0);

    gDPSetEnvColor(gDisplayListHead++, 50, 50, 50, 180);
    create_dl_translation_matrix(MENU_MTX_PUSH, -20.0f, -8.0f, 0);
    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    create_dl_translation_matrix(MENU_MTX_PUSH, 20.0f, 8.0f, 0);
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, 180.0f, 0, 0, 1.0f);
    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    create_dl_translation_matrix(MENU_MTX_PUSH, 8.0f, -20.0f, 0);
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, DEFAULT_DIALOG_BOX_ANGLE, 0, 0, 1.0f);
    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    create_dl_translation_matrix(MENU_MTX_PUSH, -8.0f, 20.0f, 0);
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, -DEFAULT_DIALOG_BOX_ANGLE, 0, 0, 1.0f);
    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
}

void reset_red_coins_collected(void) {
    gRedCoinsCollected = 0;
}

void change_dialog_camera_angle(void) {
    if (cam_select_alt_mode(0) == CAM_SELECTION_MARIO) {
        gDialogCameraAngleIndex = CAM_SELECTION_MARIO;
    } else {
        gDialogCameraAngleIndex = CAM_SELECTION_FIXED;
    }
}

void shade_screen(void) {
    Gfx* dlHead = gDisplayListHead;

    gSPDisplayList(dlHead++, dl_shade_screen_begin);
    gDPFillRectangle(dlHead++, GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(0), gBorderHeight,
        (GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(0)), ((SCREEN_HEIGHT - gBorderHeight)));
    

    if(gBorderWidth > 40) {
        //draw the portrait mode borders behind the pause menu
        gDPSetFillColor(dlHead++, GPACK_RGBA5551(0, 0, 0, 0) << 16 | GPACK_RGBA5551(0, 0, 0, 0));
        gDPSetPrimColor(dlHead++, 0, 0, 0, 0, 0, 255);
        gDPFillRectangle(dlHead++, 
            0, 0, 
            70, 240);

        gDPFillRectangle(dlHead++, 
            250, 0, 
            320, 240);
    }

    gSPDisplayList(dlHead++, dl_shade_screen_end);

    gDisplayListHead = dlHead;
}

void shade_screen_fade(u8 alpha) {
    Gfx* dlHead = gDisplayListHead;

    gSPDisplayList(dlHead++, dl_shade_screen_begin);
    gDPSetPrimColor(dlHead++, 0, 0, 0, 0, 0, alpha);
    gDPFillRectangle(dlHead++, GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(0), gBorderHeight,
        (GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(0)), ((SCREEN_HEIGHT - gBorderHeight)));
    

    //PASSIVE_PORTRAIT_MODE black bars
    if(gBorderWidth > 40) {
        //draw the portrait mode borders behind the pause menu
        gDPSetFillColor(dlHead++, GPACK_RGBA5551(0, 0, 0, 0) << 16 | GPACK_RGBA5551(0, 0, 0, 0));
        gDPSetPrimColor(dlHead++, 0, 0, 0, 0, 0, 255);
        gDPFillRectangle(dlHead++, 
            0, 0, 
            70, 240);

        gDPFillRectangle(dlHead++, 
            250, 0, 
            320, 240);
    }

    gSPDisplayList(dlHead++, dl_shade_screen_end);

    gDisplayListHead = dlHead;
}



void print_animated_red_coin(s16 x, s16 y) {
    s32 globalTimer = gGlobalTimer;

    create_dl_translation_matrix(MENU_MTX_PUSH, x, y, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, 0.2f, 0.2f, 1.0f);
    gDPSetRenderMode(gDisplayListHead++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);

    switch (globalTimer & 0x6) {
        case 0: gSPDisplayList(gDisplayListHead++, coin_seg3_dl_red_front     ); break;
        case 2: gSPDisplayList(gDisplayListHead++, coin_seg3_dl_red_tilt_right); break;
        case 4: gSPDisplayList(gDisplayListHead++, coin_seg3_dl_red_side      ); break;
        case 6: gSPDisplayList(gDisplayListHead++, coin_seg3_dl_red_tilt_left ); break;
    }


    gDPSetRenderMode(gDisplayListHead++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
}

void render_pause_red_coins(void) {
    s8 x;

    if (gRedCoinsCollected <= 9) {
        for (x = 0; x < gRedCoinsCollected; x++) {
            print_animated_red_coin(GFX_DIMENSIONS_FROM_LEFT_EDGE(30) + x * 20, 16);
        }
    }
    else {
        print_animated_red_coin(GFX_DIMENSIONS_FROM_RIGHT_EDGE(108), 16);
        Mtx *mtx;

        mtx = alloc_display_list(sizeof(*mtx));
        if (mtx == NULL) {
            return;
        }
        guOrtho(mtx, 0.0f, SCREEN_WIDTH, 0.0f, SCREEN_HEIGHT, -10.0f, 10.0f, 1.0f);
        gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(mtx), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(gDisplayListHead++, dl_hud_img_begin);

        s8 redCoinCount = gRedCoinsCollected;
        if (redCoinCount > 99) {
            redCoinCount = 99;
        }

        add_glyph_texture(GLYPH_MULTIPLY);
        render_textrect(GFX_DIMENSIONS_FROM_RIGHT_EDGE(100), 16, 0);
        add_glyph_texture(char_to_glyph_index((char) (48 + (redCoinCount / 10))));
        render_textrect(GFX_DIMENSIONS_FROM_RIGHT_EDGE(86), 16, 0);
        add_glyph_texture(char_to_glyph_index((char) (48 + (redCoinCount % 10))));
        render_textrect(GFX_DIMENSIONS_FROM_RIGHT_EDGE(86), 16, 1);

        gSPDisplayList(gDisplayListHead++, dl_hud_img_end);
    }
}

/// By default, not needed as puppycamera has an option, but should you wish to revert that, you are legally allowed.

#if defined(WIDE) && !defined(PUPPYCAM)
void render_widescreen_setting(void) {
    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
    if (!gConfig.widescreen) {
        print_generic_string(10, 20, textCurrRatio43);
        print_generic_string(10,  7, textPressL);
    } else {
        print_generic_string(10, 20, textCurrRatio169);
        print_generic_string(10,  7, textPressL);
    }
    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);
    if (gPlayer1Controller->buttonPressed & L_TRIG){
        gConfig.widescreen ^= 1;
        save_file_set_widescreen_mode(gConfig.widescreen);
    }
}
#endif

#if defined(VERSION_JP) || defined(VERSION_SH)
    #define CRS_NUM_X1 93
#elif defined(VERSION_US)
    #define CRS_NUM_X1 100
#elif defined(VERSION_EU)
    #define CRS_NUM_X1 get_string_width(LANGUAGE_ARRAY(textCourse)) + 51
#endif




// Renders the name of the course at the top of the screen, centered.
void render_pause_course_name(void) {
    u8 textCourse[] = { TEXT_COURSE };

    u8 strCourseNum[4];
    u8 levelNameX = 0;
    void **courseNameTbl = segmented_to_virtual(languageTable[gInGameLanguage][1]);
    u8 courseIndex = COURSE_NUM_TO_INDEX(gCurrCourseNum);
    u8 *courseName = segmented_to_virtual(courseNameTbl[courseIndex]);


    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    levelNameX = get_str_x_pos_from_center(160, courseName + 3, 10.0f);

    print_generic_string(levelNameX, 216, &courseName[3]);
    
    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);
}



//renders the current passive cards, or active cards the player has, using card textures 4, 5, 6, 7
void render_pause_cards(void) {
    //render passives
    gDPSetRenderMode(gDisplayListHead++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);

    gSPDisplayList(gDisplayListHead++, &card_static_load_card_face_4_tex);
    create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 32 + (80 * 0)), 112.0f, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, 1.6f, 1.6f, 1.6f); //scale up to 1:1 size
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, 180, 0, 1.0f, 0); //flip the card face-up
    gSPDisplayList(gDisplayListHead++, &card_static_card_static_mesh_layer_4);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    gSPDisplayList(gDisplayListHead++, &card_static_load_card_face_5_tex);
    create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 32 + (80 * 1)), 112.0f, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, 1.6f, 1.6f, 1.6f); //scale up to 1:1 size
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, 180, 0, 1.0f, 0); //flip the card face-up
    gSPDisplayList(gDisplayListHead++, &card_static_card_static_mesh_layer_4);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    gSPDisplayList(gDisplayListHead++, &card_static_load_card_face_6_tex);
    create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 32 + (80 * 2)), 112.0f, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, 1.6f, 1.6f, 1.6f); //scale up to 1:1 size
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, 180, 0, 1.0f, 0); //flip the card face-up
    gSPDisplayList(gDisplayListHead++, &card_static_card_static_mesh_layer_4);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    gSPDisplayList(gDisplayListHead++, &card_static_load_card_face_7_tex);
    create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 32 + (80 * 3)), 112.0f, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, 1.6f, 1.6f, 1.6f); //scale up to 1:1 size
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, 180, 0, 1.0f, 0); //flip the card face-up
    gSPDisplayList(gDisplayListHead++, &card_static_card_static_mesh_layer_4);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    gDPSetRenderMode(gDisplayListHead++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);

    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    
    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);
}


u8 deckFaceIndices[] = {0, 1, 2, 3, 4, 5};

//array of all the displaylists to draw the various card faces
Gfx *cardFaceDisplaylistTextures[] = {
    &card_static_load_card_face_0_tex,
    &card_static_load_card_face_1_tex,
    &card_static_load_card_face_2_tex,
    &card_static_load_card_face_3_tex,
    &card_static_load_card_face_4_tex,
    &card_static_load_card_face_5_tex,
    &card_static_load_card_face_6_tex,
    &card_static_load_card_face_7_tex,
};

f32 cardScrollOffset;

//renders out the masterdeck, letting you scroll through it
void render_pause_deck(void) {
    //render cards

    gDPSetRenderMode(gDisplayListHead++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);

    //off the left side of the screen
    gSPDisplayList(gDisplayListHead++, cardFaceDisplaylistTextures[deckFaceIndices[0]]);
    create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 32 + (80 * -1) + cardScrollOffset), 112.0f, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, 1.6f, 1.6f, 1.6f); //scale up to 1:1 size
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, 180, 0, 1.0f, 0); //flip the card face-up
    gSPDisplayList(gDisplayListHead++, &card_static_card_static_mesh_layer_4);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    //leftmost slot
    gSPDisplayList(gDisplayListHead++, cardFaceDisplaylistTextures[deckFaceIndices[1]]);
    create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 32 + (80 * 0) + cardScrollOffset), 112.0f, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, 1.6f, 1.6f, 1.6f); //scale up to 1:1 size
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, 180, 0, 1.0f, 0); //flip the card face-up
    gSPDisplayList(gDisplayListHead++, &card_static_card_static_mesh_layer_4);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    gSPDisplayList(gDisplayListHead++, cardFaceDisplaylistTextures[deckFaceIndices[2]]);
    create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 32 + (80 * 1) + cardScrollOffset), 112.0f, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, 1.6f, 1.6f, 1.6f); //scale up to 1:1 size
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, 180, 0, 1.0f, 0); //flip the card face-up
    gSPDisplayList(gDisplayListHead++, &card_static_card_static_mesh_layer_4);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    gSPDisplayList(gDisplayListHead++, cardFaceDisplaylistTextures[deckFaceIndices[3]]);
    create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 32 + (80 * 2) + cardScrollOffset), 112.0f, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, 1.6f, 1.6f, 1.6f); //scale up to 1:1 size
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, 180, 0, 1.0f, 0); //flip the card face-up
    gSPDisplayList(gDisplayListHead++, &card_static_card_static_mesh_layer_4);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    gSPDisplayList(gDisplayListHead++, cardFaceDisplaylistTextures[deckFaceIndices[4]]);
    create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 32 + (80 * 3) + cardScrollOffset), 112.0f, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, 1.6f, 1.6f, 1.6f); //scale up to 1:1 size
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, 180, 0, 1.0f, 0); //flip the card face-up
    gSPDisplayList(gDisplayListHead++, &card_static_card_static_mesh_layer_4);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    //off the right side of the screen
    gSPDisplayList(gDisplayListHead++, cardFaceDisplaylistTextures[deckFaceIndices[5]]);
    create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 32 + (80 * 4) + cardScrollOffset), 112.0f, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, 1.6f, 1.6f, 1.6f); //scale up to 1:1 size
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, 180, 0, 1.0f, 0); //flip the card face-up
    gSPDisplayList(gDisplayListHead++, &card_static_card_static_mesh_layer_4);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    gDPSetRenderMode(gDisplayListHead++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
}

#define TXT1_X 3
#define TXT2_X 119
#define Y_VAL7 2

void render_pause_camera_options(s16 x, s16 y, s8 *index, s16 xIndex) {
    u8 textLakituMario[] = { TEXT_LAKITU_MARIO };
    u8 textLakituStop[] = { TEXT_LAKITU_STOP };
    u8 textNormalUpClose[] = { TEXT_NORMAL_UPCLOSE };
    u8 textNormalFixed[] = { TEXT_NORMAL_FIXED };

    handle_menu_scrolling(MENU_SCROLL_HORIZONTAL, index, 1, 2, SOUND_MENU_CHANGE_SELECT);

    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    print_generic_string(x +     14, y +  2, textLakituMario);
    print_generic_string(x + TXT1_X, y - 13, LANGUAGE_ARRAY(textNormalUpClose));
    print_generic_string(x +    124, y +  2, textLakituStop);
    print_generic_string(x + TXT2_X, y - 13, LANGUAGE_ARRAY(textNormalFixed));

    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);
    create_dl_translation_matrix(MENU_MTX_PUSH, ((*index - 1) * xIndex) + x, y + Y_VAL7, 0);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    switch (*index) {
        case CAM_SELECTION_MARIO:
            cam_select_alt_mode(CAM_SELECTION_MARIO);
            break;
        case CAM_SELECTION_FIXED:
            cam_select_alt_mode(CAM_SELECTION_FIXED);
            break;
    }
}

#define X_VAL8 4
#define Y_VAL8 2

void render_pause_course_options(s16 x, s16 y, s8 *index, s16 yIndex) {
    u8 textContinue[] = { TEXT_CONTINUE };
    u8 textExitCourse[] = { TEXT_EXIT_COURSE };
    u8 textCameraAngleR[] = { TEXT_CAMERA_ANGLE_R };

    handle_menu_scrolling(MENU_SCROLL_VERTICAL, index, 1, 3, SOUND_MENU_CHANGE_SELECT);

    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    print_generic_string(x + 10, y - 2, textContinue);
    print_generic_string(x + 10, y - 17, textExitCourse);

    if (*index != MENU_OPT_CAMERA_ANGLE_R) {
        print_generic_string(x + 10, y - 33, LANGUAGE_ARRAY(textCameraAngleR));
        gSPDisplayList(gDisplayListHead++, dl_ia_text_end);

        create_dl_translation_matrix(MENU_MTX_PUSH, x - X_VAL8, (y - ((*index - 1) * yIndex)) - Y_VAL8, 0);

        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
        gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    }

    if (*index == MENU_OPT_CAMERA_ANGLE_R) {
        render_pause_camera_options(x - 42, y - 42, &gDialogCameraAngleIndex, 110);
    }
}

//gDialogRowNum -> x
//gDialogLineNum -> y

//setting for muting background music from the pause menu
u8 gBackgroundMusicMuted = FALSE;


//pause menu for levels
void render_pause_menu_options(s8 *row, s8 *line) {
    s8 dialogActiveOrPassivePrev = 1;
    u8 *texture_location_in_ram;
    char textBytes[16];
    
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    handle_menu_scrolling(MENU_SCROLL_VERTICAL, line, 1, 5, SOUND_MENU_CHANGE_SELECT);

    if (*line == 1) {
        //row of cards
        handle_menu_scrolling2(MENU_SCROLL_HORIZONTAL, row, 1, 4, SOUND_MENU_CHANGE_SELECT);

        create_dl_translation_matrix(MENU_MTX_PUSH, (8 +8 + 32 + (80 * (*row - 1))), 130 - 16 - 16, 0);
        create_dl_rotation_matrix(MENU_MTX_NOPUSH, 90.f, 0, 0, 1.f); //point the arrow up

    }
    if (*line == 2) {
        //choose between active and passive
        dialogActiveOrPassivePrev = gDialogActiveOrPassive;
        handle_menu_scrolling2(MENU_SCROLL_HORIZONTAL, &gDialogActiveOrPassive, 0, 3, SOUND_MENU_CHANGE_SELECT);
        if(gDialogActiveOrPassive == 0) {
            gDialogActiveOrPassive = 2; //wrap at either end
        }
        else if(gDialogActiveOrPassive == 3) {
            gDialogActiveOrPassive = 1; //wrap at either end
        }

        //also toggle with A button
        if (gPlayer1Controller->buttonPressed & A_BUTTON){
            play_sound(SOUND_MENU_CLICK_FILE_SELECT, gGlobalSoundSource); //click sound
            if(gDialogActiveOrPassive == MENU_CARDS_PASSIVE) {
                gDialogActiveOrPassive = MENU_CARDS_ACTIVE;
            }
            else {
                gDialogActiveOrPassive = MENU_CARDS_PASSIVE;
            }
        }
        

        if (gDialogActiveOrPassive != dialogActiveOrPassivePrev) {
            //it changed this frame, load the other cards
            if(gDialogActiveOrPassive == MENU_CARDS_PASSIVE) {
                //load passive card faces
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_4_rgba16);
                dma_read(texture_location_in_ram, ((gPermaPassives[0])*(11520))+passive_card_face_textures, ((gPermaPassives[0])*(11520))+passive_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_5_rgba16);
                dma_read(texture_location_in_ram, ((gPermaPassives[1])*(11520))+passive_card_face_textures, ((gPermaPassives[1])*(11520))+passive_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_6_rgba16);
                dma_read(texture_location_in_ram, ((gPermaPassives[2])*(11520))+passive_card_face_textures, ((gPermaPassives[2])*(11520))+passive_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_7_rgba16);
                dma_read(texture_location_in_ram, (gCurrPassive)*(11520)+passive_card_face_textures, (gCurrPassive)*(11520)+passive_card_face_textures+(11520));
            }
            else {
                //load active card faces
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_4_rgba16);
                dma_read(texture_location_in_ram, ((PlayerHand[0].enum_id)*(11520))+active_card_face_textures, ((PlayerHand[0].enum_id)*(11520))+active_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_5_rgba16);
                dma_read(texture_location_in_ram, ((PlayerHand[1].enum_id)*(11520))+active_card_face_textures, ((PlayerHand[1].enum_id)*(11520))+active_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_6_rgba16);
                dma_read(texture_location_in_ram, ((PlayerHand[2].enum_id)*(11520))+active_card_face_textures, ((PlayerHand[2].enum_id)*(11520))+active_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_7_rgba16);
                dma_read(texture_location_in_ram, (PlayerHand[3].enum_id)*(11520)+active_card_face_textures, (PlayerHand[3].enum_id)*(11520)+active_card_face_textures+(11520));
            }
            
        }

        create_dl_translation_matrix(MENU_MTX_PUSH, 160 - 32 - 10, 60, 0); //transform matrix for the triangle cursor
        
    }
    if (*line == 3) {
        //continue, change camera type
        handle_menu_scrolling2(MENU_SCROLL_HORIZONTAL, row, 1, 2, SOUND_MENU_CHANGE_SELECT);

        if(*row == 1) {
            //continue button
            create_dl_translation_matrix(MENU_MTX_PUSH, 10, 50, 0); //continue selected
        }
        if(*row == 2) {
            //toggle camera mode
            create_dl_translation_matrix(MENU_MTX_PUSH, 200 - 15, 50, 0); //toggle camera selected
            if (gPlayer1Controller->buttonPressed & A_BUTTON){
                play_sound(SOUND_MENU_CLICK_CHANGE_VIEW, gGlobalSoundSource); //camera click sound
                if(gDialogCameraAngleIndex == CAM_SELECTION_MARIO) {
                    gDialogCameraAngleIndex = CAM_SELECTION_FIXED;
                    cam_select_alt_mode(CAM_SELECTION_FIXED);
                }
                else {
                    gDialogCameraAngleIndex = CAM_SELECTION_MARIO;
                    cam_select_alt_mode(CAM_SELECTION_MARIO);
                }
            }
        }
        
    }
    if (*line == 4) {
        //forfeit, change aspect ratio
        handle_menu_scrolling2(MENU_SCROLL_HORIZONTAL, row, 1, 2, SOUND_MENU_CHANGE_SELECT);

        
        if(*row == 1) {
            create_dl_translation_matrix(MENU_MTX_PUSH, 10, 35, 0); //forfeit selected
        }
        if(*row == 2) {
            create_dl_translation_matrix(MENU_MTX_PUSH, 200 - 15, 35, 0); //aspect ratio selected
            //toggle aspect ratio
            if (gPlayer1Controller->buttonPressed & A_BUTTON){
                gConfig.widescreen ^= 1;
                save_file_set_widescreen_mode(gConfig.widescreen);
                play_sound(SOUND_MENU_CLICK_FILE_SELECT, gGlobalSoundSource); //click sound
            }
        }
        
    }
    if (*line == 5) {
        //mute BGM
        create_dl_translation_matrix(MENU_MTX_PUSH, 200 - 15, 20, 0); //mute selected
        if (gPlayer1Controller->buttonPressed & A_BUTTON){
            gBackgroundMusicMuted ^= 1;
            gSequencePlayers[SEQ_PLAYER_LEVEL].enabled = ~gBackgroundMusicMuted;
            gSequencePlayers[SEQ_PLAYER_LEVEL].muted = gBackgroundMusicMuted;
            
            play_sound(SOUND_MENU_CLICK_FILE_SELECT, gGlobalSoundSource); //click sound
            if(!gBackgroundMusicMuted) {
                set_background_music(gCurrentArea->musicParam, gCurrentArea->musicParam2, 0); //restart the music if unmuting
                
                //if you unmute mid koopa race like some kind of freak
                if (gCurrLevelNum == LEVEL_BOB && get_current_background_music() != SEQUENCE_ARGS(4, SEQ_LEVEL_SLIDE) && sTimerRunning) {
                    play_music(SEQ_PLAYER_LEVEL, SEQUENCE_ARGS(4, SEQ_LEVEL_SLIDE), 0);
                }
                // fade_volume_scale(SEQ_PLAYER_LEVEL, 255, 20); //fade it back in
                
            }
            else {
                // seq_player_fade_out(SEQ_PLAYER_LEVEL, 20); //fade it out
                // play_music(SEQ_PLAYER_LEVEL, SEQUENCE_ARGS(4, SEQUENCE_NONE), 0);
                
            }
        }
    }

    //draw the triangle with the transformation matrix set up before, then pop the matrix
    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    //print out the text

    u8 textCenter;

    if(gDialogActiveOrPassive == MENU_CARDS_PASSIVE) {
        print_generic_string(get_str_x_pos_from_center(160, textPassive, 10.0f), 60, textPassive);
        if(*line == 1) {
            if(*row < 4) {
                print_generic_string(get_str_x_pos_from_center(160, passive_card_name_table[gPermaPassives[(*row - 1)]], 10.0f), 80, passive_card_name_table[gPermaPassives[(*row - 1)]]);
            }
            else {
                print_generic_string(get_str_x_pos_from_center(160, passive_card_name_table[gCurrPassive], 10.0f), 80, passive_card_name_table[gCurrPassive]);
            }
        }
        //print text labels above cards for laminated or drawn
        textCenter = get_str_x_pos_from_center((8 + 32 + (80 * 0)), textCardLaminated, 10.0f);
        
        if(gPermaPassives[0] != NULL) {
            print_generic_string(textCenter, 112 + 92, textCardLaminated);
        }
        if(gPermaPassives[1] != NULL) {
            print_generic_string(textCenter + 80, 112 + 92, textCardLaminated);
        }
        if(gPermaPassives[2] != NULL) {
            print_generic_string(textCenter + 160, 112 + 92, textCardLaminated);
        }
        if(gCurrPassive != NULL) {
            print_generic_string(get_str_x_pos_from_center((8 + 32 + (80 * 3)), textCardDrawn, 10.0f), 112 + 92, textCardDrawn);
        }
        
    }
    else {
        print_generic_string(get_str_x_pos_from_center(160, textActive, 10.0f), 60, textActive);
        if(*line == 1) {
            print_generic_string(get_str_x_pos_from_center(160, active_card_name_table[PlayerHand[(*row - 1)].enum_id], 10.0f), 80, active_card_name_table[PlayerHand[(*row - 1)].enum_id]);
        }
        //print text labels above cards for button bound
        textCenter = get_str_x_pos_from_center((8 + 32 + (80 * 0)), textButtonB, 10.0f);
        
        print_generic_string(textCenter, 112 + 92, textButtonB);
        print_generic_string(textCenter + 80, 112 + 92, textButtonA);
        print_generic_string(textCenter + 160, 112 + 92, textButtonZ);
        print_generic_string(textCenter + 240, 112 + 92, textButtonR);
        
    }

    print_generic_string(25, 50, textContinue);

    //only allow exit course from a safe grounded action
    if((gMarioStates[0].action & ACT_FLAG_PAUSE_EXIT) && (gTotalCoins >= 20)) {
        print_generic_string(25, 35, textExitCourse); //if you have more than 20 coins in the hub, you can spend them to forfeit
    }
    else if((gMarioStates[0].action & ACT_FLAG_PAUSE_EXIT) && (gTotalCoins < 20) && (gMarioStates[0].numLives > 0)) {
        print_generic_string(25, 35, textExitCourseOneLife); //if you have less than 20 coins in the hub, it costs a life instead
    }
    else if ((gTotalCoins >= 20)){
        gDPSetEnvColor(gDisplayListHead++, 128, 128, 128, gDialogTextAlpha);
        print_generic_string(25, 35, textExitCourse);
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
    }
    else {
        gDPSetEnvColor(gDisplayListHead++, 128, 128, 128, gDialogTextAlpha);
        print_generic_string(25, 35, textExitCourseOneLife);
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
    }
    

    if (gDialogCameraAngleIndex == CAM_SELECTION_MARIO) {
        print_generic_string(200, 50, textLakituMario);
    } else {
        print_generic_string(200, 50, textLakituStop);
    }

    if (!gConfig.widescreen) {
        print_generic_string(200, 35, textCurrRatio43);
    } else {
        print_generic_string(200, 35, textCurrRatio169);
    }

    //15 pixel distance between rows, single new option at bottom
    //test
    if(gBackgroundMusicMuted) {
        print_generic_string(200, 20, textMusicOff);
    }
    else {
        print_generic_string(200, 20, textMusicOn);
    }
    
    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);

    //render card durabilities for active cards
    if(gDialogActiveOrPassive == MENU_CARDS_ACTIVE) {
        for (u8 i = 0; i < 4; i++)
        {
            if (PlayerHand[i].card_type == TYPE_ACTIVE) {
                u8 currentUses = PlayerHand[i].min_uses;
                u8 maxPossibleUses = Active_Cards[PlayerHand[i].enum_id].max_uses;
                
                if (maxPossibleUses == 1 || currentUses == maxPossibleUses) {
                    print_set_envcolour(247, 198, 0, 255); // Gold
                } else {
                    float ratio = (float)currentUses / maxPossibleUses;
                    u8 redValue = (u8)(247 * (1.0f - ratio));
                    u8 goldValue = (u8)(198 * ratio);
                    print_set_envcolour(247, goldValue, 0, 255);
                }

                sprintf(textBytes, "<SIZE_200>%d", PlayerHand[i].min_uses);

                print_small_text((3 + 32 + (80 * i) + 0), 112.0f, textBytes, PRINT_TEXT_ALIGN_CENTRE, PRINT_ALL, FONT_OUTLINE);
            }
        }
    }
}

//deckFaceIndices

void update_deck_face_indices(u8 offset) {
    u8 temp;
    temp = offset % 6;

    for (u8 i = 0; i < 6; i++)
    {
        deckFaceIndices[i] = temp;
        temp = (temp + 1) % 6;
    }
}

Texture *cardFaceTextures[] = {
    &card_static_CardFace_0_rgba16,
    &card_static_CardFace_1_rgba16,
    &card_static_CardFace_2_rgba16,
    &card_static_CardFace_3_rgba16,
    &card_static_CardFace_4_rgba16,
    &card_static_CardFace_5_rgba16,
    &card_static_CardFace_6_rgba16,
    &card_static_CardFace_7_rgba16,
};

u8 copy_subset_to_shuffle_deck(s8 type) {
    memset(ShuffleDeck, 0, sizeof(ShuffleDeck)); //wipe shuffledeck clean first
    u8 deckSizeSubset = 0;
    add_to_deck(ShuffleDeck, (Card){TYPE_DEPLETED, 0, 0, 0, 0}, DECK_MAX + 1); //pad the start with a single depleted card
    for (u8 i = 0; i < find_deck_size(MasterDeck, DECK_MAX); i++)
    {
        switch (type)
        {
            case 0:
                /* all cards */
                add_to_deck(ShuffleDeck, MasterDeck[i], DECK_MAX + 1);
                deckSizeSubset++;
                break;
            
            case TYPE_ACTIVE:
                if(MasterDeck[i].card_type == TYPE_ACTIVE) {
                    add_to_deck(ShuffleDeck, MasterDeck[i], DECK_MAX + 1);
                }
                deckSizeSubset++;
                break;
            case TYPE_PASSIVE:
                if(MasterDeck[i].card_type == TYPE_PASSIVE) {
                    add_to_deck(ShuffleDeck, MasterDeck[i], DECK_MAX + 1);
                }
                deckSizeSubset++;
                break;
            case TYPE_SPECIAL:
                if(MasterDeck[i].card_type == TYPE_SPECIAL) {
                    add_to_deck(ShuffleDeck, MasterDeck[i], DECK_MAX + 1);
                }
                deckSizeSubset++;
                break;
        }
    }
    
    return deckSizeSubset;
}


u8 deckSize;


u8 leftArrowStr[] = { TEXT_LEFT_ARROW };
u8 rightArrowStr[] = { TEXT_RIGHT_ARROW };

//pause menu for hubworld
void render_pause_menu_options_hubworld(s8 *row, s8 *line) {
    s8 dialogActiveOrPassivePrev = 1;
    u8 *texture_location_in_ram;
    u8 deckOffsetPrev = gDeckOffset;
    char textBytes[16];

    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    //gonna use the shuffledeck to store sorted subsets of the masterdeck
    //copy masterdeck to shuffledeck
    deckSize = find_deck_size(ShuffleDeck, DECK_MAX + 1);
    
    if (gRunActive == FALSE || (deckSize == 1 && gDialogActiveOrPassive != 5) || (gDialogActiveOrPassive == 5 && gCurrNumPermaPassives == 0)){
        handle_menu_scrolling(MENU_SCROLL_VERTICAL, line, 2, 5, SOUND_MENU_CHANGE_SELECT);
    } else {
        handle_menu_scrolling(MENU_SCROLL_VERTICAL, line, 1, 5, SOUND_MENU_CHANGE_SELECT);
    }

    if (*line == 1) {
        if (gDialogActiveOrPassive != 5){
            //displays the deck
            handle_menu_scrolling2(MENU_SCROLL_HORIZONTAL, row, 1, deckSize - 1, (random_u16() % 2) ? SOUND_MENU_CARD_1 : SOUND_MENU_CARD_2);

            approach_f32_asymptotic_bool(&cardScrollOffset, 0, 0.5f);

            //update the gDeckOffset if the row goes past its middle bounds
            if(*row > (gDeckOffset + 4)) {
                gDeckOffset++; 
                cardScrollOffset = 80.0f;
            }
            else if (*row < (gDeckOffset + 1)) {
                gDeckOffset--;
                cardScrollOffset = -80.0f;
            }

            //special case for the first card

            //keep decksize within bounds.
            if((gDeckOffset + 4) > deckSize - 1) {
                if(deckSize < 5) {
                    //for decks with 4 or less cards, keep deckOffset clamped
                    gDeckOffset = 0;
                    deckOffsetPrev = 0;
                }
                else {
                    gDeckOffset = deckSize - 4;
                }
                
            }

            update_deck_face_indices(gDeckOffset);

            if(gDeckOffset > deckOffsetPrev) {
                //deck offset changed, load a new card face
                texture_location_in_ram = segmented_to_virtual(cardFaceTextures[deckFaceIndices[5]]); //update the texture of the rightmost cardface 
                switch (ShuffleDeck[gDeckOffset+5].card_type)
                {
                case TYPE_ACTIVE:
                    /* code */
                    dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+5].enum_id)*(11520))+active_card_face_textures, ((ShuffleDeck[gDeckOffset+5].enum_id)*(11520))+active_card_face_textures+(11520));
                    break;
                
                case TYPE_PASSIVE:
                    dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+5].enum_id)*(11520))+passive_card_face_textures, ((ShuffleDeck[gDeckOffset+5].enum_id)*(11520))+passive_card_face_textures+(11520));
                    break;
                
                case TYPE_SPECIAL:
                    dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+5].enum_id)*(11520))+special_card_face_textures, ((ShuffleDeck[gDeckOffset+5].enum_id)*(11520))+special_card_face_textures+(11520));
                    break;

                }
                
            }
            else if (gDeckOffset < deckOffsetPrev) {
                //deck offset changed, load a new card face
                texture_location_in_ram = segmented_to_virtual(cardFaceTextures[deckFaceIndices[0]]); //update the texture of the leftmost cardface 
                switch (ShuffleDeck[gDeckOffset+0].card_type)
                {
                case TYPE_ACTIVE:
                    /* code */
                    dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+0].enum_id)*(11520))+active_card_face_textures, ((ShuffleDeck[gDeckOffset+0].enum_id)*(11520))+active_card_face_textures+(11520));
                    break;
                
                case TYPE_PASSIVE:
                    dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+0].enum_id)*(11520))+passive_card_face_textures, ((ShuffleDeck[gDeckOffset+0].enum_id)*(11520))+passive_card_face_textures+(11520));
                    break;
                
                case TYPE_SPECIAL:
                    dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+0].enum_id)*(11520))+special_card_face_textures, ((ShuffleDeck[gDeckOffset+0].enum_id)*(11520))+special_card_face_textures+(11520));
                    break;

                }
            }

            create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 8 + 32 + (80 * (*row - gDeckOffset - 1))), 130 - 16 - 16, 0);
            create_dl_rotation_matrix(MENU_MTX_NOPUSH, 90.f, 0, 0, 1.f); //point the arrow up

            

        } else {
            //displays the deck
            handle_menu_scrolling2(MENU_SCROLL_HORIZONTAL, row, 1, gCurrNumPermaPassives, (random_u16() % 2) ? SOUND_MENU_CARD_1 : SOUND_MENU_CARD_2);

            create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 8 + 32 + (80 * (*row - 1))), 130 - 16 - 16, 0);
            create_dl_rotation_matrix(MENU_MTX_NOPUSH, 90.f, 0, 0, 1.f); //point the arrow up

        }
    }
    if (*line == 2) {
        //choose between different deck sorts
        
        dialogActiveOrPassivePrev = gDialogActiveOrPassive;
        handle_menu_scrolling2(MENU_SCROLL_HORIZONTAL, &gDialogActiveOrPassive, 0, 6, SOUND_MENU_CHANGE_SELECT);
        if(gDialogActiveOrPassive == 0) {
            gDialogActiveOrPassive = 5; //wrap at either end
        }
        else if(gDialogActiveOrPassive == 6) {
            gDialogActiveOrPassive = 1; //wrap at either end
        }
        

        if (gDialogActiveOrPassive != dialogActiveOrPassivePrev) {
            //sort type changed this frame, load the new shuffledeck
            deckSize = copy_subset_to_shuffle_deck(gDialogActiveOrPassive - 1); //all, active, passive, special
            gDeckOffset = 0;
            update_deck_face_indices(gDeckOffset);
            //load new card faces, check if it needs to check perma
            if  (gDialogActiveOrPassive != 5) {
                for (u8 i = 0; i < 6; i++)
                {
                    texture_location_in_ram = segmented_to_virtual(cardFaceTextures[deckFaceIndices[gDeckOffset+i]]); //update the texture of the first 6 cardfaces
                    switch (ShuffleDeck[gDeckOffset+i].card_type)
                    {
                        case TYPE_ACTIVE:
                            dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+i].enum_id)*(11520))+active_card_face_textures, ((ShuffleDeck[gDeckOffset+i].enum_id)*(11520))+active_card_face_textures+(11520));
                            break;
                        
                        case TYPE_PASSIVE:
                            dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+i].enum_id)*(11520))+passive_card_face_textures, ((ShuffleDeck[gDeckOffset+i].enum_id)*(11520))+passive_card_face_textures+(11520));
                            break;
                        
                        case TYPE_SPECIAL:
                            dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+i].enum_id)*(11520))+special_card_face_textures, ((ShuffleDeck[gDeckOffset+i].enum_id)*(11520))+special_card_face_textures+(11520));
                            break;
                        
                        default:
                            dma_read(texture_location_in_ram, ((0)*(11520))+special_card_face_textures, ((0)*(11520))+special_card_face_textures+(11520)); //load blank
                            break;
                    }
                }
            } else {
                //load passive card faces
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_1_rgba16);
                dma_read(texture_location_in_ram, ((gPermaPassives[0])*(11520))+passive_card_face_textures, ((gPermaPassives[0])*(11520))+passive_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_2_rgba16);
                dma_read(texture_location_in_ram, ((gPermaPassives[1])*(11520))+passive_card_face_textures, ((gPermaPassives[1])*(11520))+passive_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_3_rgba16);
                dma_read(texture_location_in_ram, ((gPermaPassives[2])*(11520))+passive_card_face_textures, ((gPermaPassives[2])*(11520))+passive_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_4_rgba16);
                dma_read(texture_location_in_ram, ((0)*(11520))+special_card_face_textures, ((0)*(11520))+special_card_face_textures+(11520)); //load blank
            }
        }

        create_dl_translation_matrix(MENU_MTX_PUSH, 160 - 32 - 16, 60, 0); //transform matrix for the triangle cursor
        
    }
    if (*line == 3) {
        //continue, change camera type
        handle_menu_scrolling2(MENU_SCROLL_HORIZONTAL, row, 1, 2, SOUND_MENU_CHANGE_SELECT);

        if(*row == 1) {
            //continue button
            create_dl_translation_matrix(MENU_MTX_PUSH, 10, 50, 0); //continue selected
        }
        if(*row == 2) {
            //toggle camera mode
            create_dl_translation_matrix(MENU_MTX_PUSH, 200 - 15, 50, 0); //toggle camera selected
            if (gPlayer1Controller->buttonPressed & A_BUTTON){
                play_sound(SOUND_MENU_CLICK_CHANGE_VIEW, gGlobalSoundSource); //camera click sound
                if(gDialogCameraAngleIndex == CAM_SELECTION_MARIO) {
                    gDialogCameraAngleIndex = CAM_SELECTION_FIXED;
                    cam_select_alt_mode(CAM_SELECTION_FIXED);
                }
                else {
                    gDialogCameraAngleIndex = CAM_SELECTION_MARIO;
                    cam_select_alt_mode(CAM_SELECTION_MARIO);
                }
            }
        }
        
    }
    if (*line == 4) {
        //save and quit, change aspect ratio
        handle_menu_scrolling2(MENU_SCROLL_HORIZONTAL, row, 1, 2, SOUND_MENU_CHANGE_SELECT);

        
        if(*row == 1) {
            create_dl_translation_matrix(MENU_MTX_PUSH, 10, 35, 0); //save and quit selected
        }
        if(*row == 2) {
            create_dl_translation_matrix(MENU_MTX_PUSH, 200 - 15, 35, 0); //aspect ratio selected
            //toggle aspect ratio
            if (gPlayer1Controller->buttonPressed & A_BUTTON){
                gConfig.widescreen ^= 1;
                save_file_set_widescreen_mode(gConfig.widescreen);
                play_sound(SOUND_MENU_CLICK_FILE_SELECT, gGlobalSoundSource); //click sound
            }
        }
        
    }
    if (*line == 5) {
        //mute BGM
        create_dl_translation_matrix(MENU_MTX_PUSH, 200 - 15, 20, 0); //mute selected
        if (gPlayer1Controller->buttonPressed & A_BUTTON){
            gBackgroundMusicMuted ^= 1;
            gSequencePlayers[SEQ_PLAYER_LEVEL].enabled = ~gBackgroundMusicMuted;
            gSequencePlayers[SEQ_PLAYER_LEVEL].muted = gBackgroundMusicMuted;
            play_sound(SOUND_MENU_CLICK_FILE_SELECT, gGlobalSoundSource); //click sound
            if(!gBackgroundMusicMuted) {
                set_background_music(gCurrentArea->musicParam, gCurrentArea->musicParam2, 0); //restart the music if unmuting

                //if you unmute mid koopa race like some kind of freak
                if (gCurrLevelNum == LEVEL_BOB && get_current_background_music() != SEQUENCE_ARGS(4, SEQ_LEVEL_SLIDE) && sTimerRunning) {
                    play_music(SEQ_PLAYER_LEVEL, SEQUENCE_ARGS(4, SEQ_LEVEL_SLIDE), 0);
                }
                
            }
            else {
                // seq_player_fade_out(SEQ_PLAYER_LEVEL, 20); //fade it out
                // play_music(SEQ_PLAYER_LEVEL, SEQUENCE_ARGS(4, SEQUENCE_NONE), 0);
                
            }
        }
    }

    //draw the triangle with the transformation matrix set up before, then pop the matrix
    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    
    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    //print out the text

    u8 textCenter;

    


    //selected card names
    if(*line == 1) {
        if (gDialogActiveOrPassive != 5) {
            switch (ShuffleDeck[*row].card_type)
            {
            case TYPE_ACTIVE:
                print_generic_string(get_str_x_pos_from_center(160, active_card_name_table[ShuffleDeck[*row].enum_id], 10.0f), 80, active_card_name_table[ShuffleDeck[*row].enum_id]);
                break;
            
            case TYPE_PASSIVE:
                print_generic_string(get_str_x_pos_from_center(160, passive_card_name_table[ShuffleDeck[*row].enum_id], 10.0f), 80, passive_card_name_table[ShuffleDeck[*row].enum_id]);
                break;
            
            case TYPE_SPECIAL:
                print_generic_string(get_str_x_pos_from_center(160, special_card_name_table[ShuffleDeck[*row].enum_id], 10.0f), 80, special_card_name_table[ShuffleDeck[*row].enum_id]);
                break;
            }
        } else {
            print_generic_string(get_str_x_pos_from_center(160, passive_card_name_table[gPermaPassives[*row - 1]], 10.0f), 80, passive_card_name_table[gPermaPassives[*row - 1]]);
        }
        
    }

    //sort type
    switch (gDialogActiveOrPassive)
    {
        case 1:
            /* all */
            print_generic_string(get_str_x_pos_from_center(160, textAll, 10.0f), 60, textAll);
            break;
        
        case 2:
            /* active */
            print_generic_string(get_str_x_pos_from_center(160, textActive, 10.0f), 60, textActive);
            break;
        
        case 3:
            /* passive */
            print_generic_string(get_str_x_pos_from_center(160, textPassive, 10.0f), 60, textPassive);
            break;
        
        case 4:
            /* special */
            print_generic_string(get_str_x_pos_from_center(160, textSpecial, 10.0f), 60, textSpecial);
            break;
        case 5:
            /* laminated */
            print_generic_string(get_str_x_pos_from_center(160, textCardLaminatedHubMenu, 10.0f), 60, textCardLaminatedHubMenu);
            break;
    }
    
    //this decksize is 1 greater than the amount of cards, because of the depleted card padding at the start
    deckSize = find_deck_size(ShuffleDeck, DECK_MAX + 1);

    print_generic_string(25, 50, textContinue);

    //save and quit
    print_generic_string(25, 35, textPauseSaveAndQuit);
    

    if (gDialogCameraAngleIndex == CAM_SELECTION_MARIO) {
        print_generic_string(200, 50, textLakituMario);
    } else {
        print_generic_string(200, 50, textLakituStop);
    }

    if (!gConfig.widescreen) {
        print_generic_string(200, 35, textCurrRatio43);
    } else {
        print_generic_string(200, 35, textCurrRatio169);
    }

    //15 pixel distance between rows, single new option at bottom
    //test
    if(gBackgroundMusicMuted) {
        print_generic_string(200, 20, textMusicOff);
    }
    else {
        print_generic_string(200, 20, textMusicOn);
    }

    //print total card count

    //stripped down version of int_to_str's logic
    u8 totalDeckSize = find_deck_size(MasterDeck, DECK_MAX);
    textDeckSize[0] = (totalDeckSize / 10);
    textDeckSize[1] = ((totalDeckSize - (textDeckSize[0] * 10)));
    print_generic_string(240, 216, textDeckSize);

    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);

    //print card durabilities

    for (u8 i = 0; i < 5; i++)
    {
        if (ShuffleDeck[gDeckOffset + i + 1].card_type == TYPE_ACTIVE) {
            u8 currentUses = ShuffleDeck[gDeckOffset + i + 1].min_uses;
            u8 maxPossibleUses = Active_Cards[ShuffleDeck[gDeckOffset + i + 1].enum_id].max_uses;
            
            if (maxPossibleUses == 1 || currentUses == maxPossibleUses) {
                print_set_envcolour(247, 198, 0, 255); // Gold
            } else {
                float ratio = (float)currentUses / maxPossibleUses;
                u8 redValue = (u8)(247 * (1.0f - ratio));
                u8 goldValue = (u8)(198 * ratio);
                print_set_envcolour(247, goldValue, 0, 255);
            }

            sprintf(textBytes, "<SIZE_200>%d", ShuffleDeck[gDeckOffset + i + 1].min_uses);

            print_small_text((3 + 32 + (80 * i) + cardScrollOffset), 112.0f, textBytes, PRINT_TEXT_ALIGN_CENTRE, PRINT_ALL, FONT_OUTLINE);
        }
    }

    //to cover up the weird cards off the side of widescreen 
    render_vertical_black_bars();

    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    //scrolling arrows (drawn on top of the bars)
    if((gDeckOffset + 4) < deckSize - 1) {
        print_generic_string(314, 147, rightArrowStr);
    }

    if(gDeckOffset > 0) {
        print_generic_string(0, 147, leftArrowStr);
    }
    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);
}

void render_pause_castle_menu_box(s16 x, s16 y) {
    create_dl_translation_matrix(MENU_MTX_PUSH, x - 78, y - 32, 0);
    create_dl_scale_matrix(MENU_MTX_NOPUSH, 1.2f, 0.8f, 1.0f);
    gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, 105);
    gSPDisplayList(gDisplayListHead++, dl_draw_text_bg_box);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    create_dl_translation_matrix(MENU_MTX_PUSH, x + 6, y - 28, 0);
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, DEFAULT_DIALOG_BOX_ANGLE, 0, 0, 1.0f);
    gDPPipeSync(gDisplayListHead++);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    create_dl_translation_matrix(MENU_MTX_PUSH, x - 9, y - 101, 0);
    create_dl_rotation_matrix(MENU_MTX_NOPUSH, 270.0f, 0, 0, 1.0f);
    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
}

void highlight_last_course_complete_stars(void) {
    u8 doneCourseIndex;

    if (gLastCompletedCourseNum == COURSE_NONE) {
        doneCourseIndex = COURSE_NUM_TO_INDEX(COURSE_MIN);
    } else {
        doneCourseIndex = COURSE_NUM_TO_INDEX(gLastCompletedCourseNum);

        if (doneCourseIndex >= COURSE_NUM_TO_INDEX(COURSE_BONUS_STAGES)) {
            doneCourseIndex = COURSE_NUM_TO_INDEX(COURSE_BONUS_STAGES);
        }
    }

    gDialogLineNum = doneCourseIndex;
}

void print_hud_pause_colorful_str(void) {
    u8 textPause[] = { TEXT_PAUSE };

    gSPDisplayList(gDisplayListHead++, dl_rgba16_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    print_hud_lut_string(HUD_LUT_GLOBAL, 123, 81, textPause);

    gSPDisplayList(gDisplayListHead++, dl_rgba16_text_end);
}

void render_pause_castle_course_stars(s16 x, s16 y, s16 fileIndex, s16 courseIndex) {
    s16 hasStar = 0;

    u8 str[COURSE_STAGES_COUNT * 2];

    u8 textStar[] = { TEXT_STAR };

    u8 starFlags = save_file_get_star_flags(fileIndex, courseIndex);
    u16 starCount = save_file_get_course_star_count(fileIndex, courseIndex);

    u16 nextStar = 0;

    if (starFlags & STAR_FLAG_ACT_100_COINS) {
        starCount--;
        print_generic_string(x + 89, y - 5, textStar);
    }

    while (hasStar != starCount) {
        if (starFlags & (1 << nextStar)) {
            str[nextStar * 2] = DIALOG_CHAR_STAR_FILLED;
            hasStar++;
        } else {
            str[nextStar * 2] = DIALOG_CHAR_STAR_OPEN;
        }

        str[nextStar * 2 + 1] = DIALOG_CHAR_SPACE;
        nextStar++;
    }

    if (starCount == nextStar && starCount != 6) {
        str[nextStar * 2] = DIALOG_CHAR_STAR_OPEN;
        str[nextStar * 2 + 1] = DIALOG_CHAR_SPACE;
        nextStar++;
    }

    str[nextStar * 2] = DIALOG_CHAR_TERMINATOR;

    print_generic_string(x + 14, y + 13, str);
}

void render_pause_castle_main_strings(s16 x, s16 y) {
    void **courseNameTbl = segmented_to_virtual(languageTable[gInGameLanguage][1]);

    u8 textCoin[] = { TEXT_COIN_X };

    void *courseName;

    u8 strVal[8];
    s16 prevCourseIndex = gDialogLineNum;


    handle_menu_scrolling(
        MENU_SCROLL_VERTICAL, &gDialogLineNum,
        COURSE_NUM_TO_INDEX(COURSE_MIN) - 1, COURSE_NUM_TO_INDEX(COURSE_BONUS_STAGES) + 1, SOUND_MENU_CHANGE_SELECT
    );

    if (gDialogLineNum == COURSE_NUM_TO_INDEX(COURSE_BONUS_STAGES) + 1) {
        gDialogLineNum = COURSE_NUM_TO_INDEX(COURSE_MIN); // Exceeded max, set to min
    }

    if (gDialogLineNum == COURSE_NUM_TO_INDEX(COURSE_MIN) - 1) {
        gDialogLineNum = COURSE_NUM_TO_INDEX(COURSE_BONUS_STAGES); // Exceeded min, set to max
    }

    if (gDialogLineNum != COURSE_NUM_TO_INDEX(COURSE_BONUS_STAGES)) {
        while (save_file_get_course_star_count(gCurrSaveFileNum - 1, gDialogLineNum) == 0) {
            if (gDialogLineNum >= prevCourseIndex) {
                gDialogLineNum++;
            } else {
                gDialogLineNum--;
            }

            if (gDialogLineNum == COURSE_NUM_TO_INDEX(COURSE_STAGES_MAX) + 1
             || gDialogLineNum == COURSE_NUM_TO_INDEX(COURSE_MIN) - 1) {
                gDialogLineNum = COURSE_NUM_TO_INDEX(COURSE_BONUS_STAGES);
                break;
            }
        }
    }

    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    if (gDialogLineNum <= COURSE_NUM_TO_INDEX(COURSE_STAGES_MAX)) { // Main courses

    } else { // Castle secret stars
        u8 textStarX[] = { TEXT_STAR_X };
        courseName = segmented_to_virtual(courseNameTbl[COURSE_MAX]);
        print_generic_string(x + 40, y + 13, textStarX);
        int_to_str(save_file_get_total_star_count(gCurrSaveFileNum - 1,
                                                  COURSE_NUM_TO_INDEX(COURSE_BONUS_STAGES),
                                                  COURSE_NUM_TO_INDEX(COURSE_MAX)),
                                                  strVal);
        print_generic_string(x + 60, y + 13, strVal);
    }

    print_generic_string(x - 9, y + 30, courseName);

    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);
}

s8 gCourseCompleteCoinsEqual = FALSE;
s32 gCourseDoneMenuTimer = 0;
s32 gCourseCompleteCoins = 0;
u8 gInWorldCardID = 0;
s8 gHudFlash = HUD_FLASH_NONE;

s32 render_pause_courses_and_castle(void) {
    s16 index;
    u8 *texture_location_in_ram;

    switch (gDialogBoxState) {
        case DIALOG_STATE_OPENING:
            gDialogLineNum = 3;
            gDeckOffset = 0;
            gDialogRowNum = 1;
            gDialogTextAlpha = 0;
            gPauseBackgroundAlpha = 0;
            level_set_transition(-1, NULL);
            play_sound(SOUND_MENU_PAUSE_OPEN, gGlobalSoundSource);


            if (gCurrLevelNum != LEVEL_HUBWORLD) {
                change_dialog_camera_angle();
                shade_screen_fade(gPauseBackgroundAlpha);
                //pause opening, dma the card textures to actives first
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_4_rgba16);
                dma_read(texture_location_in_ram, ((PlayerHand[0].enum_id)*(11520))+active_card_face_textures, ((PlayerHand[0].enum_id)*(11520))+active_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_5_rgba16);
                dma_read(texture_location_in_ram, ((PlayerHand[1].enum_id)*(11520))+active_card_face_textures, ((PlayerHand[1].enum_id)*(11520))+active_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_6_rgba16);
                dma_read(texture_location_in_ram, ((PlayerHand[2].enum_id)*(11520))+active_card_face_textures, ((PlayerHand[2].enum_id)*(11520))+active_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_7_rgba16);
                dma_read(texture_location_in_ram, (PlayerHand[3].enum_id)*(11520)+active_card_face_textures, (PlayerHand[3].enum_id)*(11520)+active_card_face_textures+(11520));

                gDialogBoxState = DIALOG_STATE_VERTICAL;
            } else {
                if(gRunActive) {
                    deckSize = copy_subset_to_shuffle_deck(0); //all, active, passive, special

                    //load new card faces
                    for (u8 i = 0; i < 6; i++)
                    {
                        texture_location_in_ram = segmented_to_virtual(cardFaceTextures[deckFaceIndices[i]]); //update the texture of the leftmost cardface 
                        switch (ShuffleDeck[0+i].card_type)
                        {
                            case TYPE_ACTIVE:
                                dma_read(texture_location_in_ram, ((ShuffleDeck[0+i].enum_id)*(11520))+active_card_face_textures, ((ShuffleDeck[0+i].enum_id)*(11520))+active_card_face_textures+(11520));
                                break;
                            
                            case TYPE_PASSIVE:
                                dma_read(texture_location_in_ram, ((ShuffleDeck[0+i].enum_id)*(11520))+passive_card_face_textures, ((ShuffleDeck[0+i].enum_id)*(11520))+passive_card_face_textures+(11520));
                                break;
                            
                            case TYPE_SPECIAL:
                                dma_read(texture_location_in_ram, ((ShuffleDeck[0+i].enum_id)*(11520))+special_card_face_textures, ((ShuffleDeck[0+i].enum_id)*(11520))+special_card_face_textures+(11520));
                                break;
                        }
                    }
                }

                gDialogBoxState = DIALOG_STATE_HORIZONTAL;
            }
            break;

        case DIALOG_STATE_VERTICAL:
            //level pause
            shade_screen_fade(gPauseBackgroundAlpha);
            render_pause_course_name();
            render_pause_cards();
            render_pause_red_coins();
            gPauseMenuFullyOpen = TRUE;

            render_pause_menu_options(&gDialogRowNum, &gDialogLineNum);

            //start button always exits the pause menu, but A button has to be pressing either continue or forfeit to close
            if (gPlayer1Controller->buttonPressed & (START_BUTTON)) {
                level_set_transition(0, NULL);
                play_sound(SOUND_MENU_PAUSE_CLOSE, gGlobalSoundSource);
                gDialogBoxState = DIALOG_STATE_OPENING;
                gMenuMode = MENU_MODE_NONE;

                if (gDialogLineNum == 4 && gDialogRowNum == 1) {
                    // index = gDialogLineNum; //closed menu with exit course
                    if((gMarioStates[0].action & ACT_FLAG_PAUSE_EXIT) && (gTotalCoins >= 20)) {
                        index = MENU_OPT_EXIT_COURSE; //closed menu with exit course
                    }
                    else if((gMarioStates[0].action & ACT_FLAG_PAUSE_EXIT) && (gTotalCoins < 20) && (gMarioStates[0].numLives > 0)) {
                        index = MENU_OPT_EXIT_COURSE_ONE_LIFE; //closed menu with exit course (and not enough coins)
                    }
                    else {
                        index = MENU_OPT_DEFAULT; //closed menu normally    
                    }
                    
                } else { 
                    index = MENU_OPT_DEFAULT; //closed menu normally
                }

                gDialogActiveOrPassive = 1;
                gDialogRowNum = 1;
                return index;
            }
            if (gPlayer1Controller->buttonPressed & (A_BUTTON)) {
                //line 3 row 1 -> continue
                //line 4 row 1 -> forfeit
                if (gDialogLineNum == 4 && gDialogRowNum == 1) {
                    if((gMarioStates[0].action & ACT_FLAG_PAUSE_EXIT) && (gTotalCoins >= 20)) {
                        level_set_transition(0, NULL);
                        play_sound(SOUND_MENU_PAUSE_CLOSE, gGlobalSoundSource);
                        gDialogBoxState = DIALOG_STATE_OPENING;
                        gPauseMenuFullyOpen = FALSE;
                        gMenuMode = MENU_MODE_NONE;
                        index = MENU_OPT_EXIT_COURSE; //closed menu with exit course
                        gDialogActiveOrPassive = 1;
                        return index;
                    }
                    else if((gMarioStates[0].action & ACT_FLAG_PAUSE_EXIT) && (gTotalCoins < 20) && (gMarioStates[0].numLives > 0)) {
                        level_set_transition(0, NULL);
                        play_sound(SOUND_MENU_PAUSE_CLOSE, gGlobalSoundSource);
                        gDialogBoxState = DIALOG_STATE_OPENING;
                        gPauseMenuFullyOpen = FALSE;
                        gMenuMode = MENU_MODE_NONE;
                        index = MENU_OPT_EXIT_COURSE_ONE_LIFE; //closed menu with exit course
                        gDialogActiveOrPassive = 1;
                        return index; //closed menu with exit course (and not enough coins)
                    }
                    else {
                        play_sound(SOUND_MENU_CAMERA_BUZZ, gGlobalSoundSource); //you're in the air buddy, no exit course for you
                    }
                } else if (gDialogLineNum == 3 && gDialogRowNum == 1) { 
                    level_set_transition(0, NULL);
                    play_sound(SOUND_MENU_PAUSE_CLOSE, gGlobalSoundSource);
                    gDialogBoxState = DIALOG_STATE_OPENING;
                    gPauseMenuFullyOpen = FALSE;
                    gMenuMode = MENU_MODE_NONE;
                    index = MENU_OPT_DEFAULT; //closed menu normally
                    gDialogActiveOrPassive = 1;
                    return index;
                }
            }
            break;

        case DIALOG_STATE_HORIZONTAL:
            //hubworld pause
            shade_screen_fade(gPauseBackgroundAlpha);
            render_pause_course_name();

            if(gRunActive) {
                render_pause_deck(); //render the player's deck, if they're in a run. 
            }

            //hubworld-specific version that renders your whole deck, and lets you save and quit
            render_pause_menu_options_hubworld(&gDialogRowNum, &gDialogLineNum);


            if (gPlayer1Controller->buttonPressed & (START_BUTTON)) {
                level_set_transition(0, NULL);
                play_sound(SOUND_MENU_PAUSE_CLOSE, gGlobalSoundSource);
                gMenuMode = MENU_MODE_NONE;
                gDialogBoxState = DIALOG_STATE_OPENING;
                gDialogActiveOrPassive = 1;
                gDeckOffset = 0;
                update_deck_face_indices(gDeckOffset);

                return MENU_OPT_DEFAULT;
            }
            if (gPlayer1Controller->buttonPressed & (A_BUTTON)) {
                //line 3 row 1 -> continue
                if (gDialogLineNum == 3 && gDialogRowNum == 1) { 
                    level_set_transition(0, NULL);
                    play_sound(SOUND_MENU_PAUSE_CLOSE, gGlobalSoundSource);
                    gDialogBoxState = DIALOG_STATE_OPENING;
                    gMenuMode = MENU_MODE_NONE;
                    index = MENU_OPT_DEFAULT; //closed menu normally
                    gDialogActiveOrPassive = 1;
                    gDeckOffset = 0;
                    update_deck_face_indices(gDeckOffset);
                    return index;
                }
                if (gDialogLineNum == 4 && gDialogRowNum == 1) {
                    // play_sound(SOUND_MENU_CAMERA_BUZZ, gGlobalSoundSource); //save and quit from the hub
                    level_set_transition(0, NULL);
                    fade_into_special_warp(WARP_SPECIAL_INTRO_SPLASH_SCREEN, 0); // reset game
                    play_sound(SOUND_MENU_STAR_SOUND, gGlobalSoundSource);
                    gDialogBoxState = DIALOG_STATE_OPENING;
                    gMenuMode = MENU_MODE_NONE;
                    index = MENU_OPT_SAVE_AND_QUIT; //closed menu from save and quit
                    renderHud = TRUE;
                    gHudDisplay.flags = HUD_DISPLAY_DEFAULT;
                    save_file_do_save(0);
                    gDialogActiveOrPassive = 1;
                    gDeckOffset = 0;
                    update_deck_face_indices(gDeckOffset);
                    return index;
                }
            }
            break;
    }


    if (gDialogTextAlpha < 250) {
        gDialogTextAlpha += 50;
    }

    //fade in the shade screen over five frames
    if (gPauseBackgroundAlpha < 120) {
        gPauseBackgroundAlpha += 24;
    }

    return MENU_OPT_NONE;
}



/*New Witch Menu Rendering*/
void render_witch_menu(s8 *row, s8 *line) {
    
    render_pause_deck(); //uses the same deck rendering as the pause menu

    s8 dialogActiveOrPassivePrev = 1;
    u8 *texture_location_in_ram;
    u8 deckOffsetPrev = gDeckOffset;
    char textBytes[16];

    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    //gonna use the shuffledeck to store sorted subsets of the masterdeck
    //copy masterdeck to shuffledeck
    deckSize = find_deck_size(ShuffleDeck, DECK_MAX + 1);
    
    if (gRunActive == FALSE || (deckSize == 1 && gDialogActiveOrPassive != 5) || (gDialogActiveOrPassive == 5 && gCurrNumPermaPassives == 0)){
        handle_menu_scrolling(MENU_SCROLL_VERTICAL, line, 2, 2, SOUND_MENU_CHANGE_SELECT);
    } else {
        handle_menu_scrolling(MENU_SCROLL_VERTICAL, line, 1, 2, SOUND_MENU_CHANGE_SELECT);
    }

    if (*line == 1) {
        if (gDialogActiveOrPassive != 5){
            //displays the deck
            handle_menu_scrolling2(MENU_SCROLL_HORIZONTAL, row, 1, deckSize - 1, (random_u16() % 2) ? SOUND_MENU_CARD_1 : SOUND_MENU_CARD_2);

            approach_f32_asymptotic_bool(&cardScrollOffset, 0, 0.5f);

            //update the gDeckOffset if the row goes past its middle bounds
            if(*row > (gDeckOffset + 4)) {
                gDeckOffset++; 
                cardScrollOffset = 80.0f;
            }
            else if (*row < (gDeckOffset + 1)) {
                gDeckOffset--;
                cardScrollOffset = -80.0f;
            }

            //special case for the first card

            //keep decksize within bounds.
            if((gDeckOffset + 4) > deckSize - 1) {
                if(deckSize < 5) {
                    //for decks with 4 or less cards, keep deckOffset clamped
                    gDeckOffset = 0;
                    deckOffsetPrev = 0;
                }
                else {
                    gDeckOffset = deckSize - 4;
                }
                
            }

            update_deck_face_indices(gDeckOffset);

            if(gDeckOffset > deckOffsetPrev) {
                //deck offset changed, load a new card face
                texture_location_in_ram = segmented_to_virtual(cardFaceTextures[deckFaceIndices[5]]); //update the texture of the rightmost cardface 
                switch (ShuffleDeck[gDeckOffset+5].card_type)
                {
                case TYPE_ACTIVE:
                    /* code */
                    dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+5].enum_id)*(11520))+active_card_face_textures, ((ShuffleDeck[gDeckOffset+5].enum_id)*(11520))+active_card_face_textures+(11520));
                    break;
                
                case TYPE_PASSIVE:
                    dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+5].enum_id)*(11520))+passive_card_face_textures, ((ShuffleDeck[gDeckOffset+5].enum_id)*(11520))+passive_card_face_textures+(11520));
                    break;
                
                case TYPE_SPECIAL:
                    dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+5].enum_id)*(11520))+special_card_face_textures, ((ShuffleDeck[gDeckOffset+5].enum_id)*(11520))+special_card_face_textures+(11520));
                    break;

                }
                
            }
            else if (gDeckOffset < deckOffsetPrev) {
                //deck offset changed, load a new card face
                texture_location_in_ram = segmented_to_virtual(cardFaceTextures[deckFaceIndices[0]]); //update the texture of the leftmost cardface 
                switch (ShuffleDeck[gDeckOffset+0].card_type)
                {
                case TYPE_ACTIVE:
                    /* code */
                    dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+0].enum_id)*(11520))+active_card_face_textures, ((ShuffleDeck[gDeckOffset+0].enum_id)*(11520))+active_card_face_textures+(11520));
                    break;
                
                case TYPE_PASSIVE:
                    dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+0].enum_id)*(11520))+passive_card_face_textures, ((ShuffleDeck[gDeckOffset+0].enum_id)*(11520))+passive_card_face_textures+(11520));
                    break;
                
                case TYPE_SPECIAL:
                    dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+0].enum_id)*(11520))+special_card_face_textures, ((ShuffleDeck[gDeckOffset+0].enum_id)*(11520))+special_card_face_textures+(11520));
                    break;

                }
            }

            create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 8 + 32 + (80 * (*row - gDeckOffset - 1))) - TEXT_SHADOW_OFFSET, 130 - 16 - 16 - TEXT_SHADOW_OFFSET, 0);
            create_dl_rotation_matrix(MENU_MTX_NOPUSH, 90.f, 0, 0, 1.f); //point the arrow up

        } else {
            //displays the deck
            handle_menu_scrolling2(MENU_SCROLL_HORIZONTAL, row, 1, gCurrNumPermaPassives, (random_u16() % 2) ? SOUND_MENU_CARD_1 : SOUND_MENU_CARD_2); //rnadom card sound

            create_dl_translation_matrix(MENU_MTX_PUSH, (8 + 8 + 32 + (80 * (*row - 1))) - TEXT_SHADOW_OFFSET, 130 - 16 - 16 - TEXT_SHADOW_OFFSET, 0);
            create_dl_rotation_matrix(MENU_MTX_NOPUSH, 90.f, 0, 0, 1.f); //point the arrow up

            

        }

        //draw the triangle with the transformation matrix set up before, then pop the matrix
        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha); //SHADOW
        gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
        create_dl_translation_matrix(MENU_MTX_PUSH, TEXT_SHADOW_OFFSET, TEXT_SHADOW_OFFSET, 0); //transform matrix for the triangle cursor
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
        gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
        gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
    }
    if (*line == 2) {
        //choose between different deck sorts
        
        dialogActiveOrPassivePrev = gDialogActiveOrPassive;
        handle_menu_scrolling2(MENU_SCROLL_HORIZONTAL, &gDialogActiveOrPassive, 0, 6, SOUND_MENU_CHANGE_SELECT);
        if(gDialogActiveOrPassive == 0) {
            gDialogActiveOrPassive = 5; //wrap at either end
        }
        else if(gDialogActiveOrPassive == 6) {
            gDialogActiveOrPassive = 1; //wrap at either end
        }
        

        if (gDialogActiveOrPassive != dialogActiveOrPassivePrev) {
            //sort type changed this frame, load the new shuffledeck
            deckSize = copy_subset_to_shuffle_deck(gDialogActiveOrPassive - 1); //all, active, passive, special
            gDeckOffset = 0;
            update_deck_face_indices(gDeckOffset);
            //load new card faces, check if it needs to check perma
            if  (gDialogActiveOrPassive != 5) {
                for (u8 i = 0; i < 6; i++)
                {
                    texture_location_in_ram = segmented_to_virtual(cardFaceTextures[deckFaceIndices[gDeckOffset+i]]); //update the texture of the first 6 cardfaces
                    switch (ShuffleDeck[gDeckOffset+i].card_type)
                    {
                        case TYPE_ACTIVE:
                            dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+i].enum_id)*(11520))+active_card_face_textures, ((ShuffleDeck[gDeckOffset+i].enum_id)*(11520))+active_card_face_textures+(11520));
                            break;
                        
                        case TYPE_PASSIVE:
                            dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+i].enum_id)*(11520))+passive_card_face_textures, ((ShuffleDeck[gDeckOffset+i].enum_id)*(11520))+passive_card_face_textures+(11520));
                            break;
                        
                        case TYPE_SPECIAL:
                            dma_read(texture_location_in_ram, ((ShuffleDeck[gDeckOffset+i].enum_id)*(11520))+special_card_face_textures, ((ShuffleDeck[gDeckOffset+i].enum_id)*(11520))+special_card_face_textures+(11520));
                            break;
                        
                        default:
                            dma_read(texture_location_in_ram, ((0)*(11520))+special_card_face_textures, ((0)*(11520))+special_card_face_textures+(11520)); //load blank
                            break;
                    }
                }
            } else {
                //load passive card faces
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_1_rgba16);
                dma_read(texture_location_in_ram, ((gPermaPassives[0])*(11520))+passive_card_face_textures, ((gPermaPassives[0])*(11520))+passive_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_2_rgba16);
                dma_read(texture_location_in_ram, ((gPermaPassives[1])*(11520))+passive_card_face_textures, ((gPermaPassives[1])*(11520))+passive_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_3_rgba16);
                dma_read(texture_location_in_ram, ((gPermaPassives[2])*(11520))+passive_card_face_textures, ((gPermaPassives[2])*(11520))+passive_card_face_textures+(11520));

                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_4_rgba16);
                dma_read(texture_location_in_ram, ((0)*(11520))+special_card_face_textures, ((0)*(11520))+special_card_face_textures+(11520)); //load blank
            }
        }

        create_dl_translation_matrix(MENU_MTX_PUSH, 160 - 32 - 16 + TEXT_SHADOW_OFFSET, 80 - TEXT_SHADOW_OFFSET, 0); //transform matrix for the triangle cursor

        //draw the triangle with the transformation matrix set up before, then pop the matrix
        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha); //SHADOW
        gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
        create_dl_translation_matrix(MENU_MTX_PUSH, -TEXT_SHADOW_OFFSET, TEXT_SHADOW_OFFSET, 0); //transform matrix for the triangle cursor
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        gSPDisplayList(gDisplayListHead++, dl_draw_triangle);
        gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
        gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
        
    }



    
    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    //print out the text

    u8 textCenter;

    //selected card names
    if(*line == 1) {
        if (gDialogActiveOrPassive != 5) {
            switch (ShuffleDeck[*row].card_type)
            {
            case TYPE_ACTIVE:
                gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha); //SHADOW
                print_generic_string(get_str_x_pos_from_center(160 + TEXT_SHADOW_OFFSET, active_card_name_table[ShuffleDeck[*row].enum_id], 10.0f), 216 - TEXT_SHADOW_OFFSET, active_card_name_table[ShuffleDeck[*row].enum_id]);
                gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
                print_generic_string(get_str_x_pos_from_center(160, active_card_name_table[ShuffleDeck[*row].enum_id], 10.0f), 216, active_card_name_table[ShuffleDeck[*row].enum_id]);
                break;
            
            case TYPE_PASSIVE:
                gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha); //SHADOW
                print_generic_string(get_str_x_pos_from_center(160 + TEXT_SHADOW_OFFSET, passive_card_name_table[ShuffleDeck[*row].enum_id], 10.0f), 216 - TEXT_SHADOW_OFFSET, passive_card_name_table[ShuffleDeck[*row].enum_id]);
                gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
                print_generic_string(get_str_x_pos_from_center(160, passive_card_name_table[ShuffleDeck[*row].enum_id], 10.0f), 216, passive_card_name_table[ShuffleDeck[*row].enum_id]);
                break;
            
            case TYPE_SPECIAL:
                gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha); //SHADOW
                print_generic_string(get_str_x_pos_from_center(160 + TEXT_SHADOW_OFFSET, special_card_name_table[ShuffleDeck[*row].enum_id], 10.0f), 216 - TEXT_SHADOW_OFFSET, special_card_name_table[ShuffleDeck[*row].enum_id]);
                gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
                print_generic_string(get_str_x_pos_from_center(160, special_card_name_table[ShuffleDeck[*row].enum_id], 10.0f), 216, special_card_name_table[ShuffleDeck[*row].enum_id]);
                break;
            }
        } else {
            gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha); //SHADOW
            print_generic_string(get_str_x_pos_from_center(160 + TEXT_SHADOW_OFFSET, passive_card_name_table[gPermaPassives[*row - 1]], 10.0f), 216 - TEXT_SHADOW_OFFSET, passive_card_name_table[gPermaPassives[*row - 1]]);
            gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
            print_generic_string(get_str_x_pos_from_center(160, passive_card_name_table[gPermaPassives[*row - 1]], 10.0f), 216, passive_card_name_table[gPermaPassives[*row - 1]]);
        }
    }

    //sort type
    switch (gDialogActiveOrPassive)
    {
        case 1:
            /* all */
            gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha); //SHADOW
            print_generic_string(get_str_x_pos_from_center(160, textAll, 10.0f) + TEXT_SHADOW_OFFSET, 80 - TEXT_SHADOW_OFFSET, textAll);
            gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
            print_generic_string(get_str_x_pos_from_center(160, textAll, 10.0f), 80, textAll);
            break;
        
        case 2:
            /* active */
            gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha); //SHADOW
            print_generic_string(get_str_x_pos_from_center(160, textActive, 10.0f) + TEXT_SHADOW_OFFSET, 80 - TEXT_SHADOW_OFFSET, textActive);
            gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
            print_generic_string(get_str_x_pos_from_center(160, textActive, 10.0f), 80, textActive);
            break;
        
        case 3:
            /* passive */
            gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha); //SHADOW
            print_generic_string(get_str_x_pos_from_center(160, textPassive, 10.0f) + TEXT_SHADOW_OFFSET, 80 - TEXT_SHADOW_OFFSET, textPassive);
            gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
            print_generic_string(get_str_x_pos_from_center(160, textPassive, 10.0f), 80, textPassive);
            break;
        
        case 4:
            /* special */
            gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha); //SHADOW
            print_generic_string(get_str_x_pos_from_center(160, textSpecial, 10.0f) + TEXT_SHADOW_OFFSET, 80 - TEXT_SHADOW_OFFSET, textSpecial);
            gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
            print_generic_string(get_str_x_pos_from_center(160, textSpecial, 10.0f), 80, textSpecial);
            break;
        case 5:
            /* laminated */
            gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha); //SHADOW
            print_generic_string(get_str_x_pos_from_center(160, textCardLaminatedHubMenu, 10.0f) + TEXT_SHADOW_OFFSET, 80 - TEXT_SHADOW_OFFSET, textCardLaminatedHubMenu);
            gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
            print_generic_string(get_str_x_pos_from_center(160, textCardLaminatedHubMenu, 10.0f), 80, textCardLaminatedHubMenu);
            break;
    }
    
    //this decksize is 1 greater than the amount of cards, because of the depleted card padding at the start
    deckSize = find_deck_size(ShuffleDeck, DECK_MAX + 1);


    //selected card description
    if(*line == 1) {
        if (gDialogActiveOrPassive != 5) {
            switch (ShuffleDeck[*row].card_type)
            {
            case TYPE_ACTIVE:
                print_generic_string(TEXTBOX_X, TEXTBOX_Y, active_card_desc_table[ShuffleDeck[*row].enum_id]);
                break;
            
            case TYPE_PASSIVE:
                print_generic_string(TEXTBOX_X, TEXTBOX_Y, passive_card_desc_table[ShuffleDeck[*row].enum_id]);
                break;
            
            case TYPE_SPECIAL:
                print_generic_string(TEXTBOX_X, TEXTBOX_Y, special_card_desc_table[ShuffleDeck[*row].enum_id]);
                break;
            }
        } else {
            print_generic_string(TEXTBOX_X, TEXTBOX_Y, passive_card_desc_table[gPermaPassives[*row - 1]]);
        }
    }
    else {
        print_generic_string(TEXTBOX_X, TEXTBOX_Y, active_card_desc_table[0]); //generic "what do you wanna know about"
    }

    //print total card count

    //stripped down version of int_to_str's logic
    u8 totalDeckSize = find_deck_size(MasterDeck, DECK_MAX);
    textDeckSize[0] = (totalDeckSize / 10);
    textDeckSize[1] = ((totalDeckSize - (textDeckSize[0] * 10)));


    gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha); //SHADOW
    print_generic_string(240 + TEXT_SHADOW_OFFSET, 216 - TEXT_SHADOW_OFFSET, textDeckSize);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
    print_generic_string(240, 216, textDeckSize);


    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);


    //to cover up the weird cards off the side of widescreen 
    render_vertical_black_bars();

    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    //scrolling arrows (drawn on top of the bars)
    if((gDeckOffset + 4) < deckSize - 1) {
        print_generic_string(314, 147, rightArrowStr);
    }

    if(gDeckOffset > 0) {
        print_generic_string(0, 147, leftArrowStr);
    }
    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);
}


#define TXT_HISCORE_X 109
#define TXT_HISCORE_Y  36
#define TXT_CONGRATS_X 70
#define TXT_CONGRATS_Y 67

enum HUDCourseCompleteStringIDs {
    HUD_PRINT_HISCORE,
    HUD_PRINT_CONGRATULATIONS
};

void print_hud_course_complete_string(s8 str) {
    u8 textHiScore[] = { TEXT_HUD_HI_SCORE };
    u8 textCongratulations[] = { TEXT_HUD_CONGRATULATIONS };

    u8 colorFade = sins(gDialogColorFadeTimer) * 50.0f + 200.0f;

    gSPDisplayList(gDisplayListHead++, dl_rgba16_text_begin);
    gDPSetEnvColor(gDisplayListHead++, colorFade, colorFade, colorFade, 255);

    if (str == HUD_PRINT_HISCORE) {
        print_hud_lut_string(HUD_LUT_GLOBAL, TXT_HISCORE_X,  TXT_HISCORE_Y,  LANGUAGE_ARRAY(textHiScore));
    } else { // HUD_PRINT_CONGRATULATIONS
        print_hud_lut_string(HUD_LUT_GLOBAL, TXT_CONGRATS_X, TXT_CONGRATS_Y, LANGUAGE_ARRAY(textCongratulations));
    }

    gSPDisplayList(gDisplayListHead++, dl_rgba16_text_end);
}




// Star Par Times: (same order as dma_list)
u16 parTimes[] = {
/*BOB*/
    ((2*MINUTE) + (35)) * 30,
    ((2*MINUTE) + (15)) * 30,
    ((2*MINUTE) + (05)) * 30,
    ((2*MINUTE) + (35)) * 30,
    ((2*MINUTE) + (45)) * 30,
    ((1*MINUTE) + (05)) * 30,
/*CCM*/
    ((1*MINUTE) + (30)) * 30,
    ((2*MINUTE) + (00)) * 30,
    ((1*MINUTE) + (30)) * 30,
    ((2*MINUTE) + (30)) * 30,
    ((1*MINUTE) + (30)) * 30,
    ((2*MINUTE) + (30)) * 30,
/*WF*/
    ((2*MINUTE) + (30)) * 30,
    ((2*MINUTE) + (00)) * 30,
    ((1*MINUTE) + (30)) * 30,
    ((2*MINUTE) + (30)) * 30,
    ((1*MINUTE) + (45)) * 30,
    ((1*MINUTE) + (45)) * 30,
/*TTM*/
    ((2*MINUTE) + (15)) * 30,
    ((3*MINUTE) + (00)) * 30,
    ((2*MINUTE) + (30)) * 30,
    ((2*MINUTE) + (25)) * 30,
    ((2*MINUTE) + (15)) * 30,
    ((2*MINUTE) + (00)) * 30,
/*JRBR*/
    ((1*MINUTE) + (30)) * 30,
    ((2*MINUTE) + (00)) * 30,
    ((1*MINUTE) + (30)) * 30,
    ((1*MINUTE) + (30)) * 30,
    ((1*MINUTE) + (00)) * 30,
    ((1*MINUTE) + (25)) * 30,
/*WDWR*/
    ((1*MINUTE) + (45)) * 30,
    ((1*MINUTE) + (45)) * 30,
    ((1*MINUTE) + (50)) * 30,
    ((1*MINUTE) + (25)) * 30,
    ((1*MINUTE) + (30)) * 30,
    ((2*MINUTE) + (30)) * 30,
/*LLL*/
    ((1*MINUTE) + (45)) * 30,
    ((2*MINUTE) + (15)) * 30,
    ((0*MINUTE) + (45)) * 30,
    ((1*MINUTE) + (35)) * 30,
    ((1*MINUTE) + (45)) * 30,
    ((1*MINUTE) + (50)) * 30,
/*TTC*/
    ((1*MINUTE) + (30)) * 30,
    ((1*MINUTE) + (55)) * 30,
    ((1*MINUTE) + (45)) * 30,
    ((3*MINUTE) + (35)) * 30,
    ((1*MINUTE) + (40)) * 30,
    ((1*MINUTE) + (30)) * 30,
/*RR*/
    ((3*MINUTE) + (15)) * 30,
    ((3*MINUTE) + (30)) * 30,
    ((2*MINUTE) + (30)) * 30,
    ((2*MINUTE) + (15)) * 30,
    ((2*MINUTE) + (15)) * 30,
    ((3*MINUTE) + (30)) * 30,
/*BBH*/
    ((2*MINUTE) + (00)) * 30,
    ((2*MINUTE) + (15)) * 30,
    ((1*MINUTE) + (30)) * 30,
    ((2*MINUTE) + (15)) * 30,
    ((1*MINUTE) + (45)) * 30,
    ((1*MINUTE) + (30)) * 30,
/*SSL*/
    ((1*MINUTE) + (45)) * 30,
    ((1*MINUTE) + (45)) * 30,
    ((2*MINUTE) + (15)) * 30,
    ((2*MINUTE) + (45)) * 30,
    ((2*MINUTE) + (45)) * 30,
    ((3*MINUTE) + (15)) * 30,
/*SL*/
    ((2*MINUTE) + (00)) * 30,
    ((1*MINUTE) + (30)) * 30,
    ((1*MINUTE) + (00)) * 30,
    ((1*MINUTE) + (30)) * 30,
    ((2*MINUTE) + (15)) * 30,
    ((2*MINUTE) + (15)) * 30,
/*HMC*/
    ((2*MINUTE) + (20)) * 30,
    ((2*MINUTE) + (30)) * 30,
    ((1*MINUTE) + (30)) * 30,
    ((1*MINUTE) + (40)) * 30,
    ((2*MINUTE) + (05)) * 30,
    ((1*MINUTE) + (10)) * 30,
/*THI*/
    ((2*MINUTE) + (00)) * 30,
    ((2*MINUTE) + (30)) * 30,
    ((2*MINUTE) + (45)) * 30,
    ((2*MINUTE) + (45)) * 30,
    ((2*MINUTE) + (15)) * 30,
    ((3*MINUTE) + (30)) * 30,
/*GBK*/
    ((1*MINUTE) + (23)) * 30,
    ((3*MINUTE) + (45)) * 30,
    ((1*MINUTE) + (45)) * 30,
    ((2*MINUTE) + (45)) * 30,
    ((3*MINUTE) + (15)) * 30,
    ((3*MINUTE) + (30)) * 30,
/*DDDR*/
    ((1*MINUTE) + (23)) * 30,
    ((3*MINUTE) + (45)) * 30,
    ((1*MINUTE) + (45)) * 30,
    ((2*MINUTE) + (45)) * 30,
    ((3*MINUTE) + (15)) * 30,
    ((3*MINUTE) + (30)) * 30,
};


u8 collectedStr[] = {TEXT_HUD_COINS_GOT};
u8 starBonusStr[] = {TEXT_HUD_STAR_BONUS};
u8 timeBonusStr[] = {TEXT_HUD_TIME_BONUS};
u8 timeSpentStr[] = {TEXT_HUD_TIME_SPENT};

u8 finalCoinsStr[] = {TEXT_HUD_FINAL_COINS};
u8 coinsSpentStr[] = {TEXT_HUD_COINS_SPENT};

u8 totalStr[] = {TEXT_HUD_TOTAL_COINS};

u8 concatenatedDeckStr[24] = {'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'B', 'B', 'B', 0xFF}; //just long enough for the longest deck name, "Skeleton Deck"

extern u8 gCurrPaintingID;

void concatenate_deck_string(u8 deck, u8 ending) {
    u8 joinIndex = 0;
    u8 i = 0;
    //add the first string
    while(deck_name_table[deck][joinIndex] != 0xFF) {
        concatenatedDeckStr[joinIndex] = deck_name_table[deck][joinIndex];
        joinIndex++;
    }

    switch (ending)
    {
    case 0:
        //completed!
        while(textComplete[i] != 0xFF) {
            concatenatedDeckStr[joinIndex] = textComplete[i];
            i++;
            joinIndex++;
        }
        concatenatedDeckStr[joinIndex] = 0xFF;
        break;
    case 1:
        //unlocked!
        while(textUnlocked[i] != 0xFF) {
            concatenatedDeckStr[joinIndex] = textUnlocked[i];
            i++;
            joinIndex++;
        }
        concatenatedDeckStr[joinIndex] = 0xFF;
        break;
    }
}

//tally up the coins received from the level
void print_hud_course_complete_coins(s16 x, s16 y) {

    u8 collectedCoinsStr[] = {TEXT_HUD_STAR_BONUS_COINS}; //leave one extra byte for a space or minus and one for the colon
    u8 starBonusCoinsStr[] = {TEXT_HUD_STAR_BONUS_COINS};
    u8 timeBonusCoinsStr[] = {TEXT_HUD_STAR_BONUS_COINS};

    u8 colon[] = {TEXT_COLON};

    u8 totalCoinsStr[4];
    u8 hudTextSymCoin[] = { GLYPH_COIN, GLYPH_SPACE };
    u8 hudTextSymX[] = { GLYPH_MULTIPLY, GLYPH_SPACE };

    u8 minsStr[4];
    u8 secsStr[4];
    u8 millisStr[4];

    u8 timeStr[] = { TEXT_TIME_SPENT_TEMPLATE };
    u8 levelNameX;
    u8 timeOffset = 0;

    u16 timerValFrames = gMissionTimer;
    u16 timerMins = timerValFrames / (30 * 60);
    u16 timerSecs = (timerValFrames - (timerMins * 1800)) / 30;
    u16 timerFracSecs = ((timerValFrames - (timerMins * 1800) - (timerSecs * 30)) & 0xFFFF) / 3;

    

    //1 coin bonus for every seconds under par
    //1 coin removed for every 2 seconds over par
    s16 coinTimeBonus = 0;
    u16 parTime;
    if(gMarioState->numStars > STARS_TO_WIN) {
        parTime = 0;
    }
    else {
        //calculate par time bonus as normal
        parTime = parTimes[(gCurrPaintingID * 6) + gLastCompletedStarNum - 1];

        if(timerValFrames > parTime) {
            //over par
            coinTimeBonus = (parTime - timerValFrames) / 120;
        }
        else if (timerValFrames < parTime) {
            //under par
            coinTimeBonus = (parTime - timerValFrames) / 60;
        }
    }
    


    u8 coinStarBonus = 20; //it's just always 20... unless...
    if(gPizzaTimeActive == TRUE) {
        coinStarBonus += 20; //bonus for pizza time
    }
    
    //cap time bonus from bringing your net coins negative
    if((coinTimeBonus * -1) > (gMarioState->numCoins + coinStarBonus)) {
        coinTimeBonus = -1 * (gMarioState->numCoins + coinStarBonus);
    }

    
    u16 netCoinsGained = coinTimeBonus + gMarioState->numCoins + coinStarBonus;

    //total overall coin count: gTotalCoins
    //coins shown on the hud: gHudDisplay.coins
    //coins that mario has on his person: gMarioState->numCoins
    //coins being counted up from the last level: gCourseCompleteCoins

    //play click sounds as the numbers show up
    switch (gCourseDoneMenuTimer) {
        case 5:
        case 30:
        case 60:
        case 90:
        case 130:
            play_sound(SOUND_MENU_CLICK_FILE_SELECT, gGlobalSoundSource);
            break;
    }

    //zeroth row: time spent
    if(gCourseDoneMenuTimer > 5) {
        
        timeOffset = 0;

        int_to_str_padded_3(timerMins, minsStr); //4 bytes
        int_to_str_padded_3(timerSecs, secsStr); //4 bytes
        int_to_str_padded_3(timerFracSecs, millisStr); //4 bytes

        timeStr[0] = minsStr[0];
        if(minsStr[0] == 0) {
            timeOffset++;
        }

        timeStr[1] = minsStr[1];
        if(minsStr[1] == 0) {
            timeOffset++;
        }

        timeStr[2] = minsStr[2];

        timeStr[4] = secsStr[1];
        timeStr[5] = secsStr[2];

        timeStr[7] = millisStr[0];
        timeStr[8] = millisStr[1];
        timeStr[9] = millisStr[2];


        levelNameX = get_str_x_pos_from_center(160, timeStr + timeOffset, 10.0f);

        gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
        

        //print shadow text
        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha);
        print_generic_string(x + 40 + TEXT_SHADOW_OFFSET + CHAR_WIDTH_SPACE + CHAR_WIDTH_SPACE + 3, y + TXT_ROW_0_Y - TEXT_SHADOW_OFFSET, timeStr + timeOffset); //time string
        print_generic_string(x - 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_0_Y - TEXT_SHADOW_OFFSET, timeSpentStr);
        print_generic_string(x + 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_0_Y - TEXT_SHADOW_OFFSET, colon); //coins string
        
        //print white text on top
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        print_generic_string(x + 40 + CHAR_WIDTH_SPACE + CHAR_WIDTH_SPACE + 3, y + TXT_ROW_0_Y, timeStr + timeOffset); //time string
        print_generic_string(x - 40, y + TXT_ROW_0_Y, timeSpentStr);
        print_generic_string(x + 40, y + TXT_ROW_0_Y, colon); //coins string
        

    }
    //first row: raw coins collected from the level
    if(gCourseDoneMenuTimer > 30) {

        int_to_str(gMarioState->numCoins, collectedCoinsStr + 3); //number of coins collected in last stage
        
        //print shadow text
        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha);
        print_generic_string(x + 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_1_Y - TEXT_SHADOW_OFFSET, collectedCoinsStr); //coins string
        print_generic_string(x - 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_1_Y - TEXT_SHADOW_OFFSET, collectedStr);

        //print white text on top
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        print_generic_string(x + 40, y + TXT_ROW_1_Y, collectedCoinsStr); //coins string
        print_generic_string(x - 40, y + TXT_ROW_1_Y, collectedStr);

    }
    //second row: bonus coins from collecting a star
    if (gCourseDoneMenuTimer > 60){

        int_to_str(coinStarBonus, starBonusCoinsStr + 3);
        
        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha);
        print_generic_string(x + 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_2_Y - TEXT_SHADOW_OFFSET, starBonusCoinsStr); //coins string
        print_generic_string(x - 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_2_Y - TEXT_SHADOW_OFFSET, starBonusStr);

        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        print_generic_string(x + 40, y + TXT_ROW_2_Y, starBonusCoinsStr); //coins string
        print_generic_string(x - 40, y + TXT_ROW_2_Y, starBonusStr);
        
    }
    //third row: coins added or subtracted based on time
    if (gCourseDoneMenuTimer > 90){        

        if (gMarioState->numStars > STARS_TO_WIN) {
            //bbowser gauntlet
            int_to_str(0, timeBonusCoinsStr + 3); // no time bonus in bowser gauntlet
        }
        else if(coinTimeBonus < 0) {
            int_to_str((-1 * coinTimeBonus), timeBonusCoinsStr + 3); //prepend a negative on the time bonus
            timeBonusCoinsStr[2] = (u8)0x9F; //minus character
        }
        else {
            int_to_str(coinTimeBonus, timeBonusCoinsStr + 3); //normal positive time bonus
        }
        

        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha);
        print_generic_string(x + 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_3_Y - TEXT_SHADOW_OFFSET, timeBonusCoinsStr); //coins string
        print_generic_string(x - 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_3_Y - TEXT_SHADOW_OFFSET, timeBonusStr);

        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        print_generic_string(x + 40, y + TXT_ROW_3_Y, timeBonusCoinsStr); //coins string
        print_generic_string(x - 40, y + TXT_ROW_3_Y, timeBonusStr);
    }
    if (gCourseDoneMenuTimer > 130){
        //final row: coin total (a.k.a. the net profit)

        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha);
        print_generic_string(x - 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_4_Y - TEXT_SHADOW_OFFSET, totalStr);
        print_generic_string(x + 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_4_Y - TEXT_SHADOW_OFFSET, colon); //colon

        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        print_generic_string(x + 40, y + TXT_ROW_4_Y, colon); //colon
        print_generic_string(x - 40, y + TXT_ROW_4_Y, totalStr);

        //draw the net coin profit big and fancy
        gSPDisplayList(gDisplayListHead++, dl_ia_text_end);
        gSPDisplayList(gDisplayListHead++, dl_rgba16_text_begin);
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, 255);

        print_hud_lut_string(HUD_LUT_GLOBAL, x + 45, y - TXT_ROW_5_Y, hudTextSymCoin);
        print_hud_lut_string(HUD_LUT_GLOBAL, x + 45 + 16, y - TXT_ROW_5_Y, hudTextSymX);

        int_to_str(gCourseCompleteCoins, totalCoinsStr);
        print_hud_lut_string(HUD_LUT_GLOBAL, x + 45 + 32, y - TXT_ROW_5_Y, totalCoinsStr);

        gSPDisplayList(gDisplayListHead++, dl_rgba16_text_end);
    }
    else {
        gSPDisplayList(gDisplayListHead++, dl_ia_text_end);
    }


    if(gCourseCompleteCoinsEqual) {
        return;
    }

    if(gCourseCompleteCoins == netCoinsGained) {
        gCourseCompleteCoinsEqual = TRUE;
        gHudDisplay.coins = gTotalCoins;
        save_file_update_total_coins(); //call this after changing the global coin total to ensure the savefile remains up to date
    }
    else if ((gCourseDoneMenuTimer > 110) && ((gCourseDoneMenuTimer & 1) || (netCoinsGained - gCourseCompleteCoins) > 70)) {
        gCourseCompleteCoins++;
        gTotalCoins++;
        gTotalCollectedCoins++;
        gHudDisplay.coins = gTotalCoins; //keep this up-to-date
        
        play_sound(SOUND_MENU_YOSHI_GAIN_LIVES, gGlobalSoundSource);
        
    }
}

extern StarterDeck starterDecks[];
extern void update_starter_deck_unlocks(u32 flags, u32 winCount, u32 lossCount);

//number of real decks in starterDecks[], which start after the 3-entry leading buffer
#define NUM_REAL_STARTER_DECKS STARTER_TEST

u8 prev_decks_unlocked[NUM_REAL_STARTER_DECKS];
u8 new_decks_unlocked[NUM_REAL_STARTER_DECKS];

//returns 0 if no new decks unlocked, the deck's StarterDecks enum id if a single new deck was unlocked,
//and STARTER_TEST (the "multiple decks" slot in deck_name_table) if multiple new decks were unlocked at once.
//mario is always unlocked, so its id (0) never collides with "nothing new".
u8 get_new_unlocks(u8 deckBeaten) {
    update_starter_deck_unlocks(save_file_get_normal_mode_decks_beaten(), save_file_get_win_count(), save_file_get_loss_count());
    u8 numOldUnlocks = 0;
    u8 numNewUnlocks = 0;
    u8 unlockedDeckID = 0;
    for (u8 i = 0; i < NUM_REAL_STARTER_DECKS; i++)
    {
        if(starterDecks[3 + i].unlocked) {
            prev_decks_unlocked[i] = TRUE;
            numOldUnlocks++;
        }
        else {
            prev_decks_unlocked[i] = FALSE;
        }
    }

    // update the decks unlocked with this new win
    update_starter_deck_unlocks(save_file_get_normal_mode_decks_beaten() | (1 << deckBeaten), save_file_get_win_count() + 1, save_file_get_loss_count());

    for (u8 i = 0; i < NUM_REAL_STARTER_DECKS; i++)
    {
        if(starterDecks[3 + i].unlocked) {
            numNewUnlocks++;
            new_decks_unlocked[i] = TRUE;
            if(prev_decks_unlocked[i] == FALSE) {
                //only update this unlockedDeckID if this deck was not already unlocked before.
                //the menu list isn't in enum order, so use the entry's enum id (deck_name_table is indexed by enum)
                unlockedDeckID = starterDecks[3 + i].enumID;
            }
        }
        else {
            new_decks_unlocked[i] = FALSE;
        }
    }

    if(numOldUnlocks == numNewUnlocks) {
        return 0; //no new decks unlocked
    }
    else if(numNewUnlocks - numOldUnlocks == 1) {
        //one new unlock, return its ID
        return unlockedDeckID;
    }
    else {
        //this will be interpreted as "New Deck(s)"
        return STARTER_TEST;
    }
}


//tally up the final run stats
void print_hud_run_complete_coins(s16 x, s16 y) {

    u8 collectedCoinsStr[] = {TEXT_HUD_STAR_BONUS_COINS}; //leave one extra byte for a space or minus and one for the colon
    u8 spentCoinsStr[] = {TEXT_HUD_STAR_BONUS_COINS};
    u8 timeBonusCoinsStr[] = {TEXT_HUD_STAR_BONUS_COINS};

    u8 colon[] = {TEXT_COLON};

    u8 totalCoinsStr[4];
    u8 hudTextSymCoin[] = { GLYPH_COIN, GLYPH_SPACE };
    u8 hudTextSymX[] = { GLYPH_MULTIPLY, GLYPH_SPACE };

    u8 minsStr[4];
    u8 secsStr[4];
    u8 millisStr[4];

    u8 timeStr[] = { TEXT_TIME_SPENT_TEMPLATE };
    u8 multipleDecksStr[] = { TEXT_HUD_MULTIPLE_DECKS };
    u8 levelNameX;
    u8 timeOffset = 0;

    u32 timerValFrames = save_file_get_total_time();
    u16 timerMins = timerValFrames / (30 * 60);
    u16 timerSecs = (timerValFrames - (timerMins * 1800)) / 30;
    u16 timerFracSecs = ((timerValFrames - (timerMins * 1800) - (timerSecs * 30)) & 0xFFFF) / 3;

    u16 collectedCoins = gTotalCollectedCoins;
    u16 spentCoins = gTotalSpentCoins;

    //at this point, the savefile flag for this deck being beaten hasn't been set yet.
    u8 newUnlocks = get_new_unlocks(gLoadedCostume);

    //total overall coin count: gTotalCoins
    //coins shown on the hud: gHudDisplay.coins
    //coins that mario has on his person: gMarioState->numCoins
    //coins being counted up from the last level: gCourseCompleteCoins

    //play click sounds as the numbers show up
    switch (gCourseDoneMenuTimer) {
        case 5:
        case 30:
        case 60:
        case 90:
        case 130:
            play_sound(SOUND_MENU_CLICK_FILE_SELECT, gGlobalSoundSource);
            break;
    }

    //zeroth row: total time spent
    if(gCourseDoneMenuTimer > 5) {
        
        timeOffset = 0;

        int_to_str_padded_3(timerMins, minsStr); //4 bytes
        int_to_str_padded_3(timerSecs, secsStr); //4 bytes
        int_to_str_padded_3(timerFracSecs, millisStr); //4 bytes

        timeStr[0] = minsStr[0];
        if(minsStr[0] == 0) {
            timeOffset++;
        }

        timeStr[1] = minsStr[1];
        if(minsStr[1] == 0) {
            timeOffset++;
        }

        timeStr[2] = minsStr[2];

        timeStr[4] = secsStr[1];
        timeStr[5] = secsStr[2];

        timeStr[7] = millisStr[0];
        timeStr[8] = millisStr[1];
        timeStr[9] = millisStr[2];


        levelNameX = get_str_x_pos_from_center(160, timeStr + timeOffset, 10.0f);

        gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
        

        //print shadow text
        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha);
        print_generic_string(x + 40 + TEXT_SHADOW_OFFSET + CHAR_WIDTH_SPACE + CHAR_WIDTH_SPACE + 3, y + TXT_ROW_0_Y - TEXT_SHADOW_OFFSET, timeStr + timeOffset); //time string
        print_generic_string(x - 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_0_Y - TEXT_SHADOW_OFFSET, timeSpentStr);
        print_generic_string(x + 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_0_Y - TEXT_SHADOW_OFFSET, colon); //coins string
        
        //print white text on top
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        print_generic_string(x + 40 + CHAR_WIDTH_SPACE + CHAR_WIDTH_SPACE + 3, y + TXT_ROW_0_Y, timeStr + timeOffset); //time string
        print_generic_string(x - 40, y + TXT_ROW_0_Y, timeSpentStr);
        print_generic_string(x + 40, y + TXT_ROW_0_Y, colon); //coins string
        

    }
    //first row: total coins collected
    if(gCourseDoneMenuTimer > 30) {

        int_to_str_long(collectedCoins + gMarioState->numCoins, collectedCoinsStr + 3); //number of coins collected + coins from bowser stage
        
        //print shadow text
        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha);
        print_generic_string(x + 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_1_Y - TEXT_SHADOW_OFFSET, collectedCoinsStr); //coins string
        print_generic_string(x - 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_1_Y - TEXT_SHADOW_OFFSET, collectedStr);

        //print white text on top
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        print_generic_string(x + 40, y + TXT_ROW_1_Y, collectedCoinsStr); //coins string
        print_generic_string(x - 40, y + TXT_ROW_1_Y, collectedStr);

    }
    //second row: total coins spent
    if (gCourseDoneMenuTimer > 60){
        
        int_to_str_long(spentCoins, spentCoinsStr + 3); //number of coins collected in last stage

        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha);
        print_generic_string(x + 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_2_Y - TEXT_SHADOW_OFFSET, spentCoinsStr); //coins string
        print_generic_string(x - 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_2_Y - TEXT_SHADOW_OFFSET, coinsSpentStr);

        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        print_generic_string(x + 40, y + TXT_ROW_2_Y, spentCoinsStr); //coins string
        print_generic_string(x - 40, y + TXT_ROW_2_Y, coinsSpentStr);
        
    }
    //third row: final coin count
    if (gCourseDoneMenuTimer > 90){        

        int_to_str_long(gTotalCoins + gMarioState->numCoins, timeBonusCoinsStr + 3); // just add the coins collected from the bowser stages here, no need to fully count them

        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha);
        print_generic_string(x + 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_3_Y - TEXT_SHADOW_OFFSET, timeBonusCoinsStr); //coins string
        print_generic_string(x - 40 + TEXT_SHADOW_OFFSET, y + TXT_ROW_3_Y - TEXT_SHADOW_OFFSET, finalCoinsStr);

        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        print_generic_string(x + 40, y + TXT_ROW_3_Y, timeBonusCoinsStr); //coins string
        print_generic_string(x - 40, y + TXT_ROW_3_Y, finalCoinsStr);
    }
    if (gCourseDoneMenuTimer > 110) {
        if(newUnlocks != 0) {
            concatenate_deck_string(newUnlocks, 1); //"New Decks Unlocked" or "Mario Deck Unlocked"
            
            levelNameX = get_str_x_pos_from_center(160, concatenatedDeckStr, 10.0f);

            gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha);
            print_generic_string(levelNameX + TEXT_SHADOW_OFFSET, y + TXT_ROW_4_Y - TEXT_SHADOW_OFFSET, concatenatedDeckStr);
            gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
            print_generic_string(levelNameX, y + TXT_ROW_4_Y, concatenatedDeckStr);
        }
        else {
            //no new unlocks
        }
        

        gSPDisplayList(gDisplayListHead++, dl_ia_text_end);
    }

    else {
        gSPDisplayList(gDisplayListHead++, dl_ia_text_end);
    }


    if(gCourseCompleteCoinsEqual) {
        return;
    }

    //menu is done
    if(gCourseDoneMenuTimer == 110) {
        gCourseCompleteCoinsEqual = TRUE;
        if(newUnlocks != 0) {
            play_sound(SOUND_MENU_HIGH_SCORE, gGlobalSoundSource); //if you unlocked any new decks
        }
        
    }

}




void play_star_fanfare_and_flash_hud(s32 arg, u8 starNum) {
    if (gHudDisplay.coins == gCourseCompleteCoins && (gCurrCourseStarFlags & starNum) == 0 && gHudFlash == HUD_FLASH_NONE) {
        play_star_fanfare();
        gHudFlash = arg;
    }
}

#define TXT_NAME_X1 71
#define TXT_NAME_X2 TXT_NAME_X1 - 2
#define CRS_NUM_X2 104
#define CRS_NUM_X3 CRS_NUM_X2 - 2
#define TXT_CLEAR_X1 get_string_width(name) + 81
#define TXT_CLEAR_X2 TXT_CLEAR_X1 - 2

extern u8 bowserText;


//display the "course complete" congratulations screen and count up the coins
void render_course_complete_lvl_info_and_hud_str(void) {
    u8 textCourse[] = { TEXT_COURSE };
    u8 textClear[] = { TEXT_CLEAR };
    u8 textSymStar[] = { GLYPH_STAR, GLYPH_SPACE };

    u8 textCongratulations[] = { TEXT_HUD_CONGRATULATIONS };
    u8 textBowserGauntlet[] = { TEXT_LEVEL_NAME_BOWSER };
    u8 levelNameX;

    u8 *name;

    u8 strCourseNum[4];

    void **actNameTbl    = segmented_to_virtual(languageTable[gInGameLanguage][2]);
    void **courseNameTbl = segmented_to_virtual(languageTable[gInGameLanguage][1]);

    //if you just beat the bowser gauntlet
    if(gMarioState->numStars > STARS_TO_WIN) {
        //you win
        
        print_hud_run_complete_coins(118, 103);
        
        play_star_fanfare_and_flash_hud(HUD_FLASH_KEYS, (1 << (gLastCompletedStarNum - 1)));        

        
        
        //print deck name

        
        concatenate_deck_string(gLoadedCostume, 0); //"Mario Deck Completed"

        levelNameX = get_str_x_pos_from_center(160, concatenatedDeckStr, 10.0f);


        gSPDisplayList(gDisplayListHead++, dl_rgba16_text_begin);
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        print_hud_lut_string(HUD_LUT_GLOBAL, levelNameX - 35, 32, textSymStar); //star on the left
        print_hud_lut_string(HUD_LUT_GLOBAL, 160 + (160 - levelNameX) + 19, 32, textSymStar); //star on the right
        gSPDisplayList(gDisplayListHead++, dl_rgba16_text_end);


        gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha);
        print_generic_string(levelNameX + TEXT_SHADOW_OFFSET, 145 + 45, concatenatedDeckStr);
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        print_generic_string(levelNameX, 145 + TEXT_SHADOW_OFFSET + 45, concatenatedDeckStr);

        gSPDisplayList(gDisplayListHead++, dl_ia_text_end);

    }
    else {

        //every other course is a main course
        print_hud_course_complete_coins(118, 103);
        play_star_fanfare_and_flash_hud(HUD_FLASH_STARS, (1 << (gLastCompletedStarNum - 1)));

        if (gLastCompletedStarNum == 7) {
            name = segmented_to_virtual(actNameTbl[COURSE_STAGES_MAX * 6 + 1]);
        } else {
            name = segmented_to_virtual(actNameTbl[COURSE_NUM_TO_INDEX(gLastCompletedCourseNum) * 6 + gLastCompletedStarNum - 1]);
        }

        levelNameX = get_str_x_pos_from_center(160, name, 10.0f);

        // Print star glyph
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        gSPDisplayList(gDisplayListHead++, dl_rgba16_text_begin);

        // print_hud_lut_string(HUD_LUT_GLOBAL, 55, 77 - 45, textSymStar);

        print_hud_lut_string(HUD_LUT_GLOBAL, levelNameX - 35, 32, textSymStar); //star on the left
        print_hud_lut_string(HUD_LUT_GLOBAL, 160 + (160 - levelNameX) + 19, 32, textSymStar); //star on the right

        gSPDisplayList(gDisplayListHead++, dl_rgba16_text_end);

        // Print act name and catch text
        gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);

        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha);
        print_generic_string(levelNameX + TEXT_SHADOW_OFFSET, 145 + 45, name);

        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        print_generic_string(levelNameX, 145 + TEXT_SHADOW_OFFSET + 45, name);

        // Print course name
        name = segmented_to_virtual(courseNameTbl[COURSE_NUM_TO_INDEX(gLastCompletedCourseNum)]);
        levelNameX = get_str_x_pos_from_center(160, name + 3, 10.0f);
        

        gDPSetEnvColor(gDisplayListHead++, 0, 0, 0, gDialogTextAlpha);
        print_generic_string(levelNameX + 2, 165 + 45, name + 3);
        gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
        print_generic_string(levelNameX, 167 + 45, name + 3);

        gSPDisplayList(gDisplayListHead++, dl_ia_text_end);
    }

}

#define X_VAL9 x
#define TXT_SAVEOPTIONS_X x + 12
#define TXT_SAVECONT_Y 0
#define TXT_SAVEQUIT_Y 20
#define TXT_CONTNOSAVE_Y 40

void render_save_confirmation(s16 x, s16 y, s8 *index, s16 yPos) {
    u8 textSaveAndContinue[] = { TEXT_SAVE_AND_CONTINUE };
    u8 textSaveAndQuit[] = { TEXT_SAVE_AND_QUIT };
    u8 textContinueWithoutSave[] = { TEXT_CONTINUE_WITHOUT_SAVING };

    handle_menu_scrolling(MENU_SCROLL_VERTICAL, index, 1, 2, SOUND_MENU_CHANGE_SELECT);

    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    print_generic_string(TXT_SAVEOPTIONS_X, y + TXT_SAVECONT_Y, LANGUAGE_ARRAY(textSaveAndContinue));
    print_generic_string(TXT_SAVEOPTIONS_X, y - TXT_SAVEQUIT_Y, LANGUAGE_ARRAY(textSaveAndQuit));

    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);

    create_dl_translation_matrix(MENU_MTX_PUSH, X_VAL9, y - ((*index - 1) * yPos), 0);

    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);

    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
}


void render_continue_confirmation(s16 x, s16 y, s8 *index, s16 yPos) {
    u8 textSaveAndContinue[] = { TEXT_SAVE_AND_CONTINUE };

    handle_menu_scrolling(MENU_SCROLL_VERTICAL, index, 1, 1, SOUND_MENU_CHANGE_SELECT);

    gSPDisplayList(gDisplayListHead++, dl_ia_text_begin);
    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);

    print_generic_string(TXT_SAVEOPTIONS_X, y + 0, LANGUAGE_ARRAY(textSaveAndContinue));

    gSPDisplayList(gDisplayListHead++, dl_ia_text_end);

    create_dl_translation_matrix(MENU_MTX_PUSH, X_VAL9, y - ((*index - 1) * yPos), 0);

    gDPSetEnvColor(gDisplayListHead++, 255, 255, 255, gDialogTextAlpha);
    gSPDisplayList(gDisplayListHead++, dl_draw_triangle);

    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
}

extern Card montyMoleCards[6];
extern Card CardPickupDeck[14];

s32 render_course_complete_screen(void) {
    struct Object *obj;
    switch (gDialogBoxState) {
        case DIALOG_STATE_OPENING:
            if(gCourseDoneMenuTimer < 5) {
                shade_screen_fade(gCourseDoneMenuTimer * 31);
            }
            else {
                shade_screen();
            }
            
            render_course_complete_lvl_info_and_hud_str();
            if (gCourseDoneMenuTimer > 100 && gCourseCompleteCoinsEqual) {
                gDialogBoxState = DIALOG_STATE_VERTICAL;
                level_set_transition(-1, NULL);
                gDialogTextAlpha = 0;
                gDialogLineNum = MENU_OPT_DEFAULT;
            }
            break;

        case DIALOG_STATE_VERTICAL:
            shade_screen();
            render_course_complete_lvl_info_and_hud_str();
            if(gMarioState->numStars > STARS_TO_WIN) {
                render_continue_confirmation(100, 86 - 45, &gDialogLineNum, 20);
            }
            else {
                render_save_confirmation(100, 86 - 45, &gDialogLineNum, 20);
            }
            

            if (gCourseDoneMenuTimer > 110 && (gPlayer1Controller->buttonPressed & (A_BUTTON | START_BUTTON))) {
                level_set_transition(0, NULL);
                play_sound(SOUND_MENU_STAR_SOUND, gGlobalSoundSource);
                gDialogBoxState = DIALOG_STATE_OPENING;
                gMenuMode = MENU_MODE_NONE;
                gCourseDoneMenuTimer = 0;
                gCourseCompleteCoins = 0;
                gPizzaTimeActive = FALSE;
                gCourseCompleteCoinsEqual = FALSE;
                gHudFlash = HUD_FLASH_NONE;

                //final win condition check
                if(gMarioState->numStars > STARS_TO_WIN) {
                    gDialogLineNum = MENU_OPT_SAVE_AND_QUIT; //force a save and quit back to menu, so the level can reset all nice
                    gCourseCompleteCoins = 0;
                    gPizzaTimeActive = FALSE;
                    save_file_register_win(); //a winner is you
                    gRunActive = FALSE; //you win because you got enough stars
                    init_all_decks(); //reinitialize all decks to 0

                    gTotalCoins = 0; //reset coin count
                    save_file_reset_run(); //reset the run-specific save stuff.

                    gMarioState->numStars = 0;
                    gHudDisplay.stars = 0;

                    gMarioState->numCoins = 0;
                    gTotalCoins = 0; //start with 0 coins
                    gHudDisplay.coins = gTotalCoins;
                    
                    if (gMarioState->numLives == 3) {
                        save_file_set_flags(SAVE_FLAG_PERFECT_RUN);
                    }
                    gMarioState->numLives = 3;
                    gHudDisplay.lives = gMarioState->numLives;
                    save_file_set_lives(gMarioState->numLives);

                    montyMoleCards[0] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0}; //clear the first card in monty's deck, triggering him to refresh his stock
                    CardPickupDeck[0] = (Card){TYPE_EMPTY, 0, 0, 0, 0, 0}; //clear the first card in the card pickup deck, triggering a refresh
                    memset(LuigiShop, 0, sizeof(LuigiShop)); //clear all the cards in luigi's deck, triggering him to refresh his stock
                    
                    save_file_save_deck(0); //save the masterdeck after first generating it
                    save_file_save_deck(1); 
                    save_file_save_deck(2); 
                    save_file_save_deck(3); 
                    
                    save_file_save_laminated_passives();

                    obj = cur_obj_nearest_object_with_behavior(bhvVelvetRope);

                    if(obj != NULL) {
                        obj->oAction = 1; //find the velvet rope and tell it to prepare to block the painting
                    }

                    set_mario_action(gMarioState, ACT_END_WAVING_CUTSCENE, 0);
                    disable_time_stop();

                    gSaveFileModified = TRUE;
                    save_file_do_save(0);

                    
                    fade_into_special_warp(WARP_SPECIAL_INTRO_SPLASH_SCREEN, 0); // back to title with you
                    
                }
                else {
                    stop_background_music(SEQUENCE_ARGS(4, SEQ_BAZR));
                    play_music(SEQ_PLAYER_LEVEL, SEQUENCE_ARGS(4, SEQ_LUIGI_CASINO), 0); //play the casino music
                }

                

                return gDialogLineNum;
            }
            break;

    }

    if (gDialogTextAlpha < 250) {
        gDialogTextAlpha += 25;
    }

    gCourseDoneMenuTimer++;

    return MENU_OPT_NONE;
}

s32 render_menus_and_dialogs(void) {
    s32 mode = MENU_OPT_NONE;

    create_dl_ortho_matrix();

    if (gMenuMode != MENU_MODE_NONE) {
        switch (gMenuMode) {
            case MENU_MODE_UNUSED_0:
                mode = render_pause_courses_and_castle();
                break;
            case MENU_MODE_RENDER_PAUSE_SCREEN:
                mode = render_pause_courses_and_castle();
                break;
            case MENU_MODE_RENDER_COURSE_COMPLETE_SCREEN:
                mode = render_course_complete_screen();
                break;
            case MENU_MODE_UNUSED_3:
                mode = render_course_complete_screen();
                break;
        }

        if(gBorderWidth) {
            render_vertical_black_bars();
        }
            

        gDialogColorFadeTimer = (s16) gDialogColorFadeTimer + 0x1000;
    } else if (gDialogID != DIALOG_NONE) {
        render_dialog_entries();
        gDialogColorFadeTimer = (s16) gDialogColorFadeTimer + 0x1000;
    }

    return mode;
}
