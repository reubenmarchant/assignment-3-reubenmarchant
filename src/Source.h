// PHYS30762 Assignment 3: Source class.
// Declares the radioactive source data structure and the functions used to validate
// and decay source activity.
// Student ID: 11019133
// Date: 14/03/26

#ifndef SOURCE_H
#define SOURCE_H

#include <string>
#include <unordered_set>

// Stores one calendar date.
struct Date
{
  int year;
  int month;
  int day;
};

class Source
{
private:
  int id_;
  std::string type_;
  Date acquisition_date_;
  double activity_;

  static std::unordered_set<int> used_ids_;

  static bool is_valid_date(const Date& date);
  static bool is_valid_type(const std::string& type);
  static long long days_from_civil(const Date& date);
  static double get_half_life_days(const std::string& type);

public:
  Source();
  Source(int id, const std::string& type, const Date& date, double activity);
  ~Source();

  Source(const Source&) = delete;
  Source& operator=(const Source&) = delete;

  int get_id() const;
  std::string get_type() const;
  Date get_date() const;
  double get_activity() const;

  // Returns activity after decay from acquisition date to measurement date.
  double get_current_activity(const Date& measurement_date) const;

  void set_id(int id);
  void set_type(const std::string& type);
  void set_date(const Date& date);
  void set_activity(double activity);

  std::string to_string() const;
};

#endif