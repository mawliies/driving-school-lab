#include "drivingSchool.h"
#include "fileManager.h"
#include "AllExceptions.h"
#include <iostream>

int main() {
    DrivingSchool school;
    FileManager fileManager;

    try {
        std::cout << "===== DRIVING SCHOOL =====\n";
        if (fileManager.loadDatabase(school)) {
            std::cout << "\nDatabase successfully loaded.\n";
            fileManager.writeLog("DATABASE_LOADED");
        }
        else {
            std::cout << "\nDatabase not found.\n";
            std::cout << "Creating initial test database...\n";
            test(school);
            fileManager.saveDatabase(school);
            fileManager.writeLog("INITIAL_DATABASE_CREATED");
            std::cout << "\nInitial database successfully created.\n";
        }
        school.setFileManager(&fileManager);
        menu(school);
        fileManager.saveDatabase(school);
        fileManager.writeLog("DATABASE_SAVED");
        fileManager.generateReport(school);
        fileManager.writeLog("REPORT_GENERATED");
        std::cout << "\nDatabase saved successfully.\n";
        std::cout << "Report generated successfully.\n";
    }
    catch (const std::exception& e) {
        std::cerr << "\n[ERROR] " << e.what() << '\n';
        try {
            fileManager.writeLog(std::string("FATAL_ERROR | ") + e.what());
        }
        catch (...) {
            std::cerr << "[LOGGING FAILED] Cannot write error to log.\n";
        }
        return 1;
    }
    return 0;
}
