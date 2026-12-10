// Game 8
// Author: Muhammad Ahmed Noureldin Abdelghany (ID: 20251324)
#include "Pyramid_Game.h"

pyramidBoard :: pyramidBoard()
: Board<char>(3 , 5 , ' '){


}

bool pyramidBoard::update_board(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(( x == 0 && y == 0 ) or (x == 0 &&y == 1) or (x == 0 &&y == 3) or (x == 0 && y == 4) ){
        return false;
    }

    if(( x == 1 && y == 0 ) or ( x == 1 && y == 4 )){
        return false;
    }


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

bool pyramidBoard::is_win(const Player<char>& player) const {
  
    if (board[2][0] == player.get_symbol() && board[2][1] == player.get_symbol() && board[2][2] == player.get_symbol())
        return true;

    if (board[2][1] == player.get_symbol() && board[2][2] == player.get_symbol() && board[2][3] == player.get_symbol())
        return true;

    if (board[2][2] == player.get_symbol() && board[2][3] == player.get_symbol() && board[2][4] == player.get_symbol())
        return true;


    if (board[1][1] == player.get_symbol() && board[1][2] == player.get_symbol() && board[1][3] == player.get_symbol())
        return true;




    if (board[0][2] == player.get_symbol() && board[1][2] == player.get_symbol() && board[2][2] == player.get_symbol())
        return true;

  


    if (board[0][2] == player.get_symbol() && board[1][1] == player.get_symbol() && board[2][0] == player.get_symbol())
        return true;

    if (board[0][2] == player.get_symbol() && board[1][3] == player.get_symbol() && board[2][4] == player.get_symbol())
        return true;

    return false;

}



bool pyramidBoard::is_draw(const Player<char>& player) const {
    if( n_moves >= 9 && !is_win(player)) {
        return true;
    }
    return false;
}


vector<Move<char>> pyramidBoard:: get_valid_moves(char symbol) const{


    vector <Move<char>> validMoves;
    validMoves.reserve(9 - n_moves);

    for(int i = 0 ; i < rows ; i++){
        for(int j = 0 ; j < columns ; j++){
            if(!(( i == 0 && j == 0 ) or (i == 0 && j == 1) or (i == 0 && j == 3) or (i == 0 && j == 4) or ( i == 1 && j == 0 ) or ( i == 1 && j == 4 ))){
                if(board[i][j] == ' '){
                    validMoves.emplace_back(i, j, symbol);
                }
            }
        }
    }

    return validMoves;

}
pyramidUI::pyramidUI() : ConsoleUI<char>(3) {}


array<shared_ptr<Player<char>>, 2>  pyramidUI::setup_players(){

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

vector<vector<char>> pyramidBoard::get_display_matrix() const {


     return {
                        {' ', ' ', board[0][2], ' ', ' '},  
                {' ', board[1][1], board[1][2], board[1][3], ' '},
        {board[2][0], board[2][1], board[2][2],board[2][3], board[2][4]}
    };

}

optional<Move<char>>  pyramidUI::get_human_move(const Player<char>& player){

    int x, y;
    cout << player.get_name() << "'s turn. Enter row and column (0-based index) (row , column): ";
    cin >> x >> y;
    return Move<char>(x, y, player.get_symbol());

}

void pyramidUI :: display_board_matrix(const vector<vector<char>>& matrix) const{
   cout << "      0   1   2   3   4" << endl;
cout << "            -----" << endl;
cout << " 0          | " << matrix[0][2] << " |"  << endl;
cout << "        -------------" << endl;
cout << " 1      | " << matrix[1][1] << " | " << matrix[1][2] << " | " << matrix[1][3] << " |" << endl;
cout << "    ---------------------" << endl;
cout << " 2  | " << matrix[2][0] << " | " << matrix[2][1] << " | " << matrix[2][2] << " | " << matrix[2][3] << " | " << matrix[2][4] << " |" << endl;
cout << "    ---------------------" << endl;
}