#include "raylib.h"
#include "game.hpp"

double lastUpdateTime = 0;
bool EventTriggered(double interval){
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval){
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}
int main(){
    const int width = 300;
    const int height = 600;
    const int offset = 10;

    Color darkBlue = {44,44,127,255};
    InitWindow(width,height,"Tetris");
    SetTargetFPS(60);
    Game game = Game();

    while(!WindowShouldClose()){
        game.HandleInput();
        if (EventTriggered(0.2)){
            game.MoveBlockDown();
        }
        BeginDrawing();
        ClearBackground(darkBlue);
        game.Draw();
        
        // Draw score
        DrawText(TextFormat("Score: %d", game.score), offset, offset, 20, WHITE);
        
        
        // Draw game over message
        if (game.gameOver){
            DrawText("GAME OVER", offset, height/2 - 30, 40, RED);
            DrawText("Press any key to restart", offset, height/2 + 10, 20, WHITE);
        }
        
        EndDrawing();
    }
    CloseWindow();
    
    return 0;
}