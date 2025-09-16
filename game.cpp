#include "game.hpp"
#include <random>
#include "blocks.hpp"

Game::Game()
:grid(Grid()),blocks(GetAllBlocks()),gameOver(false),score(0){
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
}
Block Game::GetRandomBlock(){
    if (blocks.empty()){
        blocks = GetAllBlocks();
    }
    int randomIndex = rand() % blocks.size() ;
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);

    return block;
}

std::vector<Block> Game::GetAllBlocks(){
    return {IBlock(), JBlock(), LBlock(), OBlock(), SBlock(), TBlock(), ZBlock()};
}
void Game::Draw(){
    grid.Draw();
    currentBlock.Draw();
    // Draw score
    DrawText(TextFormat("Score: %d", score), 10, 10, 20, WHITE);
}
void Game::HandleInput(){
    int keyPressed = GetKeyPressed();
    if (gameOver && keyPressed != 0){
        gameOver = false;
        Reset();
    }
    switch(keyPressed){
        case KEY_LEFT:MoveBlockLeft();break;
        case KEY_RIGHT:MoveBlockRight();break;
        case KEY_DOWN:MoveBlockDown();break;
        case KEY_UP:RotateBlock();break;
    }
}
void Game::MoveBlockLeft(){
    if (!gameOver){
        currentBlock.Move(0,-1);
        if (IsBlockOutside() || !BlockFits()){
            currentBlock.Move(0,1);
        }
    }
}
void Game::MoveBlockRight(){
    if (!gameOver){
        currentBlock.Move(0,1);
        if (IsBlockOutside()|| !BlockFits()){
            currentBlock.Move(0,-1);
        }
    }
}
void Game::MoveBlockDown(){
    if(!gameOver){
        currentBlock.Move(1,0);
        if (IsBlockOutside() || !BlockFits()){
            currentBlock.Move(-1,0);
            LockBlock();
        } else {
            UpdateScore(0, 1); // Award 1 point for moving down
        }
    }
}
bool Game::IsBlockOutside(){
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    for (auto item: tiles){
        if (grid.IsCellOutside(item.row,item.column)){
            return true;
        }
    }
    return false;
}
void Game::RotateBlock(){
    currentBlock.Rotate();
    if (IsBlockOutside()){
        currentBlock.UndoRotation();
    }
}
void Game::LockBlock(){
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    for (auto item: tiles){
        grid.grid[item.row][item.column] = currentBlock.id;
    }
    currentBlock = nextBlock;
    if (!BlockFits()){
        gameOver = true;
    }
    nextBlock = GetRandomBlock();
    int linesCleared = grid.ClearFullRows();
    UpdateScore(linesCleared, 0);
}
bool Game::BlockFits(){
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    for (Position item:tiles){
        if (grid.IsCellEmpty(item.row, item.column) == false){
            return false;
        }
    }
    return true;
} 
void Game::UpdateScore(int linesCleared, int moveDownPoints){
    // Points for clearing lines
    if (linesCleared > 0) {
        score += linesCleared * 100; // 100 points per line
        if (linesCleared == 4) {
            score += 400; // Bonus 400 points for clearing 4 lines at once (Tetris)
        }
    }
    // Points for moving down
    score += moveDownPoints;
}
void Game::Reset(){
    grid.Initialize();
    score = 0;
    gameOver = false;
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
}