#ifndef SOURCE_H
#define SOURCE_H

#include <string>
#include <unordered_set>

// struct to represent a date with year, month, and day fields
struct Date
{
    int year;
    int month;
    int day;
};

class Source
{
private:
    // Source properties
    int id_;
    std::string type_;
    Date acquisition_date_;
    double activity_;

    // Static set to track used IDs and ensure uniqueness
    static std::unordered_set<int> used_ids_;

    // Validation functions for source properties
    static bool isValidDate(const Date& date);
    static bool isValidType(const std::string& type);

public:
    // Constructors and destructor
    Source();
    Source(int id, const std::string& type, const Date& date, double activity);
    ~Source();

    // Delete copy constructor and copy assignment operator to prevent copying of Source objects
    Source(const Source&) = delete;
    Source& operator=(const Source&) = delete;

    // Getters and setters for source properties
    int getId() const;
    std::string getType() const;
    Date getDate() const;
    double getActivity() const;

    // Setters include validation and manage the static set of used IDs to ensure uniqueness
    void setId(int id);
    void setType(const std::string& type);
    void setDate(const Date& date);
    void setActivity(double activity);

    // Method to return a string representation of the Source object for easy printing
    std::string toString() const;
};

#endif