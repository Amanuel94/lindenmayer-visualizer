#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <raylib.h>


int main(int argc, char** argv){

  const int screenWidth = 800;
  const int screenHeight = 450;

  InitWindow(screenWidth, screenHeight, "Hello World");
  SetTargetFPS(60);

  while (!WindowShouldClose()){
    BeginDrawing();
    ClearBackground(BLUE);
  
    DrawLineEx((Vector2){ 0, 0 }, (Vector2){ screenWidth, screenHeight }, 2.0f, RED);
    DrawLineEx((Vector2){ 0, screenHeight }, (Vector2){ screenWidth, 0 }, 2.0f, RED);
    DrawText("example base code template", 260, 400, 20, LIGHTGRAY);

    EndDrawing();

  }
    
  CloseWindow();
  return EXIT_SUCCESS;
}
