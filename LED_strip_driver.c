#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "hardware/spi.h"
#include "FreeRTOSConfig.h"
#include "FreeRTOS.h"
#include "task.h"
#include "WiFiConfig.h"
#include "mqtt_client.h"

// SPI Defines
// We are going to use SPI 0, and allocate it to the following GPIO pins
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define SPI_PORT spi0
#define PIN_MISO 16
#define PIN_CS   17
#define PIN_SCK  18
#define PIN_MOSI 19
#define TASK_PRIORITY                ( tskIDLE_PRIORITY + 1UL )


void mainTask(__unused void *params){
    stdio_init_all();
    printf("WiFi initialization\n");
    if (cyw43_arch_init()) {
        printf("Wi-Fi init failed");
        vTaskDelete(NULL);
    }
    
    cyw43_arch_enable_sta_mode();
    
    int status = 1;
    //connect to the WiFi
    if(connectToWiFi(3)){
        printf("Connection to %s failed\n", WIFI_SSID);
        vTaskDelete(NULL);
    }
    printf("Connected to %s\n", WIFI_SSID);

    printIpAddress();

    /* Init MQTT Client*/
    initMQTT();

    bool diode_on = 1;
    vTaskDelay(pdMS_TO_TICKS(10000));

    while(true){
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, diode_on);
        diode_on = !diode_on;
        if(mqtt_client_is_connected(mqtt_client)){
            mqtt_publish(mqtt_client,"home/pico/hearthbeat","ping",4,0,0,NULL,NULL);
        }
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}


void vLaunch(void){
    TaskHandle_t task;
    xTaskCreate(mainTask,"MainTask", 4096, NULL, TASK_PRIORITY, &task);
#if NO_SYS && configUSE_CORE_AFFINITY && configNUMBER_OF_CORES > 1
    vTaskCoreAffinitySet(task, 1);
#endif
     vTaskStartScheduler();
}

int main()
{
    stdio_init_all();
    vLaunch();
    // SPI initialisation. This example will use SPI at 1MHz.
    /*
    spi_init(SPI_PORT, 1000*1000);
    gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(PIN_CS,   GPIO_FUNC_SIO);
    gpio_set_function(PIN_SCK,  GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
    */
    // Chip select is active-low, so we'll initialise it to a driven-high state
    /*
    gpio_set_dir(PIN_CS, GPIO_OUT);
    gpio_put(PIN_CS, 1);
    */
    // For more examples of SPI use see https://github.com/raspberrypi/pico-examples/tree/master/spi



    while (true) {
        //printf("Hello, world!\n");
        sleep_ms(1000);
    }
}
