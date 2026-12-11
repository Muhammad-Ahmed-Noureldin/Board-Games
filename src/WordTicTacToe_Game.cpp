// Game 4
// Author: Abdelrahman Haithem Mostafa Said (ID: 20250378)
#include "WordTicTacToe_Game.h"
    
//---------------------------Word_Board-------------------------------
Word_Board::Word_Board():Board(3,3,blank){
    
    validWords={"AAH" ,  "AAL" ,  "AAS" ,  "ABA" ,  "ABO" ,  "ABS" ,  "ABY" ,  "ACE" ,  "ACT" ,  "ADD" ,  "ADO" ,  "ADS" ,  "ADZ" ,  "AFF" ,  "AFT" ,  "AGA" ,  "AGE" ,  "AGO" ,  "AHA" ,  "AID" ,  "AIL" ,  "AIM" ,  "AIN" ,  "AIR" ,  "AIS" ,  "AIT" ,  "ALA" ,  "ALB" ,  "ALE" ,  "ALL" ,  "ALP" ,  "ALS" ,  "ALT" ,  "AMA" ,  "AMI" ,  "AMP" ,  "AMU" ,  "ANA" ,  "AND" ,  "ANE" ,  "ANI" ,  "ANT" ,  "ANY" ,  "APE" ,  "APT" ,  "ARB" ,  "ARC" ,  "ARE" ,  "ARF" ,  "ARK" ,  "ARM" ,  "ARS" ,  "ART" ,  "ASH" ,  "ASK" ,  "ASP" ,  "ASS" ,  "ATE" ,  "ATT" ,  "AUK" ,  "AVA" ,  "AVE" ,  "AVO" ,  "AWA" ,  "AWE" ,  "AWL" ,  "AWN" ,  "AXE" ,  "AYE" ,  "AYS" ,  "AZO" ,  "BAA" ,  "BAD" ,  "BAG" ,  "BAH" ,  "BAL" ,  "BAM" ,  "BAN" ,  "BAP" ,  "BAR" ,  "BAS" ,  "BAT" ,  "BAY" ,  "BED" ,  "BEE" ,  "BEG" ,  "BEL" ,  "BEN" ,  "BET" ,  "BEY" ,  "BIB" ,  "BID" ,  "BIG" ,  "BIN" ,  "BIO" ,  "BIS" ,  "BIT" ,  "BIZ" ,  "BOA" ,  "BOB" ,  "BOD" ,  "BOG" ,  "BOO" ,  "BOP" ,  "BOS" ,  "BOT" ,  "BOW" ,  "BOX" ,  "BOY" ,  "BRA" ,  "BRO" ,  "BRR" ,  "BUB" ,  "BUD" ,  "BUG" ,  "BUM" ,  "BUN" ,  "BUR" ,  "BUS" ,  "BUT" ,  "BUY" ,
    "BYE" ,  "BYS" ,  "CAB" ,  "CAD" ,  "CAM" ,  "CAN" ,  "CAP" ,  "CAR" ,  "CAT" ,  "CAW" ,  "CAY" ,  "CEE" ,  "CEL" ,  "CEP" ,  "CHI" ,  "CIS" ,  "COB" ,  "COD" ,  "COG" ,  "COL" ,  "CON" ,  "COO" ,  "COP" ,  "COR" ,  "COS" ,  "COT" ,  "COW" ,  "COX" ,  "COY" ,  "COZ" ,  "CRY" ,  "CUB" ,  "CUD" ,  "CUE" ,  "CUM" ,  "CUP" ,  "CUR" ,  "CUT" ,  "CWM" ,  "DAB" ,  "DAD" ,  "DAG" ,  "DAH" ,  "DAK" ,  "DAL" ,  "DAM" ,  "DAP" ,  "DAW" ,  "DAY" ,  "DEB" ,  "DEE" ,  "DEL" ,  "DEN" ,  "DEV" ,  "DEW" ,  "DEX" ,  "DEY" ,  "DIB" ,  "DID" ,  "DIE" ,  "DIG" ,  "DIM" ,  "DIN" ,  "DIP" ,  "DIS" ,  "DIT" ,  "DOC" ,  "DOE" ,  "DOG" ,  "DOL" ,  "DOM" ,  "DON" ,  "DOR" ,  "DOS" ,  "DOT" ,  "DOW" ,  "DRY" ,  "DUB" ,  "DUD" ,  "DUE" ,  "DUG" ,  "DUI" ,  "DUN" ,  "DUO" ,  "DUP" ,  "DYE" ,  "EAR" ,  "EAT" ,  "EAU" ,  "EBB" ,  "ECU" ,  "EDH" ,  "EEL" ,  "EFF" ,  "EFS" ,  "EFT" ,  "EGG" ,  "EGO" ,  "EKE" ,  "ELD" ,  "ELF" ,  "ELK" ,  "ELL" ,  "ELM" ,  "ELS" ,  "EME" ,  "EMF" ,  "EMS" ,  "EMU" ,  "END" ,  "ENG" ,  "ENS" ,  "EON" ,  "ERA" ,  "ERE" ,  "ERG" ,  "ERN" ,  "ERR" ,  "ERS" ,  "ESS" ,  "ETA" ,  "ETH" ,
    "EVE" ,  "EWE" ,  "EYE" ,  "FAD" ,  "FAG" ,  "FAN" ,  "FAR" ,  "FAS" ,  "FAT" ,  "FAX" ,  "FAY" ,  "FED" ,  "FEE" ,  "FEH" ,  "FEM" ,  "FEN" ,  "FER" ,  "FET" ,  "FEU" ,  "FEW" ,  "FEY" ,  "FEZ" ,  "FIB" ,  "FID" ,  "FIE" ,  "FIG" ,  "FIL" ,  "FIN" ,  "FIR" ,  "FIT" ,  "FIX" ,  "FIZ" ,  "FLU" ,  "FLY" ,  "FOB" ,  "FOE" ,  "FOG" ,  "FOH" ,  "FON" ,  "FOP" ,  "FOR" ,  "FOU" ,  "FOX" ,  "FOY" ,  "FRO" ,  "FRY" ,  "FUB" ,  "FUD" ,  "FUG" ,  "FUN" ,  "FUR" ,  "GAB" ,  "GAD" ,  "GAE" ,  "GAG" ,  "GAL" ,  "GAM" ,  "GAN" ,  "GAP" ,  "GAR" ,  "GAS" ,  "GAT" ,  "GAY" ,  "GED" ,  "GEE" ,  "GEL" ,  "GEM" ,  "GEN" ,  "GET" ,  "GEY" ,  "GHI" ,  "GIB" ,  "GID" ,  "GIE" ,  "GIG" ,  "GIN" ,  "GIP" ,  "GIT" ,  "GNU" ,  "GOA" ,  "GOB" ,  "GOD" ,  "GOO" ,  "GOR" ,  "GOT" ,  "GOX" ,  "GOY" ,  "GUL" ,  "GUM" ,  "GUN" ,  "GUT" ,  "GUV" ,  "GUY" ,  "GYM" ,  "GYP" ,  "HAD" ,  "HAE" ,  "HAG" ,  "HAH" ,  "HAJ" ,  "HAM" ,  "HAO" ,  "HAP" ,  "HAS" ,  "HAT" ,  "HAW" ,  "HAY" ,  "HEH" ,  "HEM" ,  "HEN" ,  "HEP" ,  "HER" ,  "HES" ,  "HET" ,  "HEW" ,  "HEX" ,  "HEY" ,  "HIC" ,  "HID" ,  "HIE" ,  "HIM" ,  "HIN" ,
    "HIP" ,  "HIS" ,  "HIT" ,  "HMM" ,  "HOB" ,  "HOD" ,  "HOE" ,  "HOG" ,  "HON" ,  "HOP" ,  "HOT" ,  "HOW" ,  "HOY" ,  "HUB" ,  "HUE" ,  "HUG" ,  "HUH" ,  "HUM" ,  "HUN" ,  "HUP" ,  "HUT" ,  "HYP" ,  "ICE" ,  "ICH" ,  "ICK" ,  "ICY" ,  "IDS" ,  "IFF" ,  "IFS" ,  "ILK" ,  "ILL" ,  "IMP" ,  "INK" ,  "INN" ,  "INS" ,  "ION" ,  "IRE" ,  "IRK" ,  "ISM" ,  "ITS" ,  "IVY" ,  "JAB" ,  "JAG" ,  "JAM" ,  "JAR" ,  "JAW" ,  "JAY" ,  "JEE" ,  "JET" ,  "JEU" ,  "JEW" ,  "JIB" ,  "JIG" ,  "JIN" ,  "JOB" ,  "JOE" ,  "JOG" ,  "JOT" ,  "JOW" ,  "JOY" ,  "JUG" ,  "JUN" ,  "JUS" ,  "JUT" ,  "KAB" ,  "KAE" ,  "KAF" ,  "KAS" ,  "KAT" ,  "KAY" ,  "KEA" ,  "KEF" ,  "KEG" ,  "KEN" ,  "KEP" ,  "KEX" ,  "KEY" ,  "KHI" ,  "KID" ,  "KIF" ,  "KIN" ,  "KIP" ,  "KIR" ,  "KIT" ,  "KOA" ,  "KOB" ,  "KOI" ,  "KOP" ,  "KOR" ,  "KOS" ,  "KUE" ,  "LAB" ,  "LAC" ,  "LAD" ,  "LAG" ,  "LAM" ,  "LAP" ,  "LAR" ,  "LAS" ,  "LAT" ,  "LAV" ,  "LAW" ,  "LAX" ,  "LAY" ,  "LEA" ,  "LED" ,  "LEE" ,  "LEG" ,  "LEI" ,  "LEK" ,  "LET" ,  "LEU" ,  "LEV" ,  "LEX" ,  "LEY" ,  "LEZ" ,  "LIB" ,  "LID" ,  "LIE" ,  "LIN" ,  "LIP" ,  "LIS" , 
    "LIT" ,  "LOB" ,  "LOG" ,  "LOO" ,  "LOP" ,  "LOT" ,  "LOW" ,  "LOX" ,  "LUG" ,  "LUM" ,  "LUV" ,  "LUX" ,  "LYE" ,  "MAC" ,  "MAD" ,  "MAE" ,  "MAG" ,  "MAN" ,  "MAP" ,  "MAR" ,  "MAS" ,  "MAT" ,  "MAW" ,  "MAX" ,  "MAY" ,  "MED" ,  "MEL" ,  "MEM" ,  "MEN" ,  "MET" ,  "MEW" ,  "MHO" ,  "MIB" ,  "MID" ,  "MIG" ,  "MIL" ,  "MIM" ,  "MIR" ,  "MIS" ,  "MIX" ,  "MOA" ,  "MOB" ,  "MOC" ,  "MOD" ,  "MOG" ,  "MOL" ,  "MOM" ,  "MON" ,  "MOO" ,  "MOP" ,  "MOR" ,  "MOS" ,  "MOT" ,  "MOW" ,  "MUD" ,  "MUG" ,  "MUM" ,  "MUN" ,  "MUS" ,  "MUT" ,  "NAB" ,  "NAE" ,  "NAG" ,  "NAH" ,  "NAM" ,  "NAN" ,  "NAP" ,  "NAW" ,  "NAY" ,  "NEB" ,  "NEE" ,  "NET" ,  "NEW" ,  "NIB" ,  "NIL" ,  "NIM" ,  "NIP" ,  "NIT" ,  "NIX" ,  "NOB" ,  "NOD" ,  "NOG" ,  "NOH" ,  "NOM" ,  "NOO" ,  "NOR" ,  "NOS" ,  "NOT" ,  "NOW" ,  "NTH" ,  "NUB" ,  "NUN" ,  "NUS" ,  "NUT" ,  "OAF" ,  "OAK" ,  "OAR" ,  "OAT" ,  "OBE" ,  "OBI" ,  "OCA" ,  "ODD" ,  "ODE" ,  "ODS" ,  "OES" ,  "OFF" ,  "OFT" ,  "OHM" ,  "OHO" ,  "OHS" ,  "OIL" ,  "OKA" ,  "OKE" ,  "OLD" ,  "OLE" ,  "OMS" ,  "ONE" ,  "ONS" ,  "OOH" ,  "OOT" ,  "OPE" ,  "OPS" , 
    "OPT" ,  "ORA" ,  "ORB" ,  "ORC" ,  "ORE" ,  "ORS" ,  "ORT" ,  "OSE" ,  "OUD" ,  "OUR" ,  "OUT" ,  "OVA" ,  "OWE" ,  "OWL" ,  "OWN" ,  "OXO" ,  "OXY" ,  "PAC" ,  "PAD" ,  "PAH" ,  "PAL" ,  "PAM" ,  "PAN" ,  "PAP" ,  "PAR" ,  "PAS" ,  "PAT" ,  "PAW" ,  "PAX" ,  "PAY" ,  "PEA" ,  "PEC" ,  "PED" ,  "PEE" ,  "PEG" ,  "PEH" ,  "PEN" ,  "PEP" ,  "PER" ,  "PES" ,  "PET" ,  "PEW" ,  "PHI" ,  "PHT" ,  "PIA" ,  "PIC" ,  "PIE" ,  "PIG" ,  "PIN" ,  "PIP" ,  "PIS" ,  "PIT" ,  "PIU" ,  "PIX" ,  "PLY" ,  "POD" ,  "POH" ,  "POI" ,  "POL" ,  "POM" ,  "POP" ,  "POT" ,  "POW" ,  "POX" ,  "PRO" ,  "PRY" ,  "PSI" ,  "PUB" ,  "PUD" ,  "PUG" ,  "PUL" ,  "PUN" ,  "PUP" ,  "PUR" ,  "PUS" ,  "PUT" ,  "PYA" ,  "PYE" ,  "PYX" ,  "QAT" ,  "QUA" ,  "RAD" ,  "RAG" ,  "RAH" ,  "RAJ" ,  "RAM" ,  "RAN" ,  "RAP" ,  "RAS" ,  "RAT" ,  "RAW" ,  "RAX" ,  "RAY" ,  "REB" ,  "REC" ,  "RED" ,  "REE" ,  "REF" ,  "REG" ,  "REI" ,  "REM" ,  "REP" ,  "RES" ,  "RET" ,  "REV" ,  "REX" ,  "RHO" ,  "RIA" ,  "RIB" ,  "RID" ,  "RIF" ,  "RIG" ,  "RIM" ,  "RIN" ,  "RIP" ,  "ROB" ,  "ROC" ,  "ROD" ,  "ROE" ,  "ROM" ,  "ROT" ,  "ROW" , 
    "RUB" ,  "RUE" ,  "RUG" ,  "RUM" ,  "RUN" ,  "RUT" ,  "RYA" ,  "RYE" ,  "SAB" ,  "SAC" ,  "SAD" ,  "SAE" ,  "SAG" ,  "SAL" ,  "SAP" ,  "SAT" ,  "SAU" ,  "SAW" ,  "SAX" ,  "SAY" ,  "SEA" ,  "SEC" ,  "SEE" ,  "SEG" ,  "SEI" ,  "SEL" ,  "SEN" ,  "SER" ,  "SET" ,  "SEW" ,  "SEX" ,  "SHA" ,  "SHE" ,  "SHH" ,  "SHY" ,  "SIB" ,  "SIC" ,  "SIM" ,  "SIN" ,  "SIP" ,  "SIR" ,  "SIS" ,  "SIT" ,  "SIX" ,  "SKA" ,  "SKI" ,  "SKY" ,  "SLY" ,  "SOB" ,  "SOD" ,  "SOL" ,  "SON" ,  "SOP" ,  "SOS" ,  "SOT" ,  "SOU" ,  "SOW" ,  "SOX" ,  "SOY" ,  "SPA" ,  "SPY" ,  "SRI" ,  "STY" ,  "SUB" ,  "SUE" ,  "SUM" ,  "SUN" ,  "SUP" ,  "SUQ" ,  "SYN" ,  "TAB" ,  "TAD" ,  "TAE" ,  "TAG" ,  "TAJ" ,  "TAM" ,  "TAN" ,  "TAO" ,  "TAP" ,  "TAR" ,  "TAS" ,  "TAT" ,  "TAU" ,  "TAV" ,  "TAW" ,  "TAX" ,  "TEA" ,  "TED" ,  "TEE" ,  "TEG" ,  "TEL" ,  "TEN" ,  "TET" ,  "TEW" ,  "THE" ,  "THO" ,  "THY" ,  "TIC" ,  "TIE" ,  "TIL" ,  "TIN" ,  "TIP" ,  "TIS" ,  "TIT" ,  "TOD" ,  "TOE" ,  "TOG" ,  "TOM" ,  "TON" ,  "TOO" ,  "TOP" ,  "TOR" ,  "TOT" ,  "TOW" ,  "TOY" ,  "TRY" ,  "TSK" ,  "TUB" ,  "TUG" ,  "TUI" ,  "TUN" ,  "TUP" ,
    "TUT" ,  "TUX" ,  "TWA" ,  "TWO" ,  "TYE" ,  "UDO" ,  "UGH" ,  "UKE" ,  "ULU" ,  "UMM" ,  "UMP" ,  "UNS" ,  "UPO" ,  "UPS" ,  "URB" ,  "URD" ,  "URN" ,  "USE" ,  "UTA" ,  "UTS" ,  "VAC" ,  "VAN" ,  "VAR" ,  "VAS" ,  "VAT" ,  "VAU" ,  "VAV" ,  "VAW" ,  "VEE" ,  "VEG" ,  "VET" ,  "VEX" ,  "VIA" ,  "VIE" ,  "VIG" ,  "VIM" ,  "VIS" ,  "VOE" ,  "VOW" ,  "VOX" ,  "VUG" ,  "WAB" ,  "WAD" ,  "WAE" ,  "WAG" ,  "WAN" ,  "WAP" ,  "WAR" ,  "WAS" ,  "WAT" ,  "WAW" ,  "WAX" ,  "WAY" ,  "WEB" ,  "WED" ,  "WEE" ,  "WEN" ,  "WET" ,  "WHA" ,  "WHO" ,  "WHY" ,  "WIG" ,  "WIN" ,  "WIS" ,  "WIT" ,  "WIZ" ,  "WOE" ,  "WOG" ,  "WOK" ,  "WON" ,  "WOO" ,  "WOP" ,  "WOS" ,  "WOT" ,  "WOW" ,  "WRY" ,  "WUD" ,  "WYE" ,  "WYN" ,  "XIS" ,  "YAH" ,  "YAK" ,  "YAM" ,  "YAP" ,  "YAR" ,  "YAW" ,  "YAY" ,  "YEA" ,  "YEH" ,  "YEN" ,  "YEP" ,  "YES" ,  "YET" ,  "YEW" ,  "YID" ,  "YIN" ,  "YIP" ,  "YOB" ,  "YOD" ,  "YOK" ,  "YOM" ,  "YON" ,  "YOU" ,  "YOW" ,  "YUK" ,  "YUM" ,  "YUP" ,  "ZAG" ,  "ZAP" ,  "ZAX" ,  "ZED" ,  "ZEE" ,  "ZEK" ,  "ZIG" ,  "ZIN" ,  "ZIP" ,  "ZIT" ,  "ZOA" ,  "ZOO" };
}



    bool Word_Board::update_board(const Move<char>& move)
    {
        int x=move.get_x();
        int y=move.get_y();

        if(x>=3 || y>=3 || x<0 || y<0 || board[x][y]!=' ')
        {
            return false;
        }
        board[x][y]=toupper(move.get_symbol());
        n_moves++;
        return true;
    }
    
    bool Word_Board::is_win(const Player<char>& player) const
    {
        auto check_is_valid=[this](string &word)->bool
        {
            for(int i=0;i<validWords.size();i++)
            {
                if(word==validWords[i])
                {
                    return true;
                }
            }
            return false;
        };
        for(int i=0;i<3;i++)
        {
            if(board[i][0]!=' ' && board[i][1]!=' ' && board[i][2]!=' ')
            {
                string word={board[i][0],board[i][1],board[i][2]};
                if(check_is_valid(word))
                {
                    return true;
                }
            }

            if(board[0][i]!=' ' && board[1][i]!=' ' && board[2][i]!=' ')
            {
                string word={board[0][i],board[1][i],board[2][i]};
                if(check_is_valid(word))
                {
                    return true;
                }
            }
        }
        if(board[0][0]!=' ' && board[1][1]!=' ' && board[2][2]!=' ')
        {
            string word={board[0][0],board[1][1],board[2][2]};
            if(check_is_valid(word))
            {
                return true;
            }
        }

        if(board[0][2]!=' ' && board[1][1]!=' ' && board[2][0]!=' ')
        {
            string word={board[0][2],board[1][1],board[2][0]};
            if(check_is_valid(word))
            {
                return true;
            }
        }
        return false;
    }

    bool Word_Board::is_draw(const Player<char>& player) const{
        return n_moves==9 &&!is_win(player);
    }

    unique_ptr<Board<char>> Word_Board::clone() const
    {
        return make_unique<Word_Board>(*this);
    }

    vector<Move<char>> Word_Board::get_valid_moves(char symbol) const{
        vector<Move<char>> moves;
        moves.reserve(9-n_moves);
        for(int i=0;i<rows;i++)
        {
            for(int j=0;j<columns;j++)
            {
                if(board[i][j]==' ') moves.emplace_back(i,j,symbol);
            }
        }
        return moves;
    }
