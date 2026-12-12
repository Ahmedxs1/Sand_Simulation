#pragma once

enum class Mode {
    S,
    E,
    R
};

class Pen
{
private:
	Mode mode;
public:
	Pen();
	~Pen();
	
    void setMode(Mode mode);
	Mode getMode();

};
