# Neurona
Neurona is a neural network, easy to configure and encapsulated within a single class. The project now includes a built-in, simple graphical editor for interacting with the neural network, as well as a window for text-based communication.

# Getting Started
To test the neural network, add the necessary files from the relevant folder (including `save.bin` and `vocab.bin`) to a new, empty C++ project in Visual Studio. For better performance, set the build configuration to "Release" and run the project by pressing F5. This will launch both a graphical window and a console. To train the neural network on your own dataset, uncomment the relevant code at the entry point in `main.cpp` (after deleting any existing `save.bin` and `vocab.bin` files), configure the layers, number of epochs, learning rate, and dataset names, then save your changes. If you wish to modify the neural network, you can adjust the included file at the entry point or edit the class itself, including its arguments and methods.

# Paths
- Language – a simple language model
- Numbers – a neural network that recognizes hand-drawn digits
- Painter – a neural network that generates images
