#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "Collection.h"
class Person;
class Instructor;
class Student;
class Admin;
class FileManager;
enum Categories {
	AM, A, B, C, D, F, I
};
std::string ctgToString(Categories ctg);

class DrivingSchool {
private:
	Collection<Person*> members;
	int nextId;
	FileManager* fileManager;
	friend class Admin;
	friend class FileManager;
public:
	DrivingSchool();
	DrivingSchool& operator+=(Person* newMember);
	DrivingSchool& operator-=(Person* newMember);
	friend void defining(DrivingSchool& school, Student* stud);
	Collection<Person*>& getMembers();
	int getNextId() const;
	void setFileManager(FileManager* manager);
	void logEvent(const std::string& message) const;
	void registration();
	void profile(Student* stud);
	void findStudent();
	void printAllInstructors();
	void information();
	void loginAdmin();
	void statistics();
	~DrivingSchool();
};

int readInt(const std::string& errorMsg);
void defining(DrivingSchool& school, Student* stud);
void checkAge(int age, int newCategoryNum);
void menu(DrivingSchool& school);
void test(DrivingSchool& school);


 