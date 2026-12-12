#ifndef __CURSOR_H
#define __CURSOR_H

#include "buffer.h"

#include <cstddef>
#include <cmath>
#include <raylib.h>

class Cursor
{
  std::size_t line_index       { 0 };
  std::size_t column_index     { 0 };
  std::size_t preferred_column { column_index };

public:
  void draw(float x, float y);
  void moveCursorRight(const Buffer& buffer);
  void moveCursorLeft(const Buffer& buffer);
  void moveCursorUp(const Buffer& buffer);
  void moveCursorDown(const Buffer& buffer);
  void moveCursorToLineStart();

  void setCursorPositionMouse(float mouse_x, float mouse_y, float x, float y, const Buffer& buffer);

  std::size_t getLineIndex() const;
  std::size_t getColumnIndex() const;
};

#endif

