#include <PR/ultratypes.h>

#include "sm64.h"
#include "actors/common1.h"
#include "gfx_dimensions.h"
#include "game_init.h"
#include "level_update.h"
#include "camera.h"
#include "print.h"
#include "ingame_menu.h"
#include "hud.h"
#include "segment2.h"
#include "area.h"
#include "save_file.h"
#include "print.h"
#include "engine/surface_load.h"
#include "engine/math_util.h"
#include "puppycam2.h"
#include "puppyprint.h"

#include "game/object_list_processor.h"
#include "card_system.h"

#include "config.h"

#include "actors/vertical_black_bars/header.h"

#include "src/game/emutest.h"

/* @file hud.c
 * This file implements HUD rendering and power meter animations.
 * That includes stars, lives, coins, camera status, power meter, timer
 * cannon reticle, and the unused keys.
 **/

#ifdef BREATH_METER
#define HUD_BREATH_METER_X         40
#define HUD_BREATH_METER_Y         32
#define HUD_BREATH_METER_HIDDEN_Y -20
#endif

// ------------- FPS COUNTER ---------------
// To use it, call print_fps(x,y); every frame.
#define FRAMETIME_COUNT 30

OSTime frameTimes[FRAMETIME_COUNT];
u8 curFrameTimeIndex = 0;

#include "PR/os_convert.h"

#ifdef USE_PROFILER
float profiler_get_fps();
#else
// Call once per frame
f32 calculate_and_update_fps() {
    OSTime newTime = osGetTime();
    OSTime oldTime = frameTimes[curFrameTimeIndex];
    frameTimes[curFrameTimeIndex] = newTime;

    curFrameTimeIndex++;
    if (curFrameTimeIndex >= FRAMETIME_COUNT) {
        curFrameTimeIndex = 0;
    }
    return ((f32)FRAMETIME_COUNT * 1000000.0f) / (s32)OS_CYCLES_TO_USEC(newTime - oldTime);
}
#endif

void print_fps(s32 x, s32 y) {
#ifdef USE_PROFILER
    f32 fps = profiler_get_fps();
#else
    f32 fps = calculate_and_update_fps();
#endif
    char text[14];

    sprintf(text, "FPS %2.2f", fps);
#ifdef PUPPYPRINT
    print_small_text(x, y, text, PRINT_TEXT_ALIGN_LEFT, PRINT_ALL, FONT_OUTLINE);
#else
    print_text(x, y, text);
#endif
}

// ------------ END OF FPS COUNER -----------------

struct PowerMeterHUD {
    s8 animation;
    s16 x;
    s16 y;
};

struct CameraHUD {
    s16 status;
};

// Stores health segmented value defined by numHealthWedges
// When the HUD is rendered this value is 8, full health.
static s16 sPowerMeterStoredHealth;

static struct PowerMeterHUD sPowerMeterHUD = {
    POWER_METER_HIDDEN,
    HUD_POWER_METER_X,
    HUD_POWER_METER_HIDDEN_Y,
};

// Power Meter timer that keeps counting when it's visible.
// Gets reset when the health is filled and stops counting
// when the power meter is hidden.
s32 sPowerMeterVisibleTimer = 0;

#ifdef BREATH_METER
static s16 sBreathMeterStoredValue;
static struct PowerMeterHUD sBreathMeterHUD = {
    BREATH_METER_HIDDEN,
    HUD_BREATH_METER_X,
    HUD_BREATH_METER_HIDDEN_Y,
};
s32 sBreathMeterVisibleTimer = 0;
#endif

static struct CameraHUD sCameraHUD = { CAM_STATUS_NONE };

/**
 * Renders a rgba16 16x16 glyph texture from a table list.
 */
void render_hud_tex_lut(s32 x, s32 y, Texture *texture) {
    Gfx *tempGfxHead = gDisplayListHead;

    gDPPipeSync(tempGfxHead++);
    gDPSetTextureImage(tempGfxHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, texture);
    gSPDisplayList(tempGfxHead++, &dl_hud_img_load_tex_block);
    gSPTextureRectangle(tempGfxHead++, x << 2, y << 2, (x + 15) << 2, (y + 15) << 2,
                        G_TX_RENDERTILE, 0, 0, 4 << 10, 1 << 10);

    gDisplayListHead = tempGfxHead;
}

/**
 * Renders a rgba16 8x8 glyph texture from a table list.
 */
void render_hud_small_tex_lut(s32 x, s32 y, Texture *texture) {
    Gfx *tempGfxHead = gDisplayListHead;

    gDPSetTile(tempGfxHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0,
                G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOLOD);
    gDPTileSync(tempGfxHead++);
    gDPSetTile(tempGfxHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 2, 0, G_TX_RENDERTILE, 0,
                G_TX_CLAMP, 3, G_TX_NOLOD, G_TX_CLAMP, 3, G_TX_NOLOD);
    gDPSetTileSize(tempGfxHead++, G_TX_RENDERTILE, 0, 0, (8 - 1) << G_TEXTURE_IMAGE_FRAC, (8 - 1) << G_TEXTURE_IMAGE_FRAC);
    gDPPipeSync(tempGfxHead++);
    gDPSetTextureImage(tempGfxHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, texture);
    gDPLoadSync(tempGfxHead++);
    gDPLoadBlock(tempGfxHead++, G_TX_LOADTILE, 0, 0, 8 * 8 - 1, CALC_DXT(8, G_IM_SIZ_16b_BYTES));
    gSPTextureRectangle(tempGfxHead++, x << 2, y << 2, (x + 7) << 2, (y + 7) << 2, G_TX_RENDERTILE,
                        0, 0, 4 << 10, 1 << 10);

    gDisplayListHead = tempGfxHead;
}

/**
 * Renders power meter health segment texture using a table list.
 */
