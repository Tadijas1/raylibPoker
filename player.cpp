#include <iostream>
#include "player.hpp"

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
            text += "pik";
        break;
        case 2:
            text += "kier";
        break;
        case 3:
            text += "karo";
        break;
        case 4:
            text += "trefl";
        break;
        default:
            text += "ERROR";
        break;
        }

        std::cout<<name<<": "<<text<<std::endl;
    }
}
