#pragma once

#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <random>
#include <bitset>
#include <map>

#include "network.hpp"
#include "parser.hpp"

class Language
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

	std::map<std::string, int> id;
	std::vector<std::string> chars;
	std::vector<int> data;

	std::ofstream out;
	std::ifstream in;
	bool loaded = false;
public:
	Network init()
	{
		std::cout << "[INFO] Starting up Neurona...\n";
		Network neurona({ 64, 32, 16, 8 }, (float)0.05);
		std::cout << "[OK] Neurona was started\n";
		std::cout << "[INFO] Loading Neurona...\n";
		std::cout << (neurona.load("Language/save.net") ? "[OK] Neurona was loaded\n" : "");

		std::cout << "[INFO] Loading dataset...\n";
		Parser parser("Language/dataset.txt");
		id = parser.data.id;
		chars = parser.data.chars;
		data = parser.data.data;
		std::cout << (parser.loaded ? "[OK] Dataset was loaded\n" : "");
		std::cout << "[INFO] Loading vocab...\n";
		std::cout << (parser.load("Language/vocab.bin") ? "[OK] Vocab was loaded\n" : (parser.save("Language/vocab.bin") ? "[OK] Vocab was saved\n" : ""));

		return neurona;
	}

	void learn(Network& network, int window)
	{
		std::cout << "[INFO] Learning Neurona...\n\n";
		int epoch = 0;
		while (epoch < 128)
		{
			int pos = 0;
			while (pos + window < data.size())
			{
				int shift = 0;
				std::vector<float> inputs;
				while (shift < window)
				{
					int bit = 8;
					while (bit > 0)
					{
						bit--;
						inputs.push_back((float)((data[pos + shift] >> bit) & 1));
					}
					shift++;
				}

				std::vector<float> answers;
				int bit = 8;
				while (bit > 0)
				{
					bit--;
					answers.push_back((float)((data[pos + shift] >> bit) & 1));
				}

				network.learn(inputs, answers, 1);

				pos++;
			}

			std::cout << "[OK] Epoch: " << epoch + 1 << "...\n";
			network.save("Language/save.net");
			epoch++;
		}
	}

	void loop(Network& network, int window)
	{
		std::cout << "[INFO] Starting up main loop...\n\n";
		setlocale(LC_ALL, "");

		while (true)
		{
			std::string input;
			std::getline(std::cin, input);

			int space = id.count(" ") ? id.at(" ") : 0;
			std::vector<int> ctx(window, space);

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
				std::vector<float> inputs;
				for (int code : ctx)
				{
					int bit = 8;
					while (bit > 0)
					{
						bit--;
						inputs.push_back((int)((code >> bit) & 1));
					}
				}

				network.think(inputs);
				std::vector<float> output = network.get();

				int code = 0;
				for (float v : output)
				{
					code = (code << 1) | (v > 0.5f ? 1 : 0);
				}

				if (code >= (int)chars.size())
				{
					code = space;
				}

				if (chars[code] == "\n")
				{
					break;
				}

				std::cout << chars[code] << std::flush;
				result += chars[code];

				ctx.erase(ctx.begin());
				ctx.push_back(code);
				letter++;
			}

			std::cout << "\n";
		}
	}
};