#include <iostream>
#include "Client.h"
#include "ClientQueue.h"
#include "ReferenceBook.h"
#include <Windows.h>
#include "GameState.h"

int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    GameState gs;
    gs.run();
}