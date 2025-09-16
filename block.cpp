#include "block.hpp"

Block::Block()
:cellSize(30),rotationState(0),colors(GetCellColors()),RowOffset(0),ColumnOffset(0){

}
void Block::Draw(){
    std::vector<Position> tiles = GetCellPositions();
    for (Position item: tiles){
        DrawRectangle(item.column * cellSize + 1,item.row*cellSize + 1,cellSize - 1, cellSize - 1, colors[id]);
    }
}
void Block::Move(int rows, int columns){
    RowOffset += rows;
    ColumnOffset += columns;
}
std::vector<Position> Block::GetCellPositions(){
    std::vector<Position> tiles = cells[rotationState];
    std::vector<Position> movedTiles;
    for (Position item: tiles){
        Position newPos = Position (item.row + RowOffset, item.column + ColumnOffset);
        movedTiles.push_back(newPos);
    }
    return movedTiles;
}
void Block::Rotate(){
    rotationState ++;
    if (rotationState == (int)cells.size()){
        rotationState = 0;
    }
}
void Block::UndoRotation(){
    rotationState --;
    if (rotationState == -1){
        rotationState = cells.size() - 1;
    }
}