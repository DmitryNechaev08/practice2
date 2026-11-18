#include <iostream>
#pragma once
#include "Client.h"

void Client::print() {
	std::cout << "ИМЯ: " << name << ", ФАМИЛИЯ: " << surname << ", ВОЗРАСТ: " << age << ", СТРАНА: " << country << ", РЕГИОН: " << region << std::endl;
}