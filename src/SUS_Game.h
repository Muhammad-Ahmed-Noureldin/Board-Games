// Game 1
// Author: Eslam Ahmed Abdelaziz Ahmed (ID: 20250083)
#pragma once
#include "Framework/BoardGame_Framework.h"
using namespace std;
using namespace bgf;
 
class SUSBoard : public Board<char>
{
    static constexpr char BLANK = ' ';
    vector<int> scores{ 0, 0 };
    vector<int> gained_history;
public:
    SUSBoard();
    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
 
    unique_ptr<Board<char>> clone() const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
    int count_all_sus() const;
    int get_score(int idx) const { return scores[idx]; }
};
 
// Smart AI: Minimax with Alpha-Beta pruning
class SUSAIPlayer : public Player<char>
{
    int minimax(SUSBoard& b, int me, int alpha, int beta) const;
public:
    SUSAIPlayer(string name, char symbol);
    optional<Move<char>> choose_move() override;
};
 
class SUSConsoleUI : public ConsoleUI<char>
{
public:
    SUSConsoleUI();
 
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
 
