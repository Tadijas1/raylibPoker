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
    
    public:
    std::vector<Player> players;
    bool isEnd;
    int moneyBet;
    std::vector<std::pair<int, int>> outOfDeck;
    std::vector<std::pair<int, int>> tableCards;

    Table();
    std::pair<int, int> giveRandomCard();
    void distrubuteCards();
    void runRound();
    void showTableCards(int howMany);
};