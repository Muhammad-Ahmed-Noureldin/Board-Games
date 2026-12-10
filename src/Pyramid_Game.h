// Game 8
// Author: Muhammad Ahmed Noureldin Abdelghany (ID: 20251324)
#pragma once
#include "Framework/BoardGame_Framework.h"
using namespace std;
using namespace bgf;

class pyramidBoard : public Board<char> {

    int rows = 3;
    int columns = 5;
    char blank = ' ';

    public:
    pyramidBoard();
    
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
 
     vector<vector<char>> get_display_matrix() const override ;
     vector<Move<char>> get_valid_moves(char symbol) const ;
    
};


class pyramidUI : public ConsoleUI<char> {
    public:

    pyramidUI();
    
     array<shared_ptr<Player<char>>, 2> setup_players() override;
     optional<Move<char>> get_human_move(const Player<char>& player) override;
     void display_board_matrix(const vector<vector<char>>& matrix) const override;
};