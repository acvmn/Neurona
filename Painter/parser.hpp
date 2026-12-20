#pragma once

class Parser
{
private:
	uint16_t rd16(const uint8_t* p)
	{
		return (uint16_t)(p[0] | (p[1] << 8));
	}

	uint32_t rd32(const uint8_t* p)
	{
		return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
	}

	void wr16(std::vector<uint8_t>& v, uint16_t x)
	{
		v.push_back(x & 0xFF);
		v.push_back((x >> 8) & 0xFF);
	}

	void wr32(std::vector<uint8_t>& v, uint32_t x)
	{
		int count = 0;
		while (count < 4)
		{
			v.push_back((x >> (8 * count)) & 0xFF);
			count++;
		}
	}
public:
	struct Image
	{
		int width = 0;
		int height = 0;
		int channels = 0;
		std::vector<float> data;

		Image() = default;

		Image(int w, int h, int c)
		{
			width = w;
			height = h;
			channels = c;
			data = std::vector<float>((size_t)w * h * c, 0.0f);
		}

		float at(int x, int y, int c = 0) const
		{
			return data[((size_t)y * width + x) * channels + c];
		}

		float& at(int x, int y, int c = 0)
		{
			return data[((size_t)y * width + x) * channels + c];
		}
	};

	bool load(const std::string& path, Image& img, bool grayscale = false)
	{
		std::ifstream file(path, std::ios::binary);
		if (file.is_open())
		{
			std::vector<uint8_t> buf((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

			uint32_t dataOffset = rd32(&buf[10]);
			uint32_t dibSize = rd32(&buf[14]);

			int width = (int32_t)rd32(&buf[18]);
			int height = (int32_t)rd32(&buf[22]);
			int bpp = rd16(&buf[28]);
			uint32_t compression = rd32(&buf[30]);
			uint32_t colorsUsed = rd32(&buf[46]);

			bool bottomUp = height > 0;
			if (height < 0) height = -height;

			std::vector<uint8_t> palette;
			if (bpp == 8)
			{
				uint32_t count = colorsUsed ? colorsUsed : 256;
				size_t palStart = 14 + dibSize;
				palette.assign(buf.begin() + palStart, buf.begin() + palStart + (size_t)count * 4);
			}

			size_t stride = (((size_t)width * bpp + 31) / 32) * 4;

			img = Image(width, height, grayscale ? 1 : 3);

			int y = 0;
			while (y < height)
			{
				int srcRow = bottomUp ? (height - 1 - y) : y;
				const uint8_t* row = &buf[dataOffset + stride * srcRow];

				int x = 0;
				while (x < width)
				{
					uint8_t r, g, b;
					if (bpp == 8)
					{
						const uint8_t* p = &palette[(size_t)row[x] * 4];
						if ((size_t)row[x] * 4 + 3 >= palette.size()) { r = g = b = 0; }
						else { b = p[0]; g = p[1]; r = p[2]; }
					}
					else
					{
						const uint8_t* p = row + (size_t)x * (bpp / 8);
						b = p[0]; g = p[1]; r = p[2];
					}

					if (grayscale)
					{
						img.at(x, y, 0) = (0.299f * r + 0.587f * g + 0.114f * b) / 255.0f;
					}
					else
					{
						img.at(x, y, 0) = r / 255.0f;
						img.at(x, y, 1) = g / 255.0f;
						img.at(x, y, 2) = b / 255.0f;
					}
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

	bool save(const std::string& path, const Image& img)
	{
		size_t stride = ((size_t)img.width * 3 + 3) & ~(size_t)3;
		uint32_t pixelBytes = (uint32_t)(stride * img.height);

		std::vector<uint8_t> out;
		out.reserve(54 + pixelBytes);

		out.push_back('B');
		out.push_back('M');
		wr32(out, 54 + pixelBytes);
		wr32(out, 0);
		wr32(out, 54);

		wr32(out, 40);
		wr32(out, (uint32_t)img.width);
		wr32(out, (uint32_t)img.height);
		wr16(out, 1);
		wr16(out, 24);
		wr32(out, 0);
		wr32(out, pixelBytes);
		wr32(out, 2835);
		wr32(out, 2835);
		wr32(out, 0);
		wr32(out, 0);

		auto toByte = [](float v) -> uint8_t
		{
			v = std::min(1.0f, std::max(0.0f, v));
			return (uint8_t)(v * 255.0f + 0.5f);
		};

		int y = img.height - 1;
		while (y >= 0)
		{
			size_t written = 0;
			int x = 0;
			while (x < img.width)
			{
				uint8_t r, g, b;
				if (img.channels == 1)
				{
					r = g = b = toByte(img.at(x, y, 0));
				}
				else
				{
					r = toByte(img.at(x, y, 0));
					g = toByte(img.at(x, y, 1));
					b = toByte(img.at(x, y, 2));
				}

				out.push_back(b);
				out.push_back(g);
				out.push_back(r);
				written += 3;
				x++;
			}

			while (written < stride)
			{
				out.push_back(0);
				written++;
			}

			y--;
		}

		std::ofstream file(path, std::ios::binary);
		if (file.is_open())
		{
			file.write(reinterpret_cast<const char*>(out.data()), out.size());
			file.close();
			return true;
		}
		else
		{
			std::cout << "[ERROR] " << __FUNCTION__ << ": Unsuccesfull writing to BMP\n";
			return false;
		}
	}
};