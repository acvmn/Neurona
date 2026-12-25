#include "Language/language.hpp"

int main()
{
	Language language("Language/save.bin", "Language/vocab.bin", "Language/dataset.txt");
	language.loop();
	return 0;
}