#pragma once
#include "player.hpp"
#include "random.hpp"
#include <vector>
#include <random>
#include <cstdlib>

class Table
{
    Random rand;
    int round;
    int moneyInTable;
    
    public:
    int moneyBet;
    std::vector<Player> players;
    std::vector<std::pair<int, int>> outOfDeck;
    std::vector<std::pair<int, int>> tableCards;
    bool isEnd;
    bool isBet;

    Table();
    std::pair<int, int> giveRandomCard();
    void distrubuteCards();
    void runRound();
    void runHowWins();
    void showTableCards(int howMany);
    void setValues();
};