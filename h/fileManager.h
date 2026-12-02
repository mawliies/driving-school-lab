#pragma once
#pragma once
#include <string>
class DrivingSchool;
class FileManager {
private:
    std::string databaseFile;
    std::string logFile;
    std::string reportFile;
public:
    FileManager(const std::string& databasePath = "data/database.txt", const std::string& logPath = "data/log.txt", const std::string& reportPath = "data/report.txt");
    bool loadDatabase(DrivingSchool& school);
    void saveDatabase(const DrivingSchool& school) const;
    void writeLog(const std::string& message) const;
    void generateReport(const DrivingSchool& school) const;
    std::string& getDatabasePath() const;
    std::string& getLogPath() const;
    std::string& getReportPath() const;
};