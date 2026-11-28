#include "scrolling_text.h"

Scrolling_text::Scrolling_text(uint8_t row, uint8_t col, const char* text)
: _row(row), _col(col), _width(col < 20 ? 20 - col : 0) {
  setText(text);
}

void Scrolling_text::setText(const char* text) {
  if (!text) text = "";                             // if the strings is null puts an ampty string
  if (strncmp(_text, text, _max_len) == 0) return;  // if the string is the same as the previous one don't do anything

  snprintf(_text, _max_len + 1, "%s", text);       // if the text exceeds 40 it will be cutted
  const uint8_t len = strlen(_text);
  _maxOff = (len > _width) ? len - _width : 0;
  _offset = 0;
}

void Scrolling_text::scroll(LCD_cursor& cursor) {
  cursor.printPadded(_text + _offset, _row, _col);

  if (_maxOff == 0) return;  // the text is short
  if (_pause > 0) { 
    _pause--; 
    return; 
  }    
  
  if (_offset < _maxOff) {
    _offset++;
    if (_offset == _maxOff) _pause = _pause_ticks;
  } else {
    _offset = 0;
    _pause = _pause_ticks;
  }
}