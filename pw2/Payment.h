#pragma once
#include <iostream>
#include <string>

namespace Payment {
  class PaymentProcessor {
    public:
      virtual ~PaymentProcessor() = default;
      bool
      ProcessPayment(const char (&)[17]) const;
  };
}

