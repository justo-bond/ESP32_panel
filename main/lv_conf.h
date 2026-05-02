#if 1  /* Set to "1" to enable content */

#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

/* Color depth: 1 (1 byte/px), 8 (RGB332), 16 (RGB565), 32 (ARGB8888) */
#define LV_COLOR_DEPTH 16

/* Swap bytes of 16-bit RGB pixels (needed for some displays) */
#define LV_COLOR_16_SWAP 0

/* 1: Enable screen transparency */
#define LV_COLOR_SCREEN_TRANSP 0

/* Pixels on horizontal/vertical */
#define LV_HOR_RES_MAX  480
#define LV_VER_RES_MAX  480

/* ---- Memory ---- */
/* Size of LVGL's internal memory pool — use PSRAM */
#define LV_MEM_CUSTOM 0
#define LV_MEM_SIZE   (512U * 1024U)   /* 512 KB from PSRAM via spiram_malloc */
#define LV_MEM_ATTR   __attribute__((section(".ext_ram.bss")))

/* ---- Rendering ---- */
/* Partial rendering buffer size (height in lines) */
#define LV_DISP_DEF_REFR_PERIOD 16     /* ms */

/* ---- Features ---- */
#define LV_USE_LOG 1
#define LV_LOG_LEVEL LV_LOG_LEVEL_WARN
#define LV_LOG_PRINTF 1

/* ---- Fonts ---- */
#define LV_FONT_MONTSERRAT_12 1
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_16 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_24 1
#define LV_FONT_MONTSERRAT_28 1
#define LV_FONT_DEFAULT &lv_font_montserrat_16

/* ---- Widgets ---- */
#define LV_USE_ARC        1
#define LV_USE_BAR        1
#define LV_USE_BTN        1
#define LV_USE_BTNMATRIX  0
#define LV_USE_CANVAS     0
#define LV_USE_CHECKBOX   0
#define LV_USE_DROPDOWN   0
#define LV_USE_IMG        1
#define LV_USE_LABEL      1
#define LV_USE_LINE       1
#define LV_USE_ROLLER     0
#define LV_USE_SLIDER     1
#define LV_USE_SWITCH     1
#define LV_USE_TEXTAREA   0
#define LV_USE_TABLE      0
#define LV_USE_TABVIEW    0
#define LV_USE_TILEVIEW   1
#define LV_USE_MSGBOX     0
#define LV_USE_SPINBOX    1
#define LV_USE_SPINNER    0

/* ---- Themes ---- */
#define LV_USE_THEME_DEFAULT 1
#define LV_THEME_DEFAULT_DARK 1

/* ---- Animation ---- */
#define LV_USE_ANIMATION 1

/* ---- Misc ---- */
#define LV_SPRINTF_CUSTOM 0
#define LV_USE_USER_DATA  1
#define LV_USE_PERF_MONITOR 0

#endif /* LV_CONF_H */
#endif /* Enable content */
