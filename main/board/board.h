#pragma once

#include "esp_lcd_panel_ops.h"
#include "esp_lcd_touch.h"
#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ── Display resolution ─────────────────────────────────────────── */
#define BOARD_LCD_H_RES     480
#define BOARD_LCD_V_RES     480

/* ── RGB interface timings (verify against datasheet) ───────────── */
#define BOARD_LCD_PCLK_HZ   (16 * 1000 * 1000)   /* 16 MHz pixel clock */
#define BOARD_LCD_HSYNC_BACK_PORCH   10
#define BOARD_LCD_HSYNC_FRONT_PORCH  20
#define BOARD_LCD_HSYNC_PULSE_WIDTH  10
#define BOARD_LCD_VSYNC_BACK_PORCH   10
#define BOARD_LCD_VSYNC_FRONT_PORCH  10
#define BOARD_LCD_VSYNC_PULSE_WIDTH  10

/* ── Pin assignments — !! VERIFY AGAINST SCHEMATIC !! ──────────── */

/* LCD RGB data bus (R[4:0] G[5:0] B[4:0]) */
#define BOARD_LCD_R0     GPIO_NUM_45
#define BOARD_LCD_R1     GPIO_NUM_48
#define BOARD_LCD_R2     GPIO_NUM_47
#define BOARD_LCD_R3     GPIO_NUM_21
#define BOARD_LCD_R4     GPIO_NUM_14

#define BOARD_LCD_G0     GPIO_NUM_5
#define BOARD_LCD_G1     GPIO_NUM_6
#define BOARD_LCD_G2     GPIO_NUM_7
#define BOARD_LCD_G3     GPIO_NUM_15
#define BOARD_LCD_G4     GPIO_NUM_16
#define BOARD_LCD_G5     GPIO_NUM_4

#define BOARD_LCD_B0     GPIO_NUM_8
#define BOARD_LCD_B1     GPIO_NUM_3
#define BOARD_LCD_B2     GPIO_NUM_46
#define BOARD_LCD_B3     GPIO_NUM_9
#define BOARD_LCD_B4     GPIO_NUM_1

/* LCD control signals */
#define BOARD_LCD_PCLK   GPIO_NUM_42
#define BOARD_LCD_VSYNC  GPIO_NUM_41
#define BOARD_LCD_HSYNC  GPIO_NUM_39
#define BOARD_LCD_DE     GPIO_NUM_40
#define BOARD_LCD_DISP   GPIO_NUM_NC   /* -1 if not used */

/* Touch GT911 (I2C) */
#define BOARD_TOUCH_SCL  GPIO_NUM_20
#define BOARD_TOUCH_SDA  GPIO_NUM_19
#define BOARD_TOUCH_RST  GPIO_NUM_38
#define BOARD_TOUCH_INT  GPIO_NUM_18
#define BOARD_TOUCH_I2C_ADDR 0x5D      /* GT911: 0x14 or 0x5D */

/* ── LVGL task ───────────────────────────────────────────────────── */
#define BOARD_LVGL_TICK_MS  5          /* LVGL tick period ms */
#define BOARD_LVGL_TASK_STACK   (8 * 1024)
#define BOARD_LVGL_TASK_PRIO    5

/* ── API ─────────────────────────────────────────────────────────── */

/**
 * Initialise display (RGB panel), touch (GT911), LVGL and register
 * flush / read_cb.  Must be called once before any lv_ calls.
 */
void board_init(void);

/** Lock/unlock LVGL mutex (use from non-LVGL tasks) */
void lvgl_acquire(void);
void lvgl_release(void);

#ifdef __cplusplus
}
#endif
