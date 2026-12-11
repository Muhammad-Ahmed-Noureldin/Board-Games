// Game 2
// Author: Eslam Ahmed Abdelaziz Ahmed (ID: 20250083)
#include "FourInARow_Game.h"

FourBoard::FourBoard() : Board<char>(6, 7, BLANK) {} 

bool FourBoard::update_board(const Move<char>& move)
{
    int y = move.get_y();
    char sym = move.get_symbol();

    if(y>6||y<0)
        return false;

    for(int i=5;i>=0;i--)
        {
            if(board[i][y]==BLANK)
            {
            board[i][y] = sym;
            ++n_moves;
            return true;
            }     
        }

    return false;
}

bool FourBoard::undo_move(const Move<char>& move)
{
    int y = move.get_y();

    if(y>6||y<0)
        return false;
    for(int i=0;i<6;i++)
        {
            if(board[i][y]!=BLANK)
            {
                board[i][y] = BLANK;
                --n_moves;
                return true;
            }
        }
    return false;
}

bool FourBoard::is_win(const Player<char>& player) const 
{
    return FourInColumn(player)||FourInRow(player)||FourInDiagonal(player);
}

bool FourBoard::FourInColumn(const Player<char>& player) const
{
    char s = player.get_symbol();
    for (int i = 0; i < 7; ++i) {
 if ((board[0][i] == s && board[1][i] == s && board[2][i] == s && board[3][i]==s) ||(board[1][i] == s && board[2][i] == s && board[3][i] == s && board[4][i]==s)||(board[2][i] == s && board[3][i] == s && board[4][i] == s && board[5][i]==s))
        {
            return true;
        }
    }
   return false;
    
}

bool FourBoard::FourInRow(const Player<char>& player) const
{
    char s = player.get_symbol();
    for (int i = 0; i < 6; ++i) {
 if ((board[i][0] == s && board[i][1] == s && board[i][2] == s && board[i][3]==s) ||(board[i][1] == s && board[i][2] == s && board[i][3] == s && board[i][4]==s)||(board[i][2] == s && board[i][3] == s && board[i][4] == s && board[i][5]==s)||(board[i][3] == s && board[i][4] == s && board[i][5] == s && board[i][6]==s))
        {
            return true;
        }
    }
   return false;
    
}

bool FourBoard::FourInDiagonal(const Player<char>& player) const
{
    char s = player.get_symbol();
    for (int r = 0; r + 3 < rows; ++r) {
        for (int c = 0; c + 3 < columns; ++c) {
            
            if (board[r][c] == s && board[r+1][c+1] == s &&
                board[r+2][c+2] == s && board[r+3][c+3] == s)
                return true;
        }
        for (int c = 3; c < columns; ++c) {
            
            if (board[r][c] == s && board[r+1][c-1] == s &&
                board[r+2][c-2] == s && board[r+3][c-3] == s)
                return true;
        }
    }
    return false; 
    
}
bool FourBoard::is_draw(const Player<char>& player) const 
{
    return n_moves == 42 && !is_win(player);
}


unique_ptr<Board<char>> FourBoard::clone() const 
{
    return make_unique<FourBoard>(*this);
}

vector<Move<char>> FourBoard::get_valid_moves(char symbol) const 
{
    vector<Move<char>> moves;
    for (int j = 0; j < columns; ++j)
    {
        if (board[0][j] == BLANK)
            moves.emplace_back(0, j, symbol);
    }
    return moves;
}




