
#include "fileManager.h"
#include "drivingSchool.h"
#include "person.h"
#include "student.h"
#include "instructor.h"
#include "admin.h"
#include "AllExceptions.h"

#include <ctime>
#include <cstdio>
#include <cerrno>

// Definition of the nested structure declared in FileManager.h

// Constructor
FileManager::FileManager(
    const std::string& databasePath,
    const std::string& logPath,
    const std::string& reportPath
)
    : databaseFile(databasePath),
    logFile(logPath),
    reportFile(reportPath) {
}

// Date and time
void FileManager::writeTwoDigits(
    std::ofstream& out,
    int value
) const {
    if (value < 10)
        out << '0';

    out << value;
}

void FileManager::writeDateTime(std::ofstream& out) const {
    std::time_t currentTime = std::time(nullptr);

    std::tm localTime;

    if (localtime_s(&localTime, &currentTime) != 0) {
        out << "unknown date";
        return;
    }

    out << localTime.tm_year + 1900 << '-';

    writeTwoDigits(out, localTime.tm_mon + 1);
    out << '-';

    writeTwoDigits(out, localTime.tm_mday);
    out << ' ';

    writeTwoDigits(out, localTime.tm_hour);
    out << ':';

    writeTwoDigits(out, localTime.tm_min);
    out << ':';

    writeTwoDigits(out, localTime.tm_sec);
}

// Category name
const char* FileManager::categoryShortName(int category) const {
    switch (category) {
    case 0: return "AM";
    case 1: return "A";
    case 2: return "B";
    case 3: return "C";
    case 4: return "D";
    case 5: return "F";
    case 6: return "I";
    default: return "UNKNOWN";
    }
}

// Data validation
void FileManager::validateStudentData(
    int age,
    int category
) const {
    if (age < 16 || age > 100)
        throw AgeRestrictionException(
            "Student age in database must be between 16 and 100."
        );

    if (category < 0 || category > 6)
        throw InvalidDataException(
            "Student category in database is invalid."
        );

    if (age < 18 && category != 0)
        throw AgeRestrictionException(
            "A student under 18 can register only for category AM."
        );

    if (age >= 18 && age < 21 && category >= 4)
        throw AgeRestrictionException(
            "A student aged 18-20 cannot register for categories D, F or I."
        );
}

void FileManager::validateRecord(
    const PersonRecord& record
) const {
    if (record.id <= 0)
        throw InvalidDataException(
            "Every person in the database must have a positive ID."
        );

    if (record.name.empty() || record.surname.empty())
        throw InvalidDataException(
            "A person's name and surname cannot be empty."
        );

    if (record.type == "INSTRUCTOR") {
        if (record.age < 18 || record.age > 100)
            throw AgeRestrictionException(
                "Instructor age must be between 18 and 100."
            );

        if (record.experience < 0 ||
            record.experience > record.age - 18) {
            throw InvalidDataException(
                "Invalid instructor driving experience."
            );
        }

        if (record.categoryCount < 1 || record.categoryCount > 7)
            throw InvalidDataException(
                "Instructor category count must be from 1 to 7."
            );

        for (int i = 0; i < record.categoryCount; i++) {
            if (record.categories[i] < 0 ||
                record.categories[i] > 6) {
                throw InvalidDataException(
                    "Instructor contains an invalid category."
                );
            }

            for (int j = 0; j < i; j++) {
                if (record.categories[i] == record.categories[j])
                    throw DuplicateDataException(
                        "Instructor driving category."
                    );
            }
        }
    }
    else if (record.type == "STUDENT") {
        validateStudentData(record.age, record.category);

        if (record.instructorId < 0)
            throw InvalidDataException(
                "Student instructor ID cannot be negative."
            );
    }
    else if (record.type == "ADMIN") {
        if (record.password <= 0)
            throw InvalidDataException(
                "Administrator password must be positive."
            );
    }
    else {
        throw InvalidDataException(
            "Unknown person type in database."
        );
    }
}

