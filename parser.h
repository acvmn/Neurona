#pragma once

class Parser
{
public:
	struct Line
	{
		int answer = 0;
		std::vector<float> data;
	};

	std::vector<Line> tasks;

	bool loaded = false;
	size_t size = 0;

	Parser(const std::string& name)
	{
		std::ifstream in;

		in.open(name.c_str());
		if (in.is_open())
		{
			std::string line;
			while (std::getline(in, line))
			{
				Line result;

				result.answer = line.front() - 48;
				int number = 0;

				size_t symbol = 1;
				while (symbol < line.length())
				{
					if (line[symbol] == ',')
					{
						result.data.push_back((float)(number / 256.0));
						number = 0;
						symbol++;
					}
					number *= 10;
					number += line[symbol] - 48;
					symbol++;
				}

				tasks.push_back(result);
				size++;
			}
			in.close();
			loaded = true;
		}
		else
		{
			std::cout << "[ERROR] " << __FUNCTION__ << ": Unsuccesfull reading from dataset\n";
		}
	}
};