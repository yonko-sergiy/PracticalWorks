#pragma once
#include <iostream>
#include <string>
#include "order.h"

namespace Order {
  class OrderSys: virtual public Order {
    public:
      void
      SaveOrderToFile(const std::string& fileName);
  };

  class OrderWeb: virtual public Order {
    public:
      void
      SendEmail(const std::string& email);
   };
}

