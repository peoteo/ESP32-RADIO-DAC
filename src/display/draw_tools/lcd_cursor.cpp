#include "lcd_cursor.h"

/**
 * @brief Initialize the cursor class and the buffers 
 */
LCD_cursor::LCD_cursor(LiquidCrystal_PCF8574& lcd): _lcd(lcd) {
  memset(_virtual, ' ', _buffsize);
  memset(_actual, ' ', _buffsize);
};

void LCD_cursor::print(const char* text) {
  /* check if the pointer is null */
  if(!text) return; 

  /* print the text cutting it whether it reaches the last column */
  while (*text && _col < _cols) {
    _virtual[_row][_col++] = *text++;
  }
};

/**
 * @brief Print at a specific location
 */
void LCD_cursor::printAt(const char* text, uint8_t row, uint8_t col) {
  if (row >= _rows || col >= _cols) return;
  _row = row;
  _col = col;
  print(text);
}

/**
 * @brief the same as printAt but it fills the remaining space on the row with blanck spaces
 */
void LCD_cursor::printPadded(const char* text, uint8_t row, uint8_t col) {
  if (row >= _rows || col >= _cols) return;
  memset(&_virtual[row][col], ' ', _cols - col); // to print space until the end it first fills the row with space then it prints the text
  printAt(text, row, col);
}

/**
 * @brief Print the text with a scrolling effect: it needs to be recalled periodically
 */
// void LCD_cursor::printAutoScroll(const char* text, uint8_t row, uint8_t col) {
//   size_t len = strlen(text);
//   uint8_t space = _cols - col;

//   /* If the text is short, it prints it normally */
//   if (len <= space) {
//     printPadded(text,row,col);
//     return;
//   }

//   /* Prints only the characters that enter in the space */
//   char buffer[21];
//   strncpy(buffer, text + _offset, space);
//   buffer[space] = '\0';       // add the null terminator
//   printAt(buffer, row, col);

//   _offset = (_offset + 1) % (len - space + 1);  // update the offset

// }

void LCD_cursor::clear() {
  memset(_virtual, ' ', _buffsize);
  _row = 0;
  _col = 0;
}

/**
 * @brief Confronts the virtual and actual buffers and prints the differences
 */
void LCD_cursor::flush() {
  for (uint8_t r = 0; r < _rows; r++) {
    int8_t next_c = -1;
    for (uint8_t c = 0; c < _cols; c++) {

      if (_virtual[r][c] == _actual[r][c]) continue; // skips if the cell is the same
      _actual[r][c] = _virtual[r][c];

      if (next_c != (int8_t)c) _lcd.setCursor(c, r); // moves the cursor only if the column is not the c + 1 (less traffic on the i2c)
      _lcd.write(_actual[r][c]);
      next_c = c + 1;
    }
  }
}