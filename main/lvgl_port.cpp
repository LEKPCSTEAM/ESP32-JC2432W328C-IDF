#include "lvgl_port.h"
#include "esp_timer.h"
#include "esp_heap_caps.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define SCREEN_WIDTH    240
#define SCREEN_HEIGHT   320
#define LV_TICK_MS      2
#define LVGL_TASK_STACK 8192
#define BUF_LINES       32

static LGFX *_lcd = nullptr;
static CST820 *_touch = nullptr;

// Display flush callback
static void disp_flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    uint32_t w = area->x2 - area->x1 + 1;
    uint32_t h = area->y2 - area->y1 + 1;

    _lcd->startWrite();
    _lcd->setAddrWindow(area->x1, area->y1, w, h);
    _lcd->writePixels((lgfx::rgb565_t *)px_map, w * h);
    _lcd->endWrite();

    lv_display_flush_ready(disp);
}

// Touch read callback
static void touch_read_cb(lv_indev_t *indev, lv_indev_data_t *data)
{
    uint16_t x, y;
    uint8_t gesture;
    bool touched = _touch->getTouch(&x, &y, &gesture);

    if (touched) {
        data->state = LV_INDEV_STATE_PRESSED;
        data->point.x = x;
        data->point.y = y;
    } else {
        data->state = LV_INDEV_STATE_RELEASED;
    }
}

// Tick callback for esp_timer
static void lv_tick_cb(void *arg)
{
    lv_tick_inc(LV_TICK_MS);
}

// LVGL task
static void lvgl_task(void *arg)
{
    while (true) {
        lv_timer_handler();
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

void lvgl_port_init(LGFX &lcd, CST820 &touch)
{
    _lcd = &lcd;
    _touch = &touch;

    // Init LVGL
    lv_init();

    // Allocate draw buffers from heap
    size_t buf_size = SCREEN_WIDTH * BUF_LINES * sizeof(lv_color16_t);
    void *buf1 = heap_caps_malloc(buf_size, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    void *buf2 = heap_caps_malloc(buf_size, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);

    // Setup display
    lv_display_t *disp = lv_display_create(SCREEN_WIDTH, SCREEN_HEIGHT);
    lv_display_set_flush_cb(disp, disp_flush_cb);
    lv_display_set_buffers(disp, buf1, buf2, buf_size,
                           LV_DISPLAY_RENDER_MODE_PARTIAL);

    // Setup touch input
    lv_indev_t *indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, touch_read_cb);

    // Setup tick timer
    const esp_timer_create_args_t tick_timer_args = {
        .callback = &lv_tick_cb,
        .arg = nullptr,
        .dispatch_method = ESP_TIMER_TASK,
        .name = "lvgl_tick",
        .skip_unhandled_events = true,
    };
    esp_timer_handle_t tick_timer;
    esp_timer_create(&tick_timer_args, &tick_timer);
    esp_timer_start_periodic(tick_timer, LV_TICK_MS * 1000);
}

void lvgl_port_start(void)
{
    xTaskCreate(lvgl_task, "lvgl", LVGL_TASK_STACK, nullptr, 5, nullptr);
}
