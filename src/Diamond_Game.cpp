// Game 6
// Author: Nabil Mohamed Bahget Mohamed (ID: 20250699)
#include "Diamond_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

DiamondBoard::DiamondBoard()
   : bgf::Board<char>(7,7,' ') {}

bool DiamondBoard::update_board(const Move<char>& move) 
{
   int x = move.get_x();
   int y = move.get_y();
   char symbol = move.get_symbol();

   if ((x==0&&y==0)||(x==0&&y==1)||(x==0&&y==2)||(x==0&&y==4)||(x==0&&y==5)||(x==0&&y==6)) return false;
   if ((x==1&&y==0)||(x==1&&y==1)||(x==1&&y==5)||(x==1&&y==6)) return false;
   if ((x==2&&y==0)||(x==2&&y==6)) return false;
   if ((x==4&&y==0)||(x==4&&y==6)) return false;
   if ((x==5&&y==0)||(x==5&&y==1)||(x==5&&y==5)||(x==5&&y==6)) return false;
   if ((x==6&&y==0)||(x==6&&y==1)||(x==6&&y==2)||(x==6&&y==4)||(x==6&&y==5)||(x==6&&y==6)) return false;

   if (board[x][y] != ' ') return false;

   board[x][y] = symbol;
   n_moves++;
   return true; 
}   

bool DiamondBoard::is_win(const Player<char>& player) const 
{
   if (n_moves <= 25)
 {
   char s = player.get_symbol();

   auto checkvertical3 = [this,s]() -> bool {
   int numberofchecksinline = 1; 
   for (int i = 0; i < 5; i++) { 
      int now = std::abs(i-2);
     for (int j = 0; j < numberofchecksinline;j++) 
     {
      int nexti = now+1,nextii = now+2;
      if (board[now][i+1]==s&&board[nexti][i+1]==s&&board[nextii][i+1]==s) return true;
      
      now = now + 1; 
     }
     if (i < 2) 
     {
      numberofchecksinline += 2;
     }
     if (i >= 2 && i!=4)
     {
      numberofchecksinline -= 2;
     }
   }
      return false;
   };

   auto checkvertical4 = [this,s]() -> bool {
   int numberofchecksinline = 2; 
   for (int i = 0; i < 3; i++) { 
      int now = std::abs(i-1);
     for (int j = 0; j < numberofchecksinline;j++) 
     {
      int nexti = now+1,nextii = now+2,nextiii = now+3;
      if (board[now][i+2]==s&&board[nexti][i+2]==s&&board[nextii][i+2]==s&&board[nextiii][i+2]==s) return true;
      
      now = now + 1; 
     }
     if (i < 1) 
     {
      numberofchecksinline += 2;
     }
     if (i >= 1 && i!=2)
     {
      numberofchecksinline -= 2;
     }
   }
      return false;
   };

   auto checkhorizontal3 = [this,s]() -> bool {
   int numberofchecksinline = 1; 
   for (int i = 0; i < 5; i++) { 
      int now = std::abs(i-2);
     for (int j = 0; j < numberofchecksinline;j++) 
     {
      int nexti = now+1,nextii = now+2;
      if (board[i+1][now]==s&&board[i+1][nexti]==s&&board[i+1][nextii]==s) return true;
      
      now = now + 1; 
     }
     if (i < 2) 
     {
      numberofchecksinline += 2;
     }
     if (i >= 2 && i!=4)
     {
      numberofchecksinline -= 2;
     }
   }
      return false;
   };

   auto checkhorizontal4 = [this,s]() -> bool {
   int numberofchecksinline = 2; 
   for (int i = 0; i < 3; i++) { 
      int now = std::abs(i-1);
     for (int j = 0; j < numberofchecksinline;j++) 
     {
      int nexti = now+1,nextii = now+2,nextiii = now+3;
      if (board[i+2][now]==s&&board[i+2][nexti]==s&&board[i+2][nextii]==s&&board[i+2][nextiii]==s) return true;
      
      now = now + 1; 
     }
     if (i < 1) 
     {
      numberofchecksinline += 2;
     }
     if (i >= 1 && i!=2)
     {
      numberofchecksinline -= 2;
     }
   }
      return false;
   };

    auto checkdiagonal3 = [this,s]() -> bool { 
   int numberofchecksinline = 2,nowi = 0, nowj = 3; 
   for (int i = 0; i < 7; i++) { 
    if (i % 2 == 0 && i != 0)
    {
        nowj -= 1;
    }
    if (i % 2 == 1)
    {
        nowi += 1;
    }
    int clonei = nowi, clonej = nowj;
     for (int j = 0; j < numberofchecksinline;j++) 
     {
      int nexti = nowi+1,nextii = nowi+2, nextj = nowj +1, nextjj = nowj +2;
      if (board[nowi][nowj]==s&&board[nexti][nextj]==s&&board[nextii][nextjj]==s) return true;
      
      nowi = nowi + 1; 
      nowj = nowj + 1;
     }
    nowi = clonei , nowj = clonej;
     if (numberofchecksinline == 2) 
     {
      numberofchecksinline = 1;
     }
     else if (numberofchecksinline == 1)
     {
      numberofchecksinline = 2;
     }
   }
      return false;
   };

    auto checkdiagonal4 = [this,s]() -> bool { // std::abs(i - 3) + j
   int nowi = -1, nowj = 4; 
   for (int i = 0; i < 4; i++) { 
        nowj -= 1;
        nowi += 1;

    int nexti = nowi+1,nextii = nowi+2, nextj = nowj +1, nextjj = nowj +2, nextiii = nowi+3, nextjjj = nowj+3;
    if (board[nowi][nowj]==s&&board[nexti][nextj]==s&&board[nextii][nextjj]==s&&board[nextiii][nextjjj]==s) return true;

   }
      return false;
   };

      auto checkdiagonal3otherside = [this,s]() -> bool { // std::abs(i - 3) + j
   int numberofchecksinline = 2,nowi = 0, nowj = 3; 
   for (int i = 0; i < 7; i++) { 
    if (i % 2 == 0 && i != 0)
    {
        nowj += 1;
    }
    if (i % 2 == 1)
    {
        nowi += 1;
    }
    int clonei = nowi, clonej = nowj;
     for (int j = 0; j < numberofchecksinline;j++) 
     {
      int nexti = nowi+1,nextii = nowi+2, nextj = nowj -1, nextjj = nowj -2;
      if (board[nowi][nowj]==s&&board[nexti][nextj]==s&&board[nextii][nextjj]==s) return true;
      
      nowi = nowi + 1; 
      nowj = nowj - 1;
     }
    nowi = clonei , nowj = clonej;
     if (numberofchecksinline == 2) 
     {
      numberofchecksinline = 1;
     }
     else if (numberofchecksinline == 1)
     {
      numberofchecksinline = 2;
     }
   }
      return false;
   };

    auto checkdiagonal4otherside = [this,s]() -> bool { // std::abs(i - 3) + j
   int nowi = -1, nowj = 2; 
   for (int i = 0; i < 4; i++) { 
        nowj += 1;
        nowi += 1;

    int nexti = nowi+1,nextii = nowi+2, nextj = nowj -1, nextjj = nowj -2, nextiii = nowi+3, nextjjj = nowj-3;
    if (board[nowi][nowj]==s&&board[nexti][nextj]==s&&board[nextii][nextjj]==s&&board[nextiii][nextjjj]==s) return true;

   }
      return false;
   };
   
   if ((checkvertical4()&&checkdiagonal3()) || (checkvertical4()&&checkhorizontal3()) || (checkhorizontal4()&&checkdiagonal3()) || (checkhorizontal4()&&checkvertical3()) || 
       (checkdiagonal4()&&checkhorizontal3()) || (checkdiagonal4()&&checkvertical3()) || (checkdiagonal4otherside()&&checkdiagonal3()) || (checkdiagonal4otherside()&&checkhorizontal3()) ||
       (checkdiagonal4otherside()&&checkvertical3()) || (checkdiagonal3otherside()&&checkdiagonal4()) || (checkdiagonal3otherside()&&checkhorizontal4()) || 
       (checkdiagonal3otherside()&&checkvertical4())) return true;
   else return false;  
 }  
}

