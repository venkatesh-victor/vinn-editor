#include "status_bar.h"
#include "config.h"

#include <raylib.h>
#include <string>

StatusBar::StatusBar(Font font, EditorView& editor_view)
  : font        { font },
    editor_view { editor_view },
    bounds      { 0, SCREEN_HEIGHT - 25, SCREEN_WIDTH, 25 }
{}

void StatusBar::update()
{
  this->setCursorPosition();
}

void StatusBar::draw()
{
  DrawRectangleRec(bounds, DARKBLUE);
  this->renderText();
}

void StatusBar::setCursorPosition()
{
  this->cursor_line_position   = this->editor_view.getCursorLinePosition();
  this->cursor_column_position = this->editor_view.getCursorColumnPosition();
}

void StatusBar::renderText()
{
  std::string line_column_info {
    std::to_string(this->cursor_line_position) 
    + ":" 
    + std::to_string(cursor_column_position)
  };

  float info_text_size = MeasureTextEx(
    this->font,
    line_column_info.c_str(), 
    FONT_SIZE, 
    LETTER_SPACING
  ).x;

  int padding { 10 };
  float text_x { this->bounds.x + this->bounds.width - info_text_size - padding };

  DrawTextEx(
    this->font,
    line_column_info.c_str(),
    Vector2 { text_x, this->bounds.y + 2 },
    FONT_SIZE, 
    LETTER_SPACING, 
    WHITE
  );
}

