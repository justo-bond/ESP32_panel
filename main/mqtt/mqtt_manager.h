#pragma once

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ── Configuration ─────────────────────────────────────────────── */
#ifndef MQTT_BROKER_URL
#define MQTT_BROKER_URL     "mqtt://192.168.1.100"   /* Default, override via menuconfig/Kconfig */
#endif

#define MQTT_QOS            1
#define MQTT_KEEPALIVE      60

/* ── Connection state ────────────────────────────────────────────── */
typedef enum {
    MQTT_STATE_DISCONNECTED = 0,
    MQTT_STATE_CONNECTING,
    MQTT_STATE_CONNECTED,
} mqtt_state_t;

/* ── Callbacks ───────────────────────────────────────────────────── */
typedef void (*mqtt_message_cb_t)(const char *topic, const char *payload, size_t payload_len);

/* ── API ─────────────────────────────────────────────────────────── */

/** Initialise MQTT client, connect to broker.
 *  Does NOT block — connection happens in background task.
 */
void mqtt_init(void);

/** Publish message to topic (fire-and-forget, QoS 1) */
bool mqtt_publish(const char *topic, const char *payload);

/** Subscribe to topic pattern (with wildcards) */
bool mqtt_subscribe(const char *topic_pattern);

/** Get current connection state */
mqtt_state_t mqtt_get_state(void);

/** Set callback for incoming messages (call before mqtt_init) */
void mqtt_set_message_callback(mqtt_message_cb_t cb);

/** Set callback for connection state changes */
void mqtt_set_state_callback(void (*cb)(mqtt_state_t state));

#ifdef __cplusplus
}
#endif
