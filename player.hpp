#pragma once
#include <vector>
#include <utility>
#include <string>

class Table;

class Player
{
    Table* tableptr;

    std::string name;
    int money;
    int currentBet;
    
    public:
    std::vector<std::pair<int, int>> cards;

    Player(Table*, std::string, int);
    void showCards();
};