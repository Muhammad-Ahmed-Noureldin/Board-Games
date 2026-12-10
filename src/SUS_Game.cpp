// Game 1
// Author: Eslam Ahmed Abdelaziz Ahmed (ID: 20250083)
#pragma once
#include "Framework/BoardGame_Framework.h"
using namespace std;
using namespace bgf;



SUSBoard::SUSBoard() :Board<char>(3, 3, BLANK) {} 

bool SUSBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (sym != 'S' && sym != 'U') {
        return false;
    }

    int player_idx = n_moves % 2;
    int before = count_all_sus();

    board[x][y] = sym;
    ++n_moves;

    int after = count_all_sus();
    int gained = after - before;

    scores[player_idx] += gained;
    gained_history.push_back(gained);

    return true;
}

int SUSBoard::count_all_sus()
{
    int count=0;
for(int r=0;r<3;r++){
 if(board[r][0] == 'S' && board[r][1] == 'U' && board[r][2] == 'S')
     count++;
    }
    for(int r=0;r<3;r++){
 if(board[0][r] == 'S' && board[1][r] == 'U' && board[2][r] == 'S')
     count++;
    }
if(board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S' )
    count++;
if(board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S' )
    count++;

    return count;
}
bool SUSBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || n_moves == 0 || gained_history.empty()) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;

    int player_idx = n_moves % 2;
    int gained = gained_history.back();
    gained_history.pop_back();
    scores[player_idx] -= gained;

    return true;
}

bool SUSBoard::is_draw(const Player<char>& player) const
{
 
 return scores[0]==scores[1]&&(n_moves==rows*columns);

}
bool SUSBoard::is_win(const Player<char>& player) const {

    if (n_moves != rows * columns)
        return false;

    int player_idx = (player.get_symbol() == 'S') ? 0 : 1;

    return scores[player_idx] > scores[1 - player_idx];
}

vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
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
unique_ptr<Board<char>> SUSBoard::clone() const {
    return make_unique<SUSBoard>(*this);
}
bool SUSBoard::is_lose(const Player<char>& player) const {

    if (n_moves != rows * columns)
        return false;

    int player_idx = (player.get_symbol() == 'S') ? 0 : 1;

    return scores[player_idx] < scores[1 - player_idx];
}

SUSConsoleUI::SUSConsoleUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> SUSConsoleUI::setup_players() {
  auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);
      

        switch (type) {
            
        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<char>>(name, symbol);
            
       // case PlayerType::AI:
           // return make_shared<RandomPlayer>(name, symbol);
            
            case PlayerType::HUMAN:
        default:
     return make_shared<Player<char>>(name, symbol,PlayerType::HUMAN);
       }
    };

    return {
        create_player("Player 1", 'S'),
        create_player("Player 2", 'U')
    };
}

optional<Move<char>> SUSConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return Move<char>(x, y, player.get_symbol());
}