//---------------------------Word_RandomPlayer----------------------------

Word_RandomPlayer::Word_RandomPlayer(string name,char symbol):RandomPlayer<char>(name,symbol){}

optional<Move<char>> Word_RandomPlayer::choose_move(){
    const Board<char> *board= this->get_board_ptr();
    if(!board) return nullopt;

    uniform_int_distribution<char> letter('A','Z');
    char syl=static_cast<char>(letter(rng));

    vector<Move<char>> moves = board->get_valid_moves(syl);
    if (moves.empty()) return std::nullopt;

    uniform_int_distribution<int> index(0,moves.size()-1);
    return moves[index(rng)];
}

//------------------------Word_ConsoleUI-------------------------------
array<std::shared_ptr<Player<char>>, 2> Word_ConsoleUI::setup_players()
{
    cout << endl;
    cout << "1. Human VS Human" << endl;
    cout << "2. Human VS Random Computer" << endl;
    cout << "3. Random Computer VS Human" << endl;
    cout << "4. Random Computer VS Random Computer" << endl;
    cout << endl;
    cout << "Enter your choice (1 to 4): ";

    string choice;
    cin >> choice;
    while (choice != "1" && choice != "2" && choice != "3" && choice != "4") {
        cout << "Invalid choice. Please enter a number from 1 to 4: ";
        cin >> choice;
    }

    if (choice == "1") {
        string name1, name2;
        cout << "Enter name for Player 1: ";
        getline(cin >> ws, name1);
        cout << "Enter name for Player 2: ";
        getline(cin >> ws, name2);
        shared_ptr<Player<char>> player1 = make_shared<Player<char>>(name1, '1', PlayerType::HUMAN);
        shared_ptr<Player<char>> player2 = make_shared<Player<char>>(name2, '2', PlayerType::HUMAN);
        return {player1, player2};
    }
    else if (choice == "2") {
        string name;
        cout << "Enter name for Player 1: ";
        getline(cin >> ws, name);
        shared_ptr<Player<char>> player1 = make_shared<Player<char>>(name, '1', PlayerType::HUMAN);
        shared_ptr<Word_RandomPlayer> player2 = make_shared<Word_RandomPlayer>("Random Computer", '2');
        return {player1, player2};
    }
    else if (choice == "3") {
        string name;
        cout << "Enter name for Player 2: ";
        getline(cin >> ws, name);
        shared_ptr<Word_RandomPlayer> player1 = make_shared<Word_RandomPlayer>("Random Computer", '1');
        shared_ptr<Player<char>> player2 = make_shared<Player<char>>(name, '2', PlayerType::HUMAN);
        return {player1, player2};
    }

    shared_ptr<Word_RandomPlayer> player1 = make_shared<Word_RandomPlayer>("Random Computer (Player 1)", '1');
    shared_ptr<Word_RandomPlayer> player2 = make_shared<Word_RandomPlayer>("Random Computer (Player 2)", '2');
    return {player1, player2};
}

optional<Move<char>> Word_ConsoleUI::get_human_move(const Player<char>& player)
{
    int x,y;
    cout << '\n'<<player.get_name()<<" Enter x(row) , y(colum) 0based : ";
    while(!(cin >> x >> y) || x>=3 || x<0 || y>=3 || y<0)
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Invalid!!!\n";
        cout << "please enter two numbers between 0 and 2  : ";
    }
    cout << '\n';
    char sympol;
    cout << "Enter a letter between A and Z (capital or small) : ";
    while(!(cin >> sympol) || toupper(sympol)>'Z' || toupper(sympol)<'A')
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Invalid!!!\n";
        cout << "please enter a valid letter : ";
    }
    cout << '\n';
    return Move<char>(x,y,sympol);
}

