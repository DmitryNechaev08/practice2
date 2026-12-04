#include <iostream>
#include <vector>
#include <map>
#include <string>
#include "ReferenceBook.h"
#include "constants.h"

void CountryRules::set_rules(std::vector<std::string> names_arg,
	std::vector<std::string> surnames_arg, std::vector<std::string> regions_arg) {
	names = names_arg;
	surnames = surnames_arg;
	regions = regions_arg;
}

bool ReferenceBook::isValid(const std::string& country, const std::string& data, const std::string& item) {
	const CountryRules& CR = rules.at(country);
	std::map<std::string, const std::vector<std::string>*> fields = { {"name", &CR.names}, {"surname", &CR.surnames}, {"region", &CR.regions} };
	for (size_t i = 0; i < fields.at(item)->size(); i++) {
		if (data == fields.at(item)->at(i)) {
			return true;
		}
	}
	return false;
}
//bool ReferenceBook::isValidName(const std::string& country, const std::string& name) {
//	for (int i = 0; i < rules[country].names.size();i++) {
//		if (name == rules[country].names[i]) {
//			return 1;
//		}
//	}
//	return 0;
//}
//bool ReferenceBook::isValidSurname(const std::string& country, const std::string& surname) {
//	for (int i = 0; i < rules[country].surnames.size();i++) {
//		if (surname == rules[country].surnames[i]) {
//			return 1;
//		}
//	}
//	return 0;// это в одну функцию, передавать последовательно разные данные
//}
//bool ReferenceBook::isValidRegion(const std::string& country, const std::string& region) {
//	for (int i = 0; i < rules[country].regions.size();i++) {
//		if (region == rules[country].regions[i]) {
//			return 1;
//		}
//	}
//	return 0;
//}
void ReferenceBook::printReference() {
	for (int i = 0;i < country_count;i++) {
		std::cout << "ДОПУСТИМЫЕ ИМЕНА СТРАНЫ " << country_list[i] << ": ";
		for (int j = 0; j < rules[country_list[i]].names.size();j++) {
			std::cout << rules[country_list[i]].names.at(j) << " ";
		}
		std::cout << std::endl;
		std::cout << "ДОПУСТИМЫЕ ФАМИЛИИ СТРАНЫ " << country_list[i] << ": ";
		for (int j = 0; j < rules[country_list[i]].surnames.size();j++) {
			std::cout << rules[country_list[i]].surnames.at(j) << " ";
		}
		std::cout << std::endl;
		std::cout << "ДОПУСТИМЫЕ РЕГИОНЫ СТРАНЫ " << country_list[i] << ": ";
		for (int j = 0; j < rules[country_list[i]].regions.size();j++) {
			std::cout << rules[country_list[i]].regions.at(j) << " ";
		}
		std::cout << std::endl;
		std::cout << std::endl;

	}
	std::cout << "ДОПУСТИМЫЙ ВОЗРАСТ ДЛЯ ГРАЖДАН ВСЕХ СТРАН - ОТ 18 ДО 70 ЛЕТ ВКЛЮЧИТЕЛЬНО\n";
}