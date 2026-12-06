#include "Framework/BoardGame_Framework.h"
#include "Diamond_Game.h"
#include "FourInARow_Game.h"
#include "Infinity_Game.h"
#include "Memory_Game.h"
#include "Misere_Game.h"
#include "Numerical_Game.h"
#include "Obstacles_Game.h"
#include "Pyramid_Game.h"
#include "SUS_Game.h"
#include "TicTacToe4x4_Game.h"
#include "TicTacToe5x5_Game.h"
#include "Ultimate_Game.h"
#include "WordTicTacToe_Game.h"

#include <array>
#include <iostream>
#include <limits>
#include <string>

using namespace std;
using namespace bgf;

int main() {

    cout << "Welcome to our Board Games Project !!!" << endl;
    cout << "The Available Games Are :" << endl << endl;

    cout << "1. Memory Tic Tac Toe" <<endl ;
    cout << "2. 4x4 Tic Tac Toe"<< endl << endl ;

    cout << "Enter The Number Of The Game You Wish To Play : ";

    string Game ;
    cin >> Game ;

    /////////////////////////////////////////////////////////////////////////
    // to add more games to the menu please add --> " && Game != X " <-- to this while loop
    while(Game != "1" && Game != "2" ){
        cout << "Invalid Choice, Please Enter The Number Of The Game You Wish To Play : ";
        cin >> Game;
    }

    if(Game == "1"){

        cout << endl << endl;
        cout << "------------------------------------------------------------------------------------" << endl << endl << endl;
        cout << "Welcome To Memory Tic Tac Toe !!!" << endl;

        auto board = make_shared<memoryBoard>();

        auto ui = make_shared<memoryUI>();
        auto players = ui->setup_players();

        GameEngine<char> game(board, players, ui);
        game.run();
        ui->display_board_matrix(board->get_board_matrix());
    }
    else if(Game == "2"){

        cout << endl << endl;
        cout << "------------------------------------------------------------------------------------" << endl << endl << endl;
        cout << "Welcome To 4x4 Tic Tac Toe !!!" << endl;

        auto board = make_shared<FourByFourBoard>();

        auto ui = make_shared<FourByFourUI>();
        auto players = ui->setup_players();

        GameEngine<char> game(board, players, ui);
        game.run();
        
    }
}
