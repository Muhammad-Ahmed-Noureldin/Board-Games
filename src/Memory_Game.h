// Game 13
// Authors: Nabil Mohamed Bahget Mohamed (ID: 20250699), Muhammad Ahmed Noureldin Abdelghany (ID: 20251324)
#pragma once
#include "Framework/BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace std;
using namespace bgf;

class memoryBoard : public Board<char> {
    int rows = 3;
    int columns = 3;
    char blank = ' ';

    public:
    memoryBoard();
    
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
 
     vector<vector<char>> get_display_matrix() const override ;
     std::vector<Move<char>> get_valid_moves(char symbol) const ;

};

class memoryUI : public ConsoleUI<char> {
    public:

    memoryUI();
    
     array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
