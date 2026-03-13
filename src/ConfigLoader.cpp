#include "ConfigLoader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

/*
Split a token of the form key=value into its two parts.
Throws an exception if the token is malformed.
*/
static std::pair<std::string, std::string> splitKeyValue(const std::string& token)
{
    std::size_t equals_position = token.find('=');

    if (equals_position == std::string::npos)
    {
        throw std::invalid_argument("Invalid config token (expected key=value): " + token);
    }

    if (equals_position == 0 || equals_position == token.length() - 1)
    {
        throw std::invalid_argument("Invalid config token (empty key or value): " + token);
    }

    std::string key = token.substr(0, equals_position);
    std::string value = token.substr(equals_position + 1);

    return std::make_pair(key, value);
}

/*
Trim leading and trailing spaces from a string.
Useful when reading whole-value fields such as detector type.
*/
static std::string trim(const std::string& text)
{
    std::size_t start = text.find_first_not_of(" \t\r\n");
    std::size_t end = text.find_last_not_of(" \t\r\n");

    if (start == std::string::npos)
    {
        return "";
    }

    return text.substr(start, end - start + 1);
}

/*
Parse a date string in the format YYYY-MM-DD.
*/
static Date parseDate(const std::string& date_text)
{
    Date date;
    char dash_1;
    char dash_2;

    std::istringstream stream(date_text);
    stream >> date.year >> dash_1 >> date.month >> dash_2 >> date.day;

    if (!stream || dash_1 != '-' || dash_2 != '-')
    {
        throw std::invalid_argument("Invalid date format: " + date_text +
                                    ". Expected YYYY-MM-DD.");
    }

    return date;
}

/*
Parse an integer and ensure the whole string was consumed.
*/
static int parseInt(const std::string& text, const std::string& field_name)
{
    std::size_t processed_characters = 0;
    int value = 0;

    try
    {
        value = std::stoi(text, &processed_characters);
    }
    catch (const std::exception&)
    {
        throw std::invalid_argument("Invalid integer for " + field_name + ": " + text);
    }

    if (processed_characters != text.length())
    {
        throw std::invalid_argument("Invalid integer for " + field_name + ": " + text);
    }

    return value;
}

/*
Parse a floating-point value and ensure the whole string was consumed.
*/
static double parseDouble(const std::string& text, const std::string& field_name)
{
    std::size_t processed_characters = 0;
    double value = 0.0;

    try
    {
        value = std::stod(text, &processed_characters);
    }
    catch (const std::exception&)
    {
        throw std::invalid_argument("Invalid floating-point value for " + field_name + ": " + text);
    }

    if (processed_characters != text.length())
    {
        throw std::invalid_argument("Invalid floating-point value for " + field_name + ": " + text);
    }

    return value;
}

/*
Parse a config line into a map of key/value pairs.

This function supports values containing spaces by treating everything
after "type=" as part of the type value until the next recognised key
appears. That allows detector types such as "Germanium detector".
*/
static std::unordered_map<std::string, std::string> parseFields(const std::string& line_after_record_type)
{
    std::unordered_map<std::string, std::string> fields;

    const std::vector<std::string> valid_keys = {"id", "type", "date", "activity", "status"};

    std::size_t position = 0;

    while (position < line_after_record_type.length())
    {
        while (position < line_after_record_type.length() &&
               (line_after_record_type[position] == ' ' ||
                line_after_record_type[position] == '\t'))
        {
            position++;
        }

        if (position >= line_after_record_type.length())
        {
            break;
        }

        std::size_t equals_position = line_after_record_type.find('=', position);

        if (equals_position == std::string::npos)
        {
            throw std::invalid_argument("Invalid config field near: " +
                                        line_after_record_type.substr(position));
        }

        std::string key = trim(line_after_record_type.substr(position, equals_position - position));

        bool valid_key = false;
        for (std::size_t i = 0; i < valid_keys.size(); i++)
        {
            if (key == valid_keys[i])
            {
                valid_key = true;
                break;
            }
        }

        if (!valid_key)
        {
            throw std::invalid_argument("Unknown config key: " + key);
        }

        if (fields.count(key) > 0)
        {
            throw std::invalid_argument("Duplicate config key on one line: " + key);
        }

        std::size_t value_start = equals_position + 1;
        std::size_t next_key_position = std::string::npos;

        for (std::size_t search_position = value_start;
             search_position < line_after_record_type.length();
             search_position++)
        {
            if (line_after_record_type[search_position] != ' ')
            {
                continue;
            }

            std::size_t candidate_start = search_position + 1;

            for (std::size_t i = 0; i < valid_keys.size(); i++)
            {
                const std::string& candidate_key = valid_keys[i];
                std::string prefix = candidate_key + "=";

                if (line_after_record_type.compare(candidate_start,
                                                  prefix.length(),
                                                  prefix) == 0)
                {
                    next_key_position = search_position;
                    break;
                }
            }

            if (next_key_position != std::string::npos)
            {
                break;
            }
        }

        std::string value;

        if (next_key_position == std::string::npos)
        {
            value = trim(line_after_record_type.substr(value_start));
            position = line_after_record_type.length();
        }
        else
        {
            value = trim(line_after_record_type.substr(value_start,
                                                       next_key_position - value_start));
            position = next_key_position + 1;
        }

        if (value.empty())
        {
            throw std::invalid_argument("Empty value for config key: " + key);
        }

        fields[key] = value;
    }

    return fields;
}