void render_power_meter_health_segment(s16 numHealthWedges) {
    Texture *(*healthLUT)[] = segmented_to_virtual(&power_meter_health_segments_lut);
    Gfx *tempGfxHead = gDisplayListHead;

    gDPPipeSync(tempGfxHead++);
    gDPSetTextureImage(tempGfxHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1,
                       (*healthLUT)[numHealthWedges - 1]);
    gDPLoadSync(tempGfxHead++);
    gDPLoadBlock(tempGfxHead++, G_TX_LOADTILE, 0, 0, 32 * 32 - 1, CALC_DXT(32, G_IM_SIZ_16b_BYTES));
    gSP1Triangle(tempGfxHead++, 0, 1, 2, 0);
    gSP1Triangle(tempGfxHead++, 0, 2, 3, 0);

    gDisplayListHead = tempGfxHead;
}

/**
 * Renders power meter display lists.
 * That includes the "POWER" base and the colored health segment textures.
 */
void render_dl_power_meter(s16 numHealthWedges) {
    Mtx *mtx = alloc_display_list(sizeof(Mtx));

    if (mtx == NULL) {
        return;
    }

    guTranslate(mtx, (f32) sPowerMeterHUD.x, (f32) sPowerMeterHUD.y, 0);

    gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(mtx++),
              G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList(gDisplayListHead++, &dl_power_meter_base);

    if (numHealthWedges != 0) {
        gSPDisplayList(gDisplayListHead++, &dl_power_meter_health_segments_begin);
        render_power_meter_health_segment(numHealthWedges);
        gSPDisplayList(gDisplayListHead++, &dl_power_meter_health_segments_end);
    }



    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
}

/**
 * Power meter animation called when there's less than 8 health segments
 * Checks its timer to later change into deemphasizing mode.
 */
void animate_power_meter_emphasized(void) {
    s16 hudDisplayFlags = gHudDisplay.flags;

    if (!(hudDisplayFlags & HUD_DISPLAY_FLAG_EMPHASIZE_POWER)) {
        if (sPowerMeterVisibleTimer == 45.0f) {
            sPowerMeterHUD.animation = POWER_METER_DEEMPHASIZING;
        }
    } else {
        sPowerMeterVisibleTimer = 0;
    }
}

/**
 * Power meter animation called after emphasized mode.
 * Moves power meter y pos speed until it's at 200 to be visible.
 */
static void animate_power_meter_deemphasizing(void) {
    s16 speed = 5;

    if (sPowerMeterHUD.y > HUD_POWER_METER_Y - 20) speed = 3;
    if (sPowerMeterHUD.y > HUD_POWER_METER_Y - 10) speed = 2;
    if (sPowerMeterHUD.y > HUD_POWER_METER_Y -  5) speed = 1;

    sPowerMeterHUD.y += speed;

    if (sPowerMeterHUD.y > HUD_POWER_METER_Y) {
        sPowerMeterHUD.y = HUD_POWER_METER_Y;
        sPowerMeterHUD.animation = POWER_METER_VISIBLE;
    }
}

/**
 * Power meter animation called when there's 8 health segments.
 * Moves power meter y pos quickly until it's at 301 to be hidden.
 */
static void animate_power_meter_hiding(void) {
    sPowerMeterHUD.y += 20;
    if (sPowerMeterHUD.y > HUD_POWER_METER_HIDDEN_Y) {
        sPowerMeterHUD.animation = POWER_METER_HIDDEN;
        sPowerMeterVisibleTimer = 0;
    }
}

/**
 * Handles power meter actions depending of the health segments values.
 */
void handle_power_meter_actions(s16 numHealthWedges) {
    // Show power meter if health is not full, less than 8
    if (numHealthWedges < 8 && sPowerMeterStoredHealth == 8
        && sPowerMeterHUD.animation == POWER_METER_HIDDEN) {
        sPowerMeterHUD.animation = POWER_METER_EMPHASIZED;
        sPowerMeterHUD.y = HUD_POWER_METER_EMPHASIZED_Y;
    }

    // Show power meter if health is full, has 8
    if (numHealthWedges == 8 && sPowerMeterStoredHealth == 7) {
        sPowerMeterVisibleTimer = 0;
    }

    // After health is full, hide power meter
    if (numHealthWedges == 8 && sPowerMeterVisibleTimer > 45.0f) {
        sPowerMeterHUD.animation = POWER_METER_HIDING;
    }

    // Update to match health value
    sPowerMeterStoredHealth = numHealthWedges;

#ifndef BREATH_METER
    // If Mario is swimming, keep power meter visible
    if (gPlayerCameraState->action & ACT_FLAG_SWIMMING) {
        if (sPowerMeterHUD.animation == POWER_METER_HIDDEN
            || sPowerMeterHUD.animation == POWER_METER_EMPHASIZED) {
            sPowerMeterHUD.animation = POWER_METER_DEEMPHASIZING;
            sPowerMeterHUD.y = HUD_POWER_METER_EMPHASIZED_Y;
        }
        sPowerMeterVisibleTimer = 0;
    }
#endif
}

/**
 * Renders the power meter that shows when Mario is in underwater
 * or has taken damage and has less than 8 health segments.
 * And calls a power meter animation function depending of the value defined.
 */
void render_hud_power_meter(void) {
    s16 shownHealthWedges = gHudDisplay.wedges;
    if (sPowerMeterHUD.animation != POWER_METER_HIDING) handle_power_meter_actions(shownHealthWedges);
    if (sPowerMeterHUD.animation == POWER_METER_HIDDEN) return;
    switch (sPowerMeterHUD.animation) {
        case POWER_METER_EMPHASIZED:    animate_power_meter_emphasized();    break;
        case POWER_METER_DEEMPHASIZING: animate_power_meter_deemphasizing(); break;
        case POWER_METER_HIDING:        animate_power_meter_hiding();        break;
        default:                                                             break;
    }
    render_dl_power_meter(shownHealthWedges);
    sPowerMeterVisibleTimer++;
}

