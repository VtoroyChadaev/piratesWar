#ifndef CARGO_HPP
#define CARGO_HPP

struct Cargo {
  virtual void calc_max_speed() = 0;
  virtual void load_stuff(const double &amount) = 0;
  virtual double current_load() const = 0;
  virtual double max_load() const = 0;
  virtual ~Cargo() = default;
  //UPGRADE: virtual void unload_stuff(const double &amount) = 0;
};

#endif // CARGO_HPP
#define CARGO_HPP

