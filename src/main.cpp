#include<raylib.h>
#include"grid.hpp"
#include<iostream>
#include"pen.hpp"


const float STEP = 1.0f / 60.0f;

int main(){	
	InitWindow(1280, 720, "Interravtice Grid");
	SetTargetFPS(240);

	Grid grid;
	Pen pen;
	pen.setMode(Mode::R);

	float accumulator = 0.0f;


	while(!WindowShouldClose()){
		accumulator += GetFrameTime();
    	while(accumulator >= STEP){
        	grid.apply_gravity();
        	accumulator -= STEP;
    	}
		// Event Handling

		if(IsKeyPressed(KEY_S)){pen.setMode(Mode::S);} // S for sand
		if(IsKeyPressed(KEY_R)){pen.setMode(Mode::R);} // R for rock
		if(IsKeyPressed(KEY_E)){pen.setMode(Mode::E);} // E for erase

		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
			Vector2 pos = GetMousePosition();
			int i = pos.y / grid.get_cell_size();
			int j = pos.x / grid.get_cell_size();
			Mode mode = pen.getMode();
			if(mode == Mode::E){
				grid.delete_rock(i, j);	
			}else if(grid.peek_to_cell(i, j) == 'N'){
				grid.add_particle(mode, i, j);
			}
		}
		if(IsKeyPressed(KEY_UP)){
			grid.reset_grid();
		}

        char pen_mode;
        switch (pen.getMode()) {
            case Mode::E :
                pen_mode = 'E';
                break;
            case Mode::R:
                pen_mode = 'R';
                break;
            case Mode::S :
                pen_mode = 'S';
                break;
        }


		// Drawing
		BeginDrawing();
			grid.draw();
			grid.drawText(pen_mode);
		EndDrawing();
	}
	CloseWindow();
	return 0;
}
