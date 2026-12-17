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
private:
	std::string vocab;
public:
	struct Data
	{
		std::map<std::string, int> id;
		std::vector<std::string> chars;
		std::vector<int> data;
	};

	Data data;
	std::string content;
	bool loaded = false;

	Parser(const std::string& name)
	{
		vocab = name;
		loaded = load();
	}

	static std::vector<std::string> split(const std::string& text)
	{
		std::vector<std::string> result;
		size_t pos = 0;
		while (pos < text.size())
		{
			size_t len = 1;
			while (pos + len < text.size() and (text[pos + len] & 192) == 128)
			{
				len++;
			}
			result.push_back(text.substr(pos, len));
			pos += len;
		}
		return result;
	}

	bool create()
	{
		data = Data();
		for (const std::string& ch : split(content))
		{
			if (ch.size() > 4)
			{
				std::cout << "[ERROR] " << __FUNCTION__ << ": Dataset is not correct format\n";
				return false;
			}
			if (data.id.count(ch) == 0)
			{
				data.id[ch] = (int)data.chars.size();
				data.chars.push_back(ch);
			}
			data.data.push_back(data.id[ch]);
		}

		return true;
	}

	bool save()
	{
		std::ofstream out(vocab.c_str(), std::ios::binary);
		if (out.is_open())
		{
			uint32_t count = (uint32_t)data.chars.size();
			out.write(reinterpret_cast<const char*>(&count), sizeof(count));
			for (const std::string& letter : data.chars)
			{
				uint32_t len = (uint32_t)letter.size();
				out.write(reinterpret_cast<const char*>(&len), sizeof(len));
				out.write(letter.data(), len);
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

	bool load()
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
				uint32_t len = 0;
				if (!in.read(reinterpret_cast<char*>(&len), sizeof(len)) or len == 0 or len > 4)
				{
					std::cout << "[ERROR] " << __FUNCTION__ << ": Unsuccesfull loading vocab\n";
					return false;
				}

				std::string letter(len, '\0');
				if (!in.read(&letter[0], len) or result.id.count(letter))
				{
					std::cout << "[ERROR] " << __FUNCTION__ << ": Unsuccesfull loading vocab\n";
					return false;
				}

				result.id[letter] = (int)step;
				result.chars.push_back(letter);
				step++;
			}

			for (const std::string& ch : split(content))
			{
				auto it = result.id.find(ch);
				if (it != result.id.end())
				{
					result.data.push_back(it->second);
				}
			}

			data = result;
			loaded = true;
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
			loaded = create();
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
