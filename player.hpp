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
    std::vector<std::pair<int, int>> allCards; // table + player cards
    
    public:
    std::vector<std::pair<int, int>> cards;

    Player(Table*, std::string, int);
    void showCards();
    int whichSet();
};