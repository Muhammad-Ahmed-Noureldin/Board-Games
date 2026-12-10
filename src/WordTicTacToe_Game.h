// Game 4
// Author: Abdelrahman Haithem Mostafa Said (ID: 20250378)
#pragma once
#include "Framework/BoardGame_Framework.h"
#include <vector>
using namespace std;
using namespace bgf;

class Word_Board :public Board<char>
{
    private:
    vector<string> validWords;
    const static char blank=' ';
    public:
    Word_Board();

    bool update_board(const Move<char>& move) override; // done

    bool is_win(const Player<char>& player) const override; // done

    bool is_draw(const Player<char>& player) const override; // done

    std::unique_ptr<Board<char>> clone() const override; // done

    std::vector<Move<char>> get_valid_moves(char symbol) const override; // done
    
};

//--------------------------Word_RandomPlayer------------------------------------
class Word_RandomPlayer: public RandomPlayer<char>
{
    private:
    std::mt19937 rng{ std::random_device{}() };
    public:

    Word_RandomPlayer(string name,char symbol);

    optional<Move<char>> choose_move() override;
};

//------------------------Word_ConsoleUI-------------------------------

class Word_ConsoleUI : public ConsoleUI<char>
{
    public:
    array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};