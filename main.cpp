#include <raylib.h>

int main() {
  const int CELL_SIZE = 8;
  const int W = 1000;
  const int H = 800;
  const int ROWS = H / CELL_SIZE;
  const int COLS = W / CELL_SIZE;

  InitWindow(W, H, "Falling Sand");
  SetTargetFPS(120);

  short matrix[ROWS][COLS] = {};

  while (!WindowShouldClose()) {
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
      int row = GetMouseY() / CELL_SIZE;
      int col = GetMouseX() / CELL_SIZE;
      if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        matrix[row][col] = 1;
      }
    }

    if (IsKeyPressed(KEY_C)) {
      for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
          matrix[i][j] = 0;
        }
      }
    }

    for (int row = ROWS - 2; row >= 0; row--) {
      for (int col = 0; col < COLS; col++) {
        if (matrix[row][col] == 1) {
          short dir = GetRandomValue(0, 1) == 0 ? -1 : 1;
          if (matrix[row + 1][col] == 0) {
            matrix[row][col] = 0;
            matrix[row + 1][col] = 1;
          } else if (col + dir >= 0 && col + dir < COLS &&
                     matrix[row + 1][col + dir] == 0) {
            matrix[row][col] = 0;
            matrix[row + 1][col + dir] = 1;
          } else if (col - dir >= 0 && col - dir < COLS &&
                     matrix[row + 1][col - dir] == 0) {
            matrix[row][col] = 0;
            matrix[row + 1][col - dir] = 1;
          }
        }
      }
    }

    BeginDrawing();
    ClearBackground(BLACK);

    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        if (matrix[i][j] == 1) {
          DrawRectangle(j * CELL_SIZE, i * CELL_SIZE, CELL_SIZE, CELL_SIZE,
                        YELLOW);
        }
      }
    }

    DrawText("Clean: C", 50, 50, 30, WHITE);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
