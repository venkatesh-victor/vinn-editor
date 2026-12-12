#ifndef __STATUS_BAR_H
#define __STATUS_BAR_H

#include "widgets/editor_view.h"
#include <raylib.h>
#include <cstddef>

class StatusBar
{
public:
  StatusBar(Font font, EditorView& editor_view);

  void setCursorPosition();
  void update();
  void draw();

private:
  Font font;
  EditorView& editor_view;
  Rectangle bounds;
  std::size_t cursor_line_position;
  std::size_t cursor_column_position;

  void renderText();
};

#endif
