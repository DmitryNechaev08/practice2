#include <iostream>
#include "Client.h"
#include "ClientQueue.h"
#pragma once

void ClientQueue::push(Client* ClientNew) {
	ClientNew->next = nullptr; // следующий элемент - неизвестен
	ClientNew->prev = tail; // прошлый элемент - последний элемент на момент создания
	if (tail == nullptr) {
		head = tail = ClientNew; // это создание для первого элемента
	}
	else {
		tail->next = ClientNew;
		tail = ClientNew;
	}
}
void ClientQueue::pop() {
	if (is_empty() == 0) {
		Client* removed_item = head;
		head = head->next;
		if (head == nullptr) {
			tail = nullptr;
		}
		else {
			head->prev = nullptr;
		}
		delete removed_item;
	}
}
bool ClientQueue::is_empty() {
	if (head == nullptr) {
		return 1;
	}
	else {
		return 0;
	}
}
Client* ClientQueue::get() {
	return head;
}