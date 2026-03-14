// PHYS30762 Assignment 3: Detector class.
// Declares the detector used to measure source counts in the simulation.
// Student ID: 11013199
// Date: 14/03/26

#ifndef DETECTOR_H
#define DETECTOR_H

#include <string>

#include "Source.h"

class Detector
{
private:
  //declaration of private member variables and functions for the Detector class
  std::string type_;
  bool is_on_;
  int counts_;

  static bool is_valid_type(const std::string& type);
  static double get_efficiency_multiplier(const std::string& type);
  static double get_background_counts(const std::string& type);
  static Date get_measurement_date();

public:
  // constructors, destructor, getters, setters, and member functions for the Detector class
  Detector();
  Detector(const std::string& type, bool is_on);
  ~Detector();

  std::string get_type() const;
  bool get_is_on() const;
  int get_counts() const;

  void set_type(const std::string& type);
  void set_is_on(bool is_on);
  void set_counts(int counts);

  int measure(const Source& source);

  std::string to_string() const;
};

#endif