// PHYS30762 Assignment 3: Detector class implementation.
// Implements detector validation, count modelling, and formatted detector output.
// Student ID: 11019133
// Date: 14/03/26

#include "Detector.h"

#include <random>
#include <sstream>
#include <stdexcept>

// Validates that the detector type is one of the allowed values.
bool Detector::is_valid_type(const std::string& type)
{
  return type == "Scintillator" ||
         type == "Geiger" ||
         type == "Germanium detector";
}

// Returns a simple relative efficiency for each detector type.
double Detector::get_efficiency_multiplier(const std::string& type)
{
  if(type == "Scintillator")
  {
    return 1.20;
  }

  if(type == "Geiger")
  {
    return 0.85;
  }

  if(type == "Germanium detector")
  {
    return 1.05;
  }

  throw std::invalid_argument("Cannot determine efficiency for invalid detector type.");
}

// Returns a small detector-specific background count contribution.
double Detector::get_background_counts(const std::string& type)
{
  if(type == "Scintillator")
  {
    return 4.0;
  }

  if(type == "Geiger")
  {
    return 2.0;
  }

  if(type == "Germanium detector")
  {
    return 1.0;
  }

  throw std::invalid_argument("Cannot determine background for invalid detector type.");
}

// Returns a fixed measurement date so program output stays reproducible.
Date Detector::get_measurement_date()
{
  Date measurement_date{};
  measurement_date.year = 2026;
  measurement_date.month = 3;
  measurement_date.day = 14;

  return measurement_date;
}

// constructors and destructor
Detector::Detector()
  : type_("Geiger"), is_on_(false), counts_(0)
{
}

Detector::Detector(const std::string& type, bool is_on)
  : type_("Geiger"), is_on_(false), counts_(0)
{
  set_type(type);
  set_is_on(is_on);
  set_counts(0);
}

Detector::~Detector()
{
}

// getters for detector properties
std::string Detector::get_type() const
{
  return type_;
}

bool Detector::get_is_on() const
{
  return is_on_;
}

int Detector::get_counts() const
{
  return counts_;
}

// Setters include validation to ensure the detector remains in a valid state.
void Detector::set_type(const std::string& type)
{
  if(!is_valid_type(type))
  {
    throw std::invalid_argument(
      "Invalid detector type. Allowed values are Scintillator, Geiger, Germanium detector."
    );
  }

  type_ = type;
}

void Detector::set_is_on(bool is_on)
{
  is_on_ = is_on;
}

void Detector::set_counts(int counts)
{
  if(counts < 0)
  {
    throw std::invalid_argument("Detector last measured count cannot be negative.");
  }

  counts_ = counts;
}

// Measures one source and stores the result in the detector
int Detector::measure(const Source& source)
{
  if(!is_on_)
  {
    counts_ = 0;
    return counts_;
  }

  Date measurement_date = get_measurement_date();

  // Uses activity decayed to the fixed measurement date.
  double current_activity = source.get_current_activity(measurement_date);

  // Applies detector response and background.
  double efficiency_multiplier = get_efficiency_multiplier(type_);
  double background_counts = get_background_counts(type_);

  // Uses a simple expected-count model scaled to coursework-sized values.
  double mean_counts =
    background_counts + (current_activity * efficiency_multiplier * 0.05);

  if(mean_counts < 1.0)
  {
    mean_counts = 1.0;
  }

  std::random_device random_seed;
  std::mt19937 random_generator(random_seed());
  std::poisson_distribution<int> count_distribution(mean_counts);

  counts_ = count_distribution(random_generator);
  return counts_;
}

// Returns a formatted string representation of the detector's current state.
std::string Detector::to_string() const
{
  std::ostringstream output_stream;

  output_stream << "Detector{type=" << type_
                << ", status=" << (is_on_ ? "on" : "off")
                << ", last_counts=" << counts_
                << "}";

  return output_stream.str();
}