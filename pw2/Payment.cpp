#include <iostream>
#include <string>
#include <cstdlib>
#include "Payment.h"


namespace Payment {
  bool
  PaymentProcessor::ProcessPayment(const char (&card)[17]) const {
    srand(time(0));
    std::cout << "Card payment ...\n" 
              << "ID" << card 
              << std::endl;
    bool paymentResult = (rand() % 2) == 0;
    return paymentResult;
  }
}

