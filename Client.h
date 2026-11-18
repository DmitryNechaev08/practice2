#pragma once
#include <iostream>

class ClientQueue;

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
	Client(std::string name_arg, std::string surname_arg, int age_arg,
		std::string country_arg, std::string region_arg) : name(name_arg),
		surname(surname_arg), age(age_arg), country(country_arg), region(region_arg),
		next(nullptr), prev(nullptr) {
	};
	void print();
};