#ifndef RESOURCES_SERVICE_HPP
#define RESOURCES_SERVICE_HPP

#include <stdexcept>
class ResourcesService {
private:
  double amount_spent_ = 0.0;
  double max_amount_ = 0.0;

public:
  ResourcesService() {}

  ResourcesService(const double &max_amount)
      : max_amount_(max_amount) {}

  double amount_spent() const { return amount_spent_; }
  
  double amount_left() const { return max_amount_ - amount_spent_; }

  double max_amount() const { return max_amount_; }

  void set_max_amount(const double &max_amount) { max_amount_ = max_amount; }

  void take_costs(const double &costs_amount) {
    if (costs_amount + amount_spent_ > max_amount_) {
      throw std::invalid_argument("CAN'T SPEND SUCH AMOUNT");
    }

    amount_spent_ += costs_amount;
  }

  void return_costs(const double &refund_amount) {
    if (amount_spent_ - refund_amount < 0.0) {
      throw std::invalid_argument("CAN'T REFUND SUCH AMOUNT");
    }

    amount_spent_ -= refund_amount;

  }
};

#endif // RESOURCES_SERVICE_HPP
