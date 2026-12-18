#include "Language/main.hpp"

int main()
{
	Language language("Language/save.bin", "Language/vocab.bin", "Language/dataset.txt");
	// language.learn();
	language.loop();
	return 0;
}