#include <iostream>
#include <filesystem>
#include <fstream>
#include "delivery.h"


using namespace std;

// Declaration of delivery objects
Delivery::CourierDelivery     courierDelivery;
Delivery::NovaPoshtaDelivery  novaPoshtaDelivery;
Delivery::PickupDelivery      pickupDelivery;
Delivery::ExpressDelivery     expressDelivery;

Delivery::DeliveryContext     deliveryContext;


int InputInt() {
  int number;
  cout << "> ";
  while (!(cin >> number)) {  // Keep asking until the user enters a valid number
    cout << "\nInvalid input. Try again!\n";
    cout << "\n> ";
    cin.clear(); // Reset input errors
    cin.ignore(1000, '\n'); // Remove bad input
  }
  return number;
}

double InputDouble() {
  double number;
  cout << "> ";
  while (!(cin >> number)) {  // Keep asking until the user enters a valid number
    cout << "\nInvalid input. Try again!\n";
    cout << "\n> ";
    cin.clear(); // Reset input errors
    cin.ignore(1000, '\n'); // Remove bad input
  }
  return number;
}

string InputString() {
  string line;
  cout << "> ";
  cin >> line;
  return line;
}

void SelectDelivery(int *value) {
  int val;
  while (true) {

    deliveryContext.DisplayDeliveryInfo();

    cout
      << "\nChose delivery:"  << endl
      << "\t1 - Courier delivery"      << ((*value == 1) ? "*" : "") << endl
      << "\t2 - Nova Poshta delivery"  << ((*value == 2) ? "*" : "") << endl
      << "\t3 - Pickup delivery"       << ((*value == 3) ? "*" : "") << endl
      << "\t4 - Express delivery"      << ((*value == 4) ? "*" : "") << endl
      << "\t5 - ALL deliveries"        << ((*value == 5) ? "*" : "") << endl
      << "\n\t9 - Exit menu"           << endl
      << "\t0 - Exit program"          << endl
      << "Input numeric value...\n"    << endl;

    val = InputInt();

    switch (val) {
      case 1:
        *value = val;
        deliveryContext.SetStrategy(&courierDelivery);
        cout << "\nCourier delivery\n" << endl;
        break;
      case 2:
        *value = val;
        deliveryContext.SetStrategy(&novaPoshtaDelivery);
        cout << "\nNova Poshta delivery\n" << endl;
        break;
      case 3:
        *value = val;
        deliveryContext.SetStrategy(&pickupDelivery);
        cout << "\nPickup delivery\n" << endl;
        break;
      case 4:
        *value = val;
        deliveryContext.SetStrategy(&expressDelivery);
        cout << "\nExpress delivery\n" << endl;
        break;
      case 5:
        *value = val;
        cout << "\nALL deliveries\n" << endl;
        break;
      case 9:
        break;
      case 0:
        exit(0);
      default:
        cout << "\nOut of the scope!\n" << endl;
        continue;
    }
    break;
  }
}


void SelectAction(int *value) {
  cout
    << "\nChose action:"        << endl
    << "\t1 - Choose delivery"  << endl
    << "\t2 - Caculate cost"    << endl
    << "\t3 - Show history"    << endl
    << "\n\t0 - Exit program"   << endl;

  *value = InputInt();
}


double CaculateCost() {
  cout << "\nInput weight\n"    << endl;
  double weight = InputDouble();
  cout << "\nInput distance\n"  << endl;
  double distance = InputDouble();
  return deliveryContext.CaculateCost(weight, distance);
}

string RemoveLastChars(string str, int count) {
  str.resize(str.length() - count);
  return str;
}

string AllDeliveries(double discount) {

  cout << "\nInput weight\n"    << endl;
  double weight = InputDouble();
  cout << "\nInput distance\n"  << endl;
  double distance = InputDouble();

  double costs[4] = {
    courierDelivery.Caculate(weight, distance),
    novaPoshtaDelivery.Caculate(weight, distance),
    pickupDelivery.Caculate(weight, distance),
    expressDelivery.Caculate(weight, distance)
  };

  string info[4] = {
    courierDelivery.GetDeliveryInfo(),
    novaPoshtaDelivery.GetDeliveryInfo(),
    pickupDelivery.GetDeliveryInfo(),
    expressDelivery.GetDeliveryInfo()
  };
  string full = "";

  for (int i = 0; i < 4; i++) {
    full +=
      "|\t" + RemoveLastChars(to_string(costs[i]), 4) +
      "UAH\t|\t" + RemoveLastChars(to_string(costs[i] * (1 - discount)), 4) +
      "UAH\t|\t" +  info[i] + "\n";
  }
  return full;
}

void AddHistory(const string &fileName, const string &content) {
  ofstream writer;
  writer.open(fileName, ios::app);
  if (writer.is_open()) {
    writer << content;
  } else {
    cout << "\nWarning! Order is not saved.\n" << endl;
  }
  writer.close();
}

string GetHistory(const string &fileName) {
  ifstream reader(fileName);
  stringstream buffer;
  buffer << reader.rdbuf();
  return buffer.str();
}

int main() {

  int action = 1;
  int method = 0;

  double tmpCost = 0;
  double tmpDicountCost = 0;

  string tmpPakageName;
  string tmpFullPakage;

  string fileName = "file.txt";

  const double discount = .1;

  cout << "Welcome!" << endl;
  while (action) {
    if (method == 0) {
      action = 1;
    }
    switch (action) {
      case 1:
        SelectDelivery(&method);
        break;
      case 2:
        cout << "\nInput Pakage name\n" << endl;
        tmpPakageName = InputString();
        if (method == 5) {
          cout << "\nПорівняння тарифів\n" << endl;
          tmpFullPakage = "\nPakage: " + tmpPakageName + "\n";
          tmpFullPakage += AllDeliveries(
            discount
          );
        } else {
          deliveryContext.DisplayDeliveryInfo();
          tmpCost = CaculateCost();
          tmpDicountCost = tmpCost * (1 - discount);
          tmpFullPakage = "\nPakage: " + tmpPakageName + "\n" +
                          "|\trate price\t|\t" + "rebate " + RemoveLastChars(to_string(100 * discount), 4) + "%\t|\t\n"
                          "|\t" + RemoveLastChars(to_string(tmpCost), 4) + "UAH\t|\t" + RemoveLastChars(to_string(tmpDicountCost), 4) + "UAH\t|\t" +  deliveryContext.GetDeliveryInfo() + "\n";
        }
        cout << tmpFullPakage << endl;
        AddHistory(fileName, tmpFullPakage);
        break;
      case 3:
        cout << "\n####\tv History Start v\t####\n" << endl;
        cout << GetHistory(fileName) << endl;
        cout << "\n####\t^ History End ^\t####\n" << endl;
        break;
      case 0:
        exit(0);
      default:
        cout << "\nOut of the scope!\n" << endl;
    }
    SelectAction(&action);
  }

  return 0;
}

