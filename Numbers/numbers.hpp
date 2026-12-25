#pragma once

#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <random>
#include <bitset>
#include <SFML/Graphics.hpp>

#include "network.hpp"
#include "parser.hpp"
#include "window.hpp"

class Numbers
{
private:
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

	Network network;
public:
	Numbers() = default;

	Numbers(const std::string& save)
	{
		std::cout << "[INFO] Starting up network...\n";
		network = Network({ 784, 256, 10 }, 0.05f);
		std::cout << "[OK] Network was started\n";
		std::cout << "[INFO] Loading network...\n";
		std::cout << (network.load(save) ? "[OK] Network was loaded\n" : "[ERROR] Unsuccesfull loading network\n");
	}

	void learn(const std::string& dataset, const int& epochs)
	{
		std::cout << "[INFO] Loading dataset...\n";
		Parser parser(dataset, ',');
		if (parser.tasks.size() > 0)
		{
			std::cout << "[OK] Dataset was loaded\n";

			std::cout << "[INFO] Learning network...\n\n";
			size_t size = parser.size;

			int epoch = 0;
			while (epoch < epochs)
			{
				int line = 0;
				while (line < size)
				{
					std::vector<float> answers(10);
					Parser::Line task = parser.tasks[line];
					answers[task.answer] = 1;
					network.learn(task.data, answers, 1);
					line++;
				}

				std::cout << "[OK] Epoch: " << epoch + 1 << "...\n";
				network.save("Numbers/save.bin");
				epoch++;
			}

			std::cout << "[OK] Network was trained\n";
		}
	}

	void loop()
	{
		std::cout << "[INFO] Starting up main loop...\n\n";

		while (true)
		{
			Window window(28, 28, 16, 16, 64);
			network.think(window.get());
			std::cout << "[OK] Network say: " << result(network.get()) << std::endl;
		}
	}
};