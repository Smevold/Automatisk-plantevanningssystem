#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"

#define TAG "MOISTURE"
#define MOISTURE_ADC_CHANNEL ADC_CHANNEL_0  // GPIO0 on ESP32-C6
#define DRY_VALUE   2800  // Raw ADC value in dry air – calibrate this
#define WET_VALUE    800  // Raw ADC value in water – calibrate this

void app_main(void)
{
    // 1. Create an ADC unit handle
    adc_oneshot_unit_handle_t adc_handle;
    adc_oneshot_unit_init_cfg_t init_cfg = {
        .unit_id = ADC_UNIT_1,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_cfg, &adc_handle));

    // 2. Configure the ADC channel
    adc_oneshot_chan_cfg_t chan_cfg = {
        .atten = ADC_ATTEN_DB_12,   // 0–3.3V input range
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc_handle, MOISTURE_ADC_CHANNEL, &chan_cfg));

    while (1) {
        int raw = 0;
        ESP_ERROR_CHECK(adc_oneshot_read(adc_handle, MOISTURE_ADC_CHANNEL, &raw));

        // Map raw value to 0–100% (wetter = lower raw value on resistive sensors)
        int moisture_pct = (DRY_VALUE - raw) * 100 / (DRY_VALUE - WET_VALUE);
        if (moisture_pct < 0)   moisture_pct = 0;
        if (moisture_pct > 100) moisture_pct = 100;

        ESP_LOGI(TAG, "Raw ADC: %d  |  Moisture: %d%%", raw, moisture_pct);

        vTaskDelay(pdMS_TO_TICKS(1000)); // Read every second
    }
}