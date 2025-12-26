#include <ctime>
#include <fstream>
#include <nlohmann/json.hpp>
#include "reportUtils.h"

using json = nlohmann::json;

namespace Report
{
  ReportFileManager::ReportFileManager(const Report& report) : Report(report) {}

  void ReportFileManager::SaveToFile(const string& fileName) {
    ofstream writer(fileName);
    if (writer.is_open()) {
      cout << "Writing text file " << fileName << "..." << endl;
      writer << GenerateReport();
      writer.close();
      cout << "File wrote successfully!" << endl;
    } else {
      cout << "Error opening file: " << fileName << endl;
    }
  }

  void ReportFileManager::LoadFromFile(const string& fileName) {
    ifstream reader(fileName);
    string record;

    if (reader.is_open()) {
      cout << "Loading text file " << fileName << "..." << endl;
      getline(reader, record);
      this->Title = record.find(": ");
      getline(reader, record);
      record = record.find(": ");
      DateFromString(record);
      while(getline(reader, record)) {
          this->AddRecord(record);
      }
      reader.close();
      cout << "Report loaded from " << fileName << endl;
    } else {
      cout << "Error opening file: " << fileName << endl;
    }
  }

  ReportJsonManager::ReportJsonManager(const Report& report) : Report(report) {}

  void ReportJsonManager::ExportToJson(const string& fileName) {
    json jsonObject;
    ofstream writer(fileName);
    if (writer.is_open()) {
      cout << "Writing json file " << fileName << "..." << endl;
      jsonObject["Title"] = this->Title;
      jsonObject["Date"] = ctime(&this->Date);
      jsonObject["Records"] = this->Records;
      writer << jsonObject;
      writer.close();
      cout << "File wrote successfully!" << endl;
    } else {
      cout << "Error opening file: " << fileName << endl;
    }
  }

  void ReportJsonManager::ImportFromJson(const string& fileName) {
     ifstream reader(fileName);
     json jsonObject;

     if (reader.is_open()) {
       cout << "Loading json file " << fileName << "..." << endl;

       reader >> jsonObject;
       this->Title = jsonObject["Title"];
       DateFromString(jsonObject["Date"]);
       this->Records = jsonObject["Records"];
       reader.close();
       cout << "Report loaded from " << fileName << endl;
     } else {
       cout << "Error opening file: " << fileName << endl;
     }
   }

  ReportMdManager::ReportMdManager(const Report& report) : Report(report) {}
  void ReportMdManager::ExportToMd(const string& fileName)
  {
    ofstream writer(fileName);
    if (writer.is_open()) {
      cout << "Writing md file " << fileName << "..." << endl;
      writer << ctime(&this->Date) << "\n"
             << "# " << this->Title << "\n\n";
      for(string record: this->Records) {
        writer << "- " << record << "\n\n";
      }
      writer.close();
      cout << "File wrote successfully!" << endl;
    } else {
      cout << "Error opening file: " << fileName << endl;
    }
  }

  void ReportMdManager::ImportFromMd(const string& fileName)
  {
    ifstream reader(fileName);
    string record;

    if (reader.is_open()) {
      cout << "Loading md file " << fileName << "..." << endl;
      getline(reader, record);
      record = record.find(": ");
      DateFromString(record);
      getline(reader, record); // skip "\n"
      getline(reader, record);
      this->Title = record.find(": ");
      while (getline(reader, record)) {
        if (record != "\n") {
          this->AddRecord(record);
        }
      }
      cout << "Report loaded from " << fileName << endl;
    } else {
      cout << "Error opening file: " << fileName << endl;
    }
  }

  ReportEmailSender::ReportEmailSender(const Report& report) : Report(report) {}

  void ReportEmailSender::SendByEmail(const string& email) {
    cout << "Connection to SMTP server..." << endl;
    cout << "Sending report to " << email << "..." << endl;
    cout << this->GenerateReport() << endl;
    cout << "Email sent successfully!" << endl;
  }
}
