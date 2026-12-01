#include <raylib.h>

int main() {
  const int CEIL_SIZE = 4;
  const short W = 1000, H = 1000;
  InitWindow(W, H, "Falling Sand");
  SetTargetFPS(60);
  short matrix[250][250] = {};
  short row, col;
  while (!WindowShouldClose()) {
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
      row = GetMouseY() / CEIL_SIZE, col = GetMouseX() / CEIL_SIZE;
      if (row >= 0 && row < 250 && col >= 0 && col < 250)
        matrix[row][col] = 1;
    }
    for (int row = 248; row >= 0; row--) {
      for (int col = 0; col < 250; col++) {
        if (matrix[row][col] == 1 && matrix[row + 1][col] == 0) {
          matrix[row][col] = 0;
          matrix[row + 1][col] = 1;
        }
      }
    }
    BeginDrawing();
    ClearBackground(BLACK);
    for (int i = 0; i < 250; i++) {
      for (int j = 0; j < 250; j++) {
        if (matrix[i][j] == 1)
          DrawRectangle(j * CEIL_SIZE, i * CEIL_SIZE, CEIL_SIZE, CEIL_SIZE,
                        YELLOW);
      }
    }
    EndDrawing();
  }
  return 0;
}
