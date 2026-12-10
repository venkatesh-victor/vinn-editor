#include <cmath>
#include <iostream>
#include <raylib.h>
#include <raymath.h>

#include "cursor.h"
#include "config.h"
#include "widgets/editor_view.h"


void scrollIfCursorOutOfBounds(Cursor& cursor, float& x, float& y);

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    std::cout << "USAGE: editor [file name]" << '\n';
    return 0;
  }

  const char* font_path { "../font/JetBrains_Mono/static/JetBrainsMono-Regular.ttf" };

  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "sharanga");

  if (!FileExists(font_path)) 
  {
    std::cout << "ERROR: Font not found! Current working dir: " << GetWorkingDirectory() << std::endl;
  }

  Font custom_font = LoadFontEx(font_path, FONT_SIZE + 1, 0, 0);
  SetTextureFilter(custom_font.texture, TEXTURE_FILTER_BILINEAR);
  EditorView editor_view { argv[1], custom_font };

  while (!WindowShouldClose())
  {
    editor_view.handleInput();
    editor_view.update();

    BeginDrawing();
      ClearBackground(BLACK);
      editor_view.draw();
    EndDrawing();
  }

  UnloadFont(custom_font);
  CloseWindow();
  return 0;
}

