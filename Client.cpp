#include <iostream>
#include "Client.h"

void Client::print() {
	std::cout << "ИМЯ: " << name << ", ФАМИЛИЯ: " << surname << ", ВОЗРАСТ: " << age << ", СТРАНА: " << country << ", РЕГИОН: " << region << std::endl;
}