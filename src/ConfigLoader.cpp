#include "ConfigLoader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <unordered_map>


// Helper function to split a key=value token into its components
static std::pair<std::string, std::string> splitKeyValue(const std::string& token) {

    std::size_t pos = token.find('=');

    // If there is no  '=' character, the token is invalid
    if (pos == std::string::npos) {
        throw std::invalid_argument("Invalid token in config file: " + token);
    }

    // Split the token into key and value parts
    std::string key = token.substr(0, pos);
    std::string value = token.substr(pos + 1);

    return {key, value};
}

// Helper function to parse a date string in the format "YYYY-MM-DD" into a Date struct
static Date parseDate(const std::string& dateText) {

    // The expected format is "YYYY-MM-DD". We can use a stringstream to parse this.
    Date date;
    char dash1;
    char dash2;

    // Create a stringstream from the date text
    std::istringstream iss(dateText);

    // Parse the year, month, and day, expecting dashes in between
    iss >> date.year >> dash1 >> date.month >> dash2 >> date.day;

    // Validate the parsing and the format
    if (!iss || dash1 != '-' || dash2 != '-') {
        throw std::invalid_argument("Invalid date format: " + dateText);
    }

    return date;
}

// Function to load the simulation configuration from a file
SimulationConfig loadConfig(const std::string& filename) {

    // Open the configuration file for reading
    std::ifstream file(filename);

    // If the file cannot be opened, throw an exception
    if (!file) {
        throw std::runtime_error("Could not open config file: " + filename);
    }

    // Read the file line by line and parse the detector and source information
    std::string line;
    bool detectorFound = false;


    Detector detector("Geiger", false);
    std::vector<std::unique_ptr<Source>> sources;

    // Loop through each line of the file
    while (std::getline(file, line)) {

        // Skip empty lines
        if (line.empty()) {
            continue;
        }

        // Use a stringstream to parse the line into tokens
        std::istringstream lineStream(line);
        std::string recordType;

        // The first token indicates the type of record (DETECTOR or SOURCE)
        lineStream >> recordType;

        // Parse the rest of the line based on the record type
        if (recordType == "DETECTOR") {

            // Parse the key=value pairs for the detector configuration
            std::string token;
            std::string detectorType;
            bool isOn = false;

            // Loop through the remaining tokens in the line and extract the detector properties
            while (lineStream >> token) {
                auto pair = splitKeyValue(token);

                if (pair.first == "type") {
                    detectorType = pair.second;
                }
                else if (pair.first == "status") {
                    if (pair.second == "on") {
                        isOn = true;
                    }
                    else if (pair.second == "off") {
                        isOn = false;
                    }
                    else {
                        throw std::invalid_argument("Invalid detector status: " + pair.second);
                    }
                }
            }

            // Create the Detector object with the parsed properties
            detector = Detector(detectorType, isOn);
            detectorFound = true;
        }
        // Parse a source record and create a Source object
        else if (recordType == "SOURCE") {

            std::string token;

            // Variables to hold the parsed source properties
            int id = 0;
            std::string type;
            Date date = {2000, 1, 1};
            double activity = 0.0;

            // Loop through the remaining tokens in the line and extract the source properties
            while (lineStream >> token) {
                auto pair = splitKeyValue(token);

                if (pair.first == "id") {
                    id = std::stoi(pair.second);
                }
                else if (pair.first == "type") {
                    type = pair.second;
                }
                else if (pair.first == "date") {
                    date = parseDate(pair.second);
                }
                else if (pair.first == "activity") {
                    activity = std::stod(pair.second);
                }
            }

            // Create a Source object with the parsed properties and add it to the sources vector
            sources.push_back(std::make_unique<Source>(id, type, date, activity));
        }
        // If the record type is unrecognised, throw an exception
        else {
            throw std::invalid_argument("Unknown record type in config file: " + recordType);
        }
    }

    // If no detector was defined in the file, throw an exception
    if (!detectorFound) {
        throw std::runtime_error("Config file does not define a detector.");
    }

    // Create the SimulationConfig object with the loaded detector and sources and return it
    SimulationConfig config(detector);
    config.sources = std::move(sources);

    return config;
}