void FileManager::validateInstructorForSave(
    const Instructor& instructor
) const {
    if (instructor.getAge() < 18 || instructor.getAge() > 100)
        throw AgeRestrictionException(
            "Instructor age must be between 18 and 100."
        );

    if (instructor.getExperience() < 0 ||
        instructor.getExperience() > instructor.getAge() - 18) {
        throw InvalidDataException(
            "Invalid instructor driving experience."
        );
    }

    if (instructor.getCategoryCount() < 1 ||
        instructor.getCategoryCount() > MAX_CATEGORIES) {
        throw InvalidDataException(
            "Instructor must have from 1 to 7 categories."
        );
    }

    for (int i = 0; i < instructor.getCategoryCount(); i++) {
        int category = static_cast<int>(
            instructor.getCategoryAt(i)
            );

        if (category < 0 || category > 6)
            throw InvalidDataException(
                "Instructor contains an invalid category."
            );

        for (int j = 0; j < i; j++) {
            if (instructor.getCategoryAt(j) ==
                instructor.getCategoryAt(i)) {
                throw DuplicateDataException(
                    "Instructor driving category."
                );
            }
        }
    }
}

void FileManager::validateStudentForSave(
    const Student& student,
    const Collection<Person*>& members
) const {
    validateStudentData(
        student.getAge(),
        static_cast<int>(student.getCategory())
    );

    Instructor* assigned = student.getInstructor();

    if (assigned != nullptr) {
        bool instructorBelongsToSchool = false;

        for (int i = 0; i < members.getSize(); i++) {
            Person* person = members.get(i);

            if (person == assigned &&
                person->getType() == "Instructor") {
                instructorBelongsToSchool = true;
                break;
            }
        }

        if (!instructorBelongsToSchool)
            throw InvalidDataException(
                "Student references an instructor outside this school."
            );

        if (!assigned->hasCategory(student.getCategory()))
            throw InvalidDataException(
                "Assigned instructor cannot teach student's category."
            );
    }
}

void FileManager::validateAdminForSave(
    const Admin& admin
) const {
    if (admin.getPassword() <= 0)
        throw InvalidDataException(
            "Administrator password must be positive."
        );
}

void FileManager::validateSchoolForSave(
    const Collection<Person*>& members,
    int nextId
) const {
    if (members.getSize() > MAX_MEMBERS_IN_FILE)
        throw InvalidDataException(
            "Too many members to save."
        );

    if (nextId <= 0)
        throw InvalidDataException(
            "NEXT_ID must be positive before saving."
        );

    int maxId = 0;

    for (int i = 0; i < members.getSize(); i++) {
        Person* person = members.get(i);

        if (person == nullptr)
            throw InvalidDataException(
                "Cannot save a null person pointer."
            );

        if (person->getId() <= 0)
            throw InvalidDataException(
                "Every saved person must have a positive ID."
            );

        if (person->getName().empty() ||
            person->getSurname().empty()) {
            throw InvalidDataException(
                "A person's name and surname cannot be empty."
            );
        }

        for (int j = 0; j < i; j++) {
            if (members.get(j)->getId() == person->getId())
                throw DuplicateDataException("Person ID.");
        }

        if (person->getId() > maxId)
            maxId = person->getId();

        if (person->getType() == "Instructor") {
            Instructor* instructor =
                static_cast<Instructor*>(person);

            validateInstructorForSave(*instructor);
        }
        else if (person->getType() == "Student") {
            Student* student =
                static_cast<Student*>(person);

            for (int j = 0; j < i; j++) {
                Person* previous = members.get(j);

                if (previous->getType() == "Student" &&
                    previous->getName() == person->getName() &&
                    previous->getSurname() == person->getSurname()) {
                    throw DuplicateDataException(
                        person->getName() + " " + person->getSurname()
                    );
                }
            }

            validateStudentForSave(*student, members);
        }
        else if (person->getType() == "Administrator") {
            Admin* admin = static_cast<Admin*>(person);

            validateAdminForSave(*admin);
        }
        else {
            throw InvalidDataException(
                "Unknown person type in school collection."
            );
        }
    }

    if (nextId <= maxId)
        throw InvalidDataException(
            "NEXT_ID must be greater than every saved ID."
        );
}

