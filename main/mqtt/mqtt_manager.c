#include "mqtt_manager.h"
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "esp_log.h"
#include "esp_event.h"
#include "mqtt_client.h"
#include "wifi_manager.h"

static const char *TAG = "mqtt";

static esp_mqtt_client_handle_t s_client = NULL;
static mqtt_state_t s_state = MQTT_STATE_DISCONNECTED;
static mqtt_message_cb_t s_msg_cb = NULL;

static void mqtt_event_handler(void *handler_args, esp_event_base_t base, 
                               int32_t event_id, void *event_data)
{
    esp_mqtt_event_handle_t event = event_data;
    
    switch ((esp_mqtt_event_id_t)event_id) {
        case MQTT_EVENT_CONNECTED:
            ESP_LOGI(TAG, "Connected to broker");
            s_state = MQTT_STATE_CONNECTED;
            /* Subscribe to all device topics */
            mqtt_subscribe("+/+/+");
            break;
            
        case MQTT_EVENT_DISCONNECTED:
            ESP_LOGW(TAG, "Disconnected from broker");
            s_state = MQTT_STATE_DISCONNECTED;
            break;
            
        case MQTT_EVENT_SUBSCRIBED:
            ESP_LOGI(TAG, "Subscribed, msg_id=%d", event->msg_id);
            break;
            
        case MQTT_EVENT_DATA: {
            char topic[128] = {0};
            char payload[256] = {0};
            
            if (event->topic_len < sizeof(topic) && event->data_len < sizeof(payload)) {
                memcpy(topic, event->topic, event->topic_len);
                topic[event->topic_len] = '\0';
                memcpy(payload, event->data, event->data_len);
                payload[event->data_len] = '\0';
                
                if (s_msg_cb) {
                    s_msg_cb(topic, payload, event->data_len);
                }
            }
            break;
        }
        
        case MQTT_EVENT_ERROR:
            ESP_LOGE(TAG, "MQTT error, type=%d", event->error_handle->error_type);
            break;
            
        default:
            break;
    }
}

void mqtt_init(void)
{
    if (s_client) return;
    
    s_state = MQTT_STATE_CONNECTING;
    
    esp_mqtt_client_config_t cfg = {
        .broker.address.uri = MQTT_BROKER_URL,
        .credentials.client_id = "esp32_panel_01",
        .session.keepalive = MQTT_KEEPALIVE,
    };
    
    s_client = esp_mqtt_client_init(&cfg);
    esp_mqtt_client_register_event(s_client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    esp_mqtt_client_start(s_client);
}

bool mqtt_publish(const char *topic, const char *payload)
{
    if (!s_client || s_state != MQTT_STATE_CONNECTED) return false;
    
    int msg_id = esp_mqtt_client_publish(s_client, topic, payload, 
                                         strlen(payload), MQTT_QOS, 0);
    return (msg_id >= 0);
}

bool mqtt_subscribe(const char *topic_pattern)
{
    if (!s_client || s_state != MQTT_STATE_CONNECTED) return false;
    
    int msg_id = esp_mqtt_client_subscribe(s_client, topic_pattern, MQTT_QOS);
    return (msg_id >= 0);
}

mqtt_state_t mqtt_get_state(void)
{
    return s_state;
}

void mqtt_set_message_callback(mqtt_message_cb_t cb)
{
    s_msg_cb = cb;
}