SimulationConfig loadConfig(const std::string& filename)
{
    std::ifstream file(filename);

    if (!file)
    {
        throw std::runtime_error("Could not open config file: " + filename);
    }

    std::string line;
    bool detector_found = false;
    Detector detector;
    std::vector<std::unique_ptr<Source>> sources;
    int line_number = 0;

    while (std::getline(file, line))
    {
        line_number++;

        line = trim(line);

        /*
        Skip empty lines and comment lines.
        */
        if (line.empty() || line[0] == '#')
        {
            continue;
        }

        std::istringstream line_stream(line);
        std::string record_type;
        line_stream >> record_type;

        std::string remainder_of_line;
        std::getline(line_stream, remainder_of_line);
        remainder_of_line = trim(remainder_of_line);

        if (record_type == "DETECTOR")
        {
            if (detector_found)
            {
                throw std::invalid_argument("Multiple detector definitions found in config file at line " +
                                            std::to_string(line_number) + ".");
            }

            std::unordered_map<std::string, std::string> fields = parseFields(remainder_of_line);

            if (fields.count("type") == 0)
            {
                throw std::invalid_argument("Missing detector type at line " +
                                            std::to_string(line_number) + ".");
            }

            if (fields.count("status") == 0)
            {
                throw std::invalid_argument("Missing detector status at line " +
                                            std::to_string(line_number) + ".");
            }

            if (fields.size() != 2)
            {
                throw std::invalid_argument("Detector line contains invalid extra fields at line " +
                                            std::to_string(line_number) + ".");
            }

            bool is_on = false;

            if (fields["status"] == "on")
            {
                is_on = true;
            }
            else if (fields["status"] == "off")
            {
                is_on = false;
            }
            else
            {
                throw std::invalid_argument("Invalid detector status at line " +
                                            std::to_string(line_number) +
                                            ". Allowed values are on or off.");
            }

            detector = Detector(fields["type"], is_on);
            detector_found = true;
        }
        else if (record_type == "SOURCE")
        {
            std::unordered_map<std::string, std::string> fields = parseFields(remainder_of_line);

            if (fields.count("id") == 0)
            {
                throw std::invalid_argument("Missing source id at line " +
                                            std::to_string(line_number) + ".");
            }

            if (fields.count("type") == 0)
            {
                throw std::invalid_argument("Missing source type at line " +
                                            std::to_string(line_number) + ".");
            }

            if (fields.count("date") == 0)
            {
                throw std::invalid_argument("Missing source date at line " +
                                            std::to_string(line_number) + ".");
            }

            if (fields.count("activity") == 0)
            {
                throw std::invalid_argument("Missing source activity at line " +
                                            std::to_string(line_number) + ".");
            }

            if (fields.size() != 4)
            {
                throw std::invalid_argument("Source line contains invalid extra fields at line " +
                                            std::to_string(line_number) + ".");
            }

            int id = parseInt(fields["id"], "source id");
            Date date = parseDate(fields["date"]);
            double activity = parseDouble(fields["activity"], "source activity");

            sources.push_back(
                std::make_unique<Source>(id, fields["type"], date, activity));
        }
        else
        {
            throw std::invalid_argument("Unknown record type at line " +
                                        std::to_string(line_number) +
                                        ": " + record_type);
        }
    }

    if (!detector_found)
    {
        throw std::runtime_error("Config file does not define a detector.");
    }

    if (sources.empty())
    {
        throw std::runtime_error("Config file does not define any sources.");
    }

    SimulationConfig config(detector);
    config.sources = std::move(sources);

    return config;
}