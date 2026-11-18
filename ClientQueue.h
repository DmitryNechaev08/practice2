#pragma once
#include <iostream>
#include "Client.h"

class Client; // все объявления надо вынести в отдельный файл
class ClientQueue {
private:
	Client* head;
	Client* tail;
public:
	ClientQueue() : head(nullptr), tail(nullptr) {}
	// надо как-то настроить деструктор прям обязательно
	void push(Client* ClientNew);
	void pop();
	bool is_empty();
	Client* get();
};