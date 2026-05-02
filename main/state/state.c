#include "state.h"
#include <stdio.h>
#include <string.h>
#include "mqtt_manager.h"

ui_state_t g_ui_state = {0};

void state_init(void)
{
    memset(&g_ui_state, 0, sizeof(g_ui_state));
}

void state_update_from_mqtt(device_t *dev, const char *topic_suffix, const char *payload)
{
    if (!dev || !topic_suffix || !payload) return;
    
    int val;
    if (strcmp(topic_suffix, "power") == 0) {
        dev->state.power = (strcmp(payload, "1") == 0 || 
                           strcasecmp(payload, "true") == 0 ||
                           strcasecmp(payload, "on") == 0);
    } 
    else if (strcmp(topic_suffix, "brightness") == 0) {
        val = atoi(payload);
        if (val >= 0 && val <= 255) dev->state.brightness = (uint8_t)val;
    }
    else if (strcmp(topic_suffix, "color") == 0) {
        /* hex color 0xRRGGBB or #RRGGBB */
        uint32_t color = 0;
        if (payload[0] == '#') sscanf(payload + 1, "%x", &color);
        else sscanf(payload, "%x", &color);
        dev->state.color = color;
    }
    else if (strcmp(topic_suffix, "current") == 0) {
        /* temperature x10, e.g. "235" = 23.5 */
        dev->state.current_temp = atoi(payload);
    }
    else if (strcmp(topic_suffix, "setpoint") == 0) {
        dev->state.setpoint = atoi(payload);
    }
}

void state_mqtt_topic(device_t *dev, const char *suffix, char *out, size_t out_len)
{
    if (!dev || !suffix || !out || out_len == 0) return;
    snprintf(out, out_len, "%s/%s", dev->mqtt_base, suffix);
}

void state_publish_device(device_t *dev)
{
    if (!dev) return;
    
    char topic[64];
    char payload[32];
    
    /* Publish power */
    state_mqtt_topic(dev, "power", topic, sizeof(topic));
    mqtt_publish(topic, dev->state.power ? "1" : "0");
    
    /* Publish type-specific values */
    switch (dev->type) {
        case DEV_TYPE_BRIGHTNESS:
        case DEV_TYPE_RGB:
            state_mqtt_topic(dev, "brightness", topic, sizeof(topic));
            snprintf(payload, sizeof(payload), "%d", dev->state.brightness);
            mqtt_publish(topic, payload);
            break;
        default:
            break;
    }
    
    if (dev->type == DEV_TYPE_RGB) {
        state_mqtt_topic(dev, "color", topic, sizeof(topic));
        snprintf(payload, sizeof(payload), "0x%06X", (unsigned int)dev->state.color);
        mqtt_publish(topic, payload);
    }
    
    if (dev->type == DEV_TYPE_TEMPERATURE) {
        state_mqtt_topic(dev, "setpoint", topic, sizeof(topic));
        snprintf(payload, sizeof(payload), "%d", dev->state.setpoint);
        mqtt_publish(topic, payload);
    }
}
