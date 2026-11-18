#pragma once
#include "Client.h"
#include "ReferenceBook.h"
#include "ClientQueue.h"

class GameState {
public:
	Client* generateClient(bool isLegal, const ReferenceBook& book);
	ClientQueue generateQueue();
	void run();
};