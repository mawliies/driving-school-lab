#pragma once
#include <iostream>
#include <string>
#include "person.h"
class DrivingSchool;
class Admin :public Person {
private:
	int password;
public:
	Admin(std::string name, std::string surname, int age, int password);
	Admin(int id, std::string name, std::string surname, int age, int password);
	int getPassword()const;
	bool truePassword(int pass)const;
	void admin(DrivingSchool& school);
	void DeleteStudent(DrivingSchool& school);
	void DeleteInstructor(DrivingSchool& school);
	void AddStudent(DrivingSchool& school);
	void AddInstructor(DrivingSchool& school);
	void recomendation(DrivingSchool& school);
	void printAllStudents(DrivingSchool& school);
	void instructorCheck(DrivingSchool& school);
	std::string getType()const override;
	void printInfo()const override;
	void financialCalculations()const override;

	~Admin();
};
