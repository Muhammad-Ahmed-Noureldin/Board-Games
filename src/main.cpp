#include "Framework/BoardGame_Framework.h"
#include "Diamond_Game.h"
#include "FourInARow_Game.h"
#include "Infinity_Game.h"
#include "Memory_Game.h"
#include "Misere_Game.h"
#include "Numerical_Game.h"
#include "Pyramid_Game.h"
#include "SUS_Game.h"
#include "TicTacToe4x4_Game.h"
#include "TicTacToe5x5_Game.h"
#include "WordTicTacToe_Game.h"
#include "XO.h"


#include <iostream>
#include <limits>
#include <string>


using namespace std;
using namespace bgf;

int main() {

    cout << "Welcome to our Board Games Project !!!" << endl;
    cout << "The Available Games Are :" << endl << endl;

    cout << "1. Classic Tic Tac Toe" << endl;
    cout << "2. Memory Tic Tac Toe" <<endl ;
    cout << "3. 4x4 Tic Tac Toe"<< endl ;
    cout << "4. Numerical Tic-Tac-Toe"<< endl;
    cout << "5. Misere Tic Tac Toe" << endl ;
    cout << "6. Pyramid Tic Tac Toe" << endl;
    cout << "7. Word Tic-tac-toe" << endl;
    cout << "8. SUS Tic-tac-toe" << endl;
    cout << "9. Infinity Tic-tac-toe" << endl;
    cout << "10. Diamond Tic-tac-toe" << endl;
    cout << "11. Four In A Row " << endl;
    cout << "12. 5 x 5 Tic Tac Toe " << endl;
    cout << endl;
    cout << "Enter The Number Of The Game You Wish To Play : ";

    string Game ;
    //___________________________________________________________________________________________
    while( !(cin >> Game)||Game[0]-'0'>12 || Game[0]-'0'<1 || Game.length()>2){ // change here!!!
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Invalid Choice, Please Enter The Number Of The Game You Wish To Play : ";
    }


    if(Game == "1"){

        cout << endl << endl;
        cout << "------------------------------------------------------------------------------------" << endl << endl << endl;
        cout << "Welcome To Classic Tic Tac Toe !!!" << endl;

        auto board = make_shared<classicBoard>();

        auto ui = make_shared<classicUI>();
        auto players = ui->setup_players();

        GameEngine<char> game(board, players, ui);
        game.run();
        
    }
    if(Game == "2"){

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
    else if(Game == "3"){

        cout << endl << endl;
        cout << "------------------------------------------------------------------------------------" << endl << endl << endl;
        cout << "Welcome To 4x4 Tic Tac Toe !!!" << endl;

        auto board = make_shared<FourByFourBoard>();

        auto ui = make_shared<FourByFourUI>();
        auto players = ui->setup_players();
        
        GameEngine<char> game(board, players, ui);
        game.run();
        
    }
    else if(Game=="4")
    {
        cout << endl;
        cout << "==============Welcome To Numerical Tic-Tac-Toe !!!==============" << endl << endl;
        
        auto board = make_shared<Numerical_Board>();
        auto ui=make_shared<Numerical_ConsoleUI>();
        auto players = ui->setup_players();
        GameEngine<int>game(board, players, ui);
        game.run();


    }
    else if(Game == "5"){

        cout << endl << endl;
        cout << "------------------------------------------------------------------------------------" << endl << endl << endl;
        cout << "Welcome To Misere Tic Tac Toe !!!" << endl;

        auto board = make_shared<misereBoard>();

        auto ui = make_shared<misereUI>();
        auto players = ui->setup_players();

        GameEngine<char> game(board, players, ui);
        game.run();
    }
    else if(Game == "6"){

        cout << endl << endl;
        cout << "------------------------------------------------------------------------------------" << endl << endl << endl;
        cout << "Welcome To Pyramid Tic Tac Toe !!!" << endl;

        auto board = make_shared<pyramidBoard>();

        auto ui = make_shared<pyramidUI>();
        auto players = ui->setup_players();

        GameEngine<char> game(board, players, ui);
        game.run();

    }
    else if(Game =="7")
    {
        cout << endl << endl;
        cout << "------------------------------------------------------------------------------------" << endl << endl << endl;
        cout << "Welcome To Word Tic-tac-toe !!!" << endl<< endl;

        auto board = make_shared<Word_Board>();
        auto ui = make_shared<Word_ConsoleUI>();
        auto players = ui->setup_players();

        GameEngine<char> game(board, players, ui);
        game.run();
    }
    else if(Game =="8"){

        cout << endl << endl;
        cout << "------------------------------------------------------------------------------------" << endl << endl << endl;
        cout << "Welcome To SUS Tic-tac-toe !!!" << endl<< endl;

        auto board = make_shared<SUSBoard>();
        auto ui = make_shared<SUSConsoleUI>();
        auto players = ui->setup_players();

        GameEngine<char> game(board, players, ui);
        game.run();
    }
    else if(Game =="9"){

        cout << endl << endl;
        cout << "------------------------------------------------------------------------------------" << endl << endl << endl;
        cout << "Welcome To Infinity Tic-tac-toe !!!" << endl<< endl;

        auto board = make_shared<infinityBoard>();
        auto ui = make_shared<infinityUI>();
        auto players = ui->setup_players();

        GameEngine<char> game(board, players, ui);
        game.run();
    }
    else if(Game =="10"){

        cout << endl << endl;
        cout << "------------------------------------------------------------------------------------" << endl << endl << endl;
        cout << "Welcome To Diamond Tic-tac-toe !!!" << endl<< endl;

        auto board = make_shared<DiamondBoard>();
        auto ui = make_shared<DiamondUI>();
        auto players = ui->setup_players();

        GameEngine<char> game(board, players, ui);
        game.run();
    }
    else if(Game =="11"){

        // cout << endl << endl;
        // cout << "------------------------------------------------------------------------------------" << endl << endl << endl;
        // cout << "Welcome To Four IN A Row !!!" << endl<< endl;

        // auto board = make_shared<FourBoard>();
        // auto ui = make_shared<FourConsoleUI>();
        // auto players = ui->setup_players();

        // GameEngine<char> game(board, players, ui);
        // game.run();
    }
    else if(Game=="12")
    {
        cout << endl << endl;
        cout << "------------------------------------------------------------------------------------" << endl << endl << endl;
        cout << "Welcome To 5 x 5 Tic Tac Toe!!!" << endl<< endl;

        auto board = make_shared<_5x5_Board>();
        auto ui = make_shared<_5x5_ConsoleUI>();
        auto players = ui->setup_players();

        GameEngine<char> game(board, players, ui);
        game.run();
        
    }
}
