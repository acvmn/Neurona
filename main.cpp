#include "Language/main.hpp"

int main()
{
	Language language;
	Network network = language.init();
	language.learn(network, 8);
	language.loop(network, 8);
	return 0;
}