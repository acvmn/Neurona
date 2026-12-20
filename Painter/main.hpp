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
        for (int k = 1; k <= 4; k++)
        {
            float w = 3.14159265f * float(1 << k);
            f.push_back(std::sin(w * x));
            f.push_back(std::cos(w * x));
            f.push_back(std::sin(w * y));
            f.push_back(std::cos(w * y));
        }
        return f;
    }

    Parser parser;
    Parser::Image in;
    Parser::Image out;
    Network network;

    unsigned long long width = 0;
    unsigned long long height = 0;

    std::string save;
public:
    Painter(const std::string& name, const unsigned long long& w, const unsigned long long& h)
	{
        std::cout << "[INFO] Starting up Neurona...\n";
        width = w;
        height = h;
        network = Network({ 18, 64, 64, 3 }, 0.1f);
        out = Parser::Image(width, height, 3);
        save = name;
        std::cout << "[OK] Neurona was started\n";
        std::cout << "[INFO] Loading Neurona...\n";
        std::cout << (network.load(save) ? "[OK] Neurona was loaded\n" : "");
	}

    void learn(const std::string& dataset, const int& epochs)
    {
        std::cout << "[INFO] Loading dataset...\n";
        std::cout << (parser.load(dataset, in, false) ? "[OK] Dataset was loaded\n" : "");

        if (in.width != (int)width || in.height != (int)height)
        {
            std::cout << "[ERROR] " << __FUNCTION__ << ": Image size mismatch\n";
            return;
        }

        std::vector<int> order(width * height);
        std::iota(order.begin(), order.end(), 0);
        std::mt19937 rng(42);

        std::cout << "[INFO] Learning Neurona...\n\n";

        int epoch = 0;
        while (epoch < epochs)
        {
            std::shuffle(order.begin(), order.end(), rng);
            for (int i : order)
            {
                float x = (i % width) / float(width - 1);
                float y = (i / width) / float(height - 1);
                size_t p = (size_t)i * 3;
                std::vector<float> target = { in.data[p], in.data[p + 1], in.data[p + 2] };
                network.learn(features(x, y), target, 1);
            }

            std::cout << "[OK] Epoch: " << epoch + 1 << "...\n";
            network.save(save);
            epoch++;
        }

        std::cout << "[OK] Neurona was trained\n";
    }

    void gen(const std::string& output)
    {
        std::cout << "\n[INFO] Generating...\n";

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