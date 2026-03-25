#include "LGFX.h"

LGFX::LGFX(void) {
  {
    auto cfg = _bus_instance.config();
    cfg.spi_host = HSPI_HOST;
    cfg.freq_write = 40000000;
    cfg.pin_sclk = 14;  // TFT_SCK
    cfg.pin_mosi = 13;  // TFT_SDI
    cfg.pin_miso = -1;   // TFT_SDO on GPIO12 but not used 
    cfg.pin_dc   = 2;   // TFT_RS

    _bus_instance.config(cfg);
    _panel_instance.setBus(&_bus_instance);
  }

  {
    auto cfg = _panel_instance.config();

    cfg.pin_cs   = 15;  // TFT_CS
    cfg.pin_rst  = -1;
    cfg.pin_busy = -1;

    cfg.panel_width = 240;
    cfg.panel_height = 320;
    cfg.offset_x = 0;
    cfg.offset_y = 0;
    cfg.offset_rotation = 0;
    cfg.readable = false;
    cfg.invert = false;
    cfg.rgb_order = false;
    cfg.dlen_16bit = false;
    cfg.bus_shared = true;

    _panel_instance.config(cfg);
  }

  {
    auto cfg = _light_instance.config();
    cfg.pin_bl = 27;    // BL_CTRL
    cfg.invert = false;
    cfg.freq = 44100;
    cfg.pwm_channel = 7;

    _light_instance.config(cfg);
    _panel_instance.setLight(&_light_instance);
  }

  setPanel(&_panel_instance);
}
