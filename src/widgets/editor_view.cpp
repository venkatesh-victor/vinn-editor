#include <raylib.h>
#include <raymath.h>
#include <iostream>


#include "editor_view.h"
#include "config.h"


EditorView::EditorView(const char* file_name, Font font)
  : buffer { file_name },
    cursor {},
    font   { font },
    bounds { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT - 25 }
{}

void EditorView::handleInput()
{
  this->handleCoreTyping();
  this->handleEnter();
  this->handleBackspace();
  this->handleArrowKeys();
  this->handleMouseClick();
}

void EditorView::update()
{
  // NOTE FUTURE WORK: It is highly inefficient to find the max character line every
  // single frame. optimize this by tracking the max character line in the buffer.
  float max_line_width {
    static_cast<float>(buffer.getMaxLineLength() * STEP_WIDTH)
  };

  float max_scroll_x {
     std::floor(
       std::max(
        0.0f,
        max_line_width - this->bounds.width + this->editor_view_text_border_x + (5 * STEP_WIDTH)
        ) / STEP_WIDTH
     ) * STEP_WIDTH
  };

  float total_text_height {
    static_cast<float>(buffer.getLineCount() * (FONT_SIZE + 2))
  };

  float max_scroll_y {
    std::max(0.0f, total_text_height - (FONT_SIZE + 2))
  };

  Vector2 mouse_scroll { GetMouseWheelMoveV() };
  this->text_scroll_x += mouse_scroll.x * STEP_WIDTH;
  this->text_scroll_y += mouse_scroll.y * (FONT_SIZE + 2);

  this->text_scroll_x = Clamp(
    this->text_scroll_x,
    -max_scroll_x, 
    this->editor_view_text_border_x
  );
  this->text_scroll_y = Clamp(
      this->text_scroll_y,
      -max_scroll_y,
      this->editor_view_text_border_y
  );
}


void EditorView::draw()
{
  BeginScissorMode(bounds.x, bounds.y, bounds.width, bounds.height);
  this->renderText();
  this->cursor.draw(this->text_scroll_x, this->text_scroll_y);
  EndScissorMode();
}

void EditorView::handleCoreTyping()
{
  int key { GetCharPressed() };

  while (key > 0)
  {
    if (key >= 32 && key < 126)
    {
      this->buffer.insertChar(
          this->cursor.getLineIndex(),
          this->cursor.getColumnIndex(),
          static_cast<char>(key)
      );

      std::cout << "Typed '" << static_cast<char>(key) << "' at ("
          << this->cursor.getLineIndex() << ", " << this->cursor.getColumnIndex() << ") | "
          << "add='" << this->buffer.add << "' | pieces=" << this->buffer.pieces.size() << '\n';
      for (const auto& p : this->buffer.pieces) {
          std::cout << "  [" << (p.source == Source::Add ? "Add" : "Orig")
                    << " start=" << p.start << " len=" << p.length << "]\n";
      }

      this->cursor.moveCursorRight(this->buffer);
      this->scrollIfCursorOutOfBounds();
    }

    key = GetCharPressed();
  }
}

void EditorView::handleBackspace()
{
  if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE))
  {
    std::size_t line_index   { cursor.getLineIndex() };
    std::size_t column_index { cursor.getColumnIndex() };

    if (line_index > 0 || column_index > 0)
    {
      std::size_t pos { buffer.getPosFromLineColumn(line_index, column_index) };
      cursor.moveCursorLeft(this->buffer);
      buffer.deleteChar(pos - 1);

      // std::cout << "Typed '" << "backspace" << "' at ("
      //     << this->cursor.getLineIndex() << ", " << this->cursor.getColumnIndex() << ") | "
      //     << "add='" << this->buffer.add << "' | pieces=" << this->buffer.pieces.size() << '\n';
      // for (const auto& p : this->buffer.pieces) {
      //     std::cout << "  [" << (p.source == Source::Add ? "Add" : "Orig")
      //               << " start=" << p.start << " len=" << p.length << "]\n";
      // }
    }

    this->scrollIfCursorOutOfBounds();
  }
}

