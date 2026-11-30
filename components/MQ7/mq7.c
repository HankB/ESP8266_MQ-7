#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/pwm.h"
#include "mq7.h"

static const char *TAG = "MQ7";

#define MQ7_CTRL_GPIO          4U
#define MQ7_PWM_CHANNEL        0U
#define MQ7_PWM_PERIOD_US      5000U      /* 1 kHz PWM period */
#define MQ7_PWM_DUTY_SOLID_US  5000U      /* 100% duty for solid-on phase */
#define MQ7_PWM_DUTY_LOW_US    1460U      /* 30% duty for 90s PWM phase (adjust as needed) */

#define MQ7_SOLID_PHASE_MS     (60U * 1000U)
#define MQ7_PWM_PHASE_MS       (90U * 1000U)

static void mq7_take_measurement(void)
{
    /* Placeholder: trigger ADC sampling right at the start of the 60s solid-on phase */
    ESP_LOGI(TAG, "Measurement hook at start of 60s solid-on phase");
}

static void mq7_cycle_task(void *pvParameters)
{
    (void)pvParameters;

    while (1) {
        /* Phase 1: Solid ON for 60 seconds */
        ESP_LOGI(TAG, "Phase: 60s solid ON");
        ESP_ERROR_CHECK(pwm_set_duty(MQ7_PWM_CHANNEL, MQ7_PWM_DUTY_SOLID_US));
        ESP_ERROR_CHECK(pwm_start());

        mq7_take_measurement();
        vTaskDelay(pdMS_TO_TICKS(MQ7_SOLID_PHASE_MS));

        /* Phase 2: PWM ON for 90 seconds */
        ESP_LOGI(TAG, "Phase: 90s PWM (duty=%u/%u us)",
                 MQ7_PWM_DUTY_LOW_US, MQ7_PWM_PERIOD_US);
        ESP_ERROR_CHECK(pwm_set_duty(MQ7_PWM_CHANNEL, MQ7_PWM_DUTY_LOW_US));
        ESP_ERROR_CHECK(pwm_start());

        vTaskDelay(pdMS_TO_TICKS(MQ7_PWM_PHASE_MS));
    }
}

esp_err_t proj_MQ7_init(void)
{
    const uint32_t pin_list[1] = { MQ7_CTRL_GPIO };
    uint32_t duties[1] = { MQ7_PWM_DUTY_SOLID_US };
    esp_err_t err;

    err = pwm_init(MQ7_PWM_PERIOD_US, duties, 1, pin_list);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "pwm_init failed: %s", esp_err_to_name(err));
        return err;
    }

    err = pwm_start();
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "pwm_start failed: %s", esp_err_to_name(err));
        return err;
    }

    BaseType_t created = xTaskCreate(
        mq7_cycle_task,
        "mq7_cycle_task",
        2048,
        NULL,
        5,
        NULL
    );

    if (created != pdPASS) {
        ESP_LOGE(TAG, "Failed to create mq7_cycle_task");
        return ESP_FAIL;
    }

    return ESP_OK;
}