#include "esp_log.h"
#include <cstdio>
#include "soc/gpio_num.h"
#include "freertos/FreeRTOS.h"

#include "touch/CST820.h"
#include "display/LGFX.h"

#define CTP_SDA GPIO_NUM_33
#define CTP_SCL GPIO_NUM_32
#define CTP_RST GPIO_NUM_25

CST820 touch(CTP_SDA, CTP_SCL, CTP_RST, GPIO_NUM_NC);
static LGFX tft;

extern "C" void app_main()
{
    touch.begin();

    tft.init();
    tft.setRotation(0);
    tft.setBrightness(255);
    tft.fillScreen(TFT_BLACK);

    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextSize(1);
    tft.setCursor(10, 30);
    tft.println("Hello-ESP32-JC2432W328C!");
    
    tft.drawRect(10, 50, 220, 40, TFT_CYAN);
    tft.setCursor(20, 60);
    tft.setTextColor(TFT_YELLOW);
    tft.setTextSize(2);
    tft.println("Touch the screen");

    while(true) {
        uint8_t gesture;
        uint16_t touchX, touchY;

        bool touched = touch.getTouch(&touchX, &touchY, &gesture);

        if (touched) {
            tft.fillCircle(touchX, touchY, 5, TFT_GREEN);
            tft.setCursor(10, 280);
            tft.setTextColor(TFT_WHITE, TFT_BLACK);
            tft.printf("X:%3d Y:%3d G:%d ", touchX, touchY, gesture);
        }

        vTaskDelay(20 / portTICK_PERIOD_MS);
    }
}