#ifdef BREATH_METER
/**
 * Renders breath meter health segment texture using a table list.
 */
void render_breath_meter_segment(s16 numBreathWedges) {
    Texture *(*breathLUT)[];
    breathLUT = segmented_to_virtual(&breath_meter_segments_lut);
    Gfx *tempGfxHead = gDisplayListHead;

    gDPPipeSync(tempGfxHead++);
    gDPSetTextureImage(tempGfxHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, (*breathLUT)[numBreathWedges - 1]);
    gDPLoadSync(tempGfxHead++);
    gDPLoadBlock(tempGfxHead++, G_TX_LOADTILE, 0, 0, 32 * 32 - 1, CALC_DXT(32, G_IM_SIZ_16b_BYTES));
    gSP1Triangle(tempGfxHead++, 0, 1, 2, 0);
    gSP1Triangle(tempGfxHead++, 0, 2, 3, 0);

    gDisplayListHead = tempGfxHead;
}

/**
 * Renders breath meter display lists.
 * That includes the base and the colored segment textures.
 */
void render_dl_breath_meter(s16 numBreathWedges) {
    Mtx *mtx = alloc_display_list(sizeof(Mtx));

    if (mtx == NULL) {
        return;
    }

    guTranslate(mtx, (f32) sBreathMeterHUD.x, (f32) sBreathMeterHUD.y, 0);
    gSPMatrix(      gDisplayListHead++, VIRTUAL_TO_PHYSICAL(mtx++),
                    G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList( gDisplayListHead++, &dl_breath_meter_base);
    if (numBreathWedges != 0) {
        gSPDisplayList(gDisplayListHead++, &dl_breath_meter_health_segments_begin);
        render_breath_meter_segment(numBreathWedges);
        gSPDisplayList(gDisplayListHead++, &dl_breath_meter_health_segments_end);
    }
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);
}

/**
 * Breath meter animation called after emphasized mode.
 * Moves breath meter y pos speed until it's visible.
 */
static void animate_breath_meter_sliding_in(void) {
    approach_s16_symmetric_bool(&sBreathMeterHUD.y, HUD_BREATH_METER_Y, 5);
    if (sBreathMeterHUD.y         == HUD_BREATH_METER_Y) {
        sBreathMeterHUD.animation = BREATH_METER_VISIBLE;
    }
}

/**
 * Breath meter animation called when there's 8 health segments.
 * Moves breath meter y pos quickly until it's hidden.
 */
static void animate_breath_meter_sliding_out(void) {
    approach_s16_symmetric_bool(&sBreathMeterHUD.y, HUD_BREATH_METER_HIDDEN_Y, 20);
    if (sBreathMeterHUD.y         == HUD_BREATH_METER_HIDDEN_Y) {
        sBreathMeterHUD.animation = BREATH_METER_HIDDEN;
    }
}

/**
 * Handles breath meter actions depending of the health segments values.
 */
void handle_breath_meter_actions(s16 numBreathWedges) {
    // Show breath meter if health is not full, less than 8
    if ((numBreathWedges < 8) && (sBreathMeterStoredValue == 8) && sBreathMeterHUD.animation == BREATH_METER_HIDDEN) {
        sBreathMeterHUD.animation = BREATH_METER_SHOWING;
        // sBreathMeterHUD.y         = HUD_BREATH_METER_Y;
    }
    // Show breath meter if breath is full, has 8
    if ((numBreathWedges == 8) && (sBreathMeterStoredValue  == 7)) sBreathMeterVisibleTimer  = 0;
    // After breath is full, hide breath meter
    if ((numBreathWedges == 8) && (sBreathMeterVisibleTimer > 45)) sBreathMeterHUD.animation = BREATH_METER_HIDING;
    // Update to match breath value
    sBreathMeterStoredValue = numBreathWedges;
    // If Mario is swimming, keep breath meter visible
    if (gPlayerCameraState->action & ACT_FLAG_SWIMMING) {
        if (sBreathMeterHUD.animation == BREATH_METER_HIDDEN) {
            sBreathMeterHUD.animation = BREATH_METER_SHOWING;
        }
        sBreathMeterVisibleTimer = 0;
    }
}

void render_hud_breath_meter(void) {
    s16 shownBreathAmount = gHudDisplay.breath;
    if (sBreathMeterHUD.animation != BREATH_METER_HIDING) handle_breath_meter_actions(shownBreathAmount);
    if (sBreathMeterHUD.animation == BREATH_METER_HIDDEN) return;
    switch (sBreathMeterHUD.animation) {
        case BREATH_METER_SHOWING:       animate_breath_meter_sliding_in();  break;
        case BREATH_METER_HIDING:        animate_breath_meter_sliding_out(); break;
        default:                                                             break;
    }
    render_dl_breath_meter(shownBreathAmount);
    sBreathMeterVisibleTimer++;
}
#endif


/**
 * Renders the amount of lives Mario has.
 */
void render_hud_mario_lives(void) {
    s32 x_offset = 0;
    if(check_for_passive(PASSIVE_PORTRAIT_MODE)) {
        x_offset = 56.0f;
    }

    print_text(GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(22) + x_offset, HUD_TOP_Y, ","); // 'Mario Head' glyph
    print_text(GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(38) + x_offset, HUD_TOP_Y, "*"); // 'X' glyph
    print_text_fmt_int(GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(54) + x_offset, HUD_TOP_Y, "%d", gHudDisplay.lives);
}

