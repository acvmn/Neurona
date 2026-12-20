#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>
#include <cmath>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <random>
#include <bitset>
#include <numeric>

#include "parser.hpp"
#include "network.hpp"

class Painter
{
private:
    std::vector<float> features(float x, float y) const
    {
        std::vector<float> f = { x, y };
        int count = 0;
        while (count < 4)
        {
            float w = 3.14159265f * float(1 << count);
            f.push_back(std::sin(w * x));
            f.push_back(std::cos(w * x));
            f.push_back(std::sin(w * y));
            f.push_back(std::cos(w * y));
            count++;
        }
        return f;
    }

    Parser parser;
    Parser::Image in;
    Parser::Image out;
    Network network;
    std::string save;
    std::string param;
public:
    Painter(const std::string& save, const std::string& param)
	{
        std::cout << "[INFO] Starting up Neurona...\n";
        network = Network({ 18, 64, 64, 3 }, 0.1f);
        Painter::save = save;
        Painter::param = param;
        std::cout << "[OK] Neurona was started\n";
        std::cout << "[INFO] Loading Neurona...\n";
        std::cout << (network.load(save) ? "[OK] Neurona was loaded\n" : "");
	}

    void learn(const std::string& dataset, const int& epochs)
    {
        std::cout << "[INFO] Loading dataset...\n";
        std::cout << (parser.load(dataset, in) ? "[OK] Dataset was loaded\n" : "");

        std::vector<int> order(in.width * in.height);
        std::iota(order.begin(), order.end(), 0);
        std::mt19937 rng(42);

        std::cout << "[INFO] Learning Neurona...\n\n";

        int epoch = 0;
        while (epoch < epochs)
        {
            std::shuffle(order.begin(), order.end(), rng);
            for (int i : order)
            {
                float x = (i % in.width) / float(in.width - 1);
                float y = (i / in.width) / float(in.height - 1);
                size_t p = (size_t)i * 3;
                std::vector<float> target = { in.data[p], in.data[p + 1], in.data[p + 2] };
                network.learn(features(x, y), target, 1);
            }

            std::cout << "[OK] Epoch: " << epoch + 1 << "...\n";
            network.save(save);
            epoch++;
        }

        std::cout << "[OK] Neurona was trained\n";
        std::cout << "[INFO] Saving param...\n";

        std::ofstream out;
        out.open(param.c_str(), std::ios::binary);
        if (out.is_open())
        {
            out.write(reinterpret_cast<const char*>(&in.width), sizeof(in.width));
            out.write(reinterpret_cast<const char*>(&in.height), sizeof(in.height));
            out.close();
            std::cout << "[OK] Success writing to param\n";
        }
        else
        {
            std::cout << "[ERROR] " << __FUNCTION__ << ": Unsuccesfull writing to param\n";
        }
    }

    void gen(const std::string& output)
    {
        std::cout << "\n[INFO] Reading from param...\n";

        int width = 0;
        int height = 0;

        std::ifstream in;
        in.open(param.c_str(), std::ios::binary);
        if (in.is_open())
        {
            in.read(reinterpret_cast<char*>(&width), sizeof(width));
            in.read(reinterpret_cast<char*>(&height), sizeof(height));
            in.close();
            std::cout << "[OK] Success reading from param\n";
        }
        else
        {
            std::cout << "[ERROR] " << __FUNCTION__ << ": Unsuccesfull reading from param\n";
        }

        out = Parser::Image(width, height, 3);
        std::cout << "[INFO] Generating...\n";

        int y = 0;
        while (y < height)
        {
            int x = 0;
            while (x < width)
            {
                network.think(features(x / float(out.width - 1), y / float(out.height - 1)));
                std::vector<float> o = network.get();
                out.at(x, y, 0) = o[0];
                out.at(x, y, 1) = o[1];
                out.at(x, y, 2) = o[2];
                x++;
            }
            y++;
        }

        parser.save(output, out);
        std::cout << "[OK] Generated\n";
    }
};