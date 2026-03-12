#include "Source.h"

#include <sstream>
#include <stdexcept>

// Initialise the static set of used IDs to ensure uniqueness across all Source objects.
std::unordered_set<int> Source::used_ids_;

// Validation function to check if a given date is valid according to the specified rules.
bool Source::isValidDate(const Date& date)
{
    if (date.year < 1900)
    {
        return false;
    }

    if (date.month < 1 || date.month > 12)
    {
        return false;
    }

    if (date.day < 1 || date.day > 31)
    {
        return false;
    }

    return true;
}

// Validation function to check if a given source type is valid according to the specified rules.
bool Source::isValidType(const std::string& type)
{
    return type == "Na-22" || type == "Cs-136" || type == "Co-92";
}

// Default constructor. Creates a valid default Source object
Source::Source()
    : id_(0), type_("Na-22"), acquisition_date_{2000, 1, 1}, activity_(1.0)
{
    if (used_ids_.count(id_) > 0)
    {
        throw std::invalid_argument("Default Source ID 0 is already in use.");
    }

    used_ids_.insert(id_);
}

// Parameterised constructor. Uses setters so validation logic is centralised in one place.
Source::Source(int id, const std::string& type, const Date& date, double activity)
    : id_(0), type_("Na-22"), acquisition_date_{2000, 1, 1}, activity_(1.0)
{
    if (used_ids_.count(id_) > 0)
    {
        throw std::invalid_argument("Default Source ID 0 is already in use.");
    }

    used_ids_.insert(id_);

    setId(id);
    setType(type);
    setDate(date);
    setActivity(activity);
}

// Destructor. Removes the source ID from the static set of used IDs to allow it to be reused by future Source objects.
Source::~Source()
{
    used_ids_.erase(id_);
}

// Getters for source properties.
int Source::getId() const
{
    return id_;
}

std::string Source::getType() const
{
    return type_;
}

Date Source::getDate() const
{
    return acquisition_date_;
}

double Source::getActivity() const
{
    return activity_;
}

// Setters for source properties. Setters include validation and manage the static set of used IDs to ensure uniqueness.
void Source::setId(int id)
{
    if (id < 0)
    {
        throw std::invalid_argument("Source ID must be non-negative.");
    }

    if (id != id_ && used_ids_.count(id) > 0)
    {
        throw std::invalid_argument("Source ID already exists.");
    }

    used_ids_.erase(id_);
    id_ = id;
    used_ids_.insert(id_);
}

void Source::setType(const std::string& type)
{
    if (!isValidType(type))
    {
        throw std::invalid_argument(
            "Invalid source type. Allowed values are Na-22, Cs-136, Co-92.");
    }

    type_ = type;
}

void Source::setDate(const Date& date)
{
    if (!isValidDate(date))
    {
        throw std::invalid_argument("Invalid acquisition date.");
    }

    acquisition_date_ = date;
}

void Source::setActivity(double activity)
{
    if (activity <= 0.0)
    {
        throw std::invalid_argument("Activity must be greater than zero.");
    }

    activity_ = activity;
}

// Method to return a string representation of the Source object for easy printing.
std::string Source::toString() const
{
    std::ostringstream output;

    output << "Source{id=" << id_
           << ", type=" << type_
           << ", acquired="
           << acquisition_date_.year << "-"
           << acquisition_date_.month << "-"
           << acquisition_date_.day
           << ", activity=" << activity_ << " Bq/kg"
           << "}";

    return output.str();
}