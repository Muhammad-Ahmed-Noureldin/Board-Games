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
memoryUI::memoryUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2>  memoryUI::setup_players(){
    string name1, name2;
    cout << "Enter name for Player X: ";
    getline(cin, name1);
    cout << "Enter name for Player O: ";
    getline(cin, name2);

    name1 += " (X)";
    name2 += " (O)";

    shared_ptr<Player<char>> player1 = make_shared<Player<char>>(name1, 'X', PlayerType::HUMAN);
    shared_ptr<Player<char>> player2 = make_shared<Player<char>>(name2, 'O', PlayerType::HUMAN);

    return {player1, player2};
}

optional<Move<char>>  memoryUI::get_human_move(const Player<char>& player){

    int x, y;
    cout << player.get_name() << "'s turn. Enter row and column (0-based index) (row , column): ";
    cin >> x >> y;
    return Move<char>(x, y, player.get_symbol());

}
