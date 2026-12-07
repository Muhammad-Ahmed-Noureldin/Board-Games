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

//-------------------------Numerical ConsoleUI---------------------------------
array<std::shared_ptr<Player<int>>, 2>  Numerical_ConsoleUI::setup_players()
{
    auto create_Player=[this](const string& label ,int symbol)-> shared_ptr<Player<int>> 
    {
        string name= this->prompt_player_name(label);// wait
        int choice=1;
        std::cout << "Choose " << label << " type:\n"
            << "1. Human\n"
            << "2. Random Computer\n";
        while(!(cin >> choice) || choice>2 || choice<1)
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid!!!\n";
            cout << "Enter 1 or 2 : ";
        }
        switch(choice)
        {
            case 1:
            return make_shared<Player<int>>(name,symbol,PlayerType::HUMAN);
            case 2:
            return make_shared<RandomPlayer<int>>(name,symbol);
            default:
            return make_shared<Player<int>>(name,symbol,PlayerType::HUMAN);
        }
    };
    return {create_Player("Player 1",1),create_Player("Player 2",2)};
}

optional<Move<int>>Numerical_ConsoleUI::get_human_move(const Player<int>& player)
{
    int x,y; 
    cout << player.get_name() << " Enter x,y (0,2) : ";
    int value;
    while(!(cin >> x >> y) || x>2 || x<0 || y>2 || y<0)
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
    cout<< '\n';
    switch (player.get_symbol())
    {
    case 1:
        cout << "Enter a odd number form 1 and 9 : ";
        while(!(cin >> value) || value%2==0 || value>9 || value<1)
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid!!!\n";
            cout << "Enter a odd number form 1 and 9 : ";
            cout << '\n';
        }
        break;
    case 2:
        cout << "Enter a even number form 2 and 8 : ";
        while(!(cin >> value) || value%2!=0 || value>8 || value<2)
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid!!!\n";
            cout << "Enter a even number form 2 and 8 : ";
            cout << '\n';
        }
        break;
    }
    return Move<int>(x,y,value);
}



