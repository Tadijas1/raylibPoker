#include "table.hpp"
#include <iostream>

Table::Table()
:gen(std::random_device{}())
{
    
    moneyBet = 0;
    players.push_back(Player{this, "Mateusz", 400});
    players.push_back(Player{this, "BOT1", 400});
    players.push_back(Player{this, "BOT2", 400});
    players.push_back(Player{this, "BOT3", 400});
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

void Table::distrubuteCards()
{
    for (int i = 0; i < players.size(); i++)
    {
        players[i].cards.push_back(giveRandomCard());
        players[i].cards.push_back(giveRandomCard());
    }
    players[0].showCards();
    for (int i = 0; i < 5; i++) tableCards.push_back(giveRandomCard());
    showTableCards();

    std::cout<<players[0].whichSet()<<std::endl; //TESTS
    // for (auto& element : players) element.whichSet();
    
}

void Table::showTableCards()
{
    for (const auto& element : tableCards)
    {
        std::string text = "";

        switch (element.first)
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
            text += std::to_string(element.first); break;
        } text += " ";
        switch (element.second)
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

        std::cout<<"Table: "<<": "<<text<<std::endl;
    }
    std::cout<<std::endl;
}
