#include "mission.hpp"
#include "../Ships/cargo.hpp"
#include "../Ships/military.hpp"
#include "../Table/table.hpp"
#include <stdexcept>

Mission::Mission(
    vector::Vector<CargoBase> &&bases_coords,
    vector::Vector<PiratesBase> &&pirates_coords,
    const double &max_budget_amount, const double &max_cargo_amount,
    vector::Vector<Elem<std::string, std::shared_ptr<Ship>>> &&ships_models,
    vector::Vector<Elem<std::string, std::shared_ptr<Weapon>>> &&weapons_models,
    const double &secs_per_tick)
    : pirates_bases_(std::move(pirates_coords)), budget_(max_budget_amount),
      shop_(std::move(ships_models), std::move(weapons_models), budget_),
      pirates_(pirates_bases_, shop_) {

  cargo_bases_ = std::move(bases_coords);

  if (cargo_bases_.size() < 2) {
    throw std::invalid_argument("SHOULD BE >= 2 CARGO BASES, HAS LESS");
  }

  cargo_.set_max_amount(max_cargo_amount);

  secs_per_tick_ = secs_per_tick;
}

void Mission::tick() {
  if (!mission_is_going_) {
    if (cargo_.amount_left() >= 1.0) {
      throw std::invalid_argument("CAN'T START MISSION: NOT ALL CARGO LOADED");
    }

    if (escort_.commander_ship() == nullptr) {
      throw std::invalid_argument(
          "CAN'T START MISSION: COMMANDER HASN'T BEEN CHOSEN");
    }

    current_start_point_ = cargo_bases_[start_point_index_].coords_;
    current_end_point_ = cargo_bases_[start_point_index_ + 1].coords_;
    mission_is_going_ = 1;
    escort_.set_coords(current_start_point_);
    escort_.depart();
  }

  time_ += secs_per_tick_;

  auto radius_vector = current_end_point_ - current_start_point_;

  radius_vector *= (1 / radius_vector.calc_norm());

  move_ships(secs_per_tick_, radius_vector);

  bool escort_arrived = check_for_arrival();

  if (escort_arrived) {
    ++start_point_index_;

    if (start_point_index_ == cargo_bases_.size() - 1) {
      mission_is_going_ = 0;
      return;
    }

    current_start_point_ = cargo_bases_[start_point_index_].coords_;
    current_end_point_ = cargo_bases_[start_point_index_ + 1].coords_;
  }

  update_battle_status();

  if (battle_is_going_) {
    auto_atack_by_pirates();

    if (escort_.commander_ship()->is_destroyed()) {
      mission_is_going_ = 0;
    }
  }
}

void Mission::buy_escort_ship(const std::string &name, const std::string &model,
                              const std::string &cap_name,
                              const std::string &cap_rank) {
  if (mission_is_going_) {
    throw std::invalid_argument("SHOP IS CLOSED DURING MISSION");
  }

  try {
    const std::shared_ptr<Ship> &ship_from_shop = shop_.buy_ship(model);

    auto ship = ship_from_shop->clone();

    ship->name_ = name;
    ship->captain_.rank_ = cap_rank;
    ship->captain_.full_name_ = cap_name;
    escort_.add_ship(ship);

  } catch (std::invalid_argument &ia) { // no budget
    throw ia;                           // Maybe do something here later
  }
}

void Mission::refund_escort_ship(const std::string &name) {
  if (mission_is_going_) {
    throw std::invalid_argument("SHOP IS CLOSED DURING MISSION");
  }

  Ship ship;

  try {
    ship = escort_.find_ship(name);
  } catch (std::invalid_argument &ia) {
    throw std::invalid_argument("SHIP WASN'T BOUGHT");
  }

  auto model = ship.ship_model_;

  escort_.remove_ship(name);
  shop_.refund_ship(model);
}

Ship &Mission::get_escort_ship(const std::string &name) {
  return escort_.get_ship(name);
}

Ship &Mission::get_pirates_ship(const std::string &name) {
  return pirates_.get_ship(name);
}

void Mission::manual_attack_pirates(const std::string &attacker_name,
                                    const std::string &target_name) {
  Ship &attacker = escort_.get_ship(attacker_name);

  if (auto *atacking_ship = dynamic_cast<Military *>(&attacker)) {
    Ship &target_ship = pirates_.get_ship(target_name);

    double damage = atacking_ship->try_shoot(target_ship.coords_);

    target_ship.take_damage(damage);

    if (target_ship.is_destroyed()) {
      remove_pirates_ship(target_name);
    }

    return;
  }

  throw std::invalid_argument("NOT MILITARY SHIP");
}

void Mission::manual_attack_escort(const std::string &attacker_name,
                                   const std::string &target_name) {
  Ship &attacker = pirates_.get_ship(attacker_name);

  if (auto *atacking_ship = dynamic_cast<Military *>(&attacker)) {
    Ship &target_ship = escort_.get_ship(target_name);

    double damage = atacking_ship->try_shoot(target_ship.coords_);

    target_ship.take_damage(damage);

    if (target_ship.is_destroyed()) {
      remove_escort_ship(target_name);
    }

    return;
  }

  throw std::invalid_argument("NOT MILITARY SHIP");
}

void Mission::add_weapon_to_ship(const std::string &weapon_model,
                                 const std::string &ship_name) {
  if (mission_is_going_) {
    throw std::invalid_argument("SHOP IS CLOSED DURING MISSION");
  }

  const std::shared_ptr<Weapon> &weapon = shop_.buy_weapon(weapon_model);

  Ship &ship = escort_.get_ship(ship_name);

  if (Military *military_ship = dynamic_cast<Military *>(&ship)) {
    military_ship->add_weapon(*weapon);
    return;
  }

  throw std::invalid_argument("NOT MILITARY SHIP");
}

