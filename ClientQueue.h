#pragma once
#include <iostream>

class Client;
class ClientQueue {
private:
	Client* head;
	Client* tail;
public:
	~ClientQueue();
	ClientQueue() : head(nullptr), tail(nullptr) {}
	void push(Client* ClientNew);
	void pop();
	bool is_empty();
	Client* get();
};