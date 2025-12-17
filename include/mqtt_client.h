#ifndef MQTT_H
#define MQTT_H

#include <stdio.h>
#include <stdint.h>
#include "lwip/apps/mqtt.h"
#include "pico/stdlib.h"
#include "lwip/apps/mqtt_priv.h"
#include "lwip/dns.h"
#include "lwip/altcp_tls.h"


/* DEFINES */
#define MQTT_BROKER_ADDRESS "192.168.1.15"
#define MQTT_BROKER_PORT 1883
#define MQTT_CLIENT_ID "picow"
#define MQTT_TOPIC_LEN 100
#define MQTT_KEEP_ALIVE_S 60
#define MQTT_USERNAME "test"
#define MQTT_PWD "root"
#define MQTT_WILL_TOPIC "/online"
#define MQTT_WILL_MSG "picow offline"
#define MQTT_WILL_QOS 1


extern mqtt_client_t *mqtt_client;
extern ip_addr_t broker_ip;


typedef enum {
    MQTT_OK,
    MQTT_ERROR
} MQTT_CLIENT_STATUS;

/* MQTT Functions*/
MQTT_CLIENT_STATUS initMQTT();
void mqtt_incoming_publish_cb(void *arg, const char *topic, uint32_t len);
void mqtt_incoming_data_cb(void *arg, const uint8_t *data, uint16_t len, uint8_t flags);
void mqtt_connection_cb(mqtt_client_t *client, void *arg, mqtt_connection_status_t status);

/* WiFi Functions*/
void printIpAddress();
void getIpAddress(uint8_t *ip_str);
int connectToWiFi(int retries);


#endif /* MQTT_H */