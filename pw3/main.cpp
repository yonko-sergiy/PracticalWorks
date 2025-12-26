#include <iostream>
#include <string>
#include <vector>
#include <format>
#include <ctime>
#include <unistd.h>
#include <fstream>

#include <nlohmann/json.hpp>

#include "report.h"
#include "reportUtils.h"

using namespace std;
using json = nlohmann::json;

int main() {
  Report::Report report("Title");
  report.AddRecord("The first record!");
  report.AddRecord("The second record.");
  report.AddRecord("The third record...");
  Report::ReportFileManager reportFM(report);
  Report::ReportJsonManager reportJM(reportFM);
  Report::ReportEmailSender reportES(reportJM);
  Report::ReportMdManager reportMD(reportES);

  cout << "\nObject ReportFileManager working...\n" << endl;
  reportFM.SaveToFile("file.txt");
  reportFM.LoadFromFile("file.txt");
  reportFM.PrintToConsole();
  cout << "\nObject ReportFileManager finished!\n" << endl;

  cout << "\nObject ReportJsonManager working...\n" << endl;
  reportJM.ExportToJson("file.json");
  reportJM.ImportFromJson("file.json");
  reportJM.PrintToConsole();
  cout << "\nObject ReportJsonManager finished!\n" << endl;

  cout << "\nObject ReportEmailManager working...\n" << endl;
  reportES.SendByEmail("example@email");
  cout << "\nObject ReportEmailManager finished!\n" << endl;

  cout << "\nObject ReportMdManager working...\n" << endl;
  reportMD.ExportToMd("file.md");
  reportMD.ImportFromMd("file.md");
  reportJM.PrintToConsole();
  cout << "\nObject ReportMdManager finished!\n" << endl;

  return 0;
}

