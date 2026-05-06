#ifndef SHOP_HPP
#define SHOP_HPP

#include "../Mission/resources_service.hpp"
#include "../Ships/ship.hpp"
#include "../Table/table.hpp"
#include "../Weapon/weapon.hpp"
#include <memory>

class Shop {
private:
  Table<std::string, Ship> ships_;     // Ship model is key
  Table<std::string, Weapon> weapons_; // Weapon model is key
  ResourcesService &budget_service_;

public:
  Shop(vector::Vector<Elem<std::string, std::shared_ptr<Ship>>> &&ships,
       vector::Vector<Elem<std::string, std::shared_ptr<Weapon>>> &&weapons,
       ResourcesService &budget_service)
      : ships_(std::move(ships)), weapons_(std::move(weapons)),
        budget_service_(budget_service) {};

  friend std::ostream &operator << (std::ostream &os, const Shop &shop);
  void friend display_ships(const Shop &shop);
  void friend display_weapons(const Shop &shop);


  void
  set_ships(vector::Vector<Elem<std::string, std::shared_ptr<Ship>>> &&ships) {
    ships_ = std::move(ships);
  }

  void set_weapons(
      vector::Vector<Elem<std::string, std::shared_ptr<Weapon>>> &&weapons) {
    weapons_ = std::move(weapons);
  }

  void set_budget(ResourcesService &budget) { budget_service_ = budget; }

  const std::shared_ptr<Ship> &buy_ship(const std::string &model) {
    try {
      auto &elem = ships_.find(model);
      budget_service_.take_costs(elem.data_->cost_);
      return elem.data_;
    } catch (std::invalid_argument &ia) {
      throw std::invalid_argument("NO SUCH SHIP IN SHOP");
    }
  }

  const std::shared_ptr<Weapon> &buy_weapon(const std::string &model) {
    try {
      auto &elem = weapons_.find(model);
      budget_service_.take_costs(elem.data_->cost());
      return elem.data_;

    } catch (std::invalid_argument &ia) {
      throw std::invalid_argument("NO SUCH WEAPON IN SHOP");
    }
  }

  const std::shared_ptr<Weapon> &get_weapon(const std::string &model) const {
    try {
      auto &elem = weapons_.find(model);
      return elem.data_;
    } catch (std::invalid_argument &ia) {
      throw std::invalid_argument("NO SUCH WEAPON AVAILABLE");
    }
  }

  const std::shared_ptr<Ship> &get_ship(const std::string &model) const {
    try {
      auto &elem = ships_.find(model);
      return elem.data_;

    } catch (std::invalid_argument &ia) {
      throw std::invalid_argument("NO SUCH SHIP AVAILABLE");
    }
  }

  void refund_ship(const std::string &model) {
    auto &elem = ships_.find(model);
    budget_service_.return_costs(elem.data_->cost_);
  }

  /*
  void refund_weapon(const std::string &model) {
    auto &elem = weapons_.find(model);
    budget_service_.return_costs(elem.data_->cost());
  }
  */
};
#endif // SHOP_HPP
