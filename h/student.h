#pragma once
#include "person.h"
#include "drivingSchool.h"
#include <string>
#include <iostream>
class Instructor;
class DrivingSchool;

class Student : public Person{
private:
	Categories category;
	Instructor* instructor;
public:
	Student(std::string name, std::string surname, int age, Categories category, Instructor* instructor = nullptr);
	Student(int id, std::string name, std::string surname, int age, Categories category, Instructor* instructor = nullptr);
	Categories getCategory()const;
	Instructor* getInstructor()const;
	bool operator==(const Student& other)const;
	bool hasInstructor(Instructor* instr);
	void setInstructor(Instructor* instr);
	friend std::istream& operator>>(std::istream& is,Student & stud);
	friend std::ostream& operator<<(std::ostream& os, Student& stud);
	std::string getType()const override;
	void printInfo()const override;
	void financialCalculations()const override;
	void showFinancialReport(float basePrice, float discount, float markup, float finalPrice)const;

	~Student();
};
