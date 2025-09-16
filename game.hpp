#pragma once 
#include <vector>
#include "grid.hpp"
#include "block.hpp"

class Game{
    public:
        Game();
        Block GetRandomBlock();
        std::vector<Block> GetAllBlocks();
        void Draw();
        void HandleInput();
        void MoveBlockLeft();
        void MoveBlockRight();
        void MoveBlockDown();
        void RotateBlock();
        void LockBlock();
        bool IsBlockOutside();
        bool BlockFits();
        void Reset();
        Grid grid;
        int score;
        bool gameOver;

    private:
        Block currentBlock;
        Block nextBlock;
        std::vector<Block> blocks;
        void UpdateScore(int linesCleared, int moveDownPoints);
};