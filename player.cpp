#include <iostream>
#include <algorithm>
#include "player.hpp"
#include "table.hpp"

void bubbleSortFirst(std::vector<std::pair<int, int>>& tab) {
    std::size_t n = tab.size();
    bool zamiana = true;

    while (zamiana && n > 1) {
        zamiana = false;
        for (std::size_t i = 0; i < n - 1; ++i) {
            if (tab[i].first > tab[i + 1].first) {
                std::swap(tab[i], tab[i + 1]);
                zamiana = true;
            }
        }
        --n; // największy element jest już na końcu
    }
}

void bubbleSortSecond(std::vector<std::pair<int, int>>& tab) {
    std::size_t n = tab.size();
    bool zamiana = true;

    while (zamiana && n > 1) {
        zamiana = false;
        for (std::size_t i = 0; i < n - 1; ++i) {
            if (tab[i].second > tab[i + 1].second) {
                std::swap(tab[i], tab[i + 1]);
                zamiana = true;
            }
        }
        --n; // największy element jest już na końcu
    }
}


Player::Player(Table* tableptr, std::string name, int money)
{
    this -> tableptr = tableptr;
    this -> name = name;
    this -> money = money;

    currentBet = 0;
}

void Player::showCards()
{
    for (const auto& element : cards)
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

        std::cout<<name<<": "<<text<<std::endl;
    }
    std::cout<<std::endl;
}

int Player::whichSet()
{
    int set = 0;

    allCards = tableptr -> tableCards;
    allCards.insert(allCards.end(), cards.begin(), cards.end());
    
    //sortowanie ze względu na liczby
    bubbleSortFirst(allCards);
    
    int i = 0;
    while(i < allCards.size()-1)
    {    
        bool para = false;
        bool triple = false;
        
        int ile = std::count_if(allCards.begin(), allCards.end(), [&](const auto& card) {return card.first == allCards[i].first; });
        
        if(ile == 2) {
            //pair and 2 pairs
            if(set < 2 && !para) set = 2;
            else if(set < 3 && para) set = 3;
            para = true;
        } else if(ile == 3) {
            // three of a kind
            triple = true;
            if(set < 4) set = 4;
        } else if(ile == 4 && set < 8) {
            // four of a kind
            set = 8;
        }
        
        //full hous
        if(para && triple && set < 7) set = 7;
        
        i += ile;
    }

    // obliczanie strita
    // bool strit = true;
    // for(int i = 0; i < allCards.size() - 1; i++)
    // {
    //     if(allCards[i].first + 1 != allCards[i+1].first) strit = false;
    // }
    // if(strit && set < 5) set = 5;
    
    i = 0;
    int howMany = 0;
    while (i < allCards.size() - 1)
    {
        int ile = std::count_if(allCards.begin(), allCards.end(), [&](const auto& card) {return card.first == allCards[i].first; });
        if(i + ile > allCards.size() - 1) break;
        if(allCards[i].first + 1 == allCards[i + ile].first) howMany++;
        if(howMany == 4) break;
        if(allCards[i].first + 1 != allCards[i + ile].first) howMany = 0;
        
        i += ile;
    }
    bool strit = false;
    if(howMany >= 4 && set < 5) { set = 5; strit = true; }
    
    // sortowanie ze względu na kolory
    bubbleSortSecond(allCards);

    // obliczanie flush'a
    i = 0;
    bool flush = false;
    while(i < allCards.size()-1)
    {    
        int ile = std::count_if(allCards.begin(), allCards.end(), [&](const auto& card) {return card.second == allCards[i].second; });
        if(ile >= 5 && set < 6) { set = 6; flush = true; }
        i += ile;
    }

    //obliczanie pokera
    if(strit && flush) {
        set = 9;
        if(allCards[0].first == 10) set = 10;
    }

    // for(auto& element : allCards) std::cout<<"TEST "<<element.first<<" "<<element.second<<std::endl; 
    return set;
}