#ifdef VANILLA_STYLE_CUSTOM_DEBUG
void render_debug_mode(void) {
    print_text(180, 40, "DEBUG MODE");
    print_text_fmt_int(5, 20, "Z %d", gMarioState->pos[2]);
    print_text_fmt_int(5, 40, "Y %d", gMarioState->pos[1]);
    print_text_fmt_int(5, 60, "X %d", gMarioState->pos[0]);
    print_text_fmt_int(10, 100, "SPD %d", (s32) gMarioState->forwardVel);
    print_text_fmt_int(10, 120, "ANG 0*%04x", (u16) gMarioState->faceAngle[1]);
    print_fps(10,80);
}
#endif

/**
 * Renders the amount of coins collected.
 */
void render_hud_coins(void) {
    s32 x_offset = 0;
    if(check_for_passive(PASSIVE_PORTRAIT_MODE)) {
        x_offset = 56.0f;
    }

    print_text(GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(22) + x_offset, HUD_TOP_Y - 32, "$"); // 'Coin' glyph
    print_text(GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(38) + x_offset, HUD_TOP_Y - 32, "*"); // 'X' glyph
    print_text_fmt_int(GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(54) + x_offset, HUD_TOP_Y - 32, "%d", gHudDisplay.coins);
}

/**
 * Renders the amount of stars collected.
 * Disables "X" glyph when Mario has 100 stars or more.
 */
void render_hud_stars(void) {
    s32 x_offset = 0;
    if(check_for_passive(PASSIVE_PORTRAIT_MODE)) {
        x_offset = 56.0f;
    }

    if (gHudFlash == HUD_FLASH_STARS && gGlobalTimer & 0x8) return;
    s8 showX = (gHudDisplay.stars < 100);
    print_text(GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(22) + x_offset, HUD_TOP_Y - 16, "^"); // 'Star' glyph
    if (showX) print_text(GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(38) + x_offset, HUD_TOP_Y - 16, "*"); // 'X' glyph
    print_text_fmt_int(GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(54) + x_offset, HUD_TOP_Y - 16, "%d", gHudDisplay.stars);
}

/**
 * Unused function that renders the amount of keys collected.
 * Leftover function from the beta version of the game.
 */
void render_hud_keys(void) {
    s16 i;

    for (i = 0; i < gHudDisplay.keys; i++) {
        print_text((i * 16) + 220, 142, "|"); // unused glyph - beta key
    }
}

/**
 * Renders the timer when Mario start sliding in PSS.
 */
void render_hud_timer(void) {
    Texture *(*hudLUT)[58] = segmented_to_virtual(&main_hud_lut);
    u16 timerValFrames = gHudDisplay.timer;
    u16 timerMins = timerValFrames / (30 * 60);
    u16 timerSecs = (timerValFrames - (timerMins * 1800)) / 30;
    u16 timerFracSecs = ((timerValFrames - (timerMins * 1800) - (timerSecs * 30)) & 0xFFFF) / 3;

    s32 x_offset = 0;
    if(check_for_passive(PASSIVE_PORTRAIT_MODE)) {
        x_offset = -70.0f;
    }

#if MULTILANG
    switch (eu_get_language()) {
        case LANGUAGE_ENGLISH: print_text(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(150), 185,  "TIME"); break;
        case LANGUAGE_FRENCH:  print_text(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(155), 185, "TEMPS"); break;
        case LANGUAGE_GERMAN:  print_text(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(150), 185,  "ZEIT"); break;
    }
#else
    print_text(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(150) + x_offset, 145, "TIME");
#endif

    print_text_fmt_int(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(91) + x_offset, 145, "%0d", timerMins);
    print_text_fmt_int(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(71) + x_offset, 145, "%02d", timerSecs);
    print_text_fmt_int(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(37) + x_offset, 145, "%d", timerFracSecs);

    gSPDisplayList(gDisplayListHead++, dl_hud_img_begin);
    render_hud_tex_lut(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(81) + x_offset, 72, (*hudLUT)[GLYPH_APOSTROPHE]);
    render_hud_tex_lut(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(46) + x_offset, 72, (*hudLUT)[GLYPH_DOUBLE_QUOTE]);
    gSPDisplayList(gDisplayListHead++, dl_hud_img_end);
}


void render_hud_pizza_timer(void) {
    Texture *(*hudLUT)[58] = segmented_to_virtual(&main_hud_lut);
    u16 timerValFrames = gPizzaTimer;
    u16 timerMins = timerValFrames / (30 * 60);
    u16 timerSecs = (timerValFrames - (timerMins * 1800)) / 30;
    u16 timerFracSecs = ((timerValFrames - (timerMins * 1800) - (timerSecs * 30)) & 0xFFFF) / 3;


    print_text(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(150 + 80), 4, "TIME");

    print_text_fmt_int(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(91 + 80), 4, "%0d", timerMins);
    print_text_fmt_int(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(71 + 80), 4, "%02d", timerSecs);
    print_text_fmt_int(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(37 + 80), 4, "%d", timerFracSecs);

    gSPDisplayList(gDisplayListHead++, dl_hud_img_begin);
    render_hud_tex_lut(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(81 + 80), 215, (*hudLUT)[GLYPH_APOSTROPHE]);
    render_hud_tex_lut(GFX_DIMENSIONS_RECT_FROM_RIGHT_EDGE(46 + 80), 215, (*hudLUT)[GLYPH_DOUBLE_QUOTE]);
    gSPDisplayList(gDisplayListHead++, dl_hud_img_end);
}

/**
 * Sets HUD status camera value depending of the actions
 * defined in update_camera_status.
 */
void set_hud_camera_status(s16 status) {
    sCameraHUD.status = status;
}

/**
 * Renders camera HUD glyphs using a table list, depending of
 * the camera status called, a defined glyph is rendered.
 */
