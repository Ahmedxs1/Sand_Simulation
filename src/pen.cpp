#include"pen.hpp"

Pen::Pen(){
	return;
}

Pen::~Pen(){
	return;
}

Mode Pen::getMode(){
	return mode;
}

void Pen::setMode(Mode mode){
	this->mode = mode;
}
