#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_log.h"
#include "driver/adc.h"

static const char *TAG = "adc_test";

/*  Example linear calibration from multimeter measurements:
    Calibrated from 18 counts at 0 mV and ~730.7 counts at 2000 mV */
    #define RAW_ZERO_OFFSET   18.0f
    #define MV_PER_COUNT      2.806f
    
static void adc_sample_task(void *pvParameters)
{
    uint16_t raw = 0;

    while (1) {
        if (adc_read(&raw) == ESP_OK) {
            int mv = (int)(((float)raw - RAW_ZERO_OFFSET) * MV_PER_COUNT);
            ESP_LOGI(TAG, "raw: %u | est: %d mV", raw, mv);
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