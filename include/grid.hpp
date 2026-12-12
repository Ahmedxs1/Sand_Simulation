#pragma once

#include <random>

enum class Mode;

class Grid{
private:
	int rows; int cols;
	char** cells;
	int cell_size;
	int windowWidth; int windowHeight;
	void init_grid();
	int random_sign(); std::mt19937 gen{std::random_device{}()};
public:
	Grid();
	~Grid();
	void draw();
	void add_particle(Mode pen_mode , int row, int col);
	void delete_rock(int row, int col);
	int get_cell_size();
	void reset_grid();
	void apply_gravity();
	void drawText(char penMode);
	char peek_to_cell(int i, int j);
};
