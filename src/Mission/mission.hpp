#ifndef MISSION_HPP
#define MISSION_HPP

#include "../Base/cargo_base.hpp"
#include "../Base/pirates_base.hpp"
#include "../Table/table.hpp"
// #include "battle.hpp"
#include "clock.hpp"
#include "escort_service.hpp"
#include "pirates_service.hpp"
#include "resources_service.hpp"
#include "shop.hpp"

// GameService
class Mission {
public:
  vector::Vector<PiratesBase> pirates_bases_;
  ResourcesService budget_;
  Shop shop_;
  PiratesService pirates_;
  //  Battle battle_; realize later for auto_atack
  vector::Vector<CargoBase> cargo_bases_;
  ResourcesService cargo_;
  EscortService escort_;

  Mission(
      vector::Vector<CargoBase> &&bases_coords,
      vector::Vector<PiratesBase> &&pirates_coords,
      const double &max_budget_amount, const double &max_cargo_amount,
      vector::Vector<Elem<std::string, std::shared_ptr<Ship>>> &&ships_models,
      vector::Vector<Elem<std::string, std::shared_ptr<Weapon>>>
          &&weapons_models_,
      const double &secs_per_tick);

  void tick();

  void buy_escort_ship(const std::string &name, const std::string &model,
                       const std::string &cap_name,
                       const std::string &cap_rank);

  void refund_escort_ship(const std::string &name);

  void set_current_pirates_ship_model(const std::string &ship_model);

  void set_current_pirates_weapon_model(const std::string &weapon_model);

  Ship &get_escort_ship(const std::string &name);

  Ship &get_pirates_ship(const std::string &name);

  void manual_attack_pirates(const std::string &atacker_name,
                             const std::string &target_name);

  void manual_attack_escort(const std::string &atacker_name,
                            const std::string &target_name);

  void manual_pirates_shoot_point(const std::string &atacker_name,
                                  const Point &target);

  void manual_escort_shoot_point(const std::string &atacker_name,
                                 const Point &target);

  void add_weapon_to_ship(const std::string &weapon_model,
                          const std::string &ship_name);

  void load_stuff_to_ship(const double &amount,
                          const std::string &name);

  /* TODO
   * std::atomic ?
   * fetch_add
   * fetch_sub
   * > 1 operation ==> data race!
   * compare_exchange_weak(T &expected, T desired)
   * compare_exchange_strong(T &expected, T desired)
   * race condition - logic error
   * data race - low level (memory) error, can be handled with atomic
   * thread sanitizer: data race, ...
   * thread sanitizer: can't handle race condition
   */
  void auto_atack_by_pirates();


  void auto_load_stuff();

  bool battle_is_going() const { return battle_is_going_; }

  bool is_going() const { return mission_is_going_; }

  friend std::ostream &operator<<(std::ostream &os,
                                  const Mission &mission) noexcept;

  void display_battle_status() const ; // TODO: realize


  void friend display_ships_available_to_atack(
      const std::string &atacking_ship_name); // Here?

  void remove_escort_ship(const std::string &name);

  void remove_pirates_ship(const std::string &name);

private:
  void update_battle_status();

  bool check_for_arrival() const;

  void move_ships(const double &time, const Point &radius_vector);

  Point current_start_point_;

  Point current_end_point_;

  size_t start_point_index_ = 0;

  double secs_per_tick_ = 1; // 1 sec

  bool battle_is_going_ = 0;
  bool mission_is_going_ = 0;
  Clock time_;
};

#endif // MISSION_HPP
