// PHYS30762 Assignment 3: Simulation configuration loading.
// Reads a configuration file, validates detector/source records, and builds the
// simulation configuration used by the main program.
// Student ID: 11019133
// Date: 14/03/26

#include "ConfigLoader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// Removes leading and trailing whitespace from a string.
static std::string trim_text(const std::string& text)
{
  std::size_t start_position = text.find_first_not_of(" \t\r\n");
  std::size_t end_position = text.find_last_not_of(" \t\r\n");

  if(start_position == std::string::npos)
  {
    return "";
  }

  return text.substr(start_position, end_position - start_position + 1);
}

// Parses a date in YYYY-MM-DD format.
static Date parse_date(const std::string& date_text)
{
  Date parsed_date{};
  char first_dash{};
  char second_dash{};

  std::istringstream input_stream(date_text);
  input_stream >> parsed_date.year >> first_dash
               >> parsed_date.month >> second_dash
               >> parsed_date.day;

  if(!input_stream || first_dash != '-' || second_dash != '-')
  {
    throw std::invalid_argument("Invalid date format: " + date_text +
                                ". Expected YYYY-MM-DD.");
  }

  return parsed_date;
}

// Parses an integer and checks that the full field was consumed.
static int parse_integer(const std::string& text, const std::string& field_name)
{
  std::size_t processed_characters = 0;
  int parsed_value = 0;

  try
  {
    parsed_value = std::stoi(text, &processed_characters);
  }
  catch(const std::exception&)
  {
    throw std::invalid_argument("Invalid integer for " + field_name + ": " + text);
  }

  if(processed_characters != text.length())
  {
    throw std::invalid_argument("Invalid integer for " + field_name + ": " + text);
  }

  return parsed_value;
}

// Parses a floating-point value and checks that the full field was consumed.
static double parse_double(const std::string& text, const std::string& field_name)
{
  std::size_t processed_characters = 0;
  double parsed_value = 0.0;

  try
  {
    parsed_value = std::stod(text, &processed_characters);
  }
  catch(const std::exception&)
  {
    throw std::invalid_argument("Invalid floating-point value for " + field_name + ": " + text);
  }

  if(processed_characters != text.length())
  {
    throw std::invalid_argument("Invalid floating-point value for " + field_name + ": " + text);
  }

  return parsed_value;
}

// Parses key/value fields from the part of a line after DETECTOR or SOURCE.
static std::unordered_map<std::string, std::string>
parse_fields(const std::string& line_after_record_type)
{
  std::unordered_map<std::string, std::string> parsed_fields;

  const std::vector<std::string> valid_keys =
  {
    "id", "type", "date", "activity", "status"
  };

  std::size_t current_position = 0;

  // Parses key/value pairs in the line, allowing for any amount of whitespace around keys and values, and validates that keys are known and not duplicated.
  while(current_position < line_after_record_type.length())
  {
    while(current_position < line_after_record_type.length() &&
          (line_after_record_type[current_position] == ' ' ||
           line_after_record_type[current_position] == '\t'))
    {
      current_position++;
    }

    if(current_position >= line_after_record_type.length())
    {
      break;
    }

    std::size_t equals_position = line_after_record_type.find('=', current_position);

    if(equals_position == std::string::npos)
    {
      throw std::invalid_argument("Invalid config field near: " +
                                  line_after_record_type.substr(current_position));
    }

    std::string key = trim_text(
      line_after_record_type.substr(current_position, equals_position - current_position)
    );

    bool valid_key_found = false;

    for(std::size_t i = 0; i < valid_keys.size(); i++)
    {
      if(key == valid_keys[i])
      {
        valid_key_found = true;
        break;
      }
    }

    if(!valid_key_found)
    {
      throw std::invalid_argument("Unknown config key: " + key);
    }

    if(parsed_fields.count(key) > 0)
    {
      throw std::invalid_argument("Duplicate config key on one line: " + key);
    }

    std::size_t value_start_position = equals_position + 1;
    std::size_t next_key_position = std::string::npos;

    for(std::size_t search_position = value_start_position;
        search_position < line_after_record_type.length();
        search_position++)
    {
      if(line_after_record_type[search_position] != ' ')
      {
        continue;
      }

      std::size_t candidate_start_position = search_position + 1;

      for(std::size_t i = 0; i < valid_keys.size(); i++)
      {
        const std::string& candidate_key = valid_keys[i];
        std::string candidate_prefix = candidate_key + "=";

        if(line_after_record_type.compare(candidate_start_position,
                                          candidate_prefix.length(),
                                          candidate_prefix) == 0)
        {
          next_key_position = search_position;
          break;
        }
      }

      if(next_key_position != std::string::npos)
      {
        break;
      }
    }

    std::string value;

    // Extracts the value for the key, trimming whitespace, and checks that it is not empty.
    if(next_key_position == std::string::npos)
    {
      value = trim_text(line_after_record_type.substr(value_start_position));
      current_position = line_after_record_type.length();
    }
    else
    {
      value = trim_text(line_after_record_type.substr(value_start_position,
                                                      next_key_position - value_start_position));
      current_position = next_key_position + 1;
    }

    if(value.empty())
    {
      throw std::invalid_argument("Empty value for config key: " + key);
    }

    parsed_fields[key] = value;
  }

  return parsed_fields;
}

