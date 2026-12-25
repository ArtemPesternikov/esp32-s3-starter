#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_gc9a01.h"
#include "esp_lvgl_port.h"
#include "lvgl.h"

// Pins for connecting GC9A01 to ESP32-S3
#define PIN_SCK   12
#define PIN_MOSI  11
#define PIN_CS    13
#define PIN_DC    10
#define PIN_RST   9

#define LCD_H_RES 240
#define LCD_V_RES 240

static void arc_anim_cb(void *var, int32_t v)
{
    lv_arc_set_rotation((lv_obj_t *)var, v);
}

void app_main(void)
{
    // 1. Initialize SPI bus
    spi_bus_config_t buscfg = {
        .sclk_io_num = PIN_SCK,
        .mosi_io_num = PIN_MOSI,
        .miso_io_num = -1,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = LCD_H_RES * 80 * sizeof(uint16_t),
    };
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &buscfg, SPI_DMA_CH_AUTO));

    // 2. Interface configuration for GC9A01
    esp_lcd_panel_io_handle_t io_handle = NULL;
    esp_lcd_panel_io_spi_config_t io_config = {
        .dc_gpio_num = PIN_DC,
        .cs_gpio_num = PIN_CS,
        .pclk_hz = 40 * 1000 * 1000,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
        .spi_mode = 0,
        .trans_queue_depth = 10,
    };
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)SPI2_HOST, &io_config, &io_handle));

    // 3. GC9A01 driver (true gives normal black and white colors on your revision)
    esp_lcd_panel_handle_t panel_handle = NULL;
        esp_lcd_panel_dev_config_t panel_config = {
        .reset_gpio_num = PIN_RST,
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_BGR,
        .bits_per_pixel = 16,
    };
    ESP_ERROR_CHECK(esp_lcd_new_panel_gc9a01(io_handle, &panel_config, &panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_reset(panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_mirror(panel_handle, false, true)); // Перевертає по осі Y (відносно осі X)
    ESP_ERROR_CHECK(esp_lcd_panel_invert_color(panel_handle, true));
    ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel_handle, true));


    // 4. Start LVGL task and add display
    const lvgl_port_cfg_t lvgl_cfg = ESP_LVGL_PORT_INIT_CONFIG();
    ESP_ERROR_CHECK(lvgl_port_init(&lvgl_cfg));

    const lvgl_port_display_cfg_t disp_cfg = {
        .io_handle = io_handle,
        .panel_handle = panel_handle,
        .buffer_size = LCD_H_RES * 40,
        .double_buffer = true,
        .hres = LCD_H_RES,
        .vres = LCD_V_RES,
        .monochrome = false,
        .rotation = {
            .swap_xy = false,
            .mirror_x = false,
            .mirror_y = false,
        },
        .flags = {
            .buff_dma = true,
        }
    };
    lvgl_port_add_disp(&disp_cfg);

    // 5. Drawing a simple animated arc and text on the screen
    if (lvgl_port_lock(0)) {
        lv_obj_t *scr = lv_scr_act();
        lv_obj_set_style_bg_color(scr, lv_color_hex(0x000000), 0);

        // Animated blue arc
        lv_obj_t *arc = lv_arc_create(scr);
        lv_obj_set_size(arc, 228, 228);
        lv_arc_set_bg_angles(arc, 0, 360);
        lv_arc_set_angles(arc, 0, 150);
        lv_obj_remove_style(arc, NULL, LV_PART_KNOB);
        lv_obj_clear_flag(arc, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_style_arc_width(arc, 6, LV_PART_MAIN);
        lv_obj_set_style_arc_width(arc, 6, LV_PART_INDICATOR);
        lv_obj_set_style_arc_color(arc, lv_color_hex(0x000000), LV_PART_MAIN);
        lv_obj_set_style_arc_color(arc, lv_color_hex(0xFF8800), LV_PART_INDICATOR);
        lv_obj_center(arc);

        // Rotation animation
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, arc);
        lv_anim_set_exec_cb(&a, arc_anim_cb);
        lv_anim_set_values(&a, 0, 360);
        lv_anim_set_time(&a, 2200);
        lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
        lv_anim_start(&a);

        // Name
        lv_obj_t *label_name = lv_label_create(scr);
        lv_label_set_text(label_name, "ARTEM\nPESTERNIKOV");
        lv_obj_set_style_text_align(label_name, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_style_text_color(label_name, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_text_font(label_name, &lv_font_montserrat_14, 0);
        lv_obj_align(label_name, LV_ALIGN_CENTER, 0, -10);

        // Underline 
        lv_obj_t *label_role = lv_label_create(scr);
        lv_label_set_text(label_role, "ESP32-S3 // C");
        lv_obj_set_style_text_color(label_role, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_text_font(label_role, &lv_font_montserrat_14, 0);
        lv_obj_align(label_role, LV_ALIGN_CENTER, 0, 28);

        lvgl_port_unlock();
    }
}
