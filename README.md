---
title: 'UE : MODÉLISATION OBJET POUR L'

---

## MOBJ : OBJECT MODELING FOR CIRCUIT DESIGN  


### Project : Netlist Visualization Tool

The purpose of this project is to produce a simple interface to **visualize circuit netlists**(inverter, AND, OR, HalfAdder). A netlist describes how transistors are connected within a circuit. It's a critical step before designing an integrated circuit on **silicon**.

***
### Technologies used
* **C++** to write the files
* **Qt** for the visual interface, 
* **libXml2** library to parse .xml netlist files 
* **Cmake** to build the system

***
### Project Structure

* `src/` directory contains all the `.cpp` , `.h `files and the `CMakeLists.txt`.
* `work/cells` directory contains the circuit netlists that can be visualized in .xml format.

***
### Before building the project
Make sure you have 
* `g++` and `gcc` compiler
* `Qt`
* `libXml2` library
* `Cmake`

All of this can be found online depending on your OS.
***
### How to run the project 
* Clone the project 
* Create the **build** directory `mkdir build && cd build`
* Generate **Makefiles** using `cmake ../src`. All the .o will be in the build directory so the src directory will stay clean.
* Compile the project `make install`
* Run the project `./mobj_project`. Edit the CMakeLists.txt file in the src directory to change the executable file's name
***
### How to use the Netlist viewer
You can now open a netlist by entering a name of a circuit located in the `work/cells` directory, without the `.xml` extension. To open the `inverter.xml` netlist, just enter "inverter" in the viewer. 
You can also use other options : save ,quit, cell table to see the available netlists,etc
***
### Provided by the instructor 

Some parts of the project were provided as a base 
* A template CMakeLists.txt file
* Some examples `.xml` netlists
