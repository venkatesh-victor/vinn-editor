#ifndef __EDITOR_H
#define __EDITOR_H

#include "buffer.h"
#include "cursor.h"

#include <raylib.h>

class EditorView
{
public:
  EditorView(const char* file_name, Font font);

  void handleInput();
  void update();
  void draw();

private:
  Buffer buffer;
  Cursor cursor;
  Font font;

  float x { 10 };
  float y { 10 };

  std::size_t first_visible_line_index;
  std::size_t last_visible_line_index;

  void handleCoreTyping();
  void handleArrowKeys();
  void handleMouseClick();
  void scrollIfCursorOutOfBounds();
  void renderText();
};

#endif

