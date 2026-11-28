#ifndef SCROLLING_TEXT_H
#define SCROLLING_TEXT_H

#include "lcd_cursor.h"

class Scrolling_text {
public:
  Scrolling_text(uint8_t row, uint8_t col, const char* text);

  void setText(const char* text);
  void scroll(LCD_cursor& cursor);

private:
  static const uint8_t _max_len = 40;
  char _text[_max_len + 1] = "";

  uint8_t _maxOff = 0;
  uint8_t _offset = 0;
  /* variables to hold still the string at the end */
  uint8_t _pause = 0;
  uint8_t _pause_ticks = 2;  // check the timer in screenmanager, now 1 tick = 1 sec

  uint8_t _row;  
  uint8_t _col;
  uint8_t _width;
};

#endif