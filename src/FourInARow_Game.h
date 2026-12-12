// Game 2
// Author: Eslam Ahmed Abdelaziz Ahmed (ID: 20250083)
#pragma once
#include "Framework/BoardGame_Framework.h"
using namespace std;
using namespace bgf;

class FourBoard : public Board<char>
{
private:
    static constexpr char BLANK = ' ';
    bool FourInRow(const Player<char>& player) const;
    bool FourInColumn(const Player<char>& player) const;
    bool FourInDiagonal(const Player<char>& player) const;

public:
    FourBoard();

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    unique_ptr<Board<char>> clone() const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class FourConsoleUI : public ConsoleUI<char>
{
public:
    FourConsoleUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};

class FourAIPlayer : public Player<char>
{
private:
    static constexpr int MAX_DEPTH = 6;    
    static constexpr int WIN_SCORE = 1000; 

    char opponent_symbol() const;
    int evaluate(const Board<char>& b) const;
    int minimax(Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const;

public:
    FourAIPlayer(string name, char symbol);

    optional<Move<char>> choose_move() override;
};
