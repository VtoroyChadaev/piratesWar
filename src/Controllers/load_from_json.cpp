#include "load_from_json.hpp"
#include "../Ships/cargo_ship.hpp"
#include "../Ships/military_ship.hpp"
#include "../Ships/military_transport.hpp"
#include "json.hpp"
#include <fstream>
#include <memory>

using std::string;
using Json = nlohmann::json;

Mission load_mission_from_json(const string &filename) {
  std::ifstream file(filename, std::ifstream::binary);

  if (!file.is_open()) {
    throw std::runtime_error("Failed to open JSON file.");
  }

  Json config;
  file >> config;

  vector::Vector<CargoBase> cargo_bases;
  for (const auto &base : config["cargo_bases"]) {
    cargo_bases.append(
        CargoBase(Point(base["x"], base["y"]), base["width"], base["height"]));
  }

  vector::Vector<PiratesBase> pirates_bases;
  for (const auto &base : config["pirates_bases"]) {
    pirates_bases.append(PiratesBase(Point(base["x"], base["y"]),
                                     base["max_capacity"], base["range"]));
  }

  vector::Vector<Elem<string, std::shared_ptr<Ship>>> ship_models;

  for (const auto &ship : config["ships"]) {
    std::shared_ptr<Ship> ship_ptr;

    if (ship.contains("max_load") && ship.contains("armour")) {
      ship_ptr = std::make_shared<MilitaryTransport>(
          ship["model"], ship["max_speed"], ship["max_health"], ship["cost"],
          ship["armour"], ship["max_load"]);

    } else if (ship.contains("armour")) {
      ship_ptr = std::make_shared<MilitaryShip>(
          ship["model"], ship["max_speed"], ship["max_health"], ship["cost"],
          ship["armour"]);

    } else if (ship.contains("max_load")) {
      ship_ptr = std::make_shared<CargoShip>(ship["model"], ship["max_speed"],
                                             ship["max_health"], ship["cost"],
                                             ship["max_load"]);
    } else {
      ship_ptr = std::make_shared<Ship>(ship["model"], ship["max_speed"],
                                        ship["max_health"], ship["cost"]);
    }

    ship_models.append(
        Elem<string, std::shared_ptr<Ship>>(ship["model"], ship_ptr));
  }

  vector::Vector<Elem<string, std::shared_ptr<Weapon>>> weapons_models;

  for (const auto &weapon : config["weapons"]) {
    std::shared_ptr<Weapon> weapon_ptr = std::make_shared<Weapon>(
        weapon["model"], weapon["damage"], weapon["firing_rate"],
        weapon["shooting_range"], weapon["max_ammo"], weapon["cost"]);

    weapons_models.append(
        Elem<string, std::shared_ptr<Weapon>>(weapon["model"], weapon_ptr));
  }

  return Mission(std::move(cargo_bases), std::move(pirates_bases),
                 config["budget"], config["cargo"], std::move(ship_models),
                 std::move(weapons_models), 1.0);
}
