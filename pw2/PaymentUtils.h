#pragma once
#include <iostream>
#include <string>
#include "Payment.h"

namespace Payment {

  class CardPayment: public PaymentProcessor {
    public:
      bool
      IPaymentMethod(const char (&)[17]) const;
  };

  class PayPalPayment: public PaymentProcessor {
    public:
      bool
      IPaymentMethod(const char (&)[20]) const;

      bool
      ProcessPayment(const char (&)[17]) const = delete;
  };

  class CryptoPayment: public PaymentProcessor {
    public:
      bool
      IPaymentMethod(const char (&)[43]) const;

      bool
      ProcessPayment(const char (&)[17]) const = delete;
  };
}