void render_hud_camera_status(void) {
    Texture *(*cameraLUT)[6] = segmented_to_virtual(&main_hud_camera_lut);
    s32 x_offset = 0;
    if(check_for_passive(PASSIVE_PORTRAIT_MODE)) {
        x_offset = 56.0f;
    }

    s32 x = GFX_DIMENSIONS_RECT_FROM_LEFT_EDGE(HUD_CAMERA_X - 32) + x_offset;
    s32 y = 205;

    if (sCameraHUD.status == CAM_STATUS_NONE) {
        return;
    }

    gSPDisplayList(gDisplayListHead++, dl_hud_img_begin);
    render_hud_tex_lut(x, y, (*cameraLUT)[GLYPH_CAM_CAMERA]);

    switch (sCameraHUD.status & CAM_STATUS_MODE_GROUP) {
        case CAM_STATUS_MARIO:
            render_hud_tex_lut(x + 16, y, (*cameraLUT)[GLYPH_CAM_MARIO_HEAD]);
            break;
        case CAM_STATUS_LAKITU:
            render_hud_tex_lut(x + 16, y, (*cameraLUT)[GLYPH_CAM_LAKITU_HEAD]);
            break;
        case CAM_STATUS_FIXED:
            render_hud_tex_lut(x + 16, y, (*cameraLUT)[GLYPH_CAM_FIXED]);
            break;
    }

    switch (sCameraHUD.status & CAM_STATUS_C_MODE_GROUP) {
        case CAM_STATUS_C_DOWN:
            render_hud_small_tex_lut(x + 4, y + 16, (*cameraLUT)[GLYPH_CAM_ARROW_DOWN]);
            break;
        case CAM_STATUS_C_UP:
            render_hud_small_tex_lut(x + 4, y - 8, (*cameraLUT)[GLYPH_CAM_ARROW_UP]);
            break;
    }

    gSPDisplayList(gDisplayListHead++, dl_hud_img_end);
}


void render_vertical_black_bars(void) {
    if(!(gEmulator & EMU_CONSOLE)) {
        //rendering it as a model so it can go off the sides of the screen and account for widescreen viewport hack.
        gSPDisplayList(gDisplayListHead++, &vertical_black_bars_vertical_black_bars_mesh);
    }
    
}

Gfx *cardFaceImages[] = {
    card_static_load_card_face_0_tex,
    card_static_load_card_face_1_tex,
    card_static_load_card_face_2_tex,
    card_static_load_card_face_3_tex,
    card_static_load_card_face_4_tex,
    card_static_load_card_face_5_tex,
    card_static_load_card_face_6_tex,
    card_static_load_card_face_7_tex,
};

// used for timing the animation of a card being drawn
s8 card_deal_timer = 0;
u8 animate_draw = FALSE;
u8 current_hand_slot_animating = 0xFF; //if this is 0xFF, then no slot is currently animating
u8 activeCardsDrawn = 0; //when this reaches 4, then 
u8 remaining_deck_size = 0; //how many cards are left in the deck

//discard timers for each of the active cards
u8 slot_0_discard_timer = 0;
u8 slot_1_discard_timer = 0;
u8 slot_2_discard_timer = 0;
u8 slot_3_discard_timer = 0;

