#include "Client.h"
#include "ReferenceBook.h"
#include <random>
#include "constants.h"
#include "ClientQueue.h"
#include "GameState.h"
#include <vector>
#include <iostream>
#include <algorithm>

void GameState::run() {
	ClientQueue queue = generateQueue();
	ReferenceBook RB;
	enum {REFERENCE=1, SHOW_AGAIN, APPROVE, DENY};
	bool player_verdict;
	bool legal;
	int current_client_count = 0;
	int score = 0;
	queue.get()->print();
	while (current_client_count != clients_count) {
		std::cout << "1 - ОТКРЫТЬ СПРАВОЧНИК\n"
			<< "2 - ПОКАЗАТЬ ПАСПОРТ СНОВА\n"
			<< "3 - ОДОБРИТЬ\n"
			<< "4 - ОТКЛОНИТЬ\n";
		std::string input;
		std::cin >> input;
		int response;
		if (input.size() == 1) {
			response = input[0] - '0';
		}
		else {
			response = 0;
		}
		switch (response) {
		case REFERENCE: {
			RB.printReference();
			continue;
		}
		case SHOW_AGAIN: {
			queue.get()->print();
			continue;
		}
		case APPROVE: {
			player_verdict = 1;
			break;
		}
		case DENY: {
			player_verdict = 0;
			break;
		}
		default:
			std::cout << "НЕВЕРНАЯ КОМАНДА\n";
			continue;
		}
		//std::system("cls");
		//if (RB.isValidName(queue.get()->country, queue.get()->name) and
		//	RB.isValidSurname(queue.get()->country, queue.get()->surname) and
		//	RB.isValidRegion(queue.get()->country, queue.get()->region) and
		//	queue.get()->age >= min_legal_age and queue.get()->age <= max_legal_age) {
		//	std::cout << "У ГРАЖДАНИНА ВАЛИДНЫЕ ДОКУМЕНТЫ, ";
		//	legal = 1;
		//}
		if (RB.isValid(queue.get()->country, queue.get()->name, "name") and
			RB.isValid(queue.get()->country, queue.get()->surname, "surname") and
			RB.isValid(queue.get()->country, queue.get()->region, "region") and
			queue.get()->age >= min_legal_age and queue.get()->age <= max_legal_age) {
			std::cout << "У ГРАЖДАНИНА ВАЛИДНЫЕ ДОКУМЕНТЫ, ";
			legal = 1;
		}

		else {
			if (RB.isValid(queue.get()->country, queue.get()->name, "name") == 0) {
				std::cout << "У ГРАЖДАНИНА ОШИБКА В ИМЕНИ, ";
			}
			else if (RB.isValid(queue.get()->country, queue.get()->surname, "surname") == 0) {
				std::cout << "У ГРАЖДАНИНА ОШИБКА В ФАМИЛИИ, ";
			}
			else if (RB.isValid(queue.get()->country, queue.get()->region, "region") == 0) {
				std::cout << "У ГРАЖДАНИНА ОШИБКА В РЕГИОНЕ, ";
			}
			else {
				std::cout << "У ГРАЖДАНИНА ОШИБКА В ВОЗРАСТЕ, ";
			}
			legal = 0;
		}
		if (legal == player_verdict) {
			std::cout << "ВЫ БЫЛИ ПРАВЫ\n";
			score++;
		}
		else {
			std::cout << "ВЫ БЫЛИ НЕПРАВЫ\n";
		}
		current_client_count++;
		queue.pop();
		if (current_client_count != clients_count) {
			queue.get()->print();
		}
	}
	std::cout << "ВАШ СЧЕТ: " << score << " ИЗ " << clients_count;
}

Client* GameState::generateClient(bool isLegal, const ReferenceBook & book) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> country_dist(0, country_count-1);
	std::string country;
	std::string name;
	std::string surname;
	int age;
	std::string region;
	country = book.country_list[country_dist(gen)];

	std::uniform_int_distribution<int> name_dist(0, book.rules.at(country).names.size() - 1);
	std::uniform_int_distribution<int> surname_dist(0, book.rules.at(country).surnames.size() - 1);
	std::uniform_int_distribution<int> region_dist(0, book.rules.at(country).regions.size() - 1);
	std::uniform_int_distribution<int> age_dist(min_legal_age, max_legal_age);

	name = book.rules.at(country).names.at(name_dist(gen));
	surname = book.rules.at(country).surnames.at(surname_dist(gen));
	region = book.rules.at(country).regions.at(region_dist(gen));
	age = (age_dist(gen));


	if (isLegal == 0) {
		std::uniform_int_distribution<int> error_dist(0, 3);
		int error = error_dist(gen);
		enum { NAME, SURNAME, REGION, AGE };
		std::string error_country = country;
		while (error_country == country) {
			error_country = book.country_list[country_dist(gen)];
		}
		switch (error) {
		case NAME: {
			std::uniform_int_distribution<int> name_dist(0, book.rules.at(error_country).names.size() - 1);

			name = book.rules.at(error_country).names.at(name_dist(gen));
			break;
		}
		case SURNAME: {
			std::uniform_int_distribution<int> surname_dist(0, book.rules.at(error_country).surnames.size() - 1);

			surname = book.rules.at(error_country).surnames.at(surname_dist(gen));
			break;
		}
		case REGION: {
			std::uniform_int_distribution<int> region_dist(0, book.rules.at(error_country).regions.size() - 1);

			region = book.rules.at(error_country).regions.at(region_dist(gen));
			break;
		}
		case AGE: {
			std::uniform_int_distribution<int> age_section_dist(0, 1);
			int age_section = age_section_dist(gen);
			if (age_section == 0) {
				std::uniform_int_distribution<int> young_dist(1, min_legal_age-1);
				age = young_dist(gen);
			}
			else {
				std::uniform_int_distribution<int> old_dist(max_legal_age+1, max_age);
				age = old_dist(gen);
			}
			
			break;
		}
		}
	}
	Client* generated_client = new Client(name, surname, age, country, region);
	return generated_client;
}

ClientQueue GameState::generateQueue() {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> illegal_dist(least_illegal_clients, most_illegal_clients);
	int illegal_count = illegal_dist(gen);
	std::vector<Client*> temp_client_queue;
	ReferenceBook RB;
	for (int i = 0;i < illegal_count;i++) {
		temp_client_queue.push_back(generateClient(0, RB));
	}
	for (int i = 0;i < clients_count - illegal_count;i++) {
		temp_client_queue.push_back(generateClient(1, RB));
	}
	std::shuffle(temp_client_queue.begin(), temp_client_queue.end(), gen);
	ClientQueue CQ;
	for (int i = 0; i < clients_count;i++) {
		CQ.push(temp_client_queue[i]);
	}
	return CQ;
}