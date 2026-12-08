#include "editor_view.h"
#include "config.h"

#include <raylib.h>
#include <raymath.h>

EditorView::EditorView(const char* file_name, Font font)
  : buffer { file_name }, cursor {}, font { font }
{}

void EditorView::handleInput()
{
  this->handleCoreTyping();
  this->handleArrowKeys();
  this->handleMouseClick();
}

void EditorView::update()
{
  this->first_visible_line_index = 
    static_cast<std::size_t>(std::floor(std::abs(y) / (FONT_SIZE + 2)));
  this->last_visible_line_index =
    static_cast<std::size_t>(first_visible_line_index + std::ceil((SCREEN_HEIGHT / (FONT_SIZE + 2))  + 1));

  float max_line_width {};
  for (
    std::size_t i { this->first_visible_line_index };
    i < this->last_visible_line_index && i < this->buffer.lines_of_text.size(); 
    i++
  )
  {
    float line_width = this->buffer.lines_of_text[i].size() * STEP_WIDTH;
    max_line_width = std::max(line_width, max_line_width);
  }

  float max_scroll_x {
    std::floor(
      std::max(0.0f, max_line_width - GetScreenWidth() + 10 + (5 * STEP_WIDTH)) / STEP_WIDTH
    ) * STEP_WIDTH
  };

  float total_text_height { 
    static_cast<float>(buffer.lines_of_text.size() * (FONT_SIZE + 2)) 
  };

  float max_scroll_y {
    std::max(0.0f, total_text_height - GetScreenHeight() + 10)
  };

  Vector2 mouse_scroll { GetMouseWheelMoveV() };
  this->x += mouse_scroll.x * STEP_WIDTH;
  this->y += mouse_scroll.y * (FONT_SIZE + 2);

  this->x = Clamp(x, 10 - max_scroll_x, 10);
  this->y = Clamp(y, 10 - max_scroll_y, 10);
}

void EditorView::draw()
{
  this->renderText();
  this->cursor.draw(this->x, this->y);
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
      this->cursor.moveCursorRight(this->buffer);
      this->scrollIfCursorOutOfBounds();
    }

    key = GetCharPressed();
  }

  if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN))
  {
    cursor.moveCursorDown(buffer);
    this->scrollIfCursorOutOfBounds();
  }
  else if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE))
  {
    std::size_t line_index { cursor.getLineIndex() };
    std::size_t column_index { cursor.getColumnIndex() };

    if (column_index > 0)
    {
      buffer.deleteChar(line_index, column_index);
      cursor.moveCursorLeft(buffer);
    }
    else if (line_index > 0)
    {
      cursor.moveCursorLeft(buffer);
      buffer.joinLines(line_index);
    }

    this->scrollIfCursorOutOfBounds();
  }
  else if (IsKeyPressed(KEY_ENTER) || IsKeyPressedRepeat(KEY_ENTER))
  {
    buffer.insertNewline(cursor.getLineIndex(), cursor.getColumnIndex());
    cursor.moveCursorDown(buffer);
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
}

void EditorView::handleMouseClick()
{
  if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
  {
    Vector2 mouse_position = GetMousePosition();
    cursor.setCursorPositionMouse(mouse_position.x, mouse_position.y, x, y, buffer);
  }
}

void EditorView::scrollIfCursorOutOfBounds()
{
  // NOTE FUTURE WORK: Can we track the cursor position and index in the object itself
  // instead of recalculating it again and again?
  float cursor_y { static_cast<float>(y + this->cursor.getLineIndex() * (FONT_SIZE + 2)) };
  float cursor_x { static_cast<float>(x + this->cursor.getColumnIndex() * STEP_WIDTH) };

  int screen_height { GetScreenHeight() };
  int screen_width  { GetScreenWidth() };

  if (cursor_y < 0)
    y += 10 - cursor_y;

  else if (cursor_y + FONT_SIZE > screen_height - 10)
    y -= (cursor_y + FONT_SIZE) - (screen_height - 10);

  if (cursor_x < 10)
    x += 10 - cursor_x;

  else if (cursor_x + STEP_WIDTH > screen_width - 10)
    x -= (cursor_x + STEP_WIDTH) - (screen_width - 10);
}

void EditorView::renderText()
{
  float line_y { this->y + first_visible_line_index * (FONT_SIZE + 2) };
  for (
    size_t i { this->first_visible_line_index };
    i < last_visible_line_index && i < this->buffer.lines_of_text.size();
    i++
  )
  {
    const std::string& line = this->buffer.lines_of_text[i];
    DrawTextEx(this->font, line.c_str(), Vector2 { x, line_y }, FONT_SIZE, LETTER_SPACING, WHITE);
    line_y += FONT_SIZE + 2;
  }
}
