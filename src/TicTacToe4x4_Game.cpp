// Game 7
// Author: Muhammad Ahmed Noureldin Abdelghany (ID: 20251324)
#include "TicTacToe4x4_Game.h"

FourByFourBoard::FourByFourBoard()
    : Board<char>(4 , 4 , ' '){

        board[0][0] = 'O';
        board[0][1] = 'X';
        board[0][2] = 'O';
        board[0][3] = 'X';
        board[3][0] = 'X';
        board[3][1] = 'O';
        board[3][2] = 'X';
        board[3][3] = 'O'; 

    }


bool FourByFourBoard:: update_board(const Move<char>& move){

    int x = move.get_x();
    int y = move.get_y();
    int symbol= move.get_symbol();
    auto originX = move.get_from_x();
    auto originY = move.get_from_y();

    if(!in_bounds(x , y)){
        return false;
    }

    if(board[x][y] != blank){
        return false;
    }

    if(!originX  || !originY ){
        return false;
    }

    if(!in_bounds(*originX , *originY)){
        return false;
    }

    if(board[*originX][*originY] == blank){
        return false;
    }

    if(board[*originX][*originY] != move.get_symbol()){
        return false;
    }

    if( abs(x - *originX) + abs( y - *originY) != 1){
        return false;
    }

    board[x][y] = move.get_symbol();
    board[*originX][*originY] = blank;
    n_moves++;
    return true;
}

bool FourByFourBoard:: is_win(const Player<char>& player) const{


for(int i = 0 ; i < 4 ; i++){
    if(board[i][0] == player.get_symbol() && board[i][1] == player.get_symbol() && board[i][2] == player.get_symbol()){
        return true;
    }
}

/*
        0       1       2       3
    ---------------------------------
i   |   X   |   X   |   X   |       |
    ---------------------------------
i   |       |       |       |       |
    ---------------------------------
i   |       |       |       |       |
    ---------------------------------
i   |       |       |       |       |
    ---------------------------------
*/



for(int i = 0 ; i < 4 ; i++){
    if(board[i][1] == player.get_symbol() && board[i][2] == player.get_symbol() && board[i][3] == player.get_symbol()){
        return true;
    }
}

/*
        0       1       2       3
    ---------------------------------
i   |       |   X   |   X   |   X   |
    ---------------------------------
i   |       |       |       |       |
    ---------------------------------
i   |       |       |       |       |
    ---------------------------------
i   |       |       |       |       |
    ---------------------------------
*/



for(int i = 0 ; i < 4 ; i++){
    if(board[0][i] == player.get_symbol() && board[1][i] == player.get_symbol() && board[2][i] == player.get_symbol()){
        return true;
    }
}

/*
        i       i       i       i
    ---------------------------------
0   |   X   |       |       |       |
    ---------------------------------
1   |   X   |       |       |       |
    ---------------------------------
2   |   X   |       |       |       |
    ---------------------------------
3   |       |       |       |       |
    ---------------------------------
*/



for(int i = 0 ; i < 4 ; i++){
    if(board[1][i] == player.get_symbol() && board[2][i] == player.get_symbol() && board[3][i] == player.get_symbol()){
        return true;
    }
}

/*
        i       i       i       i
    ---------------------------------
0   |       |       |       |       |
    ---------------------------------
1   |   X   |       |       |       |
    ---------------------------------
2   |   X   |       |       |       |
    ---------------------------------
3   |   X   |       |       |       |
    ---------------------------------
*/

if(board[0][0] == player.get_symbol() && board[1][1] == player.get_symbol() && board[2][2] == player.get_symbol()){
    return true;
}

/*
        0       1       2       3
    ---------------------------------
0   |   X   |       |       |       |
    ---------------------------------
1   |       |   X   |       |       |
    ---------------------------------
2   |       |       |   X   |       |
    ---------------------------------
3   |       |       |       |       |
    ---------------------------------
*/



if(board[1][1] == player.get_symbol() && board[2][2] == player.get_symbol() && board[3][3] == player.get_symbol()){
    return true;
}

/*
        0       1       2       3
    ---------------------------------
0   |       |       |       |       |
    ---------------------------------
1   |       |   X   |       |       |
    ---------------------------------
2   |       |       |   X   |       |
    ---------------------------------
3   |       |       |       |   X   |
    ---------------------------------
*/



if(board[0][1] == player.get_symbol() && board[1][2] == player.get_symbol() && board[2][3] == player.get_symbol()){
    return true;
}

/*
        0       1       2       3
    ---------------------------------
0   |       |   X   |       |       |
    ---------------------------------
1   |       |       |   X   |       |
    ---------------------------------
2   |       |       |       |   X   |
    ---------------------------------
3   |       |       |       |       |
    ---------------------------------
*/



if(board[1][0] == player.get_symbol() && board[2][1] == player.get_symbol() && board[3][2] == player.get_symbol()){
    return true;
}

/*
        0       1       2       3
    ---------------------------------
0   |       |       |       |       |
    ---------------------------------
1   |   X   |       |       |       |
    ---------------------------------
2   |       |   X   |       |       |
    ---------------------------------
3   |       |       |   X   |       |
    ---------------------------------
*/



if(board[0][3] == player.get_symbol() && board[1][2] == player.get_symbol() && board[2][1] == player.get_symbol()){
    return true;
}

/*
        0       1       2       3
    ---------------------------------
0   |       |       |       |   X   |
    ---------------------------------
1   |       |       |   X   |       |
    ---------------------------------
2   |       |   X   |       |       |
    ---------------------------------
3   |       |       |       |       |
    ---------------------------------
*/



if(board[1][2] == player.get_symbol() && board[2][1] == player.get_symbol() && board[3][0] == player.get_symbol()){
    return true;
}

/*
        0       1       2       3
    ---------------------------------
0   |       |       |       |       |
    ---------------------------------
1   |       |       |   X   |       |
    ---------------------------------
2   |       |   X   |       |       |
    ---------------------------------
3   |   X   |       |       |       |
    ---------------------------------
*/



if(board[0][2] == player.get_symbol() && board[1][1] == player.get_symbol() && board[2][0] == player.get_symbol()){
    return true;
}

/*
        0       1       2       3
    ---------------------------------
0   |       |       |   X   |       |
    ---------------------------------
1   |       |   X   |       |       |
    ---------------------------------
2   |   X   |       |       |       |
    ---------------------------------
3   |       |       |       |       |
    ---------------------------------
*/



if(board[1][3] == player.get_symbol() && board[2][2] == player.get_symbol() && board[3][1] == player.get_symbol()){
    return true;
}

/*
        0       1       2       3
    ---------------------------------
0   |       |       |       |       |
    ---------------------------------
1   |       |       |       |   X   |
    ---------------------------------
2   |       |       |   X   |       |
    ---------------------------------
3   |       |   X   |       |       |
    ---------------------------------
*/

return false;
}

