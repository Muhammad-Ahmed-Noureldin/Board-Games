// Game 7
// Author: Muhammad Ahmed Noureldin Abdelghany (ID: 20251324)
#pragma once
#include "Framework/BoardGame_Framework.h"
using namespace std;
using namespace bgf;

class FourByFourBoard : public Board<char>{
    private:

        int rows = 4;
        int columns = 4;
        char blank = ' ';
    
    public:

        FourByFourBoard();

        bool update_board(const Move<char>& move) override;
        bool is_win(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;
    

        std::vector<Move<char>> get_valid_moves(char symbol) const ;
};

class FourByFourUI : public ConsoleUI<char>{

    public:

        FourByFourUI();

        array<shared_ptr<Player<char>>, 2> setup_players() override;
        optional<Move<char>> get_human_move(const Player<char>& player) override;
};