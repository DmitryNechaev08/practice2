#pragma once
#include <iostream>
#include <vector>
#include <map>
#include <string>

struct CountryRules { // вынести это куда-то в h
	std::vector<std::string> names;
	std::vector<std::string> surnames;
	std::vector<std::string> regions;
	void set_rules(std::vector<std::string> names_arg,
		std::vector<std::string> surnames_arg, std::vector<std::string> regions_arg);
	
	
};

class ReferenceBook {
public:
	std::vector<std::string> country_list = { "Свекловия", "Бананзия", "Ананасия", "Картошцка" };
	CountryRules sveklovia = { .names = {"Борис", "Глеб", "Мирон", "Ярослав",
		"Зоряна", "Хлебслав", "Мстислав", "Славслав"},
		.surnames = {"Свекольский", "Полевой", "Борщев", "Грядкин",
		"Корнеплодов", "Свекровн"}, 
		.regions = {"Северный", "Заречный", "Полевой", "Борщевой"} };
	CountryRules bananzia = { .names = {"Ахмед", "Карим", "Лейла", "Фарид", "Зарина"}, 
		.surnames = {"Бананов", "Пальмов", "Тропиков", "Желтов", "Сладков"}, 
		.regions = {"Южный", "Прибрежный", "Оазис", "Солнечный"} };
	CountryRules ananasia = { .names = {"Тиаре", "Манаи", "Хиро", "Лоа", "Кайя"}, .surnames = 
		{"Ананасов", "Шипастый", "Островной", "Цитрусов", "Коронный", "Похоронный"},
		.regions = {"Островной", "Вулканический", "Лагунный", "Коралловый"} };
	CountryRules kartoshzka = { .names = {"Тарас", "Устим", "Приска", "Оксана", "Демьян", "Александр"},
		.surnames = {"Картошев", "Бульбов", "Клубнев", "Пюрешкин", "Кожурин"},
		.regions = {"Картофельный", "Бороздовый", "Погребной", "Урожайный"} };
	std::map<std::string, CountryRules> rules = { {"Свекловия", sveklovia}, {"Бананзия", bananzia},
		{"Ананасия", ananasia}, {"Картошцка", kartoshzka} };
	bool isValid(const std::string& country, const std::string& data, const std::string& item);
	//bool isValidName(const std::string& country, const std::string& name);
	//bool isValidSurname(const std::string& country, const std::string& surname);
	//bool isValidRegion(const std::string& country, const std::string& region);
	void printReference();
	//void getRules(std::string country);
};