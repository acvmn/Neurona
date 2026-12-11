#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <random>
#include <bitset>
#include <SFML/Graphics.hpp>

#include "parser.hpp"
#include "network.hpp"
#include "window.hpp"

#define EPOCHS 32

Network init()
{
	std::cout << "[INFO] Starting up Neurona...\n";
	Network neurona({ 784, 256, 10 }, (float)0.05);
	std::cout << "[OK] Neurona was started\n";
	std::cout << "[INFO] Loading Neurona...\n";
	if (neurona.load("save.net"))
	{
		std::cout << "[OK] Neurona was loaded\n";
	}
	return neurona;
}

void learn(Network& neurona)
{
	std::cout << "[INFO] Loading dataset...\n";
	Parser parser("");
	if (parser.loaded)
	{
		std::cout << "[OK] Dataset was loaded\n";

		std::cout << "[INFO] Learning Neurona...\n\n";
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

			std::cout << "[OK] Epoch: " << epoch + 1 << "...\n";
			neurona.save("save.net");
			epoch++;
		}

		std::cout << "[OK] Neurona was trained\n";
	}
}

int result(const std::vector<float>& result)
{
	int max = 0;
	for (float output : result)
	{
		if (output > max)
		{
			auto pos = std::find(result.begin(), result.end(), *std::max_element(result.begin(), result.end()));
			max = (int)std::distance(result.begin(), pos);
		}
	}
	return max;
}

void loop(Network& neurona)
{
	std::cout << "[INFO] Starting up main loop...\n\n";

	while (true)
	{
		Window window(28, 28, 16, 16, 64);
		neurona.think(window.get());
		std::cout << "[OK] Neurona say: " << result(neurona.get()) << std::endl;
	}
}

int main()
{
	Network neurona = init();
	learn(neurona);
	loop(neurona);
	return 0;
}