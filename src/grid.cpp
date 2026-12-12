#include"grid.hpp"
#include"pen.hpp"
#include<raylib.h>
#include<iostream>
#include <random>

Grid::Grid(){
	// rows = 90;
	// cols = 160;
	windowHeight = 720;
	windowWidth = 1280;
	cell_size = 8;
	rows = windowHeight / cell_size;   
	cols = windowWidth / cell_size;  
	init_grid();	
}

Grid::~Grid(){
	for(int i = 0; i<rows; i++){
		delete[] cells[i];
	}
	delete[] cells;
}

void Grid::init_grid(){
	cells = new char*[rows];
	for(int i = 0; i<rows; i++){
		cells[i] = new char[cols];
	}

	reset_grid();
	
}

void Grid::draw() {
	// Color color = { 50, 175, 50, 255 };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
        	Color color = GRAY;
        	if(cells[i][j] == 'S'){color = BEIGE;}
        	else if(cells[i][j] == 'R'){color = DARKGRAY;}
            DrawRectangle(j * cell_size, i * cell_size, cell_size - 0, cell_size - 0, color);
        }
    }
}

void Grid::drawText(char penMode){
	// DrawText(GetFPS(), 20, 20, 30, GREEN);
	DrawFPS(10, windowHeight - 25);

	DrawText("Sand Simulation", windowWidth / 2 - 235, 60, 70, BLUE);

	DrawText("Press R to place Rock", 20, 30, 20, GREEN);
    DrawText("Press S to place Sand", 20, 55, 20, GREEN);
    DrawText("Press E to Erase", 20, 80, 20, GREEN);
    DrawText("Press KEY UP to Reset", 20, 105, 20, GREEN);

    std::string currentModeMessage;
    if(penMode == 'R'){currentModeMessage = "Place Rocks";}
    else if(penMode == 'E'){currentModeMessage = "Delete Rocks";}
    else if(penMode == 'S'){currentModeMessage = "Place Sand";}

    DrawText(currentModeMessage.c_str(), windowWidth - 210, 30, 30, GREEN);



}

void Grid::add_particle(Mode pen_mode , int row, int col){
    if(row < 0 || row >= rows || col < 0 || col >= cols) return;
    char particle;
    switch (pen_mode) {
        case Mode::S:    
            cells[row][col] = 'S';
            break;
        case Mode::R:
            cells[row][col] = 'R';
            break;

    }
}

void Grid::delete_rock(int row, int col){
	if(row < 0 || row >= rows || col < 0 || col >= cols || cells[row][col] != 'R') return;
	cells[row][col] = 'N';
}

int Grid::get_cell_size(){
	return cell_size;
}

void Grid::reset_grid(){
	for(int i = 0; i<rows; i++){
		for(int j = 0; j<cols; j++){
			cells[i][j] = 'N';
		}
	}
}

void Grid::apply_gravity(){
	for(int i = rows - 2; i >= 0; i--){
		for(int j = 0; j<cols; j++){
			if(cells[i][j] == 'S' && i < rows - 1 ){
				if(cells[i + 1][j] == 'N'){
					cells[i][j] = 'N';
					cells[i + 1][j] = 'S';
				}else if(j > 0 && j<cols - 1 && cells[i+1][j+1] == 'N' && cells[i+1][j-1] == 'N' && cells[i][j+1] == 'N' && cells[i][j-1] == 'N'){
					cells[i][j] = 'N';
					cells[i+1][j+random_sign()] = 'S';
				}else if(j > 0 && j<cols - 1 && cells[i+1][j+1] == 'N' && cells[i][j+1] == 'N'){
					cells[i][j] = 'N';
					cells[i+1][j+1] = 'S';
				}else if(j > 0 && j<cols - 1 && cells[i+1][j-1] == 'N' && cells[i][j-1] == 'N'){
					cells[i][j] = 'N';
					cells[i+1][j-1] = 'S';
				}
			}

		}
	}
}

int Grid::random_sign(){
    std::uniform_int_distribution<int> dist(0, 1);
    return dist(gen) == 0 ? -1 : 1;
}

char Grid::peek_to_cell(int i, int j){
    if(i < 0 || i >= rows || j < 0 || j >= cols) return 'N';
    return cells[i][j];
}
