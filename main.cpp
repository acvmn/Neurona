#include "Painter/painter.hpp"

int main()
{
	Painter painter("Painter/save.bin", "Painter/param.bin");
	// painter.learn("Painter/dataset.bmp", 128);
	painter.gen("Painter/output.bmp");
	return 0;
}