/*
Renders a single card on the hud
*/
void render_card(u8 id) {
    Mtx *mtx = alloc_display_list(sizeof(Mtx));
    Mtx *smtx = alloc_display_list(sizeof(Mtx));
    Mtx *rmtx = alloc_display_list(sizeof(Mtx));
    Mtx *r2mtx = alloc_display_list(sizeof(Mtx));

    f32 throw_out_modifier = 0;
    f32 button_press_scale_mod = 0;

    f32 x_offset = 0;
    if(check_for_passive(PASSIVE_PORTRAIT_MODE)) {
        x_offset = -70.0f;
    }

    gDPSetRenderMode(gDisplayListHead++,G_RM_TEX_EDGE, G_RM_TEX_EDGE2);

    if(current_hand_slot_animating == id) {
        throw_out_modifier = (CARD_DEAL_ANIM_LENGTH - card_deal_timer) * (CARD_DEAL_ANIM_LENGTH - card_deal_timer);
    }

    switch (id)
    {
    case 0:
        throw_out_modifier = slot_0_discard_timer * slot_0_discard_timer;
        if ((gMarioState->input & INPUT_B_PRESSED) || (PlayerHand[0].card_flags & FLAG_CARD_HELD && (gMarioState->input & INPUT_B_DOWN))) {
            button_press_scale_mod = 0.1;
        }
        break;
    case 1:
        throw_out_modifier = slot_1_discard_timer * slot_1_discard_timer;
        if ((gMarioState->input & INPUT_A_PRESSED) || (PlayerHand[1].card_flags & FLAG_CARD_HELD && (gMarioState->input & INPUT_A_DOWN))) {
            button_press_scale_mod = 0.1;
        }
        break;
    case 2:
        throw_out_modifier = slot_2_discard_timer * slot_2_discard_timer;
        if ((gMarioState->input & INPUT_Z_PRESSED) || (PlayerHand[2].card_flags & FLAG_CARD_HELD && (gMarioState->input & INPUT_Z_DOWN))) {
            button_press_scale_mod = 0.1;
        }
        break;
    case 3:
        throw_out_modifier = slot_3_discard_timer * slot_3_discard_timer;
        if ((gMarioState->input & INPUT_R_PRESSED) || (PlayerHand[3].card_flags & FLAG_CARD_HELD && (gMarioState->input & INPUT_R_DOWN))) {
            button_press_scale_mod = 0.1;
        }
        break;
    }

    //set the cards' position
    if(id<4) { 
        //  (0-3 are the active cards in the hand)

        guTranslate(mtx, (f32) x_offset + 200 + (30 * id), (f32) (absf(id-1.5))*-5 + 193 + throw_out_modifier + (-25.0f * button_press_scale_mod), 90);

        //working on the button_press_scale_mod do more
        if(throw_out_modifier != 0) {
            guScale(smtx, 0.8f, 0.8f, 0.8f); //adjust the cards' scale
        }
        else {
            guScale(smtx, 0.8f + button_press_scale_mod, 0.8f + button_press_scale_mod, 0.8f * button_press_scale_mod);
        }
        
        guRotate(rmtx, 180.0f, 0.0f, 1.0f, 0.0f); //flip the cards face-up
        guRotate(r2mtx, (1500 * (id-1.5f)) * 45.0f / ((f32) 0x2000), 0.0f, 0.0f, 1.0f); //fan out the cards in the hand
    }
    else if(id == 4) {
        // 4 is the current passive card in the hand
        guTranslate(mtx, (f32) x_offset + 250, (f32) 7 - throw_out_modifier, 90);
        guScale(smtx, 0.8f, 0.8f, 0.8f); //adjust the cards' scale
        guRotate(rmtx, 180.0f, 0.0f, 1.0f, 0.0f); //flip the cards face-up
        guRotate(r2mtx, 0, 0.0f, 0.0f, 1.0f); //leave roll alone
    }
    else if(id == 5) {
        // 5 is the card that was just drawn
        //smoothstep
        f32 lerp_fraction = 0.0f;
        if(card_deal_timer >= 25) {
            lerp_fraction = (f32)((CARD_DEAL_ANIM_LENGTH - card_deal_timer) / 5.0f);
            //time from 30 to 25
            //lerp from 0.8 to 1.6 scale
            //lerp from 0 to 180 yaw
            //lerp from deck position to show-off position
            //hold roll steady
            guTranslate(mtx, (f32) x_offset + smoothstep(287.0f, 280.0f, lerp_fraction), (f32) smoothstep(7.0f, 100.0f, lerp_fraction), 100);
            guScale(smtx, smoothstep(0.8f, 1.6f, lerp_fraction), smoothstep(0.8f, 1.6f, lerp_fraction), smoothstep(0.8f, 1.6f, lerp_fraction)); //adjust the cards' scale
            guRotate(rmtx, smoothstep(0.0f, 180.0f, lerp_fraction), 0.0f, 1.0f, 0.0f); //flip the cards face-up
            guRotate(r2mtx, 0, 0.0f, 0.0f, 1.0f); //leave roll alone
        } 
        else if (card_deal_timer >= 10) {
            //the holding steady from 25 to 10

            if(current_hand_slot_animating == 6) {
                //special cards only
                if(gGlobalTimer % 2 == 0 && card_deal_timer < 24) {
                    card_deal_timer++;
                }
            }

            guTranslate(mtx, (f32) x_offset + 280, (f32) 100, 100);
            guScale(smtx, 1.6f, 1.6f, 1.6f); //1.6 has pixels scaled at 1:1 size
            guRotate(rmtx, 180.0f, 0.0f, 1.0f, 0.0f); //flip the cards face-up
            guRotate(r2mtx, 0, 0.0f, 0.0f, 1.0f); //leave roll alone
        }
        else {
            lerp_fraction = (f32)((9 - card_deal_timer) / 9.0f);
            //time from 9 to 0
            //lerp from 1.6 scale to 0.8 scale
            //hold yaw steady
            //lerp from show-off position to new hand position
            //lerp from 0 to fanned out roll
            if(current_hand_slot_animating == SLOT_PASSIVE) {
                guTranslate(mtx, (f32) x_offset + smoothstep(280.0f, 250.0f, lerp_fraction), (f32) smoothstep(100.0f, 7.0f, lerp_fraction), 100);
                guRotate(r2mtx, 0.0f, 0.0f, 0.0f, 1.0f); //don't fan out the card
            }
            else if (current_hand_slot_animating < 4) {
                guTranslate(mtx, (f32) x_offset + smoothstep(280.0f, ((f32) 200 + (30 * current_hand_slot_animating)), lerp_fraction), (f32) smoothstep(100.0f, ((f32) (absf(id-1.5))*-5 + 193), lerp_fraction), 100);
                guRotate(r2mtx, smoothstep(0, (1500 * (current_hand_slot_animating-1.5f)) * 45.0f / ((f32) 0x2000), lerp_fraction), 0.0f, 0.0f, 1.0f); //fan out the card
            }
            else if (current_hand_slot_animating == 6) {
                //special cards being drawn
                guTranslate(mtx, (f32) x_offset + smoothstep(280.0f, 370.0f, lerp_fraction), 100.f, 100.f);
                guRotate(r2mtx, 0.0f, 0.0f, 0.0f, 1.0f); //don't fan out the card
            }

            guScale(smtx, smoothstep(1.6f, 0.8f, lerp_fraction), smoothstep(1.6f, 0.8f, lerp_fraction), smoothstep(1.6f, 0.8f, lerp_fraction)); //adjust the cards' scale
            guRotate(rmtx, 180.0f, 0.0f, 1.0f, 0.0f); //keep the card face-up
            
        }



    }
    else if(id == 6) {
        //card 6 represents the deck
        guTranslate(mtx, (f32) x_offset + 287, (f32) 7, 90); //35 pixels to the right of the passive
        guScale(smtx, 0.8f, 0.8f, 0.8f); //adjust the cards' scale
        guRotate(rmtx, 0.0f, 0.0f, 1.0f, 0.0f); //keep this card face-down
        guRotate(r2mtx, 0, 0.0f, 0.0f, 1.0f); //leave roll alone
    }
    else {
        guTranslate(mtx, (f32) x_offset + 200 + (30 * id), (f32) 150, 100);
        guScale(smtx, 1.6f, 1.6f, 1.6f); //1.6 has pixels scaled at 1:1 size
        guRotate(rmtx, 180.0f, 0.0f, 1.0f, 0.0f); //flip the cards face-up
        guRotate(r2mtx, 0, 0.0f, 0.0f, 1.0f); //leave roll alone
    }

    gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(mtx++),G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH); //translate
    gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(smtx++),G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH); //scale
    gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(rmtx++),G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH); //rotate 1
    gSPMatrix(gDisplayListHead++, VIRTUAL_TO_PHYSICAL(r2mtx++),G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH); //rotate 2

    

    // load the texture of the correct card face for the id being drawn
    switch (id)
    {
    case 0:
        gSPDisplayList(gDisplayListHead++, &card_static_load_card_face_0_tex);
        break;
    case 1:
        gSPDisplayList(gDisplayListHead++, &card_static_load_card_face_1_tex);
        break;
    case 2:
        gSPDisplayList(gDisplayListHead++, &card_static_load_card_face_2_tex);
        break;
    case 3:
        gSPDisplayList(gDisplayListHead++, &card_static_load_card_face_3_tex);
        break;
    case 4:
        gSPDisplayList(gDisplayListHead++, &card_static_load_card_face_4_tex);
        break;
    case 5:
        gSPDisplayList(gDisplayListHead++, &card_static_load_card_face_5_tex);
        break;
    case 6:
        gSPDisplayList(gDisplayListHead++, &card_static_load_card_face_6_tex);
        break;
    case 7:
        gSPDisplayList(gDisplayListHead++, &card_static_load_card_face_7_tex);
        break;
    }
    
    //render the card itself
    gSPDisplayList(gDisplayListHead++, &card_static_card_static_mesh_layer_4);
    gSPPopMatrix(gDisplayListHead++, G_MTX_MODELVIEW);

    //8 displaylist commands?
    //am I doing this right or do I need to like allocate space for it
}


