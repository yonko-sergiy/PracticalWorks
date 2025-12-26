#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include "order.h"

namespace Order {
  void
  Order::AddItem(const std::string& item, double price) {
      this->items.push_back(item);
      this->prices.push_back(price);
  }

  float
  Order::CalculateTotal() const {
      return std::reduce(prices.begin(), prices.end());
  }

  std::string
  Order::ReadOrder() const {
    std::string fullOrder = "";
    fullOrder += "Order details:\n";
    for (size_t i = 0; i < items.size(); i++) {
      fullOrder += items[i] + " - " + std::to_string(prices[i]) + " UAH\n";
    }
    fullOrder += "Total: " + std::to_string(CalculateTotal()) + " UAH\n";
    return fullOrder;
  }

  const std::vector<std::string>&
  Order::GetItems() const {
    return items;
  }

  const std::vector<double>&
  Order::GetPrices() const {
    return prices;
  }

}

