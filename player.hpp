#pragma once
#include <vector>
#include <utility>
#include <string>

class Table;

class Player
{
    Table* tableptr;

    std::string name;
    int currentBet;
    std::vector<std::pair<int, int>> allCards; // table + player cards
    int highestCard;
    
    public:
    int playerSet;
    int money;
    bool passed;
    std::vector<std::pair<int, int>> cards;

    Player(Table*, std::string, int);
    void calculateSet();
    void showCards();
    void showSet();
    void showWin(int tableMoney);
    void setValues();
};