// Game 13
// Authors: Nabil Mohamed Bahget Mohamed (ID: 20250699), Muhammad Ahmed Noureldin Abdelghany (ID: 20251324)
#include "Memory_Game.h"

memoryBoard::memoryBoard()
    : Board<char>(3, 3, ' ') {}



 bool memoryBoard::update_board(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();


    if (!in_bounds(x, y)) {
        return false;
    }

    if (board[x][y] != blank) {
        return false;
    }

    board[x][y] = symbol;
    n_moves++;
    return true;
}

bool memoryBoard::is_win(const Player<char>& player) const {
  
    if (n_moves <= rows * columns) {

        for(int i = 0 ; i < rows; i++) {
            if(board[i][0] == player.get_symbol() && board[i][1] == player.get_symbol() && board[i][2] == player.get_symbol()) {
                return true;
            }
            if(board[0][i] == player.get_symbol() && board[1][i] == player.get_symbol() && board[2][i] == player.get_symbol()) {
                return true;
            }
        }

        if(board[0][0] == player.get_symbol() && board[1][1] == player.get_symbol() && board[2][2] == player.get_symbol()) {
                return true;
            }
        if(board[0][2] == player.get_symbol() && board[1][1] == player.get_symbol() && board[2][0] == player.get_symbol()) {
                return true;
            }
        
    }

    return false;

}



bool memoryBoard::is_draw(const Player<char>& player) const {
    if( n_moves >= rows * columns && !is_win(player)) {
        return true;
    }
    return false;
}

vector<vector<char>> memoryBoard::get_display_matrix() const {
    vector<vector<char>> display_matrix = board;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (display_matrix[i][j] != blank) {
                display_matrix[i][j] = '#';
            }
        }
    }

    return display_matrix;
}

vector<Move<char>> memoryBoard:: get_valid_moves(char symbol) const{


    vector <Move<char>> validMoves;
    validMoves.reserve(9 - n_moves);

    for(int i = 0 ; i < rows ; i++){
        for(int j = 0 ; j < columns ; j++){
            if(board[i][j] == ' '){
                validMoves.emplace_back(i, j, symbol);
            }
        }
    }

    return validMoves;

}
memoryUI::memoryUI() : ConsoleUI<char>(3) {}


array<shared_ptr<Player<char>>, 2>  memoryUI::setup_players(){

  cout << endl;
    cout << "1. Human VS Human" << endl;
    cout << "2. Human VS Random Computer" << endl;
    cout << "3. Random Computer VS Human" << endl;
    cout << "4. Random Computer VS Random Computer"<< endl;
    cout << endl;
    cout << "Enter your choice (1 to 4): ";


    string choice;
    cin >> choice;


    while (  choice != "1" && choice != "2" && choice != "3" && choice != "4") {
         cout << "Invalid choice. Please enter a number from 1 to 4: ";
       
        cin >> choice;

       
       
    }


    if (choice == "1"){

        string name1, name2;
        cout << endl ;
        cout << "Enter name for Player X: " ;
        getline(cin >> ws, name1);

        cout << "Enter name for Player O: ";
        getline(cin >> ws, name2);

        // Nabil -> name1
        // Muhammad -> name2

        name1 += " (X)";
        name2 += " (O)";

        // Nabil -> Nabil (X)
        // Muhammad -> Muhammad (O)

        
        shared_ptr<Player<char>> player1 = make_shared<Player<char>>(name1, 'X', PlayerType::HUMAN);
        shared_ptr<Player<char>> player2 = make_shared<Player<char>>(name2, 'O', PlayerType::HUMAN);

        return {player1, player2};

    }
    else if (choice == "2"){

        string name ;
        cout << endl;
        cout << "Enter name for Player X: ";
        getline(cin >> ws, name);

        name += " (X)";

        shared_ptr<Player<char>> player1 = make_shared<Player<char>>(name, 'X', PlayerType::HUMAN);
        shared_ptr<RandomPlayer<char>> player2 = make_shared<RandomPlayer<char>>("Random Computer", 'O');

        return {player1, player2};
    }
    else if (choice == "3"){

        string name ;
        cout << endl;
        cout << "Enter name for Player O: ";
        getline(cin >> ws, name);

        name += " (O)";

        shared_ptr<Player<char>> player2 = make_shared<Player<char>>(name, 'O', PlayerType::HUMAN);
        shared_ptr<RandomPlayer<char>> player1 = make_shared<RandomPlayer<char>>("Random Computer", 'X');

        return {player1, player2};
    }
        else if (choice == "4"){



        shared_ptr<RandomPlayer<char>> player1 = make_shared<RandomPlayer<char>>("Random Computer (X)", 'X');
        shared_ptr<RandomPlayer<char>> player2 = make_shared<RandomPlayer<char>>("Random Computer (O)", 'O');

        return {player1, player2};
    }



}

optional<Move<char>>  memoryUI::get_human_move(const Player<char>& player){

    int x, y;
    cout << player.get_name() << "'s turn. Enter row and column (0-based index) (row , column): ";
    cin >> x >> y;
    return Move<char>(x, y, player.get_symbol());

}
