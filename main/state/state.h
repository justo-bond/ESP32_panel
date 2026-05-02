#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ── Device types ──────────────────────────────────────────────── */
typedef enum {
    DEV_TYPE_TOGGLE_ONLY,      /* on/off, no popup */
    DEV_TYPE_BRIGHTNESS,       /* brightness slider + on/off */
    DEV_TYPE_RGB,              /* hue + brightness + on/off */
    DEV_TYPE_TEMPERATURE,      /* setpoint + current + on/off */
    DEV_TYPE_READONLY,         /* icons only, no control */
} device_type_t;

/* ── Device state (actual, from MQTT) ──────────────────────────── */
typedef struct {
    bool     power;            /* on/off state */
    uint8_t  brightness;       /* 0-255 */
    uint32_t color;            /* 0x00RRGGBB, hue derived for UI */
    int16_t  current_temp;     /* current temperature x10 (e.g. 235 = 23.5°C) */
    int16_t  setpoint;         /* target temperature x10 */
} device_state_t;

/* ── Device descriptor ─────────────────────────────────────────── */
typedef struct {
    const char *id;            /* unique device ID, used for MQTT topic */
    const char *name;          /* display name (RU) */
    const char *icon;            /* LVGL symbol or custom icon name */
    device_type_t type;
    device_state_t state;
    /* MQTT topic base, e.g. "living/ceiling" -> publish to "living/ceiling/brightness" */
    const char *mqtt_base;
} device_t;

/* ── Popup draft state (temporary, while popup open) ────────────── */
typedef struct {
    bool     power;
    uint8_t  brightness;
    uint32_t color;
    int16_t  setpoint;
} popup_draft_t;

/* ── Global UI state ───────────────────────────────────────────── */
typedef struct {
    /* Room temperatures/humidity for header (updated from MQTT) */
    int16_t  room_temp;        /* x10, e.g. 245 = 24.5°C */
    int16_t  room_humidity;    /* x10, e.g. 455 = 45.5% */
    
    /* Currently open popup device (NULL if none) */
    device_t *popup_device;
    popup_draft_t popup_draft;
    
    /* LVGL screen objects for updates from MQTT */
    void *screen_living;       /* lv_obj_t* cast in UI code */
    void *screen_spa;
    void *screen_wc;
    void *screen_common;
} ui_state_t;

extern ui_state_t g_ui_state;

/* ── API ─────────────────────────────────────────────────────────── */

/** Initialise global UI state */
void state_init(void);

/** Update device state from incoming MQTT message.
 *  Called by mqtt_manager when message arrives.
 *  topic_suffix: e.g. "brightness", "color", "power", "current", "setpoint"
 */
void state_update_from_mqtt(device_t *dev, const char *topic_suffix, const char *payload);

/** Build MQTT topic for device property */
void state_mqtt_topic(device_t *dev, const char *suffix, char *out, size_t out_len);

/** Publish device state to MQTT (called on popup close) */
void state_publish_device(device_t *dev);

/** Get current device state pointer for UI read */
static inline device_state_t* state_get_device_state(device_t *dev) { return &dev->state; }

#ifdef __cplusplus
}
#endif
