#include "person.h"
Person::Person(std::string name, std::string surname, int age) : id(0), name(std::move(name)), surname(std::move(surname)), age(age) {}
Person::Person(int id, std::string name, std::string surname, int age) : id(id), name(std::move(name)), surname(std::move(surname)), age(age) {}

std::string Person::getName() const{
	return this->name;
}

std::string Person::getSurname() const {
	return this->surname;
}

int Person::getAge() const {
	return this->age;
}
int Person::getId() const {
	return id;
}
void Person::setName(std::string name) {
	this->name = name;
}
void Person::setSurname(std::string surname) {
	this->surname = surname;
}
void Person::printInfo() const {
	std::cout << "Name: " << name << " " << surname << ".\nAge: " << age << ".";
}

Person::~Person() {
	std::cout << "Base class Person was deleted.\n";
}