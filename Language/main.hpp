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

#define EPOCHS 4
#define WINDOW 8

class Language
{
private:
	std::map<std::string, int> id;
	std::vector<std::string> chars;
	std::vector<int> data;

	std::ofstream out;
	std::ifstream in;
	bool loaded = false;
public:
	Network init()
	{
		system("chcp 1251");

		std::cout << "[INFO] Loading vocab...\n";
		Parser parser("Language/vocab.bin");
		std::cout << (parser.loaded ? "[OK] Vocab was loaded\n" : (parser.read("Language/dataset.txt") and parser.save() ? "[OK] Vocab was created\n" : ""));
		id = parser.data.id;
		chars = parser.data.chars;
		data = parser.data.data;

		std::cout << "[INFO] Starting up Neurona...\n";
		Network neurona({ WINDOW * (size_t)chars.size(), 128, (size_t)chars.size() }, 0.05f);
		std::cout << "[OK] Neurona was started\n";
		std::cout << "[INFO] Loading Neurona...\n";
		std::cout << (neurona.load("Language/save.bin") ? "[OK] Neurona was loaded\n" : "");

		return neurona;
	}

	void learn(Network& network)
	{
		std::cout << "[INFO] Loading dataset...\n";
		Parser parser("Language/vocab.bin");
		parser.read("Language/dataset.txt");
		id = parser.data.id;
		chars = parser.data.chars;
		data = parser.data.data;
		std::cout << (parser.loaded ? "[OK] Dataset was loaded\n" : "");

		std::cout << "[INFO] Learning Neurona...\n\n";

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
			network.save("Language/save.bin");
			epoch++;
		}
	}

	void loop(Network& network)
	{
		std::cout << "[INFO] Starting up main loop...\n\n";

		while (true)
		{
			std::string input;
			std::getline(std::cin, input);
			std::cout << "\n";

			int space = id.count(" ") ? id.at(" ") : 0;
			std::vector<int> ctx(WINDOW, space);

			size_t pos = 0;
			while (pos < input.size())
			{
				size_t len = 1;
				while (pos + len < input.size() and (input[pos + len] & 192) == 128)
				{
					len++;
				}
				auto it = id.find(input.substr(pos, len));
				pos += len;

				if (it == id.end())
				{
					continue;
				}
				ctx.erase(ctx.begin());
				ctx.push_back(it->second);
			}

			std::string result;
			int letter = 0;
			while (letter < 256)
			{
				std::vector<float> inputs(WINDOW * chars.size(), 0.0f);
				int input = 0;
				while (input < WINDOW)
				{
					inputs[input * chars.size() + ctx[input]] = 1.0f;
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

				if (code >= (int)chars.size())
				{
					code = space;
				}

				std::cout << chars[code] << std::flush;
				result += chars[code];

				ctx.erase(ctx.begin());
				ctx.push_back(code);
				letter++;
			}

			std::cout << "\n\n";
		}
	}
};