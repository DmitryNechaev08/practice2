#pragma once
#include <string>

class Client {
public:
	std::string name;
	std::string surname;
	int age;
	std::string country;
	std::string region;
	Client* next;
	Client* prev;
	//Client() : name("name"), surname("surname"), age(age), country("country"), region("region"), next(nullptr), prev(nullptr) {};
	Client(const std::string& name_arg, const std::string& surname_arg, int age_arg,
		const std::string& country_arg, const std::string& region_arg) : name(name_arg),
		surname(surname_arg), age(age_arg), country(country_arg), region(region_arg),
		next(nullptr), prev(nullptr) {// они должны быть ссылкой
	};
	void print();
};