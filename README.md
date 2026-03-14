Compilation line to be entered in the terminal:
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/Source.cpp src/Detector.cpp src/ConfigLoader.cpp -o assignment3.exe
followed by:
./assignment3.exe

This program simulates a simple radiation measurement experiment involving radioactive sources and a detector. The design of this code consits of two main classes, Source and Detector. 

The Source class represents a radioactive source and stores the source ID, source type, acquisition date and the activity at acquisition in Bq/kg. The class also provides a method to calculate the current activity of the source using the formula A(t) = A(0) * (1/2)^(t / T_half), where T_half is the source half-life. 

The Detector class represents a radiation detector and stores the detector type, on/off state and the last measured count value. The measurement of the count depends on the current activity of the source, the detector efficiency, detector background counts and Poisson counting statistics. Each detector type has a different efficiency multiplier and background count rate.

The program reads reads an experimental configuration from a configuration file, creating a Detector object and a vector of Source objects. The detector measures each source sequentially and prints the source information, detector measurements and the final detector state.

The experiement can be easily modified by editing the configuration file. The allowed detector types are Scintillator, Geiger and Germanium Counter, and the status may be on/off. The allowed source types are Na-22, Cs-136 and Co-92. Each source also has an id which must be unique, an acquisition date in the form YYYY-MM-DD, and the activity at acquisition in Bq/kg. Strict input validation has been implemented here with the program terminating and returning a descriptive error if the configuration file contains invalid values. 

An iterative development process was utilised, the steps of which were as follows:
1. Setup of the file structure
2. Implement a simple Source class with id and type
3. Add acquisition date to Source class
4. Add input validation for activity, date and Source id
5. Implement the Detector class
6. Simulate measuremnts via random number generation
7. Store multiple sources in a vector and measure them sequentially
8. Implement configuration file
9. Improve input validation and error handling
10. Implement radioactive decay and detector efficiency modelling
11. Reformatted and commented code to comply with house style

Generative AI disclosure:
ChatGPT-5.2 was used throughout the development of this program to aid my understanding of C++ operations and features. Initial attempts were made by myself at each stage of the development process, after which code was debugged with the aid of AI. In earlier development iterations, comments were added using AI to explain in detail what certain C++ operations did to improve my knowledge of the programming language. All ideas on extra features and validation checks along with the final version (written in accordance to house style) was done by myself.
