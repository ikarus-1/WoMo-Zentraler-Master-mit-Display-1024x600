#include "sdkconfig.h"

#if CONFIG_IDF_TARGET_ESP32P4
#include "esp_log.h"
#include "bsp/esp-bsp.h"
#include "bsp/display.h"
#include "lvgl.h"

static const char *TAG = "BSP_BRIDGE";

lv_disp_t* womo_bsp_display_init(void)
{
    bsp_display_cfg_t cfg = {
        .lvgl_port_cfg = {
            .task_priority = 4,
            .task_stack = 16384,
            .task_affinity = 1,
            .task_max_sleep_ms = 500,
            .task_stack_caps = MALLOC_CAP_INTERNAL | MALLOC_CAP_DEFAULT,
            .timer_period_ms = 5,
        },
        .buffer_size = BSP_LCD_DRAW_BUFF_SIZE,
        .double_buffer = BSP_LCD_DRAW_BUFF_DOUBLE,
        .flags = {
            .buff_dma = false,
            .buff_spiram = false,
            .sw_rotate = false,
        }
    };

    lv_disp_t* disp = bsp_display_start_with_config(&cfg);
    if (!disp) {
        ESP_LOGE(TAG, "bsp_display_start_with_config fehlgeschlagen!");
        return NULL;
    }
    bsp_display_backlight_on();
    return disp;
}

void womo_bsp_display_lock(void)
{
    bsp_display_lock(0);
}

void womo_bsp_display_unlock(void)
{
    bsp_display_unlock();
}
#endif


