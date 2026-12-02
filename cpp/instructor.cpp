#include "instructor.h"
#include "drivingSchool.h"
#include "student.h"
#include "AllExceptions.h"
#include <iomanip>
namespace {
	void validateInstructorData(int age,int experience,Categories category) {
	if (age < 18 || age > 100)
		throw AgeRestrictionException("Instructor must be between 18 and 100 years old.");

	if (experience < 0 || experience > age - 18)
		throw InvalidDataException("Invalid driving experience for instructor age.");

	if (category < Categories::AM || category > Categories::I)
		throw OutOfRangeException(static_cast<int>(category), 6);
	}
}
Instructor::Instructor(std::string name, std::string surname, int age, int drivingExperience, Categories category) : Person(name, surname, age), drivingExperience(drivingExperience) {
	validateInstructorData(age, drivingExperience, category);
	allowedCategory.add(category);
}
Instructor::Instructor(int id, std::string name, std::string surname, int age, int drivingExperience, Categories category) : Person(id, name, surname, age), drivingExperience(drivingExperience) {
	if (id <= 0)
		throw InvalidDataException("Restored instructor ID must be positive.");
	validateInstructorData(age, drivingExperience, category);
	allowedCategory.add(category);
}
int Instructor::getExperience() const {
	return this->drivingExperience;
}
int Instructor::getCategoryCount() const {
	return allowedCategory.getSize();
}

Categories Instructor::getCategoryAt(int index) const {
	return allowedCategory.get(index);
}
void Instructor::addCategory(Categories owned) {
	if (owned < Categories::AM || owned > Categories::I)
		throw OutOfRangeException(static_cast<int>(owned), 6);

	if (this->hasCategory(owned))
		throw InvalidOperationException("Category " + ctgToString(owned) + " is already assigned to this instructor.\n");

	this->allowedCategory.add(owned);
}

bool Instructor::hasCategory(Categories ctg) {
	for (int i = 0; i < allowedCategory.getSize(); i++) {
		if (allowedCategory.get(i) == ctg)
			return true;
	}
	return false;
}

void Instructor::printInfo() const {
	Person::printInfo();
	std::cout << "\nDriving experience: " << drivingExperience << ".\nOwned categories: ";
	for (int i = 0; i < allowedCategory.getSize(); i++)
		std::cout << ctgToString(allowedCategory.get(i)) << " ";
	std::cout << "\n--------------------------------\n";
}

std::ostream& operator<<(std::ostream& os, const Instructor& instr) {
	instr.printInfo();
	return os;
}

bool Instructor::operator>(const Instructor& other) const {
	return (this->drivingExperience > other.getExperience());
}

bool Instructor::operator<(const Instructor& other) const {
	return (this->drivingExperience < other.getExperience());
}

std::string Instructor::getType() const {
	return "Instructor";
}

void Instructor::salaryCalculation(float baseSalary, float experienceBonus, float categoryBonus, float salary) const {
	std::cout << std::fixed << std::setprecision(2);
	std::cout << "\n==================================================\n";
	std::cout << "         PAYSLIP FOR INSTRUCTOR                   \n";
	std::cout << "==================================================\n";
	std::cout << "Instructor: " << this->name << " " << this->surname << "\n";
	std::cout << "Base Salary: $" << baseSalary << "\n";
	std::cout << "Experience Bonus (" << this->drivingExperience << " years): +$" << experienceBonus << "\n";
	std::cout << "Categories Bonus (" << this->allowedCategory.getSize() << " opened): +$" << categoryBonus << "\n";
	std::cout << "--------------------------------------------------\n";
	std::cout << "TOTAL NET SALARY: $" << salary << "\n";
	std::cout << "==================================================\n\n\n\n";
}

void Instructor::financialCalculations() const {
	float baseSalary = 800.00f;
	float experienceBonus = this->getExperience() * 15.00f;
	float categoryBonus = this->allowedCategory.getSize() * 35.00f;
	float salary = baseSalary + experienceBonus + categoryBonus;

	salaryCalculation(baseSalary, experienceBonus, categoryBonus, salary);
}

Instructor::~Instructor() {
	std::cout << "Instructor " << this->name << " " << this->surname << " has been deleted." << std::endl;
}