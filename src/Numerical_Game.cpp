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
    if(!in_bounds(x,y) || board[x][y]!=Blank || !freq.insert(sympol).second){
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
    cout << endl;
    cout << "1. Human VS Human" << endl;
    cout << "2. Human VS Random Computer" << endl;
    cout << "3. Random Computer VS Human" << endl;
    cout << "4. Random Computer VS Random Computer" << endl;
    cout << endl;
    cout << "Enter your choice (1 to 4): ";

    string choice;
    cin >> choice;
    while (choice != "1" && choice != "2" && choice != "3" && choice != "4") {
        cout << "Invalid choice. Please enter a number from 1 to 4: ";
        cin >> choice;
    }

    if (choice == "1") {
        string name1, name2;
        cout << "Enter name for Player 1 (odd numbers): ";
        getline(cin >> ws, name1);
        cout << "Enter name for Player 2 (even numbers): ";
        getline(cin >> ws, name2);
        shared_ptr<Player<int>> player1 = make_shared<Player<int>>(name1, 1, PlayerType::HUMAN);
        shared_ptr<Player<int>> player2 = make_shared<Player<int>>(name2, 2, PlayerType::HUMAN);
        return {player1, player2};
    }
    else if (choice == "2") {
        string name;
        cout << "Enter name for Player 1 (odd numbers): ";
        getline(cin >> ws, name);
        shared_ptr<Player<int>> player1 = make_shared<Player<int>>(name, 1, PlayerType::HUMAN);
        shared_ptr<Numerical_RandomPlayer> player2 = make_shared<Numerical_RandomPlayer>("Random Computer", 2);
        return {player1, player2};
    }
    else if (choice == "3") {
        string name;
        cout << "Enter name for Player 2 (even numbers): ";
        getline(cin >> ws, name);
        shared_ptr<Numerical_RandomPlayer> player1 = make_shared<Numerical_RandomPlayer>("Random Computer", 1);
        shared_ptr<Player<int>> player2 = make_shared<Player<int>>(name, 2, PlayerType::HUMAN);
        return {player1, player2};
    }

    shared_ptr<Numerical_RandomPlayer> player1 = make_shared<Numerical_RandomPlayer>("Random Computer (Player 1)", 1);
    shared_ptr<Numerical_RandomPlayer> player2 = make_shared<Numerical_RandomPlayer>("Random Computer (Player 2)", 2);
    return {player1, player2};
}

optional<Move<int>>Numerical_ConsoleUI::get_human_move(const Player<int>& player)
{
    int x,y; 
     cout << player.get_name() << "'s turn. Enter row and column (0-based index) (row , column): ";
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
        cout << "Enter an odd number from 1 and 9 : ";
        while(!(cin >> value) || value%2==0 || value>9 || value<1)
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid!!!\n";
            cout << "Enter a odd number from 1 and 9 : ";
        }
        break;
    case 2:
        cout << "Enter a even number from 2 and 8 : ";
        while(!(cin >> value) || value%2!=0 || value>8 || value<2)
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid!!!\n";
            cout << "Enter a even number from 2 and 8 : ";
            cout << '\n';
        }
        break;
    }
    return Move<int>(x,y,value);
}

//-------------------------Numerical RandomPlayer-------------------------
Numerical_RandomPlayer::Numerical_RandomPlayer(string n, int symbol)
: RandomPlayer<int>(n, symbol) {}

optional<Move<int>> Numerical_RandomPlayer::choose_move()
{
            const Board<int>* board = this->get_board_ptr();
        if (!board) return nullopt;

    if(symbol==1)
    {
        vector<pair<int, int>> empty_cells;
        for (int i = 0; i < board->get_rows(); ++i) {
            for (int j = 0; j < board->get_columns(); ++j) {
                if (board->get_cell(i, j) == 0) {
                    empty_cells.emplace_back(i, j);
                }
            }
        }

        if (empty_cells.empty() || Odd.empty()) {
            return nullopt;
        }

    
        uniform_int_distribution<size_t> odd_dist(0, Odd.size() - 1);
        size_t odd_idx = odd_dist(random);
        int chosen_num = Odd[odd_idx];

    
        is_used.push_back(chosen_num);
        Odd.erase(Odd.begin() + odd_idx);
  
        uniform_int_distribution<size_t> cell_dist(0, empty_cells.size() - 1);
        auto [x, y] = empty_cells[cell_dist(random)];

        return Move<int>(x, y, chosen_num);
    }
 
    else if(symbol==2)
    {
    vector<pair<int, int>> empty_cells;
        for (int i = 0; i < board->get_rows(); ++i) {
            for (int j = 0; j < board->get_columns(); ++j) {
                if (board->get_cell(i, j) == 0) {
                    empty_cells.emplace_back(i, j);
                }
            }
        }

        if (empty_cells.empty() || Even.empty()) {
            return nullopt;
        }

    
        uniform_int_distribution<size_t> even_dist(0, Even.size() - 1);
        size_t even_idx = even_dist(random);
        int chosen_num = Even[even_idx];

    
        is_used.push_back(chosen_num);
        Even.erase(Even.begin() + even_idx);
  
        uniform_int_distribution<size_t> cell_dist(0, empty_cells.size() - 1);
        auto [x, y] = empty_cells[cell_dist(random)];

        return Move<int>(x, y, chosen_num);
    }
}



