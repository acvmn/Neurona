#pragma once

class Parser
{
public:
	struct Line
	{
		Line() = default;

		int answer = 0;
		std::vector<float> data;
	};

	std::vector<Line> tasks;

	bool loaded = false;
	size_t size = 0;

	Parser() = default;

	Parser(const std::string& name, const char& separate)
	{
		std::ifstream in;

		in.open(name.c_str());
		if (in.is_open())
		{
			std::string line;
			while (std::getline(in, line))
			{
				std::stringstream stream(line);
				std::string token;
				Line result;

				int col = 0;
				while (std::getline(stream, token, separate))
				{
					col++;
					if (col == 1)
					{
						result.answer = std::stoi(token);
						continue;
					}
					result.data.push_back(std::stoi(token) / 256.0f);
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