void render_hud_cards(void) {
    //render the cards in the hand
    char textBytes[8];

    f32 x_offset = 0;
    if(check_for_passive(PASSIVE_PORTRAIT_MODE)) {
        x_offset = -70.0f;
    }

    print_text(x_offset + 200 - 6, 166, "B");
    print_text(x_offset + 230 - 6, 170, "A");
    print_text(x_offset + 260 - 6, 170, "Z");
    print_text(x_offset + 290 - 6, 166, "R");


    //print the deck remaining
    //offset it for 2 digit numbers
    if(remaining_deck_size > 9) {
        print_text_fmt_int(x_offset + 272+16 - 10, 2, "*%d", remaining_deck_size);
    }
    else {
        print_text_fmt_int(x_offset + 272+16, 2, "*%d", remaining_deck_size);
    }
    


    //render active cards in the hand only if they're not generated or in the process of discarding
    if((PlayerHand[0].card_flags & FLAG_CARD_GENERATED) || slot_0_discard_timer < CARD_DISCARD_ANIM_LENGTH) {
        render_card(0);
    }
    if((PlayerHand[1].card_flags & FLAG_CARD_GENERATED) || slot_1_discard_timer < CARD_DISCARD_ANIM_LENGTH) {
        render_card(1);
    }
    if((PlayerHand[2].card_flags & FLAG_CARD_GENERATED) || slot_2_discard_timer < CARD_DISCARD_ANIM_LENGTH) {
        render_card(2);
    }
    if((PlayerHand[3].card_flags & FLAG_CARD_GENERATED) || slot_3_discard_timer < CARD_DISCARD_ANIM_LENGTH) {
        render_card(3);
    }

    //passive card in the hand
    render_card(4);

    //the deck should be drawn so long as you have at least one card left to be drawn
    if(remaining_deck_size != 0) {
        render_card(6);
    }
    

    if(card_deal_timer > 0 && gCardDelay == 0) {
        //the drawn card, this one animates from the top of the deck, flips and shows itself, then swaps for a stationary card
        if (animate_draw && (current_hand_slot_animating != 0xFF)) {
            render_card(5); //just animate the discard, but not another draw if the deck is empty
        }

        if (!(gTimeStopState & TIME_STOP_ENABLED) && (sCurrPlayMode == PLAY_MODE_NORMAL)) {
            if(activeCardsDrawn < 4) {
                card_deal_timer -= 2; //draw cards double-time if level just started
            }
            else {
                card_deal_timer -= 1;
                activeCardsDrawn = 4;
            }

            if(!(PlayerHand[0].card_flags & FLAG_CARD_GENERATED)) {
                slot_0_discard_timer++;
            }
            if(!(PlayerHand[1].card_flags & FLAG_CARD_GENERATED)) {
                slot_1_discard_timer++;
            }
            if(!(PlayerHand[2].card_flags & FLAG_CARD_GENERATED)) {
                slot_2_discard_timer++;
            }
            if(!(PlayerHand[3].card_flags & FLAG_CARD_GENERATED)) {
                slot_3_discard_timer++;
            }
        }
        

        if(card_deal_timer == 0) {
            u8 *texture_location_in_ram;
            animate_draw = FALSE;
            switch (current_hand_slot_animating)
            {
            case 0:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_0_rgba16);
                dma_read(texture_location_in_ram, ((PlayerHand[0].enum_id)*(11520))+active_card_face_textures, ((PlayerHand[0].enum_id)*(11520))+active_card_face_textures+(11520));
                slot_0_discard_timer = 0;
                PlayerHand[0].card_flags |= FLAG_CARD_GENERATED;
                activeCardsDrawn++;
                play_sound(SOUND_MENU_CARD_1, gGlobalSoundSource); //placing the card in the slot
                break;
            case 1:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_1_rgba16);
                dma_read(texture_location_in_ram, ((PlayerHand[1].enum_id)*(11520))+active_card_face_textures, ((PlayerHand[1].enum_id)*(11520))+active_card_face_textures+(11520));
                slot_1_discard_timer = 0;
                PlayerHand[1].card_flags |= FLAG_CARD_GENERATED;
                activeCardsDrawn++;
                play_sound(SOUND_MENU_CARD_1, gGlobalSoundSource); //placing the card in the slot
                break;
            case 2:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_2_rgba16);
                dma_read(texture_location_in_ram, ((PlayerHand[2].enum_id)*(11520))+active_card_face_textures, ((PlayerHand[2].enum_id)*(11520))+active_card_face_textures+(11520));
                slot_2_discard_timer = 0;
                PlayerHand[2].card_flags |= FLAG_CARD_GENERATED;
                activeCardsDrawn++;
                play_sound(SOUND_MENU_CARD_1, gGlobalSoundSource); //placing the card in the slot
                break;
            case 3:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_3_rgba16);
                dma_read(texture_location_in_ram, ((PlayerHand[3].enum_id)*(11520))+active_card_face_textures, ((PlayerHand[3].enum_id)*(11520))+active_card_face_textures+(11520));
                slot_3_discard_timer = 0;
                PlayerHand[3].card_flags |= FLAG_CARD_GENERATED;
                activeCardsDrawn++;
                play_sound(SOUND_MENU_CARD_1, gGlobalSoundSource); //placing the card in the slot
                break;
            case 4:
                texture_location_in_ram = segmented_to_virtual(card_static_CardFace_4_rgba16);
                dma_read(texture_location_in_ram, ((PlayerHand[4].enum_id)*(11520))+passive_card_face_textures, ((PlayerHand[4].enum_id)*(11520))+passive_card_face_textures+(11520));
                play_sound(SOUND_MENU_CARD_1, gGlobalSoundSource); //placing the card in the slot
                break;
            case 6:
                //special card
                play_sound(SOUND_MENU_CARD_1, gGlobalSoundSource); //placing the card in the slot or kinda discarding it I guess
            default:
                break;
            }

            current_hand_slot_animating = 0xFF; //reset it back to the null state
            
        }
    }

    
    //print on top of the cards

    for (u8 i = 0; i < 4; i++) {
        if (PlayerHand[i].card_type == TYPE_ACTIVE) {
            u8 currentUses = PlayerHand[i].min_uses;  // Changed from max_uses
            u8 maxPossibleUses = Active_Cards[PlayerHand[i].enum_id].max_uses;
            
            if (maxPossibleUses == 1 || currentUses == maxPossibleUses) {
                print_set_envcolour(247, 198, 0, 255); // Gold
            } else {
                float ratio = (float)currentUses / maxPossibleUses;
                u8 redValue = (u8)(247 * (1.0f - ratio));
                u8 goldValue = (u8)(198 * ratio);
                print_set_envcolour(247, goldValue, 0, 255);
            }
            
            sprintf(textBytes, "%d", PlayerHand[i].min_uses);
            
            // Original x positions: 200, 230, 260, 290
            s16 xPositions[4] = {x_offset + 200, x_offset + 230, x_offset + 260, x_offset + 290};
            // Original y positions: 48, 44, 44, 48
            s16 yPositions[4] = {48, 44, 44, 48};
            
            print_small_text_light(xPositions[i] - 2, yPositions[i], textBytes, PRINT_TEXT_ALIGN_CENTRE, PRINT_ALL, FONT_OUTLINE);
        }
    }
}