void EditorView::handleEnter()
{
  if (IsKeyPressed(KEY_ENTER) || IsKeyPressedRepeat(KEY_ENTER))
  {
    std::size_t line_index   { cursor.getLineIndex() };
    std::size_t column_index { cursor.getColumnIndex() };

    std::size_t pos { buffer.getPosFromLineColumn(line_index, column_index) };
    buffer.insertChar(pos, '\n');
    cursor.moveCursorDown(this->buffer);
    cursor.moveCursorToLineStart();
    this->scrollIfCursorOutOfBounds();
  }
}

void EditorView::handleArrowKeys()
{
  if (IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT)) 
  {
    cursor.moveCursorRight(buffer);
    this->scrollIfCursorOutOfBounds();
  }
  else if (IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT)) 
  {
    cursor.moveCursorLeft(buffer);
    this->scrollIfCursorOutOfBounds();
  }
  else if (IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP)) 
  {
    cursor.moveCursorUp(buffer);
    this->scrollIfCursorOutOfBounds();
  }
  else if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN))
  {
    cursor.moveCursorDown(buffer);
    this->scrollIfCursorOutOfBounds();
  }
}

void EditorView::handleMouseClick()
{
  if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
  {
    Vector2 mouse_position = GetMousePosition();
    cursor.setCursorPositionMouse(
      mouse_position.x, 
      mouse_position.y, 
      this->text_scroll_x, 
      this->text_scroll_y,
      buffer
    );
  }
}

void EditorView::scrollIfCursorOutOfBounds()
{
  // NOTE FUTURE WORK: Can we track the cursor co-ordinate in the cursor object itself
  // instead of recalculating it again and again?
  float cursor_x { static_cast<float>(this->text_scroll_x + this->cursor.getColumnIndex() * STEP_WIDTH) };
  float cursor_y { static_cast<float>(this->text_scroll_y + this->cursor.getLineIndex() * (FONT_SIZE + 2)) };

  if (cursor_y < this->editor_view_text_border_y)
    this->text_scroll_y += this->editor_view_text_border_y - cursor_y;

  else if (cursor_y + FONT_SIZE > this->bounds.height - this->editor_view_text_border_y)
    this->text_scroll_y -= (cursor_y + FONT_SIZE) - (this->bounds.height - this->editor_view_text_border_y);

  if (cursor_x < this->editor_view_text_border_x)
    this->text_scroll_x += this->editor_view_text_border_x - cursor_x;

  else if (cursor_x + STEP_WIDTH > this->bounds.width - this->editor_view_text_border_x)
    this->text_scroll_x -= (cursor_x + STEP_WIDTH) - (this->bounds.width - this->editor_view_text_border_x);
}

void EditorView::renderText()
{
  this->first_visible_line_index =
    static_cast<std::size_t>(std::floor(std::abs(this->text_scroll_y) / (FONT_SIZE + 2)));
  this->last_visible_line_index =
    static_cast<std::size_t>(first_visible_line_index + std::ceil((SCREEN_HEIGHT / (FONT_SIZE + 2))  + 1));

  float line_y { this->bounds.y + this->text_scroll_y + this->first_visible_line_index * (FONT_SIZE + 2) };
  float line_x { bounds.x + this->text_scroll_x };

  for (
    std::size_t i { this->first_visible_line_index };
    i < this->last_visible_line_index && i < this->buffer.getLineCount();
    i++
  )
  {
    const std::string& line = this->buffer.getLine(i);
    DrawTextEx(
      this->font, 
      line.c_str(), 
      Vector2 { line_x, line_y }, 
      FONT_SIZE, 
      LETTER_SPACING, 
      WHITE
    );
    line_y += FONT_SIZE + 2;
  }
}

std::size_t EditorView::getCursorLinePosition() const
{
  return this->cursor.getLineIndex() + 1;
}

std::size_t EditorView::getCursorColumnPosition() const
{
  return this->cursor.getColumnIndex() + 1;
}

