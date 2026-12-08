#include <vector>
#include <fstream>
#include <iostream>
#include <string>
#include <random>
#include <bitset>
#include <SFML/Graphics.hpp>

#include "teacher.h"
#include "network.h"
#include "window.h"

#define EPOCHS 10

int main()
{
	std::cout << "Starting up Neurona...\n";
	Network neurona({ 784, 64, 10 }, 0.001);
	std::cout << "Loading Neurona...\n";
	neurona.load("save.net");

	std::cout << "Loading dataset...\n";
	Teacher teacher("dataset.csv");
	std::cout << "Learning Neurona...\n";
	size_t size = teacher.size;

	int epoch = 0;
	while (epoch < EPOCHS)
	{
		int line = 0;
		while (line < size)
		{
			std::vector<double> answers(10);
			Teacher::Line task = teacher.tasks[line];
			answers[task.answer] = 1;
			neurona.learn(task.data, answers, 1);
			line++;
		}

		std::cout << "Epoch: " << epoch << "...\n";
		neurona.save("save.net");
		epoch++;
	}

	while (true)
	{
		std::cout << "Restart Window...\n";
		Window window(28, 28, 20, 20, 25);
		neurona.think(window.get());
		neurona.print();
	}

	return 0;
}