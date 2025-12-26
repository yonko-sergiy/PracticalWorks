#include <string>
#include <fstream>
#include "orderUtils.h"

namespace Order {
  void
  OrderSys::SaveOrderToFile(const std::string& fileName) {
    std::ofstream writer(fileName);
    if (writer.is_open()) {
      std::cout << "Writing file " << fileName << "..." << std::endl;
      writer << ReadOrder();
      writer.close();
      std::cout << "File wrote successfully!" << std::endl;
    } else {
      std::cout << "Error opening file: " << fileName << std::endl;
    }
  }

  void
  OrderWeb::SendEmail(const std::string& email) {
    std::cout << "Sending email to " << email << "..." << std::endl;
    std::cout << ReadOrder();
    std::cout << "Email sent successfully!" << std::endl;

  }
}

