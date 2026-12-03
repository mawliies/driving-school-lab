#pragma once
#include "person.h"
#include "drivingSchool.h"
#include "Collection.h"
#include <string>
#include <vector>
#include <iostream>

class Student;
class DrivingSchool;

class Instructor :public Person {
private:
	int drivingExperience;
	Collection<Categories> allowedCategory;
public:
	Instructor(std::string name, std::string surname, int age, int drivingExperience, Categories category);
	Instructor(int id, std::string name, std::string surname, int age, int drivingExperience, Categories category);
	int getExperience()const;
	int getCategoryCount() const;
	Categories getCategoryAt(int index) const;
	void addCategory(Categories owned);
	bool hasCategory(Categories ctg);
	bool operator>(const Instructor& other)const;
	bool operator<(const Instructor& other)const;
	friend std::ostream& operator<<(std::ostream& os, const Instructor& instructor);
	std::string getType()const override;
	void printInfo()const override;
	void financialCalculations()const override;
	void salaryCalculation(float baseSalary, float experienceBonus, float categoryBonus, float salary)const;

	~Instructor();
};
