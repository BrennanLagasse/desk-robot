// LVGL Example 1 (Hello World), ported from the Waveshare ESP32-S3-Touch-LCD-1.69
// tutorial to the ESP32-S3-Touch-AMOLED-1.75 (CO5300 over QSPI, 466x466).

#include <Arduino.h>
#include <lvgl.h>
#include <Arduino_GFX_Library.h>
#include <esp_timer.h>
#include <esp_heap_caps.h>
#include "pin_config.h"

#define EXAMPLE_LVGL_TICK_PERIOD_MS 2

static const uint32_t screenWidth = SCREEN_WIDTH;
static const uint32_t screenHeight = SCREEN_HEIGHT;
static const uint32_t bufPixels = screenWidth * screenHeight / 10;

static lv_disp_draw_buf_t draw_buf;
static lv_color_t *buf = nullptr;

Arduino_DataBus *bus = new Arduino_ESP32QSPI(
    LCD_CS, LCD_PCLK, LCD_DATA0, LCD_DATA1, LCD_DATA2, LCD_DATA3);

// The trailing 6,0,0,0 are col/row offsets for this panel (from Waveshare's 1.75 demo).
Arduino_CO5300 *gfx = new Arduino_CO5300(
    bus, LCD_RESET, 0 /* rotation */, SCREEN_WIDTH, SCREEN_HEIGHT, 6, 0, 0, 0);

// Push a rendered area to the display.
void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
  uint32_t w = area->x2 - area->x1 + 1;
  uint32_t h = area->y2 - area->y1 + 1;
  
  if (LV_COLOR_16_SWAP != 0) {
    gfx->draw16bitBeRGBBitmap(area->x1, area->y1, (uint16_t *)&color_p->full, w, h);
  }
  else {
    gfx->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)&color_p->full, w, h);
  }
  lv_disp_flush_ready(disp);
}

// The CO5300 needs drawing windows that start on even and end on odd coordinates.
void my_rounder(lv_disp_drv_t *disp, lv_area_t *area) {
  area->x1 &= ~1;
  area->y1 &= ~1;
  area->x2 |= 1;
  area->y2 |= 1;
}

void example_increase_lvgl_tick(void *arg) {
  lv_tick_inc(EXAMPLE_LVGL_TICK_PERIOD_MS);
}

void setup() {
  Serial.begin(115200);
  Serial.println("LVGL Example 1: Hello World (AMOLED-1.75)");

  if (!gfx->begin()) {
    Serial.println("gfx->begin() failed!");
  }
  gfx->setBrightness(200);  // AMOLED: no backlight pin, brightness is a panel command
  gfx->fillScreen(0x0000);

  lv_init();

  // LVGL tick source: 2 ms periodic esp_timer
  const esp_timer_create_args_t tick_timer_args = {
      .callback = &example_increase_lvgl_tick,
      .name = "lvgl_tick"};
  esp_timer_handle_t tick_timer = nullptr;
  ESP_ERROR_CHECK(esp_timer_create(&tick_timer_args, &tick_timer));
  ESP_ERROR_CHECK(esp_timer_start_periodic(tick_timer, EXAMPLE_LVGL_TICK_PERIOD_MS * 1000));

  // Draw buffer (1/10 screen, ~43 KB) in DMA-capable internal RAM
  buf = (lv_color_t *)heap_caps_malloc(bufPixels * sizeof(lv_color_t), MALLOC_CAP_DMA);
  if (!buf) {
    Serial.println("LVGL draw buffer allocation failed!");
    while (true) delay(1000);
  }
  lv_disp_draw_buf_init(&draw_buf, buf, NULL, bufPixels);

  static lv_disp_drv_t disp_drv;
  lv_disp_drv_init(&disp_drv);
  disp_drv.hor_res = screenWidth;
  disp_drv.ver_res = screenHeight;
  disp_drv.flush_cb = my_disp_flush;
  disp_drv.rounder_cb = my_rounder;
  disp_drv.draw_buf = &draw_buf;
  disp_drv.sw_rotate = 1;
  disp_drv.rotated = LV_DISP_ROT_90;
  lv_disp_drv_register(&disp_drv);

  lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(0x000000), LV_PART_MAIN);

  // Two fixed light blue rounded rectangles, above and below the label
  static lv_style_t rect_style;
  lv_style_init(&rect_style);
  lv_style_set_bg_color(&rect_style, lv_color_hex(0x84D4F0));
  lv_style_set_bg_opa(&rect_style, LV_OPA_COVER);
  lv_style_set_radius(&rect_style, 75);
  lv_style_set_border_width(&rect_style, 0);

  const lv_coord_t rect_offsets_x[] = {-75, 75};
  for (lv_coord_t offset_x : rect_offsets_x) {
    lv_obj_t *rect = lv_obj_create(lv_scr_act());
    lv_obj_add_style(rect, &rect_style, 0);
    lv_obj_set_size(rect, 120, 160);
    lv_obj_clear_flag(rect, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_align(rect, LV_ALIGN_CENTER, offset_x, 0);
  }

  Serial.println("Setup done");
}

void loop() {
  lv_timer_handler();
  delay(5);
}