// Database writing
void FileManager::writeInstructorRecord(
    std::ofstream& out,
    const Instructor& instructor
) const {
    out << "INSTRUCTOR "
        << instructor.getId() << ' '
        << instructor.getName() << ' '
        << instructor.getSurname() << ' '
        << instructor.getAge() << ' '
        << instructor.getExperience() << ' '
        << instructor.getCategoryCount();

    for (int i = 0; i < instructor.getCategoryCount(); i++) {
        out << ' '
            << static_cast<int>(instructor.getCategoryAt(i));
    }

    out << '\n';
}

void FileManager::writeStudentRecord(
    std::ofstream& out,
    const Student& student
) const {
    int instructorId = 0;

    if (student.getInstructor() != nullptr)
        instructorId = student.getInstructor()->getId();

    out << "STUDENT "
        << student.getId() << ' '
        << student.getName() << ' '
        << student.getSurname() << ' '
        << student.getAge() << ' '
        << static_cast<int>(student.getCategory()) << ' '
        << instructorId << '\n';
}

void FileManager::writeAdminRecord(
    std::ofstream& out,
    const Admin& admin
) const {
    out << "ADMIN "
        << admin.getId() << ' '
        << admin.getName() << ' '
        << admin.getSurname() << ' '
        << admin.getAge() << ' '
        << admin.getPassword() << '\n';
}

void FileManager::writePersonRecord(
    std::ofstream& out,
    Person* person
) const {
    if (person == nullptr)
        throw InvalidDataException(
            "Cannot write a null person pointer."
        );

    if (person->getType() == "Instructor") {
        writeInstructorRecord(
            out,
            *static_cast<Instructor*>(person)
        );
    }
    else if (person->getType() == "Student") {
        writeStudentRecord(
            out,
            *static_cast<Student*>(person)
        );
    }
    else if (person->getType() == "Administrator") {
        writeAdminRecord(
            out,
            *static_cast<Admin*>(person)
        );
    }
    else {
        throw InvalidDataException(
            "Unknown person type while writing database."
        );
    }
}

void FileManager::saveDatabase(
    const DrivingSchool& school
) const {
    validateSchoolForSave(school.members, school.nextId);

    std::ofstream out(
        databaseFile.c_str(),
        std::ios::out | std::ios::trunc
    );

    if (!out.is_open())
        throw InvalidOperationException(
            "Cannot open database file for writing: " + databaseFile
        );

    out << "DRIVING_SCHOOL_DATABASE\n";
    out << "VERSION " << DATABASE_VERSION << '\n';
    out << "NEXT_ID " << school.nextId << '\n';
    out << "MEMBERS " << school.members.getSize() << '\n';

    if (!out)
        throw InvalidOperationException(
            "Writing database header failed: " + databaseFile
        );

    for (int i = 0; i < school.members.getSize(); i++) {
        Person* person = school.members.get(i);

        writePersonRecord(out, person);

        if (!out)
            throw InvalidOperationException(
                "Writing database failed: " + databaseFile
            );
    }

    out << "END\n";
    out.flush();

    if (!out)
        throw InvalidOperationException(
            "Flushing database failed: " + databaseFile
        );

    out.close();

    if (out.fail())
        throw InvalidOperationException(
            "Closing database failed: " + databaseFile
        );
}

// Database reading
bool FileManager::readPersonRecord(
    std::ifstream& in,
    PersonRecord& record
) const {
    if (!(in >> record.type))
        return false;

    if (record.type == "INSTRUCTOR") {
        if (!(in >> record.id
            >> record.name
            >> record.surname
            >> record.age
            >> record.experience
            >> record.categoryCount)) {
            throw InvalidDataException(
                "Incorrect or incomplete INSTRUCTOR record."
            );
        }

        if (record.categoryCount < 1 ||
            record.categoryCount > MAX_CATEGORIES) {
            throw InvalidDataException(
                "Instructor category count must be from 1 to 7."
            );
        }

        for (int i = 0; i < record.categoryCount; i++) {
            if (!(in >> record.categories[i]))
                throw InvalidDataException(
                    "Missing instructor category value."
                );
        }
    }
    else if (record.type == "STUDENT") {
        if (!(in >> record.id
            >> record.name
            >> record.surname
            >> record.age
            >> record.category
            >> record.instructorId)) {
            throw InvalidDataException(
                "Incorrect or incomplete STUDENT record."
            );
        }
    }
    else if (record.type == "ADMIN") {
        if (!(in >> record.id
            >> record.name
            >> record.surname
            >> record.age
            >> record.password)) {
            throw InvalidDataException(
                "Incorrect or incomplete ADMIN record."
            );
        }
    }
    else {
        throw InvalidDataException(
            "Unknown member record type: " + record.type
        );
    }

    validateRecord(record);
    return true;
}

