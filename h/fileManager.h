#pragma once
#include "drivingSchool.h"
#include "person.h"
#include "student.h"
#include "instructor.h"
#include "admin.h"
#include "AllExceptions.h"
#include <ctime>
#include <cstdio>
#include <cerrno>
#include <string>
#include <fstream>
#include "Collection.h"

class DrivingSchool;
class Person;
class Student;
class Instructor;
class Admin;

class FileManager {
private:
    static const int DATABASE_VERSION = 1;
    static const int MAX_MEMBERS_IN_FILE = 100;
    static const int MAX_CATEGORIES = 7;
    std::string databaseFile;
    std::string logFile;
    std::string reportFile;

public:
    struct PersonRecord {
        std::string type;
        int id;
        std::string name;
        std::string surname;
        int age;

        int experience;
        int categoryCount;
        int categories[7];

        int category;
        int instructorId;
        int password;

        PersonRecord() : id(0), age(0), experience(0), categoryCount(0), category(0), instructorId(0), password(0) {
            for (int i = 0; i < 7; i++)
                categories[i] = 0;
        }
    };
    FileManager(const std::string& databasePath = "data/database.txt", const std::string& logPath = "data/log.txt", const std::string& reportPath = "data/report.txt");

    void writeTwoDigits(std::ofstream& out, int value) const;
    void writeDateTime(std::ofstream& out) const;

    void validateStudentData(int age, int category) const;
    void validateInstructorForSave(const Instructor& instructor) const;
    void validateStudentForSave(const Student& student, const Collection<Person*>& members) const;
    void validateAdminForSave(const Admin& admin) const;
    void validateSchoolForSave(const Collection<Person*>& members, int nextId) const;
    void validateRecord(const PersonRecord& record) const;
    const char* categoryShortName(int category) const;
   
    void writeInstructorRecord(std::ofstream& out, const Instructor& instructor) const;
    void writeStudentRecord(std::ofstream& out, const Student& student) const;
    void writeAdminRecord(std::ofstream& out, const Admin& admin) const;
    void writePersonRecord(std::ofstream& out, Person* person) const;
    void saveDatabase(const DrivingSchool& school) const;

    void readDatabaseHeader(std::ifstream& in, int& loadedNextId, int& memberCount) const;
    void readPersonRecords(std::ifstream& in, int memberCount, Collection<PersonRecord>& records, int& maxId) const;
    void validateStudentInstructorLinks(Collection<PersonRecord>& records) const;
    void restoreMembers(DrivingSchool& school, Collection<PersonRecord>& records, int loadedNextId) const;
    void createInstructors(Collection<PersonRecord>& records, Person** loadedObjects) const;
    void createAdmins(Collection<PersonRecord>& records, Person** loadedObjects) const;
    void createStudents(Collection<PersonRecord>& records, Person** loadedObjects) const;
    void installLoadedMembers(DrivingSchool& school, Person** loadedObjects, int memberCount, int loadedNextId, bool& transferredToSchool) const;
    void deleteLoadedObjects(Person** loadedObjects, int memberCount) const;
    bool readPersonRecord(std::ifstream& in, PersonRecord& record) const;
    Instructor* findInstructorById(int instructorId, Collection<PersonRecord>& records, Person** loadedObjects) const;
    bool loadDatabase(DrivingSchool& school);

    void writeLog(const std::string& message) const;

    void generateReport(const DrivingSchool& school) const;

    std::string getDatabasePath() const;
    std::string getLogPath() const;
    std::string getReportPath() const;
};
