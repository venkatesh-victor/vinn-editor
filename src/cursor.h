#ifndef __CURSOR_H
#define __CURSOR_H

#include <cstddef>
#include <cmath>
#include <raylib.h>

#include "buffer/piece_table.h"

class Cursor
{
  std::size_t line_index       { 0 };
  std::size_t column_index     { 0 };
  std::size_t preferred_column { column_index };

public:
  void draw(float x, float y);
  void moveCursorRight(const PieceTable& buffer);
  void moveCursorLeft(const PieceTable& buffer);
  void moveCursorUp(const PieceTable& buffer);
  void moveCursorDown(const PieceTable& buffer);
  void moveCursorToLineStart();

  void setCursorPositionMouse(float mouse_x, float mouse_y, float x, float y, const PieceTable& buffer);

  std::size_t getLineIndex() const;
  std::size_t getColumnIndex() const;
};

#endif

