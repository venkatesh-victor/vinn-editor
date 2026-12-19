#ifndef __EDITOR_H
#define __EDITOR_H

// #include "buffer.h"
#include "cursor.h"
#include "buffer/piece_table.h"

#include <raylib.h>

class EditorView
{
public:
  EditorView(const char* file_name, Font font);

  void handleInput();
  void update();
  void draw();

  std::size_t getCursorLinePosition() const;
  std::size_t getCursorColumnPosition() const;

private:
  PieceTable buffer;
  Cursor cursor;
  Font font;

  Rectangle bounds;

  const float editor_view_text_border_x { 10 };
  const float editor_view_text_border_y { 10 };
  float text_scroll_x { editor_view_text_border_x };
  float text_scroll_y { editor_view_text_border_y };

  std::size_t first_visible_line_index;
  std::size_t last_visible_line_index;

  void handleCoreTyping();
  void handleArrowKeys();
  void handleMouseClick();
  void handleEnter();
  void handleBackspace();
  void scrollIfCursorOutOfBounds();
  void renderText();
};

#endif

