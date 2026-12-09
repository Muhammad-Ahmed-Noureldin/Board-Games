// Game 5
// Author: Nabil Mohamed Bahget Mohamed (ID: 20250699)
#pragma once
#include "Framework/BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace std;
using namespace bgf;


class misereBoard : public bgf::Board<char>
{
    private:
    static constexpr char BLANK = ' ';

    public:
    misereBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override; 
    bool is_draw(const Player<char>& player) const override;


    virtual std::vector<Move<char>> get_valid_moves(char symbol) const override; 
};


class misereUI : public bgf::ConsoleUI<char>
{
    public:
    misereUI();

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};


// class miserePlayer : public bgf::Player<char>
// {
//    private:
//     char opponent_symbol() const;
//     int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

// public:
//     miserePlayer(std::string name, char symbol);

//     std::optional<bgf::Move<char>> choose_move() override;
// };