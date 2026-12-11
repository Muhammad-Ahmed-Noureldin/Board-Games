// Game 3
// Author: Abdelrahman Haithem Mostafa Said (ID: 20250378)
#include "TicTacToe5x5_Game.h"

//------------------------_5x5_Board---------------------------

_5x5_Board::_5x5_Board():Board(5,5,blank) {
    point_playerX=0;
    point_playerO=0;
}

bool _5x5_Board::update_board(const Move<char>& move)
{
    int x=move.get_x();
    int y=move.get_y();
    char symbol=move.get_symbol();

    if(!in_bounds(x,y) || board[x][y]!=blank)
    {
        return false;
    }

    board[x][y]=symbol;
    n_moves++;
    if(n_moves==24) calculate_points();
    return true;
}

void _5x5_Board::calculate_points()
{
    for(int i=0;i<5;i++)
    {
        for(int r=0;r<=2;r++)
        {
            if(board[i][r]=='X'&& board[i][r+1]=='X' && board[i][r+2]=='X') point_playerX++;
            if(board[i][r]=='O'&& board[i][r+1]=='O' && board[i][r+2]=='O') point_playerO++;
        }
        for(int c=0;c<=2;c++)
        {
            if(board[c][i]=='X' && board[c+1][i]=='X' && board[c+2][i]=='X')point_playerX++;
            if(board[c][i]=='O' && board[c+1][i]=='O' && board[c+2][i]=='O')point_playerO++;
        }
    }
    for(int i=0;i<=2;i++)
    {
        for(int j=0;j<=2-i;j++)
        {
            if(board[i+j][j]=='X' && board[i+j+1][j+1]=='X' && board[i+j+2][j+2]=='X') point_playerX++;
            if(board[i+j][j]=='O' && board[i+j+1][j+1]=='O' && board[i+j+2][j+2]=='O') point_playerO++;

            if(i!=0)if(board[j][i+j]=='X' && board[j+1][i+j+1]=='X' && board[j+2][i+j+2]=='X') point_playerX++;
            if(i!=0)if(board[j][i+j]=='O' && board[j+1][i+j+1]=='O' && board[j+2][i+j+2]=='O') point_playerO++;

            if(board[i+j][4-j]=='X' && board[i+j+1][4-(j+1)]=='X' && board[i+j+2][4-(j+2)]=='X') point_playerX++;
            if(board[i+j][4-j]=='O' && board[i+j+1][4-(j+1)]=='O' && board[i+j+2][4-(j+2)]=='O') point_playerO++;

            if(i!=0)if(board[4-(i+j)][j]=='X' && board[4-(i+j+1)][j+1]=='X' && board[4-(i+j+2)][j+2]=='X') point_playerX++;
            if(i!=0)if(board[4-(i+j)][j]=='O' && board[4-(i+j+1)][j+1]=='O' && board[4-(i+j+2)][j+2]=='O') point_playerO++;

        }
    }
}
bool _5x5_Board::is_win(const Player<char>& player) const
{
    if(n_moves==24)
    {
        if(point_playerO > point_playerX) return true;
        else return false;
    }
    else return false;
}

bool _5x5_Board::is_lose(const Player<char>& player) const
{
    if(n_moves==24)
    {
        if(point_playerO < point_playerX) return true;
        else return false;
    }
    else return false;
}

bool _5x5_Board::is_draw(const Player<char>& player) const
{
   if(n_moves==24)
    {
        if(point_playerO == point_playerX) return true;
        else return false;
    }
    else return false; 
}

unique_ptr<Board<char>> _5x5_Board::clone() const
{
    return make_unique<_5x5_Board>(*this);
}

vector<Move<char>> _5x5_Board::get_valid_moves(char symbol) const
{
    vector<Move<char>>moves;
    moves.reserve(25-n_moves);
    for(int i=0;i<rows;i++)
    {
        for(int j=0;j<columns;j++)
        {
            if(board[i][j]==blank){moves.emplace_back(i,j,symbol);}
        }
    }
    return moves;
}

//-----------------------------_5x5_ConsoleUI-------------------------------

array<std::shared_ptr<Player<char>>, 2> _5x5_ConsoleUI::setup_players()
{
    auto set_player = [this](string label,char symbol)->shared_ptr<Player<char>>
    {
        string name=prompt_player_name(label);
        cout << '\n';
        
        PlayerType type = prompt_player_type(label);
        cout << '\n';

        if(type==PlayerType::HUMAN) return make_shared<Player<char>>(name,symbol,PlayerType::HUMAN);
        else if(type==PlayerType::RANDOM) return make_shared<RandomPlayer<char>>(name,symbol);
        else return nullptr;
    };
    return{set_player("Player X",'X'),set_player("Player O",'O')};
}
    
optional<Move<char>> _5x5_ConsoleUI::get_human_move(const Player<char>& player)
{
    int x,y;
    char symbol=player.get_symbol();
    cout << player.get_name() << " Enter x(row) , y(column) 0based : ";
    while(!(cin >> x >> y) || x>=5 || x<0 || y>=5 || y<0)
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Invalid!!!\n";
        cout << "Invalid input. Please enter two numbers between 0 and 4 : ";
    }
    cout << '\n';
    return Move(x,y,symbol);
}

void _5x5_ConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const
{
    if (matrix.empty() || matrix[0].empty()) return;

    cout << '\n';
    cout << "      0      1     2      3      4\n";
    cout << "  -----------------------------------\n";
    for(int i=0;i<5;i++)
    {
        cout << i;
        for(int j=0;j<5;j++)
        {
            cout <<" |" << "  " << matrix[i][j] << "  ";
        }
        cout <<'|';
        cout << '\n';
        cout << "  -----------------------------------\n";
    }
}