// Loads the full simulation configuration from file.
SimulationConfig load_config(const std::string& filename)
{
  std::ifstream input_file(filename);

  if(!input_file)
  {
    throw std::runtime_error("Could not open config file: " + filename);
  }

  std::string line;
  bool detector_found = false;
  Detector detector;
  std::vector<std::unique_ptr<Source>> sources;
  int line_number = 0;

  while(std::getline(input_file, line))
  {
    line_number++;
    line = trim_text(line);

    // Ignores empty lines and comment lines.
    if(line.empty() || line[0] == '#')
    {
      continue;
    }

    std::istringstream line_stream(line);
    std::string record_type;
    line_stream >> record_type;

    std::string remainder_of_line;
    std::getline(line_stream, remainder_of_line);
    remainder_of_line = trim_text(remainder_of_line);

    // Parses the line based on whether it defines a DETECTOR or a SOURCE, validating fields and building the corresponding objects.
    if(record_type == "DETECTOR")
    {
      if(detector_found)
      {
        throw std::invalid_argument("Multiple detector definitions found in config file at line " +
                                    std::to_string(line_number) + ".");
      }

      std::unordered_map<std::string, std::string> fields = parse_fields(remainder_of_line);

      if(fields.count("type") == 0)
      {
        throw std::invalid_argument("Missing detector type at line " +
                                    std::to_string(line_number) + ".");
      }

      if(fields.count("status") == 0)
      {
        throw std::invalid_argument("Missing detector status at line " +
                                    std::to_string(line_number) + ".");
      }

      if(fields.size() != 2)
      {
        throw std::invalid_argument("Detector line contains invalid extra fields at line " +
                                    std::to_string(line_number) + ".");
      }

      bool detector_is_on = false;

      if(fields["status"] == "on")
      {
        detector_is_on = true;
      }
      else if(fields["status"] == "off")
      {
        detector_is_on = false;
      }
      else
      {
        throw std::invalid_argument("Invalid detector status at line " +
                                    std::to_string(line_number) +
                                    ". Allowed values are on or off.");
      }

      detector = Detector(fields["type"], detector_is_on);
      detector_found = true;
    }
    else if(record_type == "SOURCE")
    {
      std::unordered_map<std::string, std::string> fields = parse_fields(remainder_of_line);

      if(fields.count("id") == 0)
      {
        throw std::invalid_argument("Missing source id at line " +
                                    std::to_string(line_number) + ".");
      }

      if(fields.count("type") == 0)
      {
        throw std::invalid_argument("Missing source type at line " +
                                    std::to_string(line_number) + ".");
      }

      if(fields.count("date") == 0)
      {
        throw std::invalid_argument("Missing source date at line " +
                                    std::to_string(line_number) + ".");
      }

      if(fields.count("activity") == 0)
      {
        throw std::invalid_argument("Missing source activity at line " +
                                    std::to_string(line_number) + ".");
      }

      if(fields.size() != 4)
      {
        throw std::invalid_argument("Source line contains invalid extra fields at line " +
                                    std::to_string(line_number) + ".");
      }

      int source_id = parse_integer(fields["id"], "source id");
      Date source_date = parse_date(fields["date"]);
      double source_activity = parse_double(fields["activity"], "source activity");

      sources.push_back(
        std::make_unique<Source>(source_id, fields["type"], source_date, source_activity)
      );
    }
    else
    {
      throw std::invalid_argument("Unknown record type at line " +
                                  std::to_string(line_number) +
                                  ": " + record_type);
    }
  }

  if(!detector_found)
  {
    throw std::runtime_error("Config file does not define a detector.");
  }

  if(sources.empty())
  {
    throw std::runtime_error("Config file does not define any sources.");
  }

  // Builds the final simulation configuration object with the loaded detector and sources.
  SimulationConfig config(detector);
  config.sources = std::move(sources);

  return config;
}