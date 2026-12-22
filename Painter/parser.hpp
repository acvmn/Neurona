#pragma once

class Parser
{
private:
	uint32_t read(const uint8_t* p)
	{
		return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
	}

	void write(std::vector<uint8_t>& v, uint32_t x)
	{
		v.push_back(x & 0xFF);
		v.push_back((x >> 8) & 0xFF);
		v.push_back((x >> 16) & 0xFF);
		v.push_back((x >> 24) & 0xFF);
	}
public:
	Parser() = default;

	struct Image
	{
		Image() = default;

		int width = 0;
		int height = 0;
		std::vector<float> data;

		Image(int w, int h)
		{
			width = w;
			height = h;
		}
	};

	Image image;

	bool load(const std::string& path)
	{
		std::ifstream in(path, std::ios::binary);
		if (in.is_open())
		{
			std::vector<uint8_t> buffer((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

			uint32_t offset = read(&buffer[10]);

			int width = (int32_t)read(&buffer[18]);
			int height = (int32_t)read(&buffer[22]);

			uint32_t stride = (width * 3 + 3) & ~3;

			image = Image(width, height);

			int y = 0;
			while (y < height)
			{
				int row = height - 1 - y;

				int x = 0;
				while (x < width)
				{
					uint8_t r = buffer[offset + stride * row + (size_t)x * 3 + 2];
					uint8_t g = buffer[offset + stride * row + (size_t)x * 3 + 1];
					uint8_t b = buffer[offset + stride * row + (size_t)x * 3 + 0];

					image.data.push_back(r / 255.0f);
					image.data.push_back(g / 255.0f);
					image.data.push_back(b / 255.0f);
					x++;
				}
				y++;
			}
			return true;
		}
		else
		{
			std::cout << "[ERROR] " << __FUNCTION__ << ": Unsuccesfull reading from BMP\n";
			return false;
		}
	}

	bool save(const std::string& path, const Image& image)
	{
		std::ofstream out(path, std::ios::binary);
		if (out.is_open())
		{
			std::vector<uint8_t> buffer;

			uint32_t row = image.width * 3;
			uint32_t stride = (row + 3) & ~3;
			uint32_t padding = stride - row;
			uint32_t data_size = stride * image.height;
			uint32_t file_size = 54 + data_size;

			buffer.push_back('B');
			buffer.push_back('M');
			write(buffer, file_size);
			write(buffer, 0);
			write(buffer, 54);

			write(buffer, 40);
			write(buffer, (uint32_t)image.width);
			write(buffer, (uint32_t)image.height);
			buffer.push_back(1);
			buffer.push_back(0);
			buffer.push_back(24);
			buffer.push_back(0);
			write(buffer, 0);
			write(buffer, data_size);
			write(buffer, 2835);
			write(buffer, 2835);
			write(buffer, 0);
			write(buffer, 0);

			int y = image.height - 1;
			while (y >= 0)
			{
				int x = 0;
				while (x < image.width)
				{
					uint8_t r = (uint8_t)(image.data[(y * image.width + x) * 3 + 2] * 255.0f + 0.5f);
					uint8_t g = (uint8_t)(image.data[(y * image.width + x) * 3 + 1] * 255.0f + 0.5f);
					uint8_t b = (uint8_t)(image.data[(y * image.width + x) * 3 + 0] * 255.0f + 0.5f);

					buffer.push_back(r);
					buffer.push_back(g);
					buffer.push_back(b);
					x++;
				}

				int end = 0;
				while (end < padding)
				{
					buffer.push_back(0);
					end++;
				}
				y--;
			}

			out.write(reinterpret_cast<const char*>(buffer.data()), buffer.size());
			return true;
		}
		else
		{
			std::cout << "[ERROR] " << __FUNCTION__ << ": Unsuccesfull writting to BMP\n";
			return false;
		}
	}
};