# Neurona
Neurona is a simple, easy‑to‑configure neural network, packaged in a single class. The project now includes a built‑in, simple graphic editor for learning about neural networks.

# Tools neurona.h
 - To get started, initialize the class Network with your name and pass the layers and learning rate to it. Example:
   
   ``` Network neurona({ 2, 4, 8, 16, 8, 4, 2 }, 0.01); ```
   
 - To train the neural network, call the train method and pass the input data, answers, and the number of epochs. Example:
   
   ``` neurona.train({ 0, 1 }, { 1, 0 }, 4096); ```
   
 - To calculate the response, call the thinking method with the passed input data. Example:
   
   ``` neurona.thinking({ 0, 1 }); ```
<<<<<<< HEAD

 - To save the neural network, use the save method and pass the file name as an argument. Example:
   
   ``` neurona.save("save.net"); ```

 - To load the neural network, use the load method and pass the file name as an argument. Example:
   
   ``` neurona.load("save.net"); ```
=======
>>>>>>> 1e244c7 (upd)
   
 - To get the latest output data as an array, call the get method. Example:
   
   ``` std::vector<double> result = neurona.get(); ```
   
 - To display the latest output data, call the print method. Example:
   
   ``` neurona.print(); ```

<<<<<<< HEAD
# Tools teacher.h
 - To get the dataset, initialize the Teacher class by passing the dataset name as an argument. After that, your tasks and answers will be in the tasks vector in the class. Example:

   ``` Teacher teacher("dataset.csv"); ```

# Tools window.h
 - To create a window, call the Window method with your own name and pass arguments indicating the number of cells and their size. Example:
   ``` Window window(28, 28, 20, 20, 25); ```

 - To get the latest output data as an array, call the get method. Example:
   
   ``` std::vector<double> result = window.get(); ```
   
 - To display the latest output data, call the print method. Example:
   
   ``` window.print(); ```
=======
# Tools window.h
 - To create a window, call the Window method with your own name and pass arguments indicating the number of cells and their size. Example:
   ``` Window window(28, 28, 20, 20); ```

# Under developing
Currently, the plan is to train the neural network on the MNIST dataset, provide it with information about the image as input, and display its response in the window.
>>>>>>> 1e244c7 (upd)
