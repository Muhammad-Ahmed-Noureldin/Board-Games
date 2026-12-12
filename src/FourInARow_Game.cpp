// Game 2
// Author: Eslam Ahmed Abdelaziz Ahmed (ID: 20250083)
#include "FourInARow_Game.h"
#include <algorithm>

FourBoard::FourBoard() : Board<char>(6, 7, BLANK) {}

bool FourBoard::update_board(const Move<char>& move)
{
    int y = move.get_y();
    if (y < 0 || y >= columns) return false;

    for (int i = rows - 1; i >= 0; --i) 
    { 
        if (board[i][y] == BLANK) {
            board[i][y] = move.get_symbol();
            ++n_moves;
            return true;
        }
    }
    return false; 
}

bool FourBoard::undo_move(const Move<char>& move)
{
    int y = move.get_y();
    if (y < 0 || y >= columns) return false;

    for (int i = 0; i < rows; ++i) { 
        if (board[i][y] != BLANK) {
            board[i][y] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;
}

bool FourBoard::is_win(const Player<char>& player) const
{
    return FourInColumn(player) || FourInRow(player) || FourInDiagonal(player);
}

bool FourBoard::FourInColumn(const Player<char>& player) const
{
    char s = player.get_symbol();
    for (int c = 0; c < columns; ++c)
        for (int r = 0; r + 3 < rows; ++r)
            if (board[r][c] == s && board[r+1][c] == s &&
                board[r+2][c] == s && board[r+3][c] == s)
                return true;
    return false;
}

bool FourBoard::FourInRow(const Player<char>& player) const
{
    char s = player.get_symbol();
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c + 3 < columns; ++c)
            if (board[r][c] == s && board[r][c+1] == s &&
                board[r][c+2] == s && board[r][c+3] == s)
                return true;
    return false;
}

bool FourBoard::FourInDiagonal(const Player<char>& player) const
{
    char s = player.get_symbol();
    for (int r = 0; r + 3 < rows; ++r) {
        for (int c = 0; c + 3 < columns; ++c)
            if (board[r][c] == s && board[r+1][c+1] == s &&
                board[r+2][c+2] == s && board[r+3][c+3] == s)
                return true;

        for (int c = 3; c < columns; ++c)
            if (board[r][c] == s && board[r+1][c-1] == s &&
                board[r+2][c-2] == s && board[r+3][c-3] == s)
                return true;
    }
    return false;
}

bool FourBoard::is_draw(const Player<char>& player) const
{
    return n_moves == rows * columns && !is_win(player);
}

unique_ptr<Board<char>> FourBoard::clone() const
{
    return make_unique<FourBoard>(*this);
}

vector<Move<char>> FourBoard::get_valid_moves(char symbol) const
{
    vector<Move<char>> moves;
    for (int j = 0; j < columns; ++j)
        if (board[0][j] == BLANK)
            moves.emplace_back(0, j, symbol);
    return moves;
}

FourConsoleUI::FourConsoleUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> FourConsoleUI::setup_players()
{
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {
        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<char>>(name, symbol);
        case PlayerType::AI:
            return make_shared<FourAIPlayer>(name, symbol);
        case PlayerType::HUMAN:
        default:
            return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<Move<char>> FourConsoleUI::get_human_move(const Player<char>& player)
{
    int y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), select column (0 to 6): ";

    while (!(cin >> y) || y < 0 || y > 6) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter one number between 0 and 6: ";
    }

    return Move<char>(-1, y, player.get_symbol()); // row is computed by the board
}

FourAIPlayer::FourAIPlayer(string name, char symbol)
    : Player<char>(move(name), symbol, PlayerType::AI) {}

char FourAIPlayer::opponent_symbol() const
{
    return (symbol == 'X') ? 'O' : 'X';
}

int FourAIPlayer::evaluate(const Board<char>& b) const
{
    // right, down, down-right, down-left
    const int dirs[4][2] = {{0,1}, {1,0}, {1,1}, {1,-1}};
    int score = 0;

    for (int r = 0; r < b.get_rows(); ++r)
        for (int c = 0; c < b.get_columns(); ++c)
            for (const auto& d : dirs) {
                if (!b.in_bounds(r + 3*d[0], c + 3*d[1])) continue;

                int mine = 0, theirs = 0;
                for (int k = 0; k < 4; ++k) {
                    char cell = b.get_cell(r + k*d[0], c + k*d[1]);
                    if (cell == symbol) ++mine;
                    else if (cell == opponent_symbol()) ++theirs;
                }
                if (theirs == 0) score += mine * mine;
                if (mine == 0)   score -= theirs * theirs;
            }
    return score;
}

int FourAIPlayer::minimax(Board<char>& sim_board, int depth, int alpha, int beta,
                          bool is_maximizing) const
{
    Player<char> self_probe(name, symbol, PlayerType::AI);
    Player<char> opp_probe("Opponent", opponent_symbol(), PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return WIN_SCORE - depth; 
    if (sim_board.is_win(opp_probe))  return depth - WIN_SCORE; 
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth == MAX_DEPTH) return evaluate(sim_board);

    char current = is_maximizing ? symbol : opponent_symbol();
    int best = is_maximizing ? numeric_limits<int>::min() : numeric_limits<int>::max();

    for (const auto& move : sim_board.get_valid_moves(current)) {
        sim_board.update_board(move);
        int score = minimax(sim_board, depth + 1, alpha, beta, !is_maximizing);
        sim_board.undo_move(move);

        if (is_maximizing) {
            best = max(best, score);
            alpha = max(alpha, best);
        } else {
            best = min(best, score);
            beta = min(beta, best);
        }
        if (alpha >= beta) break; 
    }
    return best;
}

optional<Move<char>> FourAIPlayer::choose_move()
{
    const Board<char>* board = get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<Move<char>> best_move = nullopt;

    for (const auto& move : sim_board->get_valid_moves(symbol)) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, best_score, numeric_limits<int>::max(), false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}
