#pragma once

#include "display/LGFX.h"
#include "touch/CST820.h"
#include <lvgl.h>

void lvgl_port_init(LGFX &lcd, CST820 &touch);

void lvgl_port_start(void);
