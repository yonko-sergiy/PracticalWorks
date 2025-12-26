#include <string>
#include <cstdlib>
#include "Payment.h"
#include "PaymentUtils.h"

namespace Payment {

  bool
  CardPayment::IPaymentMethod(const char (&card)[17]) const {
    bool paymentResult = this->ProcessPayment(card);
    return paymentResult;
  }

  bool
  PayPalPayment::IPaymentMethod(const char (&id)[20]) const {
    srand(time(0));
    std::cout << "PayPal payment ...\n" 
              << "ID(" << id
              << ")" <<std::endl;
    bool paymentResult = (rand() % 5) == 0;
    return paymentResult;
  }

  bool
  CryptoPayment::IPaymentMethod(const char (&id)[43]) const {
    srand(time(0));
    std::cout << "Crypto payment ...\n" 
              << "ID(" << id
              << ")" <<std::endl;
    bool paymentResult = (rand() % 3) == 0;
    return paymentResult;
  }
}

