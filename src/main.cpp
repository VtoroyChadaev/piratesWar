#include "Controllers/load_from_json.hpp"
#include "Mission/mission.hpp"
#include <iostream>

using std::cin;
using std::cout;
using std::endl;
using std::string;

void wait_for_key_press() {
  cout << "Press any key to continue...";
  cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  cin.get();
}

template <class T>
void user_input(std::istream &is, std::ostream &os, const string &prompt,
                std::reference_wrapper<T> var) {
  os << prompt;
  is >> var.get();

  if (is.eof()) {
    throw std::runtime_error("KeyboardInterrupt");
  }

  if (is.bad()) {
    throw std::runtime_error("BadStream");
  }

  if (is.fail()) {
    is.clear();
    is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    throw std::invalid_argument("Wrong Input");
  }
}

void shop_menu(Mission &mission);
void battle_menu(Mission &mission);

void game_menu(Mission &mission) {

  shop_menu(mission);

  while (mission.is_going()) {
    cout << endl << mission << endl;

    if (mission.battle_is_going()) {
      int choice;

      try {
        user_input<int>(cin, cout,
                        "A battle is occurring!\nPress 1 to step in!\n> ",
                        std::ref(choice));
      } catch (const std::invalid_argument &ia) {
        mission.tick();
        continue;
      }

      if (choice == 1) {
        battle_menu(mission);
      }
    }

    wait_for_key_press();
    mission.tick();
  }

  if (mission.escort_.commander_ship()->is_destroyed()) {
    cout << "Escort commander ship has been destroyed!" << endl;
    cout << "Mission failed!" << endl;
    return;
  }

  cout << endl << "Mission completed!" << endl;
  cout << "Cargo delivered: "
       << mission.cargo_.max_amount() - mission.escort_.lost_cargo_weight()
       << endl;
  cout << "Cargo lost: " << mission.escort_.lost_cargo_weight() << endl;
  cout << "Distance covered: " << mission.escort_.distance_covered() << endl;
}

void shop_menu(Mission &mission) {
  bool flag = true;
  string options("1. Buy ship\n"
                 "2. Buy weapon to ship\n"
                 "3. Refund ship\n"
                 "4. Load cargo\n"
                 "5. Auto-load cargo\n"
                 "6. Show bought ships\n"
                 "7. Choose escort commander\n"
                 "8. Start mission\n> ");

  while (flag) {
    string shop_layout =
        "\n===== SHOP Menu =====\nBuddget left: " +
        std::to_string(mission.budget_.amount_left()) +
        "\nCargo to load: " + std::to_string(mission.cargo_.amount_left()) +
        "\n";

    string menu_format = shop_layout + options;

    int choice;
    user_input<int>(cin, cout, menu_format, std::ref(choice));

    switch (choice) {

    case 1: {
      display_ships(mission.shop_);
      string name, model, captain_name, captain_rank;

      try {
        user_input<string>(cin, cout, "\nEnter ship model: ", std::ref(model));
        user_input<string>(cin, cout, "\nEnter ship name: ", std::ref(name));
        user_input<string>(cin, cout,
                           "\nEnter captain name: ", std::ref(captain_name));
        user_input<string>(cin, cout,
                           "\nEnter captain rank: ", std::ref(captain_rank));
      } catch (const std::invalid_argument &ia) {
        cout << ia.what() << endl;
      }

      try {
        mission.buy_escort_ship(name, model, captain_name, captain_rank);
        cout << "Successfull purchase!\n";
      } catch (const std::invalid_argument &ia) {
        cout << ia.what() << endl;
      }

      break;
    }

    case 2: {
      display_weapons(mission.shop_);
      string weapon_model, ship_name;

      try {
        user_input<string>(cin, cout,
                           "\nEnter weapon model: ", std::ref(weapon_model));
        user_input<string>(cin, cout,
                           "\nEnter ship name: ", std::ref(ship_name));
      } catch (const std::invalid_argument &ia) {
        cout << ia.what() << endl;
      }

      try {
        mission.add_weapon_to_ship(weapon_model, ship_name);
        cout << "\nWeapon successfully installed!\n";
      } catch (const std::invalid_argument &ia) {
        cout << ia.what() << endl;
      }

      break;
    }

    case 3: {
      string ship_name;

      try {
        user_input<string>(cin, cout, "Enter ship name: ", std::ref(ship_name));
      } catch (const std::invalid_argument &ia) {
        cout << ia.what() << endl;
      }

      try {
        mission.refund_escort_ship(ship_name);
        cout << "Ship successfully refunded, budget increased!\n";
      } catch (const std::invalid_argument &ia) {
        cout << ia.what() << endl;
      }

      break;
    }

    case 4: {
      string ship_name;
      double amount;
      try {
        user_input<string>(cin, cout, "Enter ship name: ", std::ref(ship_name));
        user_input<double>(cin, cout,
                           "\nEnter cargo amount: ", std::ref(amount));
      } catch (const std::invalid_argument &ia) {
        cout << ia.what() << endl;
      }

      try {
        mission.load_stuff_to_ship(amount, ship_name);
        cout << "Cargo loaded successfully!\n";
      } catch (const std::invalid_argument &ia) {
        cout << ia.what() << endl;
      }

      break;
    }

    case 5: {
      try {
        mission.auto_load_stuff();
      } catch (const std::invalid_argument &ia) {
        cout << ia.what() << endl;
      }

      break;
    }

    case 6: {
      display_bought_ships(mission.escort_);
      break;
    }

    case 7: {
      try {
        string commander_name;
        user_input<string>(cin, cout,
                           "Enter commander name: ", std::ref(commander_name));
        mission.escort_.set_commander(commander_name);
      } catch (const std::invalid_argument &ia) {
        cout << ia.what() << endl;
      }
      break;
    }

    case 8: {
      try {
        mission.tick();
        cout << "Mission Started!" << endl;
        flag = false;
      } catch (const std::invalid_argument &ia) {
        cout << ia.what() << endl;
      }
      break;
    }

    default: {
      cout << "Invalid choice. Try again!" << endl;
      break;
    }
    }
  }
}