void Mission::load_stuff_to_ship(const double &amount,
                                 const std::string &name) {
  if (mission_is_going_) {
    throw std::invalid_argument("CAN'T LOAD CARGO DURING MISSION");
  }

  auto &ship = escort_.get_ship(name);

  if (auto *cargo_ship = dynamic_cast<Cargo *>(&ship)) {
    if (cargo_.amount_spent() + amount >= cargo_.max_amount()) {
      throw std::invalid_argument("NO MORE CARGO AVAILABLE");
    }

    cargo_ship->load_stuff(amount);
    cargo_ship->calc_max_speed();
    escort_.recalc_max_speed();
    cargo_.take_costs(amount);
    return;
  }

  throw std::invalid_argument("NOT CARGO SHIP");
}

void Mission::auto_atack_by_pirates() {
  if (!battle_is_going_) {
    return;
  }
  
  auto target_ship = escort_.commander_ship();

  for (auto &elem: pirates_) {
    auto m_ship = dynamic_pointer_cast<Military>(elem.data_);

    if (!m_ship) {
      throw std::invalid_argument("NON-MILITARY SHIP AMONG PIRATES");
    }

    m_ship->try_shoot(target_ship);

    if (target_ship->is_destroyed()) {
      return;
    }
  }
}

// UPGRADE: create smart algorithm
void Mission::auto_load_stuff() {
  for (auto it = escort_.begin(); it != escort_.end(); ++it) {
    Ship &ship = *(it->data_);

    try {
      Cargo &cargo_ship = dynamic_cast<Cargo &>(ship);

      if (cargo_ship.max_load() == cargo_ship.current_load()) {
        continue;
      }

      if (cargo_ship.max_load() - cargo_ship.current_load() <=
          cargo_.amount_left()) {
        double stuff_amount =
            cargo_ship.max_load() - cargo_ship.current_load();

        cargo_ship.load_stuff(stuff_amount);
        cargo_ship.calc_max_speed();
        cargo_.take_costs(stuff_amount);
      } else {
        double stuff_amount = cargo_.amount_left();
        cargo_ship.load_stuff(stuff_amount);
        cargo_ship.calc_max_speed();
        cargo_.take_costs(stuff_amount);
        break;
      }
    } catch (const std::bad_cast &bc) {
      continue;
    }
  }

  escort_.recalc_max_speed();

  if (cargo_.amount_left() > 0) {
    throw std::invalid_argument("NOT ENOUGH SHIPS TO LOAD ALL CARGO");
  }
}

void Mission::update_battle_status() {
  auto escort_coords = escort_.commander_ship_coords();

  bool flag = pirates_.update_battle_status(escort_coords);

  if (flag && !battle_is_going_) {
    pirates_.spawn_ships(escort_.speed(), escort_.commander_ship_coords());
  }

  battle_is_going_ = flag;
}

bool Mission::check_for_arrival() const {
  auto escort_coords = escort_.commander_ship_coords();

  return cargo_bases_[start_point_index_ + 1].check_arrival(escort_coords);
}

void Mission::move_ships(const double &time, const Point &radius_vector) {
  escort_.move_ships(time, radius_vector);

  if (battle_is_going_) {
    pirates_.move_ships(time, radius_vector, escort_.commander_ship_coords());
  }
}

void Mission::remove_escort_ship(const std::string &name) {
  escort_.remove_ship(name);
}

void Mission::remove_pirates_ship(const std::string &name) {
  pirates_.remove_ship(name);
}

void Mission::set_current_pirates_ship_model(const std::string &ship_model) {
  pirates_.set_ship_model(ship_model);
}

void Mission::set_current_pirates_weapon_model(
    const std::string &weapon_model) {
  pirates_.set_weapon_model(weapon_model);
}

void Mission::manual_pirates_shoot_point(const std::string &attacker_name,
                                         const Point &target) {
  Ship &attacker = pirates_.get_ship(attacker_name);

  if (auto *atacking_ship = dynamic_cast<Military *>(&attacker)) {
    try {
      Ship &target_ship = escort_.get_ship(target); // throw if not found

      double damage = atacking_ship->try_shoot(target_ship.coords_);

      if (!damage) {
        throw std::invalid_argument("NO HIT");
      }

      target_ship.take_damage(damage);

      if (target_ship.is_destroyed()) {
        remove_escort_ship(target_ship.name_);
      }

      return;
    } catch (std::invalid_argument &ia) {
      throw std::invalid_argument("NO HIT");
    }
  }
  throw std::invalid_argument("NOT MILITARY SHIP");
}

void Mission::manual_escort_shoot_point(const std::string &attacker_name,
                                        const Point &target) {
  Ship &attacker = escort_.get_ship(attacker_name);

  if (auto *atacking_ship = dynamic_cast<Military *>(&attacker)) {
    try {
      Ship &target_ship = pirates_.get_ship(target); // throw if not found

      double damage = atacking_ship->try_shoot(target_ship.coords_);

      if (!damage) {
        throw std::invalid_argument("NO HIT");
      }

      target_ship.take_damage(damage);

      if (target_ship.is_destroyed()) {
        remove_pirates_ship(target_ship.name_);
      }

      return;
    } catch (std::invalid_argument &ia) {
      throw std::invalid_argument("NO HIT");
    }
  }
  throw std::invalid_argument("NOT MILITARY SHIP");
}
