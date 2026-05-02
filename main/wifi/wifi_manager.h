#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ── Configuration (override via Kconfig or menuconfig) ────────── */
#ifndef WIFI_SSID
#define WIFI_SSID           "YOUR_SSID"
#endif
#ifndef WIFI_PASSWORD
#define WIFI_PASSWORD       "YOUR_PASSWORD"
#endif

#define WIFI_MAX_RETRY      5

/* ── States ──────────────────────────────────────────────────────── */
typedef enum {
    WIFI_STATE_DISCONNECTED = 0,
    WIFI_STATE_CONNECTING,
    WIFI_STATE_CONNECTED,
    WIFI_STATE_FAILED,
} wifi_state_t;

/* ── API ─────────────────────────────────────────────────────────── */

/** Initialise WiFi in STA mode, start connection.
 *  Non-blocking, connection happens in background.
 */
void wifi_init(void);

/** Get current WiFi connection state */
wifi_state_t wifi_get_state(void);

/** Wait for connection (blocking, with timeout). Returns true if connected */
bool wifi_wait_connected(uint32_t timeout_ms);

/** Set callback for state changes */
void wifi_set_state_callback(void (*cb)(wifi_state_t state));

#ifdef __cplusplus
}
#endif
