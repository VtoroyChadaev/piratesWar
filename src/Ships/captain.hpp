#ifndef CAPTAIN_HPP
#define CAPTAIN_HPP

#include <string>

struct Captain {
  std::string full_name_ = "";
  std::string rank_ = "";

  Captain() {};

  Captain(const std::string &full_name, const std::string &rank)
      : full_name_(full_name), rank_(rank) {}

  Captain &operator=(const Captain&other_cap) {
    if (this == &other_cap) {
      return *this;
    }

    full_name_ = other_cap.full_name_;
    rank_ = other_cap.rank_;

    return *this;
  }

  friend std::ostream &operator<<(std::ostream &os, const Captain &cap) {
    std::string output = cap.full_name_;

    if (cap.rank_.size() && cap.rank_ != "-") {
      output += ", " + cap.rank_;
    }

    os << output;
    return os;
  }
};

#endif // CAPTAIN_HPP
