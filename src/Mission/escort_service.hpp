#ifndef ESCORT_SERVICE_HPP
#define ESCORT_SERVICE_HPP

#include "../Point/point.hpp"
#include "../Ships/captain.hpp"
#include "../Ships/ship.hpp"
#include "../Table/table.hpp"

class EscortService {
private:
  double speed_ = 0.0;
  double max_speed_ = 0.0;
  size_t escort_size_ = 0;
  Table<std::string, Ship> ships_;
  Captain commander_;
  double distance_covered_ = 0.0;
  double lost_cargo_weight_ = 0.0;
  Point commander_ship_coords_;
  std::shared_ptr<Ship> commander_ship_;
  double time_interval = 0.1;

public:
  TableIterator<std::string, Ship> begin() { return ships_.begin(); }

  TableIterator<std::string, Ship> end() { return ships_.end(); }

  std::reverse_iterator<TableIterator<std::string, Ship>> rbegin() {
    return ships_.rbegin();
  }

  std::reverse_iterator<TableIterator<std::string, Ship>> rend() {
    return ships_.rend();
  }

  EscortService() {};

  EscortService(
      vector::Vector<Elem<std::string, std::shared_ptr<Ship>>> &&ships);

  friend std::ostream &operator<<(std::ostream &os,
                                  const EscortService &) noexcept;

  void friend display_bought_ships(const EscortService &escort);

  const double &speed() const { return speed_; }
  const Captain &commander() const { return commander_; }
  const Point &commander_ship_coords() const { return commander_ship_coords_; }
  double lost_cargo_weight() const { return lost_cargo_weight_; }
  double distance_covered() const { return distance_covered_; }
  const size_t size() const { return escort_size_; }

  std::shared_ptr<Ship> commander_ship() {
    return commander_ship_;
  }
  
  const std::shared_ptr<Ship> commander_ship() const {
    return commander_ship_;
  }

  void set_commander(const std::string &full_name);

  void set_coords(const Point &coords);

  void recalc_max_speed();

  void depart();

  void add_ship(
      const std::shared_ptr<Ship> &ship); // consider speed, total weight, etc!

  void remove_ship(const std::string &name);

  Ship &get_ship(const std::string &name);

  Ship &get_ship(const Point &point);

  const Ship &find_ship(const std::string &name) const;

  const Ship &find_ship(const Point &point) const;

  void move_ships(const double &time, const Point &radius_vector);

  friend std::ostream &operator<<(std::ostream &os,
                                  const EscortService &escort) noexcept;
};

#endif // ESCORT_SERVICE_HPP
