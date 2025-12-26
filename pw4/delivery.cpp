

#include "delivery.h"

namespace Delivery {
  double
  CourierDelivery::Caculate(double weight, double distance) const {
    return 50 + weight * 10 + distance * 5;
  }

  string
  CourierDelivery::GetDeliveryInfo() const {
    return "Розрахунок за формулою кур'єрської доставки";
  }

  double
  NovaPoshtaDelivery::Caculate(double weight, double distance) const {
    int additional = 0;
    if (distance >= 200) {
      additional = 30;
    } else if (distance >= 50) {
      additional = 15;
    }
    return 40 + weight * 8 + additional;
  }

  string
  NovaPoshtaDelivery::GetDeliveryInfo() const {
    return "Розрахунок за формулою Нової Пошти";
  }

  double
  PickupDelivery::Caculate(double weight, double distance) const {
    return 0;
  }

  string
  PickupDelivery::GetDeliveryInfo() const {
    return "Самовивіз з пункту видачі (безкоштовно)";
  }

  double
  ExpressDelivery::Caculate(double weight, double distance) const {
    return 100 + weight * 15 + distance * 8;
  }

  string
  ExpressDelivery::GetDeliveryInfo() const {
    return "Доставка до дому, гарантовано протягом 24 годин";
  }

  void DeliveryContext::SetStrategy(IDeliveryStrategy *strategy) {
    this->strategy.release();
    this->strategy.reset(strategy);
  }

  // Do not reccomend for use (experimental)
  void DeliveryContext::SetStrategy(unique_ptr<IDeliveryStrategy> strategy) {
    this->strategy = move(strategy);
  }

  // Do not reccomend for use (experimental)
  template<typename Strategy>
  void DeliveryContext::SetStrategy() {
    this->strategy = std::make_unique<Strategy>();
  }

  double DeliveryContext::CaculateCost(double weight, double distance) const {
    if (this->strategy) {
      return this->strategy->Caculate(weight, distance);
    }
    return -1;
  }

  void DeliveryContext::DisplayDeliveryInfo() const {
    if (this->strategy) {
      cout << "\n" << this->strategy->GetDeliveryInfo() << endl;
    } else {
      cout << "\n#Warning: Delivery is not chosed!\n" << endl;
    }
  }
  string DeliveryContext::GetDeliveryInfo() const {
    if (this->strategy) {
      return this->strategy->GetDeliveryInfo();
    } else {
      return "#Warning: Delivery is not chosed!";
    }
  }
}
