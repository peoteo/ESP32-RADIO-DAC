#ifndef LCD_CURSOR_H
#define LCD_CURSOR_H

#include <LiquidCrystal_PCF8574.h>

/**
 * @class LCD cursor
 * @brief LCD render class: it works with two buffers (one for the virtual screen and one for the real screen)
 *        and prints only the differences between the two
 */
class LCD_cursor {
public:
  LCD_cursor(LiquidCrystal_PCF8574& lcd);

	void print(const char* text);
	void printAt(const char* text, uint8_t row, uint8_t col);
	void printPadded(const char* text, uint8_t row, uint8_t col);
	//void printAutoScroll(const char* text, uint8_t row, uint8_t col);
	void clear();
	void flush();
	
private:
	LiquidCrystal_PCF8574& _lcd;

	/* buffers definition */
	static const uint8_t _rows = 4;
	static const uint8_t _cols = 20;
	char _virtual[_rows][_cols];
	char _actual[_rows][_cols];
	size_t _buffsize = sizeof(_virtual);

	/* cursor position */
	uint8_t _row = 0;
	uint8_t _col = 0;
 };
#endif