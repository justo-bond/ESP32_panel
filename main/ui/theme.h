#pragma once

#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ── Theme colors (dark theme as on screenshots) ──────────────────── */
#define COLOR_BG_PRIMARY    lv_color_hex(0x2D2B45)   /* Dark purple-navy background */
#define COLOR_BG_SECONDARY  lv_color_hex(0x3D3B55)  /* Slightly lighter for cards */
#define COLOR_BG_TERTIARY   lv_color_hex(0x1E1C30)  /* Darkest for popup overlay */
#define COLOR_TEXT_PRIMARY  lv_color_hex(0xFFFFFF)  /* White */
#define COLOR_TEXT_SECONDARY lv_color_hex(0xAAAAAA) /* Light grey */
#define COLOR_ACCENT        lv_color_hex(0xF5A623)  /* Orange for active nav */
#define COLOR_TOGGLE_ON     lv_color_hex(0x4CAF50)  /* Green for ON state */
#define COLOR_TOGGLE_OFF    lv_color_hex(0x555555)  /* Grey for OFF state */
#define COLOR_SLIDER_TRACK  lv_color_hex(0x555577)  /* Slider track */
#define COLOR_SLIDER_KNOB   lv_color_hex(0xF5A623)  /* Orange slider knob */
#define COLOR_CARD_BORDER   lv_color_hex(0x4A4860)  /* Card border */
#define COLOR_POPUP_BG      lv_color_hex(0x2A283D)  /* Popup background */
#define COLOR_PRESET_BG     lv_color_hex(0x3D3B55)  /* Preset button bg */

/* ── Font sizes (lv_font_montserrat_12/14/16/20/24/28 defined in lv_conf) ─── */
#define FONT_SMALL      &lv_font_montserrat_12
#define FONT_NORMAL     &lv_font_montserrat_14
#define FONT_MEDIUM     &lv_font_montserrat_16
#define FONT_LARGE      &lv_font_montserrat_20
#define FONT_XL         &lv_font_montserrat_24

/* ── Dimensions ───────────────────────────────────────────────────── */
#define SCREEN_WIDTH    480
#define SCREEN_HEIGHT   480
#define NAV_BAR_HEIGHT  64
#define HEADER_HEIGHT   48
#define CARD_HEIGHT     80
#define CARD_MARGIN     8
#define POPUP_PADDING   20

/* ── Style helpers ────────────────────────────────────────────────── */
static inline void theme_apply_card_bg(lv_obj_t *obj) {
    lv_obj_set_style_bg_color(obj, COLOR_BG_SECONDARY, 0);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(obj, 8, 0);
    lv_obj_set_style_border_width(obj, 1, 0);
    lv_obj_set_style_border_color(obj, COLOR_CARD_BORDER, 0);
    lv_obj_set_style_pad_all(obj, 12, 0);
}

static inline void theme_apply_text_primary(lv_obj_t *lbl) {
    lv_obj_set_style_text_color(lbl, COLOR_TEXT_PRIMARY, 0);
    lv_obj_set_style_text_font(lbl, FONT_MEDIUM, 0);
}

static inline void theme_apply_text_secondary(lv_obj_t *lbl) {
    lv_obj_set_style_text_color(lbl, COLOR_TEXT_SECONDARY, 0);
    lv_obj_set_style_text_font(lbl, FONT_SMALL, 0);
}

static inline void theme_apply_accent(lv_obj_t *obj) {
    lv_obj_set_style_bg_color(obj, COLOR_ACCENT, 0);
    lv_obj_set_style_text_color(obj, lv_color_black(), 0);
}

static inline void theme_apply_toggle_on(lv_obj_t *sw) {
    lv_obj_set_style_bg_color(sw, COLOR_TOGGLE_ON, LV_PART_KNOB);
    lv_obj_set_style_bg_color(sw, COLOR_TOGGLE_ON, LV_PART_INDICATOR);
}

static inline void theme_apply_toggle_off(lv_obj_t *sw) {
    lv_obj_set_style_bg_color(sw, COLOR_TOGGLE_OFF, LV_PART_KNOB);
    lv_obj_set_style_bg_color(sw, COLOR_TOGGLE_OFF, LV_PART_INDICATOR);
}

static inline void theme_apply_slider(lv_obj_t *slider) {
    lv_obj_set_style_bg_color(slider, COLOR_SLIDER_TRACK, LV_PART_MAIN);
    lv_obj_set_style_bg_color(slider, COLOR_ACCENT, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(slider, COLOR_SLIDER_KNOB, LV_PART_KNOB);
    lv_obj_set_style_radius(slider, 6, LV_PART_KNOB);
}

static inline lv_color_t theme_color_from_hue(uint16_t hue) {
    return lv_color_hsv_to_rgb(hue, 100, 100);
}

#ifdef __cplusplus
}
#endif
