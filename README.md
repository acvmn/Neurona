# Neurona
Neurona is a simple, easy‑to‑configure neural network, packaged in a single class.

# Tools
 - To get started, initialize the class with your name and pass the layers and learning rate to it.
   
   Example:
   
   ``` Network neurona({ 2, 4, 8, 16, 8, 4, 2 }, 0.01); ```
   
 - To train the neural network, call the train method and pass the input data, answers, and the number of epochs.
   
   Example:
   
   ``` neurona.train({ 0, 1 }, { 1, 0 }, 4096); ```
   
 - To calculate the response, call the thinking method with the passed input data.
   
   Example:
   
   ``` neurona.thinking({ 0, 1 }); ```
   
 - To get the latest output data as an array, call the get method.
   
   Example:
   
   ``` std::vector<double> result = neurona.get(); ```
 - To display the latest output data, call the print method.
   Example:
   
   ``` neurona.print(); ```