/**
 * Render HUD strings using hudDisplayFlags with it's render functions,
 * excluding the cannon reticle which detects a camera preset for it.
 */
void render_hud(void) {
    s16 hudDisplayFlags = gHudDisplay.flags;

    if (hudDisplayFlags == HUD_DISPLAY_NONE) {
        sPowerMeterHUD.animation = POWER_METER_HIDDEN;
        sPowerMeterStoredHealth = 8;
        sPowerMeterVisibleTimer = 0;
    } else {

        create_dl_ortho_matrix();


        if (gCurrentArea != NULL && gCurrentArea->camera->mode == CAMERA_MODE_INSIDE_CANNON) {
            render_hud_cannon_reticle();
        }

#ifdef ENABLE_LIVES
        if (hudDisplayFlags & HUD_DISPLAY_FLAG_LIVES) {
            render_hud_mario_lives();
        }
#endif

        //render the cards on the hud

        
        if (hudDisplayFlags & HUD_DISPLAY_FLAG_CARDS) {
            render_hud_cards();
        }

        if (hudDisplayFlags & HUD_DISPLAY_FLAG_COIN_COUNT) {
            render_hud_coins();
        }

        if (hudDisplayFlags & HUD_DISPLAY_FLAG_STAR_COUNT) {
            render_hud_stars();
        }

        //only in case of certain passives
        if(gBorderWidth) {
            render_vertical_black_bars();
        }
        


#ifdef BREATH_METER
        if (hudDisplayFlags & HUD_DISPLAY_FLAG_BREATH_METER) render_hud_breath_meter();
#endif

        if (hudDisplayFlags & HUD_DISPLAY_FLAG_CAMERA_AND_POWER) {
            render_hud_power_meter();
#ifdef PUPPYCAM
            if (!gPuppyCam.enabled) {
#endif
            render_hud_camera_status();
#ifdef PUPPYCAM
            }
#endif
        }

        if (hudDisplayFlags & HUD_DISPLAY_FLAG_TIMER) {
            render_hud_timer();
        }

        if(gPizzaTimeActive && gCurrLevelNum != LEVEL_HUBWORLD) {
            render_hud_pizza_timer();
        }

#ifdef VANILLA_STYLE_CUSTOM_DEBUG
        if (gCustomDebugMode) {
            render_debug_mode();
        }
#endif
    }
}
