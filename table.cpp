#include "table.hpp"
#include <iostream>
#include <ncurses.h>

Table::Table()
:gen(std::random_device{}())
{
    moneyBet = 0;
    players.push_back(Player{this, "Mateusz", 400});
    players.push_back(Player{this, "BOT1", 400});
    players.push_back(Player{this, "BOT2", 400});
    players.push_back(Player{this, "BOT3", 400});

    isEnd = false;
    isBet = false;
    round = 1;
}

std::pair<int, int> Table::giveRandomCard()
{
    bool flag = true;
    std::pair<int, int> Rcard;
    int i = 0;
    do {
        // randomyzing
        std::uniform_int_distribution<int> dist(2, 14);
        int number = dist(gen);    // int number = GetRandomValue(2, 14);
        std::uniform_int_distribution<int> dist2(1, 4);
        int color = dist2(gen);    // int color = GetRandomValue(1, 4);
        
        Rcard = {number, color};
        
        // this card is in deck?
        bool isUnic = true;
        for (auto& element : outOfDeck)
        {
            if(Rcard.first == element.first && Rcard.second == element.second) isUnic = false;
        }
        if(isUnic) flag = true;
        else flag = false;
    } while(!flag);
    outOfDeck.push_back(Rcard);
    
    return Rcard;
}

void Table::showTableCards(int howMany)
{
    for (int i = 0; i < tableCards.size(); i++)
    {
        std::string text = "";

        switch (tableCards[i].first)
        {
        case 11:
            text += "walet"; break;
        case 12:
            text += "dama"; break;
        case 13:
            text += "krol"; break;
        case 14:
            text += "as"; break;
        default:
            text += std::to_string(tableCards[i].first); break;
        } text += " ";
        switch (tableCards[i].second)
        {
        case 1:
            text += "♠️";
        break;
        case 2:
            text += "♥️";
        break;
        case 3:
            text += "♦️";
        break;
        case 4:
            text += "♣️";
        break;
        default:
            text += "ERROR";
        break;
        }

        if(i <= howMany-1) std::cout<<"Table: "<<text<<std::endl;
        else std::cout<<"Table: ?"<<std::endl;
    }
    std::cout<<std::endl;
}

void Table::distrubuteCards()
{
    for(auto& element : players)
    {
        element.cards.push_back(giveRandomCard());
        element.cards.push_back(giveRandomCard());
        
    }
    for (int i = 0; i < 5; i++) tableCards.push_back(giveRandomCard());
    for(auto& element : players) element.calculateSet();
}

void Table::runRound()
{
    // show cards
    players[0].showCards();
    showTableCards(round+2);

    // shoudl end the game?
    if(round == 3) isEnd = true;

    // printing the player options
    if(isBet) std::cout<<"1. PAS"<<std::endl;
    else std::cout<<"1. SKIP"<<std::endl;
    std::cout<<"2. RISE"<<std::endl;
    if(isBet) std::cout<<"3. STAY"<<std::endl;

    // question
    initscr();
    noecho();
    int question = getch();
    endwin();
    std::cout<<std::endl;


    // another round valable
    round++;
}
