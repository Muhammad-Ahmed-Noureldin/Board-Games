// Game 6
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


class DiamondBoard : public bgf::Board<char>
{
    private:
    const char BLANK = ' ';
      
    public:
    DiamondBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    std::vector<Move<char>> get_valid_moves(char symbol) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
};


class DiamondUI : public ConsoleUI<char>
{
    public: 
    DiamondUI();

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};