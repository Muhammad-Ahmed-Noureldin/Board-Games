// Game 3
// Author: Abdelrahman Haithem Mostafa Said (ID: 20250378)
#pragma once
#include "Framework/BoardGame_Framework.h"
using namespace std;
using namespace bgf;

//------------------------_5x5_Board---------------------------
class _5x5_Board : public Board<char>
{
    private:
    const static char blank=' ';
    int point_playerX;
    int point_playerO;
    public:
    _5x5_Board(); // done

    void calculate_points(); //done

    bool update_board(const Move<char>& move) override; // done

    bool is_win(const Player<char>& player) const override; //done
    
    bool is_lose(const Player<char>& player) const override; // done
    
    bool is_draw(const Player<char>& player) const override; //done

    unique_ptr<Board<char>> clone() const override; //done

    vector<Move<char>> get_valid_moves(char symbol) const override; //done

};

//-----------------------------_5x5_ConsoleUI-------------------------------

class _5x5_ConsoleUI : public ConsoleUI<char>
{
    public:
    array<std::shared_ptr<Player<char>>, 2> setup_players();

    optional<Move<char>> get_human_move(const Player<char>& player);

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};
