#include "Language/main.hpp"

int main()
{
	Language language;
	Network network = language.init();
	// language.learn(network);
	language.loop(network);
	return 0;
}