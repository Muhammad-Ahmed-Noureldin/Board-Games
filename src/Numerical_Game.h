// Game 9
// Authors: Eslam Ahmed Abdelaziz Ahmed (ID: 20250083), Abdelrahman Haithem Mostafa Said (ID: 20250378)
#pragma once
#include "Framework/BoardGame_Framework.h"

using namespace bgf;
using namespace std;

class Numerical_Board : public Board<int>
{
    private:
    static const int Blank=0;
    public:
    Numerical_Board(); // done
    bool update_board(const Move<int>& move) override; // done
    bool is_win(const Player<int>& player) const override; // done
    bool is_draw(const Player<int>& player) const override; // done
    unique_ptr<Board<int>> clone() const override; // done
    vector<Move<int>> get_valid_moves(int symbol) const override; // done
};

