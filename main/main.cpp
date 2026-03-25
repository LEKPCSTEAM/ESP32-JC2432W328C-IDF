#include "esp_log.h"
#include "soc/gpio_num.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "touch/CST820.h"
#include "display/LGFX.h"
#include "lvgl_port.h"
#include <lvgl.h>

#define CTP_SDA GPIO_NUM_33
#define CTP_SCL GPIO_NUM_32
#define CTP_RST GPIO_NUM_25

CST820 touch(CTP_SDA, CTP_SCL, CTP_RST, GPIO_NUM_NC);
static LGFX tft;

extern "C" void app_main()
{
    // Init hardware
    touch.begin();

    tft.init();
    tft.setRotation(0);
    tft.setBrightness(255);

    // Init LVGL + display/touch port
    lvgl_port_init(tft, touch);

    // Demo UI
    lv_obj_t *label = lv_label_create(lv_screen_active());
    lv_label_set_text(label, "Hello ESP32-JC2432W328C!");
    lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 20);

    lv_obj_t *btn = lv_button_create(lv_screen_active());
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 0);
    lv_obj_t *btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "Touch Me");
    
    // Start LVGL task after UI is ready
    lvgl_port_start();

    while (true) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
