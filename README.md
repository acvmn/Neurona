# Neurona
Neurona is a simple, easy‑to‑configure neural network, packaged in a single class. The project now includes a built‑in, simple graphic editor for learning neural network.

# Starting up
To test the neural network, add the required files from the repository (including save.net) to a new empty C++ project in Visual Studio. Then, to make the neural network faster, switch the compilation mode to Release and run it with F5. After that, a graphical window and the console will launch. To train the neural network on your own dataset, remove the comment at the entry point in the main.cpp file (after deleting the old save.net), and configure the layers, epochs, learning rate, and the names of the dataset and save files.

# Files
 - network.h - file of neural network
 - parser.h - parser CSV files
 - window.h - editor of images

# Methods network.h
 - To get started, initialize the class Network with your name and pass the layers and learning rate to it. Example:
   
   ``` Network neurona({ 784, 256, 10 }, (float)0.05); ```
   
 - To train the neural network, call the learn method and pass the input data, answers, and the number of epochs. Example:
   
   ``` neurona.learn(task.data, answers, 1); ```

 - To correct weights and bias, call the correct method with the passed answers data. Example:
   
   ``` neurona.correct(answers); ```
   
 - To calculate the response, call the thinking method with the passed input data. Example:
   
   ``` neurona.think(window.get()); ```

 - To save the neural network, use the save method and pass the file name as an argument. Example:
   
   ``` neurona.save("save.net"); ```

 - To load the neural network, use the load method and pass the file name as an argument. Example:
   
   ``` neurona.load("save.net"); ```
   
 - To get the latest output data as an array, call the get method. Example:
   
   ``` std::vector<float> result = neurona.get(); ```
   
 - To display the latest output data, call the print method. Example:
   
   ``` neurona.print(); ```

# Methods parser.h
 - To get the dataset, initialize the Parser class by passing the dataset name as an argument. After that, your tasks and answers will be in the tasks vector in the class. Example:

   ``` Parser parser("dataset.csv"); ```

# Methods window.h
 - To create a window, call the Window method with your own name and pass arguments indicating the number of cells and their size. Example:
   ``` Window window(28, 28, 8, 8, 64); ```

 - To get the latest output data as an array, call the get method. Example:
   
   ``` std::vector<double> result = window.get(); ```
   
 - To display the latest output data, call the print method. Example:
   
   ``` window.print(); ```
