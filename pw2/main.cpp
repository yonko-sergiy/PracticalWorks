#include <iostream>
#include "PaymentUtils.h"

void PaymentSimulation(bool paymentResult) {
  std::cout << "_____________" << std::endl;
  if (paymentResult) {
    std::cout << "Payment successfully complited!" << std::endl;
  } else {
    std::cout << "Payment failed!" << std::endl;
  }
  std::cout << "\n" << std::endl;
}

int main() {
  char card[17]   = "1234567890101112";
  char paypal[20] = "c14Ub4BG0E06rt186ns";
  char crypto[43] = "bc1d42UNb54eBiGm0qEM0h6r2h8n532to9jtp186ns";


  Payment::CardPayment cardPayment;
  Payment::PayPalPayment payPalPayment;
  Payment::CryptoPayment cryptoPayment;

  PaymentSimulation(cardPayment.IPaymentMethod(card));
  PaymentSimulation(payPalPayment.IPaymentMethod(paypal));
  PaymentSimulation(cryptoPayment.IPaymentMethod(crypto));

  // ProcessPayment for PayPalPayment and CryptoPayment is deleted.
  // PaymentSimulation(payPalPayment.ProcessPayment(card)); <-- code will throw error.

  // Functional of PaymentProcessor is stable.
  Payment::PaymentProcessor paymentProcessor;
  PaymentSimulation(paymentProcessor.ProcessPayment(card));

  return 0;
}

