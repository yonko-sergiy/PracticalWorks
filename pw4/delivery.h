#pragma once
#include <iostream>
#include <memory>

using namespace std;

namespace Delivery {
  class IDeliveryStrategy {
    public:
      virtual double Caculate(double weight, double distance) const = 0;
      virtual string GetDeliveryInfo() const = 0;
  };

  class CourierDelivery : public IDeliveryStrategy {
    public:
      double Caculate(double weight, double distance) const override;
      string GetDeliveryInfo() const override;
  };

  class NovaPoshtaDelivery : public IDeliveryStrategy {
    public:
      double Caculate(double weight, double distance) const override;
      string GetDeliveryInfo() const override;
  };

  class PickupDelivery : public IDeliveryStrategy {
    public:
      double Caculate(double weight, double distance) const override;
      string GetDeliveryInfo() const override;
  };

  class ExpressDelivery : public IDeliveryStrategy {
    public:
      double Caculate(double weight, double distance) const override;
      string GetDeliveryInfo() const override;
  };

  class DeliveryContext {
    private:
      unique_ptr<IDeliveryStrategy> strategy;
    public:
      void SetStrategy(IDeliveryStrategy *strategy);
      void SetStrategy(unique_ptr<IDeliveryStrategy> strategy);

      template<typename Strategy>
      void SetStrategy();
      double CaculateCost(double weight, double distance) const;
      void DisplayDeliveryInfo() const;
      string GetDeliveryInfo() const;
  };

  class Package {
    public:
      double Weight;
      string description;
  };
}

