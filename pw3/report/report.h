#pragma once
#include <iostream>
#include <string>
#include <vector>


using namespace std;

namespace
  Report {
  class Report {
  public:
    string Title;
    time_t Date;
    vector<string> Records;

    Report(string title);
    Report(const Report& report);

    void AddRecord(string record);
    void PrintToConsole();

    string GenerateReport();

  protected:
    void DateFromString(string sdate);

  };
}