Instructor* FileManager::findInstructorById(
    int instructorId,
    Collection<PersonRecord>& records,
    Person** loadedObjects
) const {
    for (int i = 0; i < records.getSize(); i++) {
        PersonRecord record = records.get(i);

        if (record.type == "INSTRUCTOR" &&
            record.id == instructorId) {
            return static_cast<Instructor*>(loadedObjects[i]);
        }
    }

    return nullptr;
}

bool FileManager::loadDatabase(DrivingSchool& school) {
    errno = 0;

    std::FILE* fileCheck = nullptr;

    errno_t errorCode = fopen_s(
        &fileCheck,
        databaseFile.c_str(),
        "r"
    );

    if (errorCode != 0 || fileCheck == nullptr) {
        if (errorCode == ENOENT)
            return false;

        throw InvalidOperationException(
            "Cannot access database file: " + databaseFile
        );
    }

    std::fclose(fileCheck);

    std::ifstream in(databaseFile.c_str());

    if (!in.is_open())
        throw InvalidOperationException(
            "Cannot open database file for reading: " + databaseFile
        );

    std::string signature;
    std::string keyword;

    int version = 0;
    int loadedNextId = 0;
    int memberCount = 0;

    if (!(in >> signature) ||
        signature != "DRIVING_SCHOOL_DATABASE") {
        throw InvalidDataException(
            "Invalid database signature."
        );
    }

    if (!(in >> keyword >> version) ||
        keyword != "VERSION") {
        throw InvalidDataException(
            "Missing or invalid VERSION field."
        );
    }

    if (version != DATABASE_VERSION)
        throw InvalidDataException(
            "Unsupported database version."
        );

    if (!(in >> keyword >> loadedNextId) ||
        keyword != "NEXT_ID" ||
        loadedNextId <= 0) {
        throw InvalidDataException(
            "Missing or invalid NEXT_ID field."
        );
    }

    if (!(in >> keyword >> memberCount) ||
        keyword != "MEMBERS" ||
        memberCount < 0 ||
        memberCount > MAX_MEMBERS_IN_FILE) {
        throw InvalidDataException(
            "Missing or invalid MEMBERS field."
        );
    }

    Collection<PersonRecord> records;
    int maxId = 0;

    // Read and validate all records before creating objects
    for (int i = 0; i < memberCount; i++) {
        PersonRecord record;

        if (!readPersonRecord(in, record))
            throw InvalidDataException(
                "Unexpected end of database while reading members."
            );

        for (int j = 0; j < records.getSize(); j++) {
            if (records.get(j).id == record.id)
                throw DuplicateDataException(
                    "Person ID in database."
                );
        }

        if (record.id > maxId)
            maxId = record.id;

        if (record.type == "STUDENT") {
            for (int j = 0; j < records.getSize(); j++) {
                PersonRecord previous = records.get(j);

                if (previous.type == "STUDENT" &&
                    previous.name == record.name &&
                    previous.surname == record.surname) {
                    throw DuplicateDataException(
                        record.name + " " + record.surname
                    );
                }
            }
        }

        records.add(record);
    }

    if (loadedNextId <= maxId)
        throw InvalidDataException(
            "NEXT_ID must be greater than every stored ID."
        );

    std::string endMarker;

    if (!(in >> endMarker) || endMarker != "END")
        throw InvalidDataException(
            "Database END marker is missing."
        );

    std::string extraData;

    if (in >> extraData)
        throw InvalidDataException(
            "Unexpected data found after END marker."
        );

    if (in.bad())
        throw InvalidDataException(
            "Error while reading database file."
        );

    // Check references between students and instructors
    for (int i = 0; i < records.getSize(); i++) {
        PersonRecord studentRecord = records.get(i);

        if (studentRecord.type != "STUDENT" ||
            studentRecord.instructorId == 0) {
            continue;
        }

        bool instructorFound = false;
        bool categorySupported = false;

        for (int j = 0; j < records.getSize(); j++) {
            PersonRecord instructorRecord = records.get(j);

            if (instructorRecord.type == "INSTRUCTOR" &&
                instructorRecord.id == studentRecord.instructorId) {
                instructorFound = true;

                for (int k = 0;
                    k < instructorRecord.categoryCount;
                    k++) {
                    if (instructorRecord.categories[k] ==
                        studentRecord.category) {
                        categorySupported = true;
                    }
                }

                break;
            }
        }

        if (!instructorFound)
            throw NotFoundException(
                "Instructor referenced by a student does not exist in database."
            );

        if (!categorySupported)
            throw InvalidDataException(
                "Assigned instructor does not support student's category."
            );
    }

    // Create objects only after all records have been validated
    Person** loadedObjects = new Person * [memberCount];

    for (int i = 0; i < memberCount; i++)
        loadedObjects[i] = nullptr;

    bool transferredToSchool = false;

    try {
        // Restore instructors first
        for (int i = 0; i < records.getSize(); i++) {
            PersonRecord record = records.get(i);

            if (record.type != "INSTRUCTOR")
                continue;

            Instructor* instructor = new Instructor(
                record.id,
                record.name,
                record.surname,
                record.age,
                record.experience,
                static_cast<Categories>(record.categories[0])
            );

            loadedObjects[i] = instructor;

            for (int j = 1; j < record.categoryCount; j++) {
                instructor->addCategory(
                    static_cast<Categories>(record.categories[j])
                );
            }
        }

        // Restore administrators
        for (int i = 0; i < records.getSize(); i++) {
            PersonRecord record = records.get(i);

            if (record.type == "ADMIN") {
                loadedObjects[i] = new Admin(
                    record.id,
                    record.name,
                    record.surname,
                    record.age,
                    record.password
                );
            }
        }

        // Restore students after instructors
        for (int i = 0; i < records.getSize(); i++) {
            PersonRecord record = records.get(i);

            if (record.type != "STUDENT")
                continue;

            Instructor* assignedInstructor = nullptr;

            if (record.instructorId != 0) {
                assignedInstructor = findInstructorById(
                    record.instructorId,
                    records,
                    loadedObjects
                );

                if (assignedInstructor == nullptr)
                    throw NotFoundException(
                        "Cannot restore student's instructor."
                    );
            }

            loadedObjects[i] = new Student(
                record.id,
                record.name,
                record.surname,
                record.age,
                static_cast<Categories>(record.category),
                assignedInstructor
            );
        }

        // Prepare the new collection
        Collection<Person*> newMembers;

        for (int i = 0; i < memberCount; i++) {
            if (loadedObjects[i] == nullptr)
                throw InvalidDataException(
                    "A database member was not restored."
                );

            newMembers.add(loadedObjects[i]);
        }

        // Replace old school data only after successful restoration
        Collection<Person*> oldMembers(school.members);

        school.members = newMembers;
        school.nextId = loadedNextId;

        transferredToSchool = true;

        for (int i = 0; i < oldMembers.getSize(); i++)
            delete oldMembers.get(i);

        delete[] loadedObjects;

        return true;
    }
    catch (...) {
        if (!transferredToSchool) {
            for (int i = 0; i < memberCount; i++)
                delete loadedObjects[i];
        }

        delete[] loadedObjects;
        throw;
    }
}

