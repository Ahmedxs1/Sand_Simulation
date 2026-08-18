#include<raylib.h>
#include"grid.hpp"
#include<iostream>
#include"pen.hpp"


int main(){	
	InitWindow(1280, 720, "Interravtice Grid");
	SetTargetFPS(160);

	Grid grid;
	Pen pen;
	pen.setMode('R');

	float accumulator = 0.0f;
	const float STEP = 1.0f / 60.0f;


	while(!WindowShouldClose()){
		accumulator += GetFrameTime();
    	while(accumulator >= STEP){
        	grid.apply_gravity();
        	accumulator -= STEP;
    	}
		// Event Handling

		if(IsKeyPressed(KEY_S)){pen.setMode('S');} // S for sand
		if(IsKeyPressed(KEY_R)){pen.setMode('R');} // R for rock
		if(IsKeyPressed(KEY_E)){pen.setMode('E');} // E for erase

		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
			Vector2 pos = GetMousePosition();
			int i = pos.y / grid.get_cell_size();
			int j = pos.x / grid.get_cell_size();
			char mode = pen.getMode();
			if(mode == 'E'){
				grid.delete_rock(i, j);	
			}else if(grid.peek_to_cell(i, j) == 'N'){
				grid.add_particle(mode, i, j);
			}
		}
		if(IsKeyPressed(KEY_UP)){
			grid.reset_grid();
		}

		// grid.apply_gravity();

		// Drawing
		BeginDrawing();
			ClearBackground(BLACK);
			grid.draw();
			grid.drawText(pen.getMode());
		EndDrawing();
	}
	CloseWindow();
	return 0;
}