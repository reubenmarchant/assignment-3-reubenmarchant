// PHYS30762 Assignment 3: Source class implementation.
// Implements source validation, source ID management, radioactive decay, and
// formatted source output.
// Student ID: 11019133
// Date: 14/03/26

#include "Source.h"

#include <cmath>
#include <sstream>
#include <stdexcept>

std::unordered_set<int> Source::used_ids_;

// Validates that the date is a plausible calendar date
bool Source::is_valid_date(const Date& date)
{
  if(date.year < 1900)
  {
    return false;
  }

  if(date.month < 1 || date.month > 12)
  {
    return false;
  }

  if(date.day < 1 || date.day > 31)
  {
    return false;
  }

  return true;
}

// Validates that the source type is one of the allowed values.
bool Source::is_valid_type(const std::string& type)
{
  return type == "Na-22" || type == "Cs-136" || type == "Co-92";
}

// Converts a calendar date into an absolute day count.
long long Source::days_from_civil(const Date& date)
{
  int year = date.year;
  unsigned int month = static_cast<unsigned int>(date.month);
  unsigned int day = static_cast<unsigned int>(date.day);

  year -= (month <= 2) ? 1 : 0;

  const int era = (year >= 0 ? year : year - 399) / 400;
  const unsigned int year_of_era = static_cast<unsigned int>(year - era * 400);
  const unsigned int day_of_year =
    (153 * (month + (month > 2 ? static_cast<unsigned int>(-3) : 9)) + 2) / 5 + day - 1;
  const unsigned int day_of_era =
    year_of_era * 365 + year_of_era / 4 - year_of_era / 100 + day_of_year;

  return static_cast<long long>(era) * 146097LL +
         static_cast<long long>(day_of_era) -
         719468LL;
}

// Returns a simplified half-life in days for each isotope.
double Source::get_half_life_days(const std::string& type)
{
  if(type == "Na-22")
  {
    return 950.0;
  }

  if(type == "Cs-136")
  {
    return 13.0;
  }

  if(type == "Co-92")
  {
    return 0.5;
  }

  throw std::invalid_argument("Cannot determine half-life for invalid source type.");
}

// constructors and destructor
Source::Source()
  : id_(0), type_("Na-22"), acquisition_date_{2000, 1, 1}, activity_(1.0)
{
  if(used_ids_.count(id_) > 0)
  {
    throw std::invalid_argument("Default Source ID 0 is already in use.");
  }

  used_ids_.insert(id_);
}

Source::Source(int id, const std::string& type, const Date& date, double activity)
  : id_(0), type_("Na-22"), acquisition_date_{2000, 1, 1}, activity_(1.0)
{
  if(used_ids_.count(id_) > 0)
  {
    throw std::invalid_argument("Default Source ID 0 is already in use.");
  }

  used_ids_.insert(id_);

  set_id(id);
  set_type(type);
  set_date(date);
  set_activity(activity);
}

Source::~Source()
{
  used_ids_.erase(id_);
}

// Getters for source properties
int Source::get_id() const
{
  return id_;
}

std::string Source::get_type() const
{
  return type_;
}

Date Source::get_date() const
{
  return acquisition_date_;
}

double Source::get_activity() const
{
  return activity_;
}

double Source::get_current_activity(const Date& measurement_date) const
{
  long long acquisition_day_count = days_from_civil(acquisition_date_);
  long long measurement_day_count = days_from_civil(measurement_date);
  long long elapsed_days = measurement_day_count - acquisition_day_count;

  // Leaves activity unchanged if measurement happens before acquisition.
  if(elapsed_days <= 0)
  {
    return activity_;
  }

  double half_life_days = get_half_life_days(type_);
  double decay_factor = std::pow(0.5, static_cast<double>(elapsed_days) / half_life_days);

  return activity_ * decay_factor;
}

// Setters include validation to ensure the source remains in a valid state.
void Source::set_id(int id)
{
  if(id < 0)
  {
    throw std::invalid_argument("Source ID must be non-negative.");
  }

  if(id != id_ && used_ids_.count(id) > 0)
  {
    throw std::invalid_argument("Source ID already exists.");
  }

  used_ids_.erase(id_);
  id_ = id;
  used_ids_.insert(id_);
}

void Source::set_type(const std::string& type)
{
  if(!is_valid_type(type))
  {
    throw std::invalid_argument(
      "Invalid source type. Allowed values are Na-22, Cs-136, Co-92."
    );
  }

  type_ = type;
}

void Source::set_date(const Date& date)
{
  if(!is_valid_date(date))
  {
    throw std::invalid_argument("Invalid acquisition date.");
  }

  acquisition_date_ = date;
}

void Source::set_activity(double activity)
{
  if(activity <= 0.0)
  {
    throw std::invalid_argument("Activity must be greater than zero.");
  }

  activity_ = activity;
}

// Returns a formatted string representation of the source's current state.
std::string Source::to_string() const
{
  std::ostringstream output_stream;

  output_stream << "Source{id=" << id_
                << ", type=" << type_
                << ", acquired="
                << acquisition_date_.year << "-"
                << acquisition_date_.month << "-"
                << acquisition_date_.day
                << ", activity=" << activity_ << " Bq/kg"
                << "}";

  return output_stream.str();
}