// Logging
void FileManager::writeLog(
    const std::string& message
) const {
    std::ofstream out(
        logFile.c_str(),
        std::ios::out | std::ios::app
    );

    if (!out.is_open())
        throw InvalidOperationException(
            "Cannot open log file for appending: " + logFile
        );

    writeDateTime(out);
    out << " | " << message << '\n';

    out.flush();

    if (!out)
        throw InvalidOperationException(
            "Writing log file failed: " + logFile
        );

    out.close();

    if (out.fail())
        throw InvalidOperationException(
            "Closing log file failed: " + logFile
        );
}

// Report
void FileManager::generateReport(
    const DrivingSchool& school
) const {
    std::ofstream out(
        reportFile.c_str(),
        std::ios::out | std::ios::trunc
    );

    if (!out.is_open())
        throw InvalidOperationException(
            "Cannot open report file for writing: " + reportFile
        );

    int students = 0;
    int instructors = 0;
    int admins = 0;

    for (int i = 0; i < school.members.getSize(); i++) {
        Person* person = school.members.get(i);

        if (person == nullptr)
            throw InvalidDataException(
                "Null person found while generating report."
            );

        if (person->getType() == "Student")
            students++;
        else if (person->getType() == "Instructor")
            instructors++;
        else if (person->getType() == "Administrator")
            admins++;
        else
            throw InvalidDataException(
                "Unknown person type while generating report."
            );
    }

    out << "========================================\n";
    out << "         DRIVING SCHOOL REPORT          \n";
    out << "========================================\n\n";

    out << "Generated: ";
    writeDateTime(out);

    out << "\n\nGENERAL STATISTICS\n";
    out << "Total members: " << school.members.getSize() << '\n';
    out << "Students: " << students << '\n';
    out << "Instructors: " << instructors << '\n';
    out << "Administrators: " << admins << "\n\n";

    out << "----------------------------------------\n";
    out << "INSTRUCTORS\n";
    out << "----------------------------------------\n";

    for (int i = 0; i < school.members.getSize(); i++) {
        Person* person = school.members.get(i);

        if (person->getType() != "Instructor")
            continue;

        Instructor* instructor =
            static_cast<Instructor*>(person);

        out << "ID: " << instructor->getId() << '\n';
        out << "Name: "
            << instructor->getName() << ' '
            << instructor->getSurname() << '\n';

        out << "Age: " << instructor->getAge() << '\n';

        out << "Driving experience: "
            << instructor->getExperience()
            << " years\n";

        out << "Categories: ";

        for (int j = 0; j < instructor->getCategoryCount(); j++) {
            if (j > 0)
                out << ", ";

            out << categoryShortName(
                static_cast<int>(instructor->getCategoryAt(j))
            );
        }

        out << "\n\n";
    }

    out << "----------------------------------------\n";
    out << "STUDENTS\n";
    out << "----------------------------------------\n";

    int unassignedStudents = 0;

    for (int i = 0; i < school.members.getSize(); i++) {
        Person* person = school.members.get(i);

        if (person->getType() != "Student")
            continue;

        Student* student =
            static_cast<Student*>(person);

        out << "ID: " << student->getId() << '\n';

        out << "Name: "
            << student->getName() << ' '
            << student->getSurname() << '\n';

        out << "Age: " << student->getAge() << '\n';

        out << "Desired category: "
            << categoryShortName(
                static_cast<int>(student->getCategory())
            ) << '\n';

        if (student->getInstructor() != nullptr) {
            out << "Instructor: "
                << student->getInstructor()->getName() << ' '
                << student->getInstructor()->getSurname() << '\n';

            out << "Instructor ID: "
                << student->getInstructor()->getId() << '\n';
        }
        else {
            out << "Instructor: Not assigned\n";
            unassignedStudents++;
        }

        out << '\n';
    }

    out << "Students without an instructor: "
        << unassignedStudents << "\n\n";

    out << "----------------------------------------\n";
    out << "ADMINISTRATORS\n";
    out << "----------------------------------------\n";

    for (int i = 0; i < school.members.getSize(); i++) {
        Person* person = school.members.get(i);

        if (person->getType() != "Administrator")
            continue;

        Admin* admin = static_cast<Admin*>(person);

        out << "ID: " << admin->getId() << '\n';

        out << "Name: "
            << admin->getName() << ' '
            << admin->getSurname() << '\n';

        out << "Age: " << admin->getAge() << "\n\n";
    }

    out << "========================================\n";
    out << "END OF REPORT\n";

    out.flush();

    if (!out)
        throw InvalidOperationException(
            "Writing report failed: " + reportFile
        );

    out.close();

    if (out.fail())
        throw InvalidOperationException(
            "Closing report failed: " + reportFile
        );
}

// Getters
std::string FileManager::getDatabasePath() const {
    return databaseFile;
}

std::string FileManager::getLogPath() const {
    return logFile;
}

std::string FileManager::getReportPath() const {
    return reportFile;
}
