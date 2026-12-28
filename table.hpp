#pragma once
#include "player.hpp"
#include <vector>
#include <random>
#include <cstdlib>

class Table
{
    std::mt19937 gen;
    int round;
    bool isBet;
    int moneyBet;
    int moneyInTable;
    
    public:
    std::vector<Player> players;
    bool isEnd;
    std::vector<std::pair<int, int>> outOfDeck;
    std::vector<std::pair<int, int>> tableCards;

    Table();
    std::pair<int, int> giveRandomCard();
    void distrubuteCards();
    void runRound();
    void runHowWins();
    void showTableCards(int howMany);
};