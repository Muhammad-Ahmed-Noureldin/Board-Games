// Game 9
// Authors: Eslam Ahmed Abdelaziz Ahmed (ID: 20250083), Abdelrahman Haithem Mostafa Said (ID: 20250378)
#include "Numerical_Game.h"
//----------------Numerical_Board--------------------
Numerical_Board::Numerical_Board():Board(3,3,0){}

bool Numerical_Board::update_board(const Move<int>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    int sympol= move.get_symbol();
    if(!in_bounds(x,y) || board[x][y]!=Blank){
        return false;
    }
    else board[x][y]=sympol;
    n_moves++;
    return true;    
}

bool Numerical_Board::is_win(const Player<int>& player) const
{
    int sum_Row=0, sum_Column=0,sum_Diagonal=0;
    for(int i=0;i<rows;i++)
    {
        if(board[i][0]!=Blank && board[i][1]!=Blank && board[i][2]!=Blank)
        {
            sum_Row=board[i][0]+board[i][1]+board[i][2];
            if(sum_Row==15) return true;
        }
        if(board[0][i]!=Blank && board[1][i]!=Blank && board[2][i]!=Blank)
        {
            sum_Column=board[0][i]+board[1][i]+board[2][i];
            if(sum_Column==15) return true;
        }
    }
    if(board[0][0]!=Blank && board[1][1]!=Blank && board[2][2]!=Blank)
    {
        sum_Diagonal=board[0][0]+board[1][1]+board[2][2];
        if(sum_Diagonal==15) return true;
    }
    if(board[0][2]!=Blank && board[1][1]!=Blank && board[2][0]!=Blank)
    {
        sum_Diagonal=board[0][2]+board[1][1]+board[2][0];
        if(sum_Diagonal==15) return true;
    }
    return false;
}

bool Numerical_Board::is_draw(const Player<int>& player) const{
    return n_moves==rows*columns && !is_win(player);
}

unique_ptr<Board<int>> Numerical_Board::clone() const{
    return make_unique<Numerical_Board>(*this);
}

vector<Move<int>> Numerical_Board::get_valid_moves(int symbol) const{
    vector<Move<int>> moves;
    moves.reserve(9-n_moves);
    for(int i=0;i<rows;i++)
    {
        for(int j=0;j<columns;j++)
        {
            if(board[i][j]==Blank)
            {
                moves.emplace_back(i,j,symbol);
            }
        }
    }
    return moves;
}




