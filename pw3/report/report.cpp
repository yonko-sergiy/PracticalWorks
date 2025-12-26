#include <ctime>
#include <iostream>
#include <string>
#include <report.h>


namespace Report
{
  Report::Report(string title)
  {
    this->Title = title;
    time(&this->Date);
  }
  Report::Report(const Report& report) {
    this->Title   = report.Title;
    this->Date    = report.Date;
    this->Records = report.Records;
  }

  void Report::AddRecord(string record) {
    this->Records.push_back(record);
  }

  string Report::GenerateReport() {
    string reportText = "Report: " + this->Title + "\n";
    reportText += "Date: ";
    reportText += ctime(&this->Date);
    reportText += "Records:\n";

    for(string record : this->Records) {
      reportText += record + "\n";
    }

    return reportText;
  }

  void Report::DateFromString(string sdate) {
    const char *cdate = sdate.c_str();
    char dateFormat[21] = "%a %b %d %H:%I:%S %Y";
    struct tm datetime;
    strptime(cdate, dateFormat, &datetime);
    this->Date = mktime(&datetime);
  }
  void Report::PrintToConsole() {
    cout << this->GenerateReport() << endl;
  }
}
