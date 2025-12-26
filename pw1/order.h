#pragma once
#include <iostream>
#include <vector>
#include <string>

namespace
Order {
  class Order {
    private:
        std::vector<std::string> items;
        std::vector<double> prices;

    public:
      void
      AddItem(const std::string& item, double price);

      float
      CalculateTotal() const;

      std::string
      ReadOrder() const;

      const std::vector<std::string>&
      GetItems() const;

      const std::vector<double>&
      GetPrices() const;
  };
}