bool DiamondBoard::is_draw(const Player<char>& player) const 
{
   return n_moves == 25 && !is_win(player);
}

std::vector<Move<char>> DiamondBoard::get_valid_moves(char symbol) const 
{
   int jIndex = 1;
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < jIndex; ++j) {
            if (board[i][std::abs(i - 3) + j] == ' ') {
                moves.emplace_back(i, std::abs(i - 3) + j, symbol);
            }
        }
        if (i < 3) jIndex += 2;
        if (i >= 3)  jIndex -= 2;
    }
    return moves;
}

std::vector<std::vector<char>> DiamondBoard::get_display_matrix() const
{
   return {       
                             {' ',' ',' ',board[0][3],' ',' ',' '},
                     {' ',' ',board[1][2],board[1][3],board[1][4],' ',' '},
            {' ',board[2][1],board[2][2],board[2][3],board[2][4],board[2][5],' '}, 
    {board[3][0],board[3][1],board[3][2],board[3][3],board[3][4],board[3][5],board[3][6]},
            {' ',board[4][1],board[4][2],board[4][3],board[4][4],board[4][5],' '},
                     {' ',' ',board[5][2],board[5][3],board[5][4],' ',' '},
                             {' ',' ',' ',board[6][3],' ',' ',' '},
   };
}

DiamondUI::DiamondUI()
  : bgf::ConsoleUI<char>(7) {}

std::array<std::shared_ptr<Player<char>>, 2> DiamondUI::setup_players()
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

        

        name1 += " (X)";
        name2 += " (O)";


        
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

std::optional<Move<char>> DiamondUI::get_human_move(const Player<char>& player)
{
   int x, y;
    std::cout << "\n" << player.get_name() << ", enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6 ) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

void DiamondUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
            if (matrix.empty() || matrix[0].empty()) return;

           
            int spacein = 14, spaceout = 9,underscore = 12, AddTwo = 1;
            std::cout << "\n    ";
            for (int j = 0; j < 7; ++j) 
                std::cout << std::setw(3+1) << j;
            std::cout << "\n      " << std::setw(12)  << "-" << std::string(4, '-') << "\n";

            for (int i = 0; i < 7; ++i) {
                std::cout << std::setw(2) << i << "  " << std::setw(spacein) << " |";
                 for (int j = 0; j < AddTwo; ++j)
                     std::cout << std::setw(2) << matrix[i][std::abs(i - 3) + j] << " |";
                  std::cout << "\n     " << std::setw(spaceout) << "-" << std::string(underscore, '-') << "\n";
                  if (i < 3) {
                      spacein -= 4;
                      AddTwo += 2;
                  }
                  if (i >= 3) {
                      spacein += 4;
                      AddTwo -= 2;
                  }
                  if (i < 2) {
                      underscore += 8;
                      spaceout -= 4;
                  }
                  if (i > 2) {
                  underscore -= 8;
                  spaceout += 4;
                  }
            }
            std::cout << std::endl;
        }