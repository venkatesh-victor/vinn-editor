#include <cstddef>
#include <raylib.h>
#include <algorithm>
#include <cmath>


#include "cursor.h"
#include "config.h"
// #include "buffer.h"
#include "piece_table.h"

void Cursor::draw(float x, float y)
{
  float cursor_x { x + this->column_index * STEP_WIDTH };
  float cursor_y { y + this->line_index * (FONT_SIZE + 2) };
  DrawRectangle(cursor_x, cursor_y, 2, FONT_SIZE, WHITE);
}

void Cursor::moveCursorRight(const PieceTable& buffer)
{
  if (this->line_index == buffer.getLineCount() - 1 &&
      this->column_index == buffer.getLine(line_index).size())
    return;

  if (this->column_index == buffer.getLine(line_index).size())
  {
    this->line_index += 1;
    this->column_index = 0;
    this->preferred_column = 0;
    return;
  }

  this->column_index += 1;
  this->preferred_column += 1;
}

void Cursor::moveCursorLeft(const PieceTable& buffer)
{
  if (this->line_index == 0 && this->column_index == 0)
    return;

  if (this->column_index == 0)
  {
    this->line_index -= 1;
    this->column_index = buffer.getLine(this->line_index).size();
    this->preferred_column = this->column_index;
    return;
  }

  this->column_index -= 1;
  this->preferred_column -= 1;
}

void Cursor::moveCursorUp(const PieceTable& buffer)
{
  if (this->line_index == 0)
    return;

  this->line_index -= 1;
  this->column_index = std::min(this->preferred_column, buffer.getLine(this->line_index).size());
}

void Cursor::moveCursorDown(const PieceTable& buffer)
{
  if (this->line_index == buffer.getLineCount() - 1)
    return;

  this->line_index += 1;
  this->column_index = std::min(this->preferred_column, buffer.getLine(this->line_index).size());
}

void Cursor::moveCursorToLineStart()
{
  this->column_index = 0;
}

void Cursor::setCursorPositionMouse(float mouse_x, float mouse_y, float x, float y, const PieceTable& buffer)
{
  this->line_index = static_cast<std::size_t>(std::max(0.0f, std::floor(mouse_y - y) / (FONT_SIZE + 2)));
  this->line_index = std::min(this->line_index, buffer.getLineCount() - 1);
  this->column_index = static_cast<std::size_t>(std::max(0.0f, std::floor(mouse_x - x) / STEP_WIDTH));
  this->column_index = std::min(this->column_index, buffer.getLine(this->line_index).size());
}

std::size_t Cursor::getLineIndex() const
{
  return this->line_index;
}

std::size_t Cursor::getColumnIndex() const
{
  return this->column_index;
}

