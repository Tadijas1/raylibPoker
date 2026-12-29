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

    setValues();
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
            text += "♠️"; break;
        case 2:
            text += "♥️"; break;
        case 3:
            text += "♦️"; break;
        case 4:
            text += "♣️"; break;
        default:
            text += "ERROR"; break;
        }

        std::cout<<name<<": "<<text<<std::endl;
    }
}

void Player::showSet()
{
    // which set
    switch (playerSet)
    {
        case 1:
            std::cout<<"high card"; break;
        case 2:
            std::cout<<"pair"; break;
        case 3:
            std::cout<<"2 pairs"; break;
        case 4:
            std::cout<<"three of a kind"; break;
        case 5:
            std::cout<<"straight"; break;
        case 6:
            std::cout<<"flush"; break;
        case 7:
            std::cout<<"full hous"; break;
        case 8:
            std::cout<<"four of a kind"; break;
        case 9:
            std::cout<<"poker"; break;
        case 10:
            std::cout<<"royal poker"; break;    
    }
    // highest card in set
    std::cout<<std::endl;
    std::cout<<"highest card in set: "<<highestCard<<std::endl;
    std::cout<<std::endl;

}

void Player::showWin(int tableMoney)
{
    // showing winner
    std::cout<<"Winner: "<<name<<std::endl;
    std::cout<<"Erned money: "<<tableMoney<<std::endl;
    money += tableMoney;
}

int Player::botCalculations()
{
    // bot's AI
    int precent = rand.random(1, 100);
    int betMoney = 0;
    if(tableptr -> isBet == false) {
        // no bet
        switch (precent)
        {
        case 1 ... 70:
            betMoney = 0;
        break;
        case 71 ... 85:
            if(money - 10 < 0) {betMoney = money; haveAllIn = true;}
            else betMoney = 10;
        break;
        case 86 ... 95:
            if(money - 25 < 0) {betMoney = money; haveAllIn = true;}
            else {betMoney = 25;}
        break;
        case 96 ... 100:
            if(money - 50 < 0) {betMoney = money; haveAllIn = true;}
            else betMoney = 50;
        break;
        }
    } else if (money < (tableptr -> moneyBet)/2) {
        // bet < 50 % players money
        switch (precent)
        {
        case 1 ... 20:
            betMoney = 0;
            passed = true;
        break;
        case 21 ... 80:
            if(money - tableptr -> moneyBet < 0) {betMoney = money; haveAllIn = true;} 
            else betMoney = tableptr -> moneyBet;
        break;
        case 81 ... 89:
            if(money - ((tableptr -> moneyBet) + 10) < 0) {betMoney = money; haveAllIn = true;}
            else betMoney += 10;
        break;
        case 90 ... 96:
            if(money - 25 < 0) {betMoney = money; haveAllIn = true;}
            else betMoney += 25;
        break;
        case 97 ... 100:
            if(money - 35 < 0) {betMoney = money; haveAllIn = true;}
            else betMoney += 35;
        break;
        }
    } else {
        // bet > 50% players money
        switch (precent)
        {
        case 0 ... 25:
            betMoney = 0;
            passed = true;
        break;
        case 26 ... 90:
            if(money - tableptr -> moneyBet < 0) {betMoney = money; haveAllIn = true;} 
            else betMoney = tableptr -> moneyBet;
        break;
        case 91 ... 97:
            if(money - 10 < 0) {betMoney = money; haveAllIn = true;}
            else betMoney += 10;
        break;
        case 98 ... 100:
            if(money - 25 < 0) {betMoney = money; haveAllIn = true;}
            else betMoney += 25;
        break;
        }
    }
    std::cout<<name<<": "<<"+"<<betMoney<<std::endl;

    return betMoney;
}

void Player::calculateSet()
{
    int set = 1;

    allCards = tableptr -> tableCards;
    allCards.insert(allCards.end(), cards.begin(), cards.end());
    
    //sortowanie ze względu na liczby
    bubbleSortFirst(allCards);
    
    int i = 0;
    bool para = false;
    bool triple = false;
    while(i < allCards.size()-1)
    {    
        
        int ile = std::count_if(allCards.begin(), allCards.end(), [&](const auto& card) {return card.first == allCards[i].first; });
        
        if(ile == 2) {
            //pair and 2 pairs
            if(set < 2 && !para) set = 2;
            else if(set < 3 && para) set = 3;
            if(highestCard < allCards[i].first) highestCard = allCards[i].first;
            para = true;
        } else if(ile == 3) {
            // three of a kind
            triple = true;
            if(set < 4) set = 4;
            if(highestCard < allCards[i].first) highestCard = allCards[i].first;
        } else if(ile == 4 && set < 8) {
            // four of a kind
            set = 8;
            if(highestCard < allCards[i].first) highestCard = allCards[i].first;
        }
        
        //full hous
        if(para && triple && set < 7) {
            set = 7;
        }
        
        i += ile;
    }
    
    // obliczanie strita
    i = 0;
    int howMany = 0;
    while (i < allCards.size() - 1)
    {
        int ile = std::count_if(allCards.begin(), allCards.end(), [&](const auto& card) {return card.first == allCards[i].first; });
        if(i + ile > allCards.size() - 1) break;
        if(allCards[i].first + 1 == allCards[i + ile].first) howMany++;
        if(howMany == 4) { highestCard = allCards[i+1].first; break;}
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
        if(ile >= 5 && set < 6) { 
            set = 6;
            flush = true;
            // which card in flash is the highest
            int color = allCards[i].second;
            bubbleSortFirst(allCards);
            for (int i = allCards.size()-1; i >= 0; i--)
            {
                if(allCards[i].second == color) {highestCard = allCards[i].first; break;}
            }
        }
        i += ile;
    }

    //obliczanie pokera
    if(strit && flush) {
        set = 9;
        if(allCards[0].first == 10) set = 10;
    }

    // When player have nothing, highest card is the last one
    if(set == 1) highestCard = allCards[allCards.size()-1].first;

    playerSet = set;
}

void Player::setValues()
{
    currentBet = 0;
    highestCard = 2;
    passed = false;
    haveAllIn = false;
    allCards.clear();
    cards.clear();
}