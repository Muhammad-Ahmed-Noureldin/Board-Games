// Game 1
// Author: Eslam Ahmed Abdelaziz Ahmed (ID: 20250083)
#include "SUS_Game.h"
 
SUSBoard::SUSBoard() : Board<char>(3, 3, BLANK) {}
 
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
 
int SUSBoard::count_all_sus() const
{
    int count = 0;
    for (int r = 0; r < 3; r++) {
        if (board[r][0] == 'S' && board[r][1] == 'U' && board[r][2] == 'S')
            count++;
    }
    for (int c = 0; c < 3; c++) {
        if (board[0][c] == 'S' && board[1][c] == 'U' && board[2][c] == 'S')
            count++;
    }
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
        count++;
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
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
    return scores[0] == scores[1] && (n_moves == rows * columns);
}
 
bool SUSBoard::is_win(const Player<char>& player) const {
    if (n_moves != rows * columns)
        return false;
 
    int player_idx = (player.get_symbol() == 'S') ? 0 : 1;
    return scores[player_idx] > scores[1 - player_idx];
}
 
bool SUSBoard::is_lose(const Player<char>& player) const {
    if (n_moves != rows * columns)
        return false;
 
    int player_idx = (player.get_symbol() == 'S') ? 0 : 1;
    return scores[player_idx] < scores[1 - player_idx];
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
 
// ---------------- Smart AI ----------------
 
SUSAIPlayer::SUSAIPlayer(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}
 
// Returns (my score - opponent score) assuming both play optimally.
// 'me' is the index of the AI player: 0 = 'S', 1 = 'U'.
int SUSAIPlayer::minimax(SUSBoard& b, int me, int alpha, int beta) const {
    if (b.get_n_moves() == 9)
        return b.get_score(me) - b.get_score(1 - me);
 
    int turn = b.get_n_moves() % 2;            // whose turn it is
    char sym = (turn == 0) ? 'S' : 'U';        // each player has a fixed letter
    bool maximizing = (turn == me);
    int best = maximizing ? -100 : 100;
 
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (b.get_cell(i, j) != ' ') continue;
 
            Move<char> m(i, j, sym);
            b.update_board(m);
            int val = minimax(b, me, alpha, beta);
            b.undo_move(m);
 
            if (maximizing) {
                best = max(best, val);
                alpha = max(alpha, best);
            }
            else {
                best = min(best, val);
                beta = min(beta, best);
            }
            if (beta <= alpha) return best;    // prune
        }
    }
    return best;
}
 
optional<Move<char>> SUSAIPlayer::choose_move() {
    const SUSBoard* real = dynamic_cast<const SUSBoard*>(get_board_ptr());
    if (!real) return nullopt;
 
    SUSBoard b = *real;                        // work on a copy
    int me = (symbol == 'S') ? 0 : 1;
 
    int bestVal = -100;
    optional<Move<char>> bestMove = nullopt;
 
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (b.get_cell(i, j) != ' ') continue;
 
            Move<char> m(i, j, symbol);
            b.update_board(m);
            int val = minimax(b, me, -100, 100);
            b.undo_move(m);
 
            if (val > bestVal) {
                bestVal = val;
                bestMove = m;
            }
        }
    }
    return bestMove;
}
 
// ---------------- Console UI ----------------
 
SUSConsoleUI::SUSConsoleUI() : ConsoleUI<char>(3) {}
 
array<shared_ptr<Player<char>>, 2> SUSConsoleUI::setup_players() {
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
        cout << "Enter name for Player S: " ;
        getline(cin >> ws, name1);

        cout << "Enter name for Player U: ";
        getline(cin >> ws, name2);

        

        name1 += " (S)";
        name2 += " (U)";

        
        shared_ptr<Player<char>> player1 = make_shared<Player<char>>(name1, 'S', PlayerType::HUMAN);
        shared_ptr<Player<char>> player2 = make_shared<Player<char>>(name2, 'U', PlayerType::HUMAN);

        return {player1, player2};

    }
    else if (choice == "2"){

        string name ;
        cout << endl;
        cout << "Enter name for Player S: ";
        getline(cin >> ws, name);

        name += " (S)";

        shared_ptr<Player<char>> player1 = make_shared<Player<char>>(name, 'S', PlayerType::HUMAN);
        shared_ptr<RandomPlayer<char>> player2 = make_shared<RandomPlayer<char>>("Random Computer", 'U');

        return {player1, player2};
    }
    else if (choice == "3"){

        string name ;
        cout << endl;
        cout << "Enter name for Player U: ";
        getline(cin >> ws, name);

        name += " (U)";

        shared_ptr<Player<char>> player2 = make_shared<Player<char>>(name, 'U', PlayerType::HUMAN);
        shared_ptr<RandomPlayer<char>> player1 = make_shared<RandomPlayer<char>>("Random Computer", 'S');

        return {player1, player2};
    }
        else if (choice == "4"){



        shared_ptr<RandomPlayer<char>> player1 = make_shared<RandomPlayer<char>>("Random Computer (S)", 'S');
        shared_ptr<RandomPlayer<char>> player2 = make_shared<RandomPlayer<char>>("Random Computer (U)", 'U');

        return {player1, player2};
    }


    
}
 
optional<Move<char>> SUSConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << ", enter x and y (0 to 2): ";
 
    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
 
    return Move<char>(x, y, player.get_symbol());
}
 
