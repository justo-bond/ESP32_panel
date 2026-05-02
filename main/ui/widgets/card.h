#pragma once

#include "lvgl.h"
#include "state.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ── Card types match device_type_t ─────────────────────────────── */
typedef enum {
    CARD_TYPE_TOGGLE = DEV_TYPE_TOGGLE_ONLY,
    CARD_TYPE_BRIGHTNESS = DEV_TYPE_BRIGHTNESS,
    CARD_TYPE_RGB = DEV_TYPE_RGB,
    CARD_TYPE_TEMPERATURE = DEV_TYPE_TEMPERATURE,
    CARD_TYPE_READONLY = DEV_TYPE_READONLY,
} card_type_t;

/* ── Card user data ─────────────────────────────────────────────────
 * Stored in lv_obj_get_user_data(card) via custom property.
 * Use lv_obj_set_user_data / lv_obj_get_user_data.
 */

typedef struct {
    device_t *dev;
    lv_obj_t *label_name;
    lv_obj_t *label_value;  /* Shows temperature / brightness */
    lv_obj_t *switch_obj;   /* Toggle switch */
    lv_obj_t *icon;         /* Central icon */
    lv_obj_t *indicators;   /* For ventilation: row of icons */
} card_widgets_t;

/* ── API ─────────────────────────────────────────────────────────── */

/** Create a device card for screen.
 *  dev: pointer to device descriptor (stored in card user_data).
 *  parent: parent LVGL object.
 *  Returns: card object.
 */
lv_obj_t* card_create(lv_obj_t *parent, device_t *dev);

/** Update card visuals from current device state.
 *  Call when MQTT state arrives or user toggles.
 */
void card_update(lv_obj_t *card);

/** Get device pointer from card */
static inline device_t* card_get_device(lv_obj_t *card) {
    return (device_t*)lv_obj_get_user_data(card);
}

#ifdef __cplusplus
}
#endif
