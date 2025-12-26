#include <iostream>
#include "order.h"
#include "orderUtils.h"

class OrderUniversal:
public Order::OrderSys,
public Order::OrderWeb {};

int main() {
    OrderUniversal order;

    order.AddItem("Laptop", 25000);
    order.AddItem("Mouse", 800);
    order.AddItem("Keyboard", 1200);

    order.OrderSys::SaveOrderToFile("order.txt");
    order.OrderWeb::SendEmail("customer@example.com");

    std::cout << "Order completed!" << std::endl;
    return 0;
}

