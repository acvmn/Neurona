#pragma once

class Network
{
private:
	float sigmoid(const float& x)
	{
		return 1.0f / (1.0f + std::exp(-x));
	}

	float dsigmoid(const float& x)
	{
		return x * (1.0f - x);
	}

	struct Neuron
	{
		Neuron() = default;

		float output = 0;
		std::vector<float> inputs;
		std::vector<float> weights;
		float bias = 0;
		float error = 0;

		Neuron(const size_t& size)
		{
			static std::random_device random;
			static std::mt19937 seed(random());
			std::uniform_real_distribution<float> gen(-0.1f, 0.1f);

			inputs.resize(size, 0);
			weights.resize(size);
			for (float& weight : weights)
			{
				weight = gen(seed);
			}
		}
	};

	size_t inputs = 0;
	float learning = 0;
	size_t outputs = 0;
	size_t layers = 0;

	std::vector<std::vector<Neuron>> network;
	std::ofstream out;
	std::ifstream in;
public:
	Network() = default;

	void learn(const std::vector<float>& inputs, const std::vector<float>& answers, const int& epochs)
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
			std::cout << "[ERROR] " << __FUNCTION__ << ": Invalid input data\n";
		}
	}

	void correct(const std::vector<float>& answers)
	{
		if (answers.size() <= Network::outputs)
		{
			int neuron = 0;
			while (neuron < network.back().size())
			{
				float output = network.back()[neuron].output;
				network.back()[neuron].error = answers[neuron] - output;
				neuron++;
			}

			int layer = (int)layers - 2;
			while (layer >= 0)
			{
				int neuron = 0;
				while (neuron < network[layer].size())
				{
					float error = 0;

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
		else
		{
			std::cout << "[ERROR] " << __FUNCTION__ << ": Invalid input data\n";
		}
	}

	void think(const std::vector<float>& inputs)
	{
		std::vector<float> prevs = inputs;

		if (inputs.size() == Network::inputs)
		{
			int layer = 0;
			while (layer < layers)
			{
				std::vector<float> news;

				for (Neuron& neuron : network[layer])
				{
					float output = neuron.bias;

					int weight = 0;
					while (weight < prevs.size())
					{
						neuron.inputs[weight] = prevs[weight];
						output += prevs[weight] * neuron.weights[weight];
						weight++;
					}
					output = sigmoid(output);

					news.push_back(output);
					neuron.output = output;
				}

				prevs = news;
				layer++;
			}
		}
		else
		{
			std::cout << "[ERROR] " << __FUNCTION__ << ": Invalid input data\n";
		}
	}

	bool load(const std::string& name)
	{
		in.open(name.c_str(), std::ios::binary);
		if (in.is_open())
		{
			for (std::vector<Neuron>& layer : network)
			{
				for (Neuron& neuron : layer)
				{
					in.read(reinterpret_cast<char*>(&neuron.output), sizeof(neuron.output));
					for (float& weight : neuron.weights)
					{
						in.read(reinterpret_cast<char*>(&weight), sizeof(weight));
					}
					in.read(reinterpret_cast<char*>(&neuron.bias), sizeof(neuron.bias));
				}
			}
			in.close();
		}
		else
		{
			std::cout << "[ERROR] " << __FUNCTION__ << ": Unsuccesfull reading from save\n";
			return false;
		}
		return true;
	}

	bool save(const std::string& name)
	{
		out.open(name.c_str(), std::ios::binary);
		if (out.is_open())
		{
			for (std::vector<Neuron>& layer : network) {
				for (Neuron& neuron : layer) {
					out.write(reinterpret_cast<const char*>(&neuron.output), sizeof(neuron.output));
					for (float& weight : neuron.weights) {
						out.write(reinterpret_cast<const char*>(&weight), sizeof(weight));
					}
					out.write(reinterpret_cast<const char*>(&neuron.bias), sizeof(neuron.bias));
				}
			}
			out.close();
		}
		else
		{
			std::cout << "[ERROR] " << __FUNCTION__ << ": Unsuccesfull writing to save\n";
			return false;
		}
		return true;
	}

	std::vector<float> get()
	{
		std::vector<float> result{};
		if (network.size() > 0)
		{
			for (Neuron& neuron : network.back())
			{
				result.push_back(neuron.output);
			}
		}
		else
		{
			std::cout << "[ERROR] " << __FUNCTION__ << ": Network is uninitialized\n";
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
			std::cout << "[ERROR] " << __FUNCTION__ << ": Network is uninitialized\n";
		}
	}

	Network(const std::vector<size_t>& layers, const float& learning)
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
			std::cout << "[ERROR] " << __FUNCTION__ << ": Invalid input data\n";
		}
	}
};