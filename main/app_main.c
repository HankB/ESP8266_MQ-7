#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_log.h"
#include "driver/adc.h"

static const char *TAG = "adc_test";

/* Set to 1.0f for a bare 0-1V TOUT pin, or 3.3f if your board has a 0-3.3V divider */
#define ADC_FULL_SCALE_V 1.0f

static void adc_sample_task(void *pvParameters)
{
    uint16_t raw = 0;

    while (1) {
        if (adc_read(&raw) == ESP_OK) {
            float voltage = ((float)raw / 1023.0f) * ADC_FULL_SCALE_V;
            ESP_LOGI(TAG, "raw: %u | est_voltage: %.3f V", raw, voltage);
        } else {
            ESP_LOGE(TAG, "adc_read failed");
        }

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void app_main(void)
{
    adc_config_t adc_config = {
        .mode = ADC_READ_TOUT_MODE,
        .clk_div = 8, /* ADC clock = 80 MHz / clk_div (valid range: 8 to 32) */
    };

    ESP_ERROR_CHECK(adc_init(&adc_config));

    xTaskCreate(adc_sample_task, "adc_sample_task", 2048, NULL, 5, NULL);
}