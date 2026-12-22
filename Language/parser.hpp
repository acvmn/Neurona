#pragma once

#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

class Parser
{
public:
	struct Data
	{
		Data() = default;

		std::map<char, int> id;
		std::vector<char> chars;
		std::vector<int> data;
	};

	Data data;
	std::string content;
	bool loaded = false;

	Parser() = default;

	Parser(const std::string& name)
	{
		loaded = load(name);
	}

	static std::vector<char> split(const std::string& text)
	{
		std::vector<char> result;
		size_t pos = 0;
		while (pos < text.size())
		{
			result.push_back(text[pos]);
			pos++;
		}
		return result;
	}

	bool create()
	{
		data = Data();
		for (const char& ch : split(content))
		{
			if (data.id.count(ch) == 0)
			{
				data.id[ch] = (int)data.chars.size();
				data.chars.push_back(ch);
			}
			data.data.push_back(data.id[ch]);
		}

		return true;
	}

	bool save(const std::string& vocab)
	{
		std::ofstream out(vocab.c_str(), std::ios::binary);
		if (out.is_open())
		{
			uint32_t count = (uint32_t)data.chars.size();
			out.write(reinterpret_cast<const char*>(&count), sizeof(count));
			for (const char& letter : data.chars)
			{
				out.write(reinterpret_cast<const char*>(&letter), sizeof(letter));
			}
			out.close();
			return true;
		}
		else
		{
			std::cout << "[ERROR] " << __FUNCTION__ << ": Unsuccesfull saving vocab\n";
			return false;
		}
	}

	bool load(const std::string& vocab)
	{
		std::ifstream in(vocab, std::ios::binary);
		if (in.is_open())
		{
			Data result;
			uint32_t count = 0;
			in.read(reinterpret_cast<char*>(&count), sizeof(count));

			uint32_t step = 0;
			while (step < count)
			{
				char letter;
				in.read(&letter, sizeof(letter));
				result.id[letter] = (int)step;
				result.chars.push_back(letter);
				step++;
			}

			for (const char& ch : split(content))
			{
				auto it = result.id.find(ch);
				if (it != result.id.end())
				{
					result.data.push_back(it->second);
				}
			}

			data = result;
			in.close();
			return true;
		}
		else
		{
			std::cout << "[ERROR] " << __FUNCTION__ << ": Unsuccesfull loading vocab\n";
			return false;
		}
	}

	bool read(const std::string& name)
	{
		std::ifstream in(name.c_str());
		if (in.is_open())
		{
			content.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
			in.close();
			return true;
		}
		else
		{
			std::cout << "[ERROR] " << __FUNCTION__ << ": Unsuccesfull reading from dataset\n";
			return false;
		}
	}
};