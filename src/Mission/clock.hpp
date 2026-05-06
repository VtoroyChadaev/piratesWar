#ifndef CLOCK_HPP
#define CLOCK_HPP

class Clock {
public:
  Clock() {};
  void reset();

  Clock &operator+=(const double &time) {
    current_time_ += time;
    return *this;
  }

  double current_time() const;

private:
  double current_time_ = 0.0;
};

#endif // CLOCK_HPP
