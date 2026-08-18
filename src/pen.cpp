#include"pen.hpp"

Pen::Pen(){
	return;
}

Pen::~Pen(){
	return;
}

char Pen::getMode(){
	return mode;
}

void Pen::setMode(char modeChar){
	mode = modeChar;
}