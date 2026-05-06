#include "../src/Base/cargo_base.hpp"
#include "../src/Base/pirates_base.hpp"
#include "../src/Mission/mission.hpp"
#include "../src/Point/point.hpp"
#include "../src/Ships/cargo_ship.hpp"
#include "../src/Ships/military_ship.hpp"
#include "../src/Table/table.hpp"
#include "../src/Table/vector.hpp"
#include "../src/Weapon/weapon.hpp"
#include <gtest/gtest.h>

using std::string;

class MissionTest : public ::testing::Test {
protected:
  void SetUp() override {
    // Initialize cargo bases
    vector::Vector<CargoBase> cargo_bases;
    cargo_bases.append(CargoBase(Point(0.0, 0.0), 5.0, 5.0));
    cargo_bases.append(CargoBase(Point(100.0, 100.0), 5.0, 5.0));

    // Initialize pirate bases
    vector::Vector<PiratesBase> pirate_bases;

    unsigned pirates_base_ships_capacity = 6;
    double base_range = 5.0;

    pirate_bases.append(
        PiratesBase(Point(7.0, 7.0), pirates_base_ships_capacity, base_range));

    // Initialize ships for shop
    vector::Vector<Elem<string, std::shared_ptr<Ship>>> ships;

    double max_speed = 10.0;
    double health = 100.0;
    double cost = 1000.0;
    double max_load = 100.0;

    CargoShip cargo_ship("BasicCargo", max_speed, health, cost, max_load);

    ships.append(Elem<string, std::shared_ptr<Ship>>(
        "BasicCargo", std::make_shared<CargoShip>(cargo_ship)));

    double armour = 100.0;

    MilitaryShip military_ship("BasicMilitary", max_speed, health, cost,
                               armour);

    MilitaryShip pirates_ship("RubberBoat", max_speed, health, cost, armour);

    ships.append(Elem<string, std::shared_ptr<Ship>>(
        "BasicMilitary", std::make_shared<MilitaryShip>(military_ship)));

    ships.append(Elem<string, std::shared_ptr<Ship>>(
        "RubberBoat", std::make_shared<MilitaryShip>(pirates_ship)));

    // Initialize weapons for shop
    vector::Vector<Elem<string, std::shared_ptr<Weapon>>> weapons;

    double damage = 10.0;
    unsigned firing_rate = 1;
    double shooting_range = 100.0;
    double max_ammo_size = 10.0;
    cost = 100.0;

    Weapon weapon("BasicWeapon", damage, firing_rate, shooting_range,
                  max_ammo_size, cost);

    Weapon pirates_weapon("AK-47", damage, firing_rate, shooting_range,
                          max_ammo_size, cost);

    weapons.append(Elem<string, std::shared_ptr<Weapon>>(
        "BasicWeapon", std::make_shared<Weapon>(weapon)));

    weapons.append(Elem<string, std::shared_ptr<Weapon>>(
        "AK-47", std::make_shared<Weapon>(pirates_weapon)));

    // Create mission
    double budget = 5000.0;
    double cargo_amount = 100.0;
    double secs_per_tick = 1.0;

    mission = new Mission(std::move(cargo_bases), std::move(pirate_bases),
                          budget, cargo_amount, std::move(ships),
                          std::move(weapons), secs_per_tick);
  }

  void TearDown() override { delete mission; }

  Mission *mission;
};

// Test ship purchase
TEST_F(MissionTest, BuyEscortShip) {
  size_t old_max_budget = mission->budget_.max_amount();

  mission->buy_escort_ship("escort1", "BasicCargo", "Jane Doe", "Lieutenant");
  Ship &ship = mission->get_escort_ship("escort1");

  EXPECT_EQ(mission->budget_.max_amount(), old_max_budget);
  EXPECT_EQ(mission->budget_.amount_spent(), ship.cost_);
  EXPECT_EQ(ship.name_, "escort1");
  EXPECT_EQ(ship.captain_.full_name_, "Jane Doe");
  EXPECT_EQ(ship.captain_.rank_, "Lieutenant");
}

// Test refund ship
TEST_F(MissionTest, RefundEscortShip) {
  mission->buy_escort_ship("escort1", "BasicCargo", "Jane Doe", "Lieutenant");
  mission->refund_escort_ship("escort1");
  EXPECT_THROW(mission->get_escort_ship("escort1"), std::invalid_argument);
  EXPECT_EQ(mission->budget_.amount_spent(), 0);
}

// Test adding weapon to ship
TEST_F(MissionTest, AddWeaponToShip) {
  mission->buy_escort_ship("military1", "BasicMilitary", "Jane Doe",
                           "Lieutenant");
  mission->add_weapon_to_ship("BasicWeapon", "military1");
  Ship &ship = mission->get_escort_ship("military1");

  auto *military_ship = dynamic_cast<MilitaryShip *>(&ship);
  ASSERT_NE(military_ship, nullptr);
  EXPECT_EQ(military_ship->weapons_[0].cost(), 100);
  EXPECT_EQ(military_ship->weapons_installed_, 1);
}

// Test loading stuff onto cargo ship
TEST_F(MissionTest, LoadStuffToCargoShip) {
  mission->buy_escort_ship("cargo1", "BasicCargo", "Jane Doe", "Lieutenant");
  mission->load_stuff_to_ship(80, "cargo1");
  Ship &ship = mission->get_escort_ship("cargo1");

  auto *cargo_ship = dynamic_cast<CargoShip *>(&ship);
  ASSERT_NE(cargo_ship, nullptr);
  EXPECT_EQ(cargo_ship->current_load_, 80);
}

// Test tick progression
TEST_F(MissionTest, TickProgression) {
  mission->buy_escort_ship("cargo1", "BasicCargo", "Jane Doe", "Lieutenant");
  mission->escort_.set_commander("Jane Doe");
  mission->auto_load_stuff();
  mission->tick();
  Point coords = mission->escort_.commander_ship_coords();
  std::cout << "(" << coords.x_ << ", " << coords.y_ << ")" << std::endl;
  EXPECT_NEAR(coords.x_, 7, 0.1);
  EXPECT_NEAR(coords.y_, 7, 0.1);
}

// Test exception on invalid refund
TEST_F(MissionTest, RefundNonexistentShip) {
  EXPECT_THROW(mission->refund_escort_ship("nonexistent"),
               std::invalid_argument);
}

// Test exception on adding weapon to non-military ship
TEST_F(MissionTest, AddWeaponToNonMilitaryShip) {
  mission->buy_escort_ship("cargo1", "BasicCargo", "Jane Doe", "Lieutenant");
  EXPECT_THROW(mission->add_weapon_to_ship("BasicWeapon", "cargo1"),
               std::invalid_argument);
}

// Test exception on loading too much cargo
TEST_F(MissionTest, LoadTooMuchCargo) {
  mission->buy_escort_ship("cargo1", "BasicCargo", "Jane Doe", "Lieutenant");
  EXPECT_THROW(mission->load_stuff_to_ship(1500, "cargo1"),
               std::invalid_argument);
}

// Test battle check logic (placeholder)
TEST_F(MissionTest, BattleCheck) {
  mission->buy_escort_ship("cargo1", "BasicCargo", "Jane Doe", "Lieutenant");
  mission->escort_.set_commander("Jane Doe");
  mission->auto_load_stuff();
  mission->tick();
  bool flag = mission->battle_is_going();
  EXPECT_TRUE(flag);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
