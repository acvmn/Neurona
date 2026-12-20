#include "Painter/main.hpp"

int main()
{
	Painter painter("Painter/save.bin", 500, 420);
	painter.learn("Painter/dataset.bmp", 64);
	painter.gen("Painter/output.bmp");
	return 0;
}