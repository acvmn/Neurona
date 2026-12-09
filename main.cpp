#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <random>
#include <bitset>
#include <SFML/Graphics.hpp>

#include "parser.h"
#include "network.h"
#include "window.h"

#define EPOCHS 16

int main()
{
	std::cout << "[INFO] Starting up Neurona...\n";
	Network neurona({ 784, 64, 10 }, (float)0.05);
	std::cout << "[INFO] Loading Neurona...\n";
	if (neurona.load("save.net"))
	{
		std::cout << "[OK] Neurona was loaded\n";
	}

	std::cout << "[INFO] Loading dataset...\n";
	Parser parser("dataset.csv");
	std::cout << "[OK] Dataset was loaded\n";
	std::cout << "[INFO] Learning Neurona...\n";
	size_t size = parser.size;

	int epoch = 0;
	while (epoch < EPOCHS)
	{
 		int line = 0;
		while (line < size)
	 	{
	 		std::vector<float> answers(10);
			Parser::Line task = parser.tasks[line];
	 		answers[task.answer] = 1;
	 		neurona.learn(task.data, answers, 1);
	 		line++;
	 	}

	 	std::cout << "[INFO] Epoch: " << epoch + 1 << "...\n";
	 	neurona.save("save.net");
	 	epoch++;
	}

	std::cout << "[OK] Neurona was trained\n";
	std::cout << "[INFO] Starting up Window...\n";

	while (true)
	{
		Window window(28, 28, 20, 20, 25);
		std::cout << "[OK] Window was loaded\n";
		neurona.think(window.get());
		neurona.print();
	}

	return 0;
}