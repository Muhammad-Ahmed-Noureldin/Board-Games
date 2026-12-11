// Game 11
// Authors: ALL TEAM MEMBERS
#pragma once
#include "Framework/BoardGame_Framework.h"
#include <deque>
using namespace std;
using namespace bgf;

class infinityBoard : public Board<char> {
    int rows = 3;
    int columns = 3;
    char blank = ' ';

    public:
    infinityBoard();
    
    deque<Move<char>> memory ;

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    bool has_won(char symbol);

     vector<Move<char>> get_valid_moves(char symbol) const ;

};

class infinityUI : public ConsoleUI<char> {
    public:

    infinityUI();
    
     array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};