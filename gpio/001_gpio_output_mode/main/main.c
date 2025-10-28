#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/gpio.h"

/* Define GPIO2 pin for LED */
#define LED_PIN GPIO_NUM_2

static const char *TAG = "GPIO_OUT";



/* app_main() is not main() like in a desktop C program — it’s a task function running under the FreeRTOS scheduler. */
void app_main(void)
{

    /* Configure GPIO2 as output */
    /* Configuring GPIO parameters using HAL provided by ESP-IDF */
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << LED_PIN),
        .mode         = GPIO_MODE_OUTPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE
    };

    esp_err_t ret = gpio_config(&io_conf);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "GPIO config failed: %s", esp_err_to_name(ret));
        return;
    }


    /* Print hello world once, then blink */
    ESP_LOGI(TAG, "Hello World! ESP32-C61 demo starting...\n");

    /* Infinit loop inside FreeRTOS main task */
    while (1) {
        // Toggle the LED
        ret = gpio_set_level(LED_PIN, 1);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "GPIO set level failed: %s", esp_err_to_name(ret));
            return;
        }

        int level = gpio_get_level(GPIO_NUM_2);
        ESP_LOGI(TAG, "GPIO2 level: %d", level);

        ESP_LOGI(TAG, "LED ON");
        vTaskDelay(pdMS_TO_TICKS(500)); /* delay 500 ms (scheduler tick delay) */

        ret = gpio_set_level(LED_PIN, 0);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "GPIO set level failed: %s", esp_err_to_name(ret));
            return;
        }

        level = gpio_get_level(GPIO_NUM_2);
        ESP_LOGI(TAG, "GPIO2 level: %d", level);
        
        ESP_LOGI(TAG, "LED OFF");
        vTaskDelay(pdMS_TO_TICKS(500));
    }


}