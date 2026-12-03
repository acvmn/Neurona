#include <vector>
#include <iostream>

class Network
{
private:
	void correcting(const std::vector<double> answers)
	{
		int neuron = 0;
		while (neuron < base[layers - 1].size())
		{
			double output = base[layers - 1][neuron].output;
			base[layers - 1][neuron].error = (answers[neuron] - output) * dsigmoid(output);
			neuron++;
		}

		int layer = layers - 2;
		while (layer >= 0)
		{
			int neuron = 0;
			while (neuron < base[layer].size())
			{
				double error = 0;

				int next = 0;
				while (next < base[layer + 1].size())
				{
					error += base[layer + 1][next].error * base[layer + 1][next].weights[neuron];
					next++;
				}

				base[layer][neuron].error = error * dsigmoid(base[layer][neuron].output);
				neuron++;
			}
			layer--;
		}

		layer = 0;
		while (layer < layers)
		{
			int neuron = 0;
			while (neuron < base[layer].size())
			{
				base[layer][neuron].bias += Network::learning * base[layer][neuron].error;

				int weight = 0;
				while (weight < base[layer][neuron].weights.size())
				{
					base[layer][neuron].weights[weight] += Network::learning * base[layer][neuron].error * base[layer][neuron].inputs[weight];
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
			inputs.resize(size, 0);
			weights.resize(size, 0);
		}
	};

	size_t inputs = 0;
	double learning = 0;
	size_t outputs = 0;
	size_t layers = 0;

	std::vector<std::vector<Neuron>> base{};

public:
	void train(const std::vector<double> inputs, const std::vector<double> answers, int epochs)
	{
		if (inputs.size() == Network::inputs and answers.size() == Network::outputs and base.size() != 0)
		{
			int epoch = 0;
			while (epoch < epochs)
			{
				thinking(inputs);
				correcting(answers);
				epoch++;
			}
		}
		else
		{
			std::cout << __FUNCTION__ << ": Invalid data\n";
		}
	}

	void thinking(const std::vector<double> inputs)
	{
		std::vector<double> prevs = inputs;

		int layer = 0;
		while (layer < layers)
		{
			std::vector<double> news;
			news.reserve(base[layer].size());

			double output = 0;
			int neuron = 0;
			while (neuron < base[layer].size())
			{
				double output = base[layer][neuron].bias;

				int weight = 0;
				while (weight < prevs.size())
				{
					base[layer][neuron].inputs[weight] = prevs[weight];
					output += prevs[weight] * base[layer][neuron].weights[weight];
					weight++;
				}
				output = sigmoid(output);

				news.push_back(output);
				base[layer][neuron].output = output;

				neuron++;
			}

			prevs = news;
			layer++;
		}
	}

	void print()
	{
		for (Neuron neuron : base.back())
		{
			std::cout << neuron.output << " ";
		}
		std::cout << std::endl;
	}

	std::vector<double> get()
	{
		std::vector<double> result{};
		for (Neuron neuron : base.back())
		{
			result.push_back(neuron.output);
		}
		return result;
	}

	Network(std::vector<size_t> layers, const double learning)
	{
		if (layers.size() >= 2)
		{
			Network::inputs = layers.front();
			Network::learning = learning;
			Network::outputs = layers.back();
			Network::layers = layers.size() - 1;

			layers.assign(layers.begin() + 1, layers.end());
			size_t prevs = inputs;

			for (size_t current : layers)
			{
				std::vector<Neuron> layer{};
				int neurons = 0;
				while (neurons < current)
				{
					layer.push_back(Neuron(prevs));
					neurons++;
				}
				base.push_back(layer);
				prevs = current;
			}
		}
		else
		{
			std::cout << __FUNCTION__ << ": Invalid data\n";
		}
	}
};

int main()
{
	Network neurona({ 2, 4, 8, 16, 8, 4, 2 }, 0.01);
	neurona.train({ 0, 1 }, { 1, 0 }, 4096);
	neurona.print();
	return 0;
}