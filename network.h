#pragma once

#include <vector>
#include <random>
#include <fstream>
#include <bitset>
#include <iostream>

class Network
{
private:
	void correct(const std::vector<double>& answers)
	{
		int neuron = 0;
		while (neuron < network.back().size())
		{
			double output = network.back()[neuron].output;
			network.back()[neuron].error = (answers[neuron] - output) * dsigmoid(output);
			neuron++;
		}

		int layer = (int)layers - 2;
		while (layer >= 0)
		{
			int neuron = 0;
			while (neuron < network[layer].size())
			{
				double error = 0;

				int next = 0;
				while (next < network[layer + 1].size())
				{
					error += network[layer + 1][next].error * network[layer + 1][next].weights[neuron];
					next++;
				}

				network[layer][neuron].error = error * dsigmoid(network[layer][neuron].output);
				neuron++;
			}
			layer--;
		}

		layer = 0;
		while (layer < layers)
		{
			int neuron = 0;
			while (neuron < network[layer].size())
			{
				network[layer][neuron].bias += Network::learning * network[layer][neuron].error;

				int weight = 0;
				while (weight < network[layer][neuron].weights.size())
				{
					network[layer][neuron].weights[weight] += Network::learning * network[layer][neuron].error * network[layer][neuron].inputs[weight];
					weight++;
				}

				neuron++;
			}
			layer++;
		}
	}

	double sigmoid(double x)
	{
		return 1 / (1 + exp(-x));
	}

	double dsigmoid(double x)
	{
		return x * (1 - x);
	}

	struct Neuron
	{
		double output = 0;
		std::vector<double> inputs;
		std::vector<double> weights;
		double bias = 0;
		double error = 0;

		Neuron(size_t size)
		{
			std::random_device rd;
			std::mt19937 eng(rd());
			std::uniform_real_distribution<double> distr(0.0, 1.0);

			inputs.resize(size, 0);
			weights.resize(size, distr(eng));
		}
	};

	size_t inputs = 0;
	double learning = 0;
	size_t outputs = 0;
	size_t layers = 0;

	std::vector<std::vector<Neuron>> network{};
	std::ofstream out;
	std::ifstream in;
public:
	void learn(const std::vector<double>& inputs, const std::vector<double>& answers, int epochs)
	{
		if (inputs.size() == Network::inputs and answers.size() == Network::outputs and network.size() != 0)
		{
			int epoch = 0;
			while (epoch < epochs)
			{
				think(inputs);
				correct(answers);
				epoch++;
			}
		}
		else
		{
			std::cout << __FUNCTION__ << ": Invalid input data\n";
		}
	}

	void think(const std::vector<double>& inputs)
	{
		std::vector<double> prevs = inputs;

		int layer = 0;
		while (layer < layers)
		{
			std::vector<double> news;
			news.reserve(network[layer].size());

			double output = 0;
			int neuron = 0;
			while (neuron < network[layer].size())
			{
				double output = network[layer][neuron].bias;

				int weight = 0;
				while (weight < prevs.size())
				{
					network[layer][neuron].inputs[weight] = prevs[weight];
					output += prevs[weight] * network[layer][neuron].weights[weight];
					weight++;
				}
				output = sigmoid(output);

				news.push_back(output);
				network[layer][neuron].output = output;

				neuron++;
			}

			prevs = news;
			layer++;
		}
	}

	void load(std::string name)
	{
		in.open(name.c_str(), std::ios::binary);
		if (in.is_open())
		{
			for (std::vector<Neuron>& layer : network)
			{
				for (Neuron& neuron : layer)
				{
					for (double& weight : neuron.weights)
					{
						in.read(reinterpret_cast<char*>(&weight), sizeof(weight));
					}
					in.read(reinterpret_cast<char*>(&neuron.bias), sizeof(neuron.bias));
				}
			}
		}
		else
		{
			std::cout << __FUNCTION__ << ": Unsuccesfull reading from file\n";
		}
		in.close();
	}

	void save(std::string name)
	{
		out.open(name.c_str(), std::ios::binary);
		if (out.is_open())
		{
			for (std::vector<Neuron>& layer : network) {
				for (Neuron& neuron : layer) {
					for (double& weight : neuron.weights) {
						out.write(reinterpret_cast<const char*>(&weight), sizeof(weight));
					}
					out.write(reinterpret_cast<const char*>(&neuron.bias), sizeof(neuron.bias));
				}
			}
		}
		else
		{
			std::cout << __FUNCTION__ << ": Unsuccesfull writing to file\n";
		}

		out.write(reinterpret_cast<const char*>(network.data()), network.size() * sizeof(int));
		out.close();
	}

	std::vector<double> get()
	{
		std::vector<double> result{};
		if (network.size() > 0)
		{
			for (Neuron& neuron : network.back())
			{
				result.push_back(neuron.output);
			}
		}
		else
		{
			std::cout << __FUNCTION__ << ": Network is uninitialized\n";
		}
		return result;
	}

	void print()
	{
		if (network.size() > 0)
		{
			for (Neuron& neuron : network.back())
			{
				std::cout << neuron.output << " ";
			}
			std::cout << std::endl;
		}
		else
		{
			std::cout << __FUNCTION__ << ": Network is uninitialized\n";
		}
	}

	Network(const std::vector<size_t>& layers, const double learning)
	{
		if (layers.size() >= 2)
		{
			Network::inputs = layers.front();
			Network::layers = layers.size() - 1;
			Network::outputs = layers.back();
			Network::learning = learning;

			bool skipped = false;
			size_t prevs = inputs;
			for (size_t current : layers)
			{
				if (!skipped)
				{
					skipped = true;
					continue;
				}

				std::vector<Neuron> layer{};
				int neurons = 0;
				while (neurons < current)
				{
					layer.push_back(Neuron(prevs));
					neurons++;
				}
				network.push_back(layer);
				prevs = current;
			}
		}
		else
		{
			std::cout << __FUNCTION__ << ": Invalid input data\n";
		}
	}
};