bool FourByFourBoard :: is_draw(const Player<char>& player) const{

    
    char nextSymbol = ' ';

    if(player.get_symbol()=='X'){
        nextSymbol = 'O';
    }
    else{
        nextSymbol = 'X';
    }
    return get_valid_moves(nextSymbol).empty(); // if the next player has no legal moves then it is a draw
}

vector<Move<char>> FourByFourBoard:: get_valid_moves(char symbol) const{


    vector <Move<char>> validMoves;


    for(int x = 0 ; x < 4 ; x++){
        for(int y = 0; y < 4 ; y++){
            if(board[x][y] == symbol ){
                int upX , downX , rightY , leftY ;

                upX = x+1 ;
                downX = x-1;
                rightY = y + 1;
                leftY = y - 1;

                if(in_bounds(upX , y) && board[upX][y] == blank){
                    validMoves.emplace_back(upX , y , symbol , x , y);
                }
                if(in_bounds(downX , y) && board[downX][y] == blank){
                    validMoves.emplace_back(downX , y , symbol , x , y);
                }
                if(in_bounds(x , rightY) && board[x][rightY] == blank){
                    validMoves.emplace_back(x , rightY , symbol , x , y);
                }
                if(in_bounds(x , leftY) && board[x][leftY] == blank){
                    validMoves.emplace_back(x , leftY , symbol , x , y);
                }
            }
        }
    }

    return validMoves;

}

FourByFourUI:: FourByFourUI()
    : ConsoleUI<char>(4){}


array<shared_ptr<Player<char>>, 2>  FourByFourUI::setup_players(){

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

optional<Move<char>>  FourByFourUI::get_human_move(const Player<char>& player){

    int originX, originY;
    cout << player.get_name() << "'s turn. Enter row and column (0-based index) (row , column) Of The Symbol You Want To Move : ";
    cin >> originX >> originY;

    cout << endl;
    cout << "Enter The Cell You Want To Move Your Symbol To (0-based index) (row , column): ";
    int x , y ;
    cin >> x >> y ;
    return Move<char>(x, y, player.get_symbol(),originX, originY);

}