void battle_menu(Mission &mission) {
  bool flag = true;

  string menu_format =
      "1. Show Escort ships\n2. Show pirates ships\n3. Attack Escort\n4. "
      "Attack Pirates\n5. I'm a fence-sitter\n> ";

  while (flag) {
    int choice;
    mission.display_battle_status();
    user_input<int>(cin, cout, menu_format, std::ref(choice));

    switch (choice) {
    case 1: {
      cout << mission.escort_;
      break;
    }

    case 2: {
      cout << mission.pirates_;
      break;
    }

    case 3: {
      string attacker;
      Point target_coords;
      try {
        user_input<string>(cin, cout,
                           "Enter attacker ship name: ", std::ref(attacker));
        user_input<Point>(cin, cout, "\nEnter point coords through space: ",
                          std::ref(target_coords));

        mission.manual_pirates_shoot_point(attacker, target_coords);
        cout << "Successful shot!" << endl;
      } catch (const std::invalid_argument &ia) {
        cout << ia.what() << endl;
      }
      break;
    }

    case 4: {
      string attacker;
      Point target_coords;
      try {
        user_input<string>(cin, cout,
                           "Enter attacker ship name: ", std::ref(attacker));
        user_input<Point>(cin, cout,
                          "\nEnter point coords sepparated by space: ",
                          std::ref(target_coords));

        mission.manual_escort_shoot_point(attacker, target_coords);
        cout << "Successful shot!" << endl;
      } catch (const std::invalid_argument &ia) {
        cout << ia.what() << endl;
      }
      break;
    }

    case 5: {
      flag = false;
      break;
    }
    default: {
      cout << "Invalid choice. Try again!" << endl;
      break;
    }
    }
  }
}

std::ostream &operator<<(std::ostream &os, const Mission &mission) noexcept {
  os << "Escort captain: " << mission.escort_.commander() << endl;
  os << "Escort position: " << mission.escort_.commander_ship_coords() << endl;
  os << "Escort speed: " << mission.escort_.speed() << endl;
  os << "Ships left: " << mission.escort_.size() << endl;
  os << "Cargo lost: " << mission.escort_.lost_cargo_weight() << endl;
  os << "Distance covered: " << mission.escort_.distance_covered() << endl;

  return os;
}

std::ostream &operator<<(std::ostream &os, const Ship &ship) noexcept {
  ship.output(os);
  return os;
}

std::ostream &operator<<(std::ostream &os, const Weapon &weapon) noexcept {
  weapon.output(os);
  return os;
}

void display_ships(const Shop &shop) {
  for (auto &elem : shop.ships_) {
    cout << endl << "============" << endl;
    elem.data_->shop_output(cout);
    cout << endl << "============" << endl;
  }
}

void display_weapons(const Shop &shop) {
  for (auto &elem : shop.weapons_) {
    cout << endl
         << "============" << endl
         << *(elem.data_) << endl
         << "============" << endl;
  }
}

std::ostream &operator<<(std::ostream &os,
                         const EscortService &escort) noexcept {
  for (auto &elem : escort.ships_) {
    os << endl << "============" << endl;
    elem.data_->mission_output(os);
    os << endl << "============" << endl;
  }

  return os;
}

std::ostream &operator<<(std::ostream &os,
                         const PiratesService &pirates) noexcept {
  for (auto &elem : pirates.ships_) {
    os << endl << "$$$$$$$$$$$$" << endl;
    elem.data_->mission_output(os);
    os << endl << "$$$$$$$$$$$$" << endl;
  }

  return os;
}

void display_bought_ships(const EscortService &escort) {
  for (auto &elem : escort.ships_) {
    cout << endl
         << "============" << endl
         << *(elem.data_) << endl
         << "============" << endl;
  }
}

void Mission::display_battle_status() const {
  cout << endl << "Escort commander ship state: " << endl;
  escort_.commander_ship()->mission_output(cout);
  cout << endl << "Escort ships left: " << escort_.size() << endl;
  cout << "Cargo lost: " << escort_.lost_cargo_weight() << endl;
  cout << "Pirates ships left: " << pirates_.size() << endl;
  cout << endl
       << "Pirates chase escort on a " << pirates_.current_ship_model()
       << " :-o" << endl;
  cout << "They shoot with " << pirates_.current_weapon_model() << " :-o"
       << endl;
}

int main() {
  try {
    Mission mission = load_mission_from_json("config.json");
    game_menu(mission);
  } catch (const std::exception &e) {
    std::cerr << e.what() << endl;
  }
}
