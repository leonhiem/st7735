/* fake_st7735.c - st7735.h on the host: draws into fb[][] instead of SPI. */
#include "st7735.h"
#include <string.h>
uint16_t fb[ST7735_HEIGHT][ST7735_WIDTH];
void st7735_init(void) {}
void st7735_backlight(bool on) { (void)on; }
void st7735_set_addr_window(uint8_t a, uint8_t b, uint8_t c, uint8_t d) {(void)a;(void)b;(void)c;(void)d;}
void st7735_write_cmd(uint8_t c) {(void)c;}
void st7735_write_data(uint8_t d) {(void)d;}
void st7735_write_data_buf(const uint8_t *b, size_t n) {(void)b;(void)n;}
void st7735_draw_pixel(int16_t x, int16_t y, uint16_t c) {
    if (x >= 0 && y >= 0 && x < ST7735_WIDTH && y < ST7735_HEIGHT) fb[y][x] = c;
}
void st7735_fill_rect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t c) {
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) st7735_draw_pixel(x + i, y + j, c);
}
void st7735_fill_screen(uint16_t c) { st7735_fill_rect(0, 0, ST7735_WIDTH, ST7735_HEIGHT, c); }
void st7735_draw_bitmap(int16_t x, int16_t y, int16_t w, int16_t h, const uint16_t *b) {
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) st7735_draw_pixel(x + i, y + j, b[j * w + i]);
}
