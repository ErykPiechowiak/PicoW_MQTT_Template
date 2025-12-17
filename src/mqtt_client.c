#include "mqtt_client.h"
#include <stdio.h>
#include <stdint.h>
#include "pico/cyw43_arch.h"
#include "lwip/ip4_addr.h"
#include "WiFiConfig.h"
#include "lwip/apps/mqtt.h"
#include "pico/stdlib.h"

mqtt_client_t *mqtt_client;
ip_addr_t broker_ip;
MQTT_CLIENT_STATUS initMQTT(){
    mqtt_client = mqtt_client_new(); 
    mqtt_set_inpub_callback(mqtt_client,mqtt_incoming_publish_cb,mqtt_incoming_data_cb,NULL); //setup callbacks 
    ipaddr_aton(MQTT_BROKER_ADDRESS,&broker_ip); //set broker ip address
    
    struct mqtt_connect_client_info_t ci = {
        .client_id = MQTT_CLIENT_ID,
        .keep_alive = 60
    };

    mqtt_client_connect(mqtt_client,&broker_ip,MQTT_BROKER_PORT,mqtt_connection_cb,NULL,&ci);
    return MQTT_OK;
}


/* Connection callback */
void mqtt_connection_cb(mqtt_client_t *client, void *arg, mqtt_connection_status_t status){
    if(status == MQTT_CONNECT_ACCEPTED){
        printf("Connected to MQTT server\n");
        mqtt_subscribe(client, "home/pico/cmd",1,NULL,NULL);
        mqtt_publish(client, "home/pico/status", "online", 6,1,1,NULL,NULL);
    }
    else{
        printf("Connection to MQTT Server failed: %d\n",status);
    }
}

/* Topic callback*/
void mqtt_incoming_publish_cb(void *arg, const char *topic, uint32_t len){
    printf("Incoming topic: %s\n",topic);
}

/* Incoming data callback*/
void mqtt_incoming_data_cb(void *arg, const uint8_t *data, uint16_t len, uint8_t flags){
    printf("Data: %.*s\n",len,data);
}



/* Prints ip address */
void printIpAddress(){
    const ip4_addr_t *ip4 = netif_ip4_addr(&cyw43_state.netif[0]);
    printf("IP address: %d.%d.%d.%d\n",
       ip4_addr1(ip4),
       ip4_addr2(ip4),
       ip4_addr3(ip4),
       ip4_addr4(ip4));
}


int connectToWiFi(int retries){
    int i = 1;
    int status = 1;
    while(i<=retries){
        printf("Connecting to %s. Try nr %d\n",WIFI_SSID,i);
        status = cyw43_arch_wifi_connect_timeout_ms(WIFI_SSID,WIFI_PWD,CYW43_AUTH_WPA2_AES_PSK,20000);
        if(!status)
            break;
        i++;
    }
    return status;
}


void getIpAddress(uint8_t *ip_str){
    memcpy(ip_str,netif_ip4_addr(&cyw43_state.netif[0]),4);
}