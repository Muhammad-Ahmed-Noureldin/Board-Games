// Game 5
// Author: Nabil Mohamed Bahget Mohamed (ID: 20250699)
#include "Misere_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>


misereBoard::misereBoard()
   : bgf::Board<char>( 3, 3, BLANK) {} 


 bool misereBoard::update_board(const Move<char>& move) 
 {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x,y) || board[x][y] != BLANK) return false;

    board[x][y] = symbol;
    n_moves++;
    return true; 
 }


 bool misereBoard::is_win(const Player<char>& player) const
 {
    return false;
 } 


 bool misereBoard::is_lose(const Player<char>& player) const
 {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
 }


 bool misereBoard::is_draw(const Player<char>& player) const
 {
    return n_moves == 9 && !is_lose(player);
 }


 std::vector<Move<char>> misereBoard::get_valid_moves(char symbol) const
 {
     std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
 }


 misereUI::misereUI()
 : bgf::ConsoleUI<char>(3) {}


 std::array<std::shared_ptr<Player<char>>, 2> misereUI::setup_players()
 {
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


 std::optional<Move<char>> misereUI::get_human_move(const Player<char>& player)
 {
    int x, y;
    std::cout << "\n" << player.get_name() << ", enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
 }

