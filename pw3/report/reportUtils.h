
#include <report.h>

namespace Report
{
  class ReportFileManager : public Report {
  public:
    using Report::Report;
    ReportFileManager(const Report& report);
    void SaveToFile(const string& fileName);
    void LoadFromFile(const string& fileName);
  };

  class ReportJsonManager : public Report {
  public:
    using Report::Report;
    ReportJsonManager(const Report& report);
    void ExportToJson(const string& fileName);
    void ImportFromJson(const string& fileName);
  };

  class ReportMdManager : public Report {
  public:
      using Report::Report;
      ReportMdManager(const Report& report);
      void ExportToMd(const string& fileName);
      void ImportFromMd(const string& fileName);
  };

  class ReportEmailSender : public Report {
  public:
    using Report::Report;
    ReportEmailSender(const Report& report);
    void SendByEmail(const string& email);
  };

}
