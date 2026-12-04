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

    auto board = make_shared<memoryBoard>();

    auto ui = make_shared<memoryUI>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
    ui->display_board_matrix(board->get_board_matrix());
    
}
