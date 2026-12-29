#pragma once
#include "random.hpp"
#include <vector>
#include <utility>
#include <string>

class Table;

class Player
{
    Table* tableptr;
    Random rand;

    std::string name;
    std::vector<std::pair<int, int>> allCards; // table + player cards
    int currentBet;
    int highestCard;
    bool haveAllIn;
    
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
    int botCalculations();
    void setValues();
};