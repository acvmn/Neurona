#pragma once

#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <random>
#include <bitset>
#include <map>
#include <cstdlib>

#include "network.hpp"
#include "parser.hpp"

#define EPOCHS 16
#define WINDOW 16
#define LETTERS 256

class Language
{
private:
	std::map<char, int> id;
	std::vector<char> chars;
	std::vector<int> data;

	std::ofstream out;
	std::ifstream in;
	Parser parser;
	Network network;

	std::string save;
	std::string dataset;
	bool loaded = false;
public:
	Language(const std::string& save, const std::string& vocab, const std::string& dataset)
	{
#ifdef _WIN32
		system("chcp 1251");
#endif
		Language::save = save;
		Language::dataset = dataset;

		std::cout << "[INFO] Loading vocab...\n";
		parser = Parser(vocab);
		std::cout << (parser.data.id.size() ? "[OK] Vocab was loaded\n" : (parser.read(dataset) and parser.create() and parser.save(vocab) ? "[OK] Vocab was created\n" : "[ERROR] Unsuccesfull loading vocab\n"));
		id = parser.data.id;
		chars = parser.data.chars;
		data = parser.data.data;

		std::cout << "[INFO] Starting up network...\n";
		network = Network({ WINDOW * (size_t)chars.size(), 256, (size_t)chars.size() }, 0.05f);
		std::cout << "[OK] Network was started\n";
		std::cout << "[INFO] Loading network...\n";
		std::cout << (network.load(save) ? "[OK] Network was loaded\n" : "[ERROR] Unsuccesfull loading network\n");
	}

	void learn()
	{
		std::cout << "[INFO] Loading dataset...\n";
		parser.read(dataset);
		parser.create();
		id = parser.data.id;
		chars = parser.data.chars;
		data = parser.data.data;
		std::cout << (parser.data.id.size() ? "[OK] Dataset was loaded\n" : "[ERROR] Unsuccesfull loading dataset\n");

		std::cout << "[INFO] Learning network...\n\n";

		int epoch = 0;
		while (epoch < EPOCHS)
		{
			int pos = 0;
			while (pos + WINDOW < data.size())
			{
				std::vector<float> inputs(WINDOW * chars.size(), 0.0f);
				int input = 0;
				while (input < WINDOW)
				{
					inputs[input * chars.size() + data[pos + input]] = 1.0f;
					input++;
				}

				std::vector<float> answers(chars.size(), 0.0f);
				answers[data[pos + WINDOW]] = 1.0f;

				network.learn(inputs, answers, 1);

				pos++;
			}

			std::cout << "[OK] Epoch: " << epoch + 1 << "...\n";
			network.save(save);
			epoch++;
		}
	}

	void loop()
	{
		std::cout << "[INFO] Starting up main loop...\n\n";

		while (true)
		{
			std::string input;
			std::getline(std::cin, input);
			std::cout << "\n";

			std::vector<int> window(WINDOW);

			size_t pos = 0;
			while (pos < input.size())
			{
				window.erase(window.begin());
				window.push_back(id.find(input[pos])->second);
				pos++;
			}

			int letter = 0;
			while (letter < LETTERS)
			{
				std::vector<float> inputs(WINDOW * chars.size(), 0.0f);
				int input = 0;
				while (input < WINDOW)
				{
					inputs[input * chars.size() + window[input]] = 1.0f;
					input++;
				}

				network.think(inputs);
				std::vector<float> output = network.get();

				static std::mt19937 rng(std::random_device{}());
				for (float& v : output)
				{
					v = v * v;
				}
				std::discrete_distribution<int> gen(output.begin(), output.end());
				int code = gen(rng);

				std::cout << chars[code] << std::flush;

				window.erase(window.begin());
				window.push_back(code);
				letter++;
			}

			std::cout << "\n\n";
		}
	}
};