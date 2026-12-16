// gui.cpp - Qt Widgets front end for the CS213 Board Game Suite.
//
// Build: compile this file with every game .cpp EXCEPT main.cpp (main is defined here).
// Works with Qt 5.15 or Qt 6. No Q_OBJECT is used, so no moc step is needed.
//
// CMakeLists.txt:
//   cmake_minimum_required(VERSION 3.16)
//   project(BoardGamesGUI CXX)
//   set(CMAKE_CXX_STANDARD 17)
//   find_package(Qt6 REQUIRED COMPONENTS Widgets)
//   file(GLOB GAMES *_Game.cpp XO.cpp)
//   add_executable(BoardGamesGUI gui.cpp ${GAMES})
//   target_link_libraries(BoardGamesGUI PRIVATE Qt6::Widgets)
//
// Optional: put a logo.png next to the executable to show it in the header.

#include <QtWidgets>

#include <algorithm>
#include <chrono>
#include <functional>
#include <memory>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "Framework/BoardGame_Framework.h"
#include "XO.h"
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

// ===================================================================
//  Shared random generator
// ===================================================================
namespace extra {

inline std::mt19937& rng() {
    static std::mt19937 g{std::random_device{}()};
    return g;
}

}  // namespace extra

// ===================================================================
//  One uniform interface over all the boards
// ===================================================================
enum class GameId { Classic, SUS, FourInARow, Five, Word, Misere, Diamond, FourByFour,
                    Pyramid, Numerical, Infinity, Memory };

struct GameInfo {
    GameId id;
    int number;
    QString name, shortRule, rules;
    bool group;
};

static const std::vector<GameInfo>& games() {
    static const std::vector<GameInfo> g = {
        {GameId::Classic, 1, "Classic Tic-Tac-Toe", "3 in a row wins",
         "3x3 board. The first player with three in a row wins.", false},
        {GameId::SUS, 2, "SUS", "Form S-U-S, high score wins",
         "Player 1 places S, player 2 places U. Each completed S-U-S line scores a point. "
         "Highest score when the board is full wins.", false},
        {GameId::FourInARow, 3, "Four in a Row", "Connect four",
         "Drop tokens into a 6x7 grid. The first player to connect four horizontally, vertically, or diagonally wins.", false},
        {GameId::Five, 4, "5x5 Tic-Tac-Toe", "Most 3-in-a-rows wins",
         "After 24 moves, the player with more lines of three wins.", false},
        {GameId::Word, 5, "Word Tic-Tac-Toe", "Complete a 3-letter word",
         "Pick a letter, then a cell. Whoever completes a dictionary word wins.", false},
        {GameId::Misere, 6, QString::fromUtf8("Mis\xc3\xa8re Tic-Tac-Toe"), "Avoid 3 in a row",
         "Whoever makes three in a row loses.", false},
        {GameId::Diamond, 7, "Diamond Tic-Tac-Toe", "Lines of 3 and 4 together",
         "Win by completing a line of 3 and a line of 4 in different directions.", false},
        {GameId::FourByFour, 8, "4x4 Tic-Tac-Toe", "Slide tokens, 3 in a row",
         "Click one of your tokens, then an adjacent empty cell. Three in a row wins.", false},
        {GameId::Pyramid, 9, "Pyramid Tic-Tac-Toe", "1-3-5 pyramid",
         "Three in a row on the pyramid wins.", false},
        {GameId::Numerical, 10, "Numerical Tic-Tac-Toe", "Odd vs even, sum to 15",
         "Player 1 uses odd numbers, player 2 even. Each number is used once. "
         "Complete a line summing to 15 to win.", true},
        {GameId::Infinity, 11, "Infinity Tic-Tac-Toe", "Oldest marks vanish",
         "3x3. From the 7th move on, each non-winning move removes the oldest mark.", true},
        {GameId::Memory, 12, "Memory Tic-Tac-Toe", "Marks are hidden",
         "3x3. Marks are hidden once played. Remember where they are.", true},
    };
    return g;
}

static const GameInfo& infoOf(GameId id) {
    for (auto& g : games())
        if (g.id == id) return g;
    return games().front();
}

struct Mv {
    int r = -1, c = -1;
    int value = 0;           // symbol, letter or number placed
    int fr = -1, fc = -1;    // origin (4x4 only)
};

enum class Outcome { None, Win, Loss, Draw };   // from the mover's point of view

struct State {
    virtual ~State() = default;
    virtual int rows() const = 0;
    virtual int cols() const = 0;
    virtual int cell(int r, int c) const = 0;                 // 0 = empty
    virtual std::vector<Mv> moves(int player) const = 0;
    virtual Outcome apply(const Mv& m, int player) = 0;       // m must come from the UI or moves()
    virtual bool tryApply(const Mv& m, int player, Outcome& out) = 0;
    virtual bgf::Board<char>* charBoard() { return nullptr; }
};

using SymbolFn = std::function<char(int)>;

static char symbolFor(GameId id, int p) {
    switch (id) {
    case GameId::SUS:  return p == 0 ? 'S' : 'U';
    case GameId::FourInARow: return p == 0 ? 'X' : 'O';
    case GameId::Word: return p == 0 ? '1' : '2';
    default:           return p == 0 ? 'X' : 'O';
    }
}

template <class BoardT>
struct CharState : State {
    GameId id;
    std::shared_ptr<BoardT> b;
    explicit CharState(GameId i) : id(i), b(std::make_shared<BoardT>()) {}

    int rows() const override { return b->get_rows(); }
    int cols() const override { return b->get_columns(); }
    int cell(int r, int c) const override {
        const char v = b->get_board_matrix()[r][c];
        return v == ' ' ? 0 : v;
    }
    bgf::Board<char>* charBoard() override { return b.get(); }

    std::vector<Mv> moves(int p) const override {
        std::vector<Mv> out;
        const char sym = symbolFor(id, p);
        if (id == GameId::Word) {
            const auto m = b->get_board_matrix();
            for (int r = 0; r < 3; ++r)
                for (int c = 0; c < 3; ++c)
                    if (m[r][c] == ' ')
                        for (char l = 'A'; l <= 'Z'; ++l) out.push_back({r, c, l, -1, -1});
            return out;
        }
        for (const auto& m : b->get_valid_moves(sym)) {
            Mv v{m.get_x(), m.get_y(), sym, -1, -1};
            if (m.get_from_x()) { v.fr = *m.get_from_x(); v.fc = *m.get_from_y(); }
            out.push_back(v);
        }
        return out;
    }

    bool tryApply(const Mv& m, int p, Outcome& out) override {
        const char sym = id == GameId::Word ? char(m.value) : symbolFor(id, p);
        const bool ok = m.fr >= 0
            ? b->update_board(bgf::Move<char>(m.r, m.c, sym, m.fr, m.fc))
            : b->update_board(bgf::Move<char>(m.r, m.c, sym));
        if (!ok) return false;
        bgf::Player<char> me("p", symbolFor(id, p), bgf::PlayerType::HUMAN);
        const bgf::Board<char>& base = *b;
        if (base.is_win(me)) out = Outcome::Win;
        else if (base.is_lose(me)) out = Outcome::Loss;
        else if (base.is_draw(me)) out = Outcome::Draw;
        else out = Outcome::None;
        return true;
    }
    Outcome apply(const Mv& m, int p) override {
        Outcome o = Outcome::None;
        tryApply(m, p, o);
        return o;
    }

};

struct NumState : State {
    std::shared_ptr<Numerical_Board> b = std::make_shared<Numerical_Board>();
    std::set<int> used;

    int rows() const override { return 3; }
    int cols() const override { return 3; }
    int cell(int r, int c) const override { return b->get_board_matrix()[r][c]; }
    std::vector<int> available(int p) const {
        std::vector<int> v;
        for (int n = p == 0 ? 1 : 2; n <= 9; n += 2)
            if (!used.count(n)) v.push_back(n);
        return v;
    }
    std::vector<Mv> moves(int p) const override {
        std::vector<Mv> out;
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c)
                if (cell(r, c) == 0)
                    for (int n : available(p)) out.push_back({r, c, n, -1, -1});
        return out;
    }
    bool tryApply(const Mv& m, int p, Outcome& out) override {
        if (!b->update_board(bgf::Move<int>(m.r, m.c, m.value))) return false;
        used.insert(m.value);
        bgf::Player<int> me("p", p + 1, bgf::PlayerType::HUMAN);
        const bgf::Board<int>& base = *b;
        out = base.is_win(me) ? Outcome::Win : base.is_draw(me) ? Outcome::Draw : Outcome::None;
        return true;
    }
    Outcome apply(const Mv& m, int p) override {
        Outcome o = Outcome::None;
        tryApply(m, p, o);
        return o;
    }
};

template <class B>
static std::shared_ptr<State> makeChar(GameId id) { return std::make_shared<CharState<B>>(id); }

static std::shared_ptr<State> makeState(GameId id) {
    switch (id) {
    case GameId::Classic:    return makeChar<classicBoard>(id);
    case GameId::SUS:        return makeChar<SUSBoard>(id);
    case GameId::FourInARow: return makeChar<FourBoard>(id);
    case GameId::Five:       return makeChar<_5x5_Board>(id);
    case GameId::Word:       return makeChar<Word_Board>(id);
    case GameId::Misere:     return makeChar<misereBoard>(id);
    case GameId::Diamond:    return makeChar<DiamondBoard>(id);
    case GameId::FourByFour: return makeChar<FourByFourBoard>(id);
    case GameId::Pyramid:    return makeChar<pyramidBoard>(id);
    case GameId::Numerical:  return std::make_shared<NumState>();
    case GameId::Infinity:   return makeChar<infinityBoard>(id);
    case GameId::Memory:     return makeChar<memoryBoard>(id);
    }
    return nullptr;
}

// Cells that are not part of the board shape are not drawn or clickable.
static bool inShape(GameId id, int r, int c) {
    if (id == GameId::Diamond) return std::abs(r - 3) + std::abs(c - 3) <= 3;
    if (id == GameId::Pyramid) return std::abs(c - 2) <= r;
    return true;
}

// ===================================================================
//  SUS smart player: uses the team's SUSAIPlayer
// ===================================================================
// SUSAIPlayer reads the board through the framework's board pointer.
// If the framework has no set_board_ptr, the Smart AI option is not offered.
template <class P, class B>
static auto attachBoard(P& p, B* b, int) -> decltype(p.set_board_ptr(b), true) {
    p.set_board_ptr(b);
    return true;
}
template <class P, class B>
static bool attachBoard(P&, B*, long) { return false; }

static bool susAiAvailable() {
    SUSBoard b;
    SUSAIPlayer p("probe", 'S');
    return attachBoard(p, static_cast<bgf::Board<char>*>(&b), 0);
}

// ===================================================================
//  Painting helpers
// ===================================================================
static const QColor RED(232, 76, 76), BLUE(70, 140, 235), TEAL(0, 137, 140),
                    PANEL(28, 38, 54), LINE(70, 86, 110), TEXT(232, 237, 244), MUTED(160, 174, 192);

static void drawX(QPainter& p, const QRectF& r, const QColor& col, double w) {
    const QRectF a = r.adjusted(r.width() * .24, r.height() * .24, -r.width() * .24, -r.height() * .24);
    p.setPen(QPen(col, w, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(a.topLeft(), a.bottomRight());
    p.drawLine(a.topRight(), a.bottomLeft());
}
static void drawO(QPainter& p, const QRectF& r, const QColor& col, double w) {
    const QRectF a = r.adjusted(r.width() * .22, r.height() * .22, -r.width() * .22, -r.height() * .22);
    p.setPen(QPen(col, w));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(a);
}
static void drawText(QPainter& p, const QRectF& r, const QString& t, const QColor& col, double frac) {
    QFont f = p.font();
    f.setPixelSize(std::max(8, int(r.height() * frac)));
    f.setBold(true);
    p.setFont(f);
    p.setPen(col);
    p.drawText(r, Qt::AlignCenter, t);
}

// Small picture for each game card and the preview box.
class IconWidget : public QWidget {
    GameId id;
public:
    explicit IconWidget(GameId i, QWidget* parent = nullptr) : QWidget(parent), id(i) {
        setMinimumSize(72, 72);
        setAttribute(Qt::WA_TransparentForMouseEvents);
    }
    void setGame(GameId i) { id = i; update(); }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        int R = 3, C = 3;
        if (id == GameId::FourInARow) { R = 6; C = 7; }
        else if (id == GameId::Five) R = C = 5;
        else if (id == GameId::Diamond) R = C = 7;
        else if (id == GameId::FourByFour) R = C = 4;
        else if (id == GameId::Pyramid) { R = 3; C = 5; }
        const double s = std::min(width() / double(C), height() / double(R));
        const QPointF o((width() - s * C) / 2, (height() - s * R) / 2);
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) {
                if (!inShape(id, r, c)) continue;
                const QRectF q(o.x() + c * s, o.y() + r * s, s, s);
                p.setPen(QPen(LINE, 1));
                p.setBrush(Qt::NoBrush);
                p.drawRect(q);
                const int k = (r * r * 3 + c * 5 + r * c * 7 + 1) % 7;   // decorative pattern
                const double w = std::max(1.5, s * .09);
                if (id == GameId::SUS) {
                    drawText(p, q, (r + c) % 2 ? "U" : "S", TEXT, .55);
                } else if (id == GameId::Word) {
                    static const char* L = "CATO E N  ";
                    drawText(p, q, QString(QChar(L[r * 3 + c])), TEXT, .55);
                } else if (id == GameId::Numerical) {
                    static const int n[9] = {8, 3, 0, 0, 5, 2, 0, 4, 0};
                    if (n[r * 3 + c]) drawText(p, q, QString::number(n[r * 3 + c]), TEXT, .55);
                } else if (id == GameId::Memory && k < 3) {
                    drawText(p, q, "?", MUTED, .6);
                } else if (k == 0) drawX(p, q, RED, w);
                else if (k == 1) drawO(p, q, BLUE, w);
            }
    }
};

// The playing area. It only draws the state and reports clicks.
class BoardWidget : public QWidget {
public:
    GameId id = GameId::Classic;
    const State* state = nullptr;
    std::function<void(int, int)> clicked;
    bool reveal = false;                 // memory game: show marks
    bool inputEnabled = false;
    int selR = -1, selC = -1;            // 4x4 selected token
    int lastR = -1, lastC = -1;

    BoardWidget() {
        setMinimumSize(420, 420);
        setMouseTracking(true);
    }

protected:
    QRectF cellRect(int r, int c) const {
        const int R = state->rows(), C = state->cols();
        const double s = std::min((width() - 16) / double(C), (height() - 36) / double(R));
        const double x0 = (width() - s * C) / 2, y0 = 30 + (height() - 36 - s * R) / 2;
        return QRectF(x0 + c * s, y0 + r * s, s, s);
    }

    bool cellAt(const QPoint& pt, int& r, int& c) const {
        if (!state) return false;
        for (r = 0; r < state->rows(); ++r)
            for (c = 0; c < state->cols(); ++c)
                if (inShape(id, r, c) && cellRect(r, c).contains(pt)) return true;
        return false;
    }

    void mousePressEvent(QMouseEvent* e) override {
        int r, c;
        if (inputEnabled && e->button() == Qt::LeftButton && cellAt(e->pos(), r, c) && clicked) clicked(r, c);
    }
    void mouseMoveEvent(QMouseEvent* e) override {
        int r, c;
        setCursor(inputEnabled && cellAt(e->pos(), r, c) ? Qt::PointingHandCursor : Qt::ArrowCursor);
    }

    void paintEvent(QPaintEvent*) override {
        if (!state) return;
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);

        for (int r = 0; r < state->rows(); ++r)
            for (int c = 0; c < state->cols(); ++c) {
                if (!inShape(id, r, c)) continue;
                const QRectF q = cellRect(r, c);
                const double w = std::max(2.0, q.width() * .08);
                QColor bg = PANEL;
                if (r == lastR && c == lastC) bg = bg.lighter(145);
                if (r == selR && c == selC) bg = QColor(120, 100, 30);
                p.setPen(QPen(LINE, 1.5));
                p.setBrush(bg);
                p.drawRect(q);

                const int v = state->cell(r, c);
                if (!v) continue;
                if (id == GameId::Memory && !reveal) { drawText(p, q, "?", MUTED, .55); continue; }
                if (id == GameId::Numerical) {
                    drawText(p, q, QString::number(v), v % 2 ? RED : BLUE, .55);
                } else if (v == 'X') drawX(p, q, RED, w);
                else if (v == 'O') drawO(p, q, BLUE, w);
                else drawText(p, q, QString(QChar(v)), v == 'S' ? RED : v == 'U' ? BLUE : TEXT, .55);
            }
    }
};

// ===================================================================
//  Main window
// ===================================================================
enum class Kind { Human = 0, Random = 1, Smart = 2 };

struct Seat {
    Kind kind = Kind::Human;
    QString name;
};

static QLabel* label(const QString& t, const char* role = nullptr) {
    auto* l = new QLabel(t);
    l->setWordWrap(true);
    if (role) l->setProperty("role", role);
    return l;
}
static QFrame* panel(const QString& title, QVBoxLayout*& lay) {
    auto* f = new QFrame;
    f->setProperty("role", "panel");
    lay = new QVBoxLayout(f);
    if (!title.isEmpty()) lay->addWidget(label(title, "title"));
    return f;
}
static QPushButton* button(const QString& t, const char* role = nullptr) {
    auto* b = new QPushButton(t);
    if (role) b->setProperty("role", role);
    b->setCursor(Qt::PointingHandCursor);
    return b;
}

// Makes a card clickable without needing signals on a custom class.
class ClickFrame : public QFrame {
public:
    std::function<void()> onClick;
protected:
    void mousePressEvent(QMouseEvent*) override { if (onClick) onClick(); }
};

class MainWindow : public QMainWindow {
public:
    // ---- match state ----
    GameId gameId = GameId::Classic;
    std::shared_ptr<State> state;
    Seat seats[2];
    int turn = 0, moveNo = 0, generation = 0, turnSeconds = 0;
    bool over = false, paused = false;
    QStringList log;

    // ---- widgets ----
    QStackedWidget* pages;
    std::vector<QPushButton*> nav;
    QWidget* hubPage;
    QGridLayout* cardGrid;
    QLabel* hubTitle;
    std::vector<std::pair<GameId, QFrame*>> cards;
    IconWidget* preview;
    QLabel* previewName;
    QComboBox* kindBox[2];
    QLineEdit* nameEdit[2];

    BoardWidget* board;
    QLabel *playerLabel[2], *banner, *infoBar, *rulesLabel, *moveLog, *valueCaption;
    QComboBox* valueBox;
    QScrollArea* logScroll;
    QPushButton* pauseBtn;
    QTimer clock;

    MainWindow() {
        setWindowTitle("FCAI Cairo University - CS213 Board Game Suite");
        auto* central = new QWidget;
        auto* root = new QVBoxLayout(central);
        root->setContentsMargins(0, 0, 0, 0);
        root->setSpacing(0);
        root->addWidget(buildHeader());

        pages = new QStackedWidget;
        pages->addWidget(buildHub());     // 0
        pages->addWidget(buildGame());    // 1
        root->addWidget(pages, 1);
        setCentralWidget(central);

        QObject::connect(&clock, &QTimer::timeout, this, [this] {
            if (pages->currentIndex() == 1 && !over && !paused) { ++turnSeconds; updateBanner(); }
        });
        clock.start(1000);
        selectGame(GameId::Classic);
    }

    // ----------------------------------------------------------------
    //  Construction
    // ----------------------------------------------------------------
    QWidget* buildHeader() {
        auto* h = new QFrame;
        h->setProperty("role", "header");
        auto* l = new QHBoxLayout(h);
        auto* logo = new QLabel("FCAI");
        const QString file = QCoreApplication::applicationDirPath() + "/logo.png";
        if (QFile::exists(file)) logo->setPixmap(QPixmap(file).scaledToHeight(48, Qt::SmoothTransformation));
        else logo->setProperty("role", "logo");
        l->addWidget(logo);
        auto* t = new QVBoxLayout;
        t->addWidget(label("CAIRO UNIVERSITY  |  FACULTY OF COMPUTING AND ARTIFICIAL INTELLIGENCE", "title"));
        t->addWidget(label("CS213: Object Oriented Programming - Board Game Suite", "muted"));
        l->addLayout(t, 1);
        auto* r = new QLabel("Academic Year 2026-2027  |  First Semester\nCourse Instructor: Dr. Mohammad El-Ramly");
        r->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        r->setProperty("role", "muted");
        l->addWidget(r);
        return h;
    }

    QWidget* buildHub() {
        hubPage = new QWidget;
        auto* l = new QHBoxLayout(hubPage);

        // sidebar
        QVBoxLayout* side;
        auto* sideFrame = panel("", side);
        sideFrame->setFixedWidth(230);
        auto* mid = new QStackedWidget;
        const QStringList items = {"Main Menu / Hub", "Individual Games (1 - 8)", "Group Games (10 - 12)"};
        for (int i = 0; i < items.size(); ++i) {
            auto* b = button(items[i], "nav");
            b->setCheckable(true);
            side->addWidget(b);
            nav.push_back(b);
            QObject::connect(b, &QPushButton::clicked, this, [this, i, mid] {
                for (size_t k = 0; k < nav.size(); ++k) nav[k]->setChecked(int(k) == i);
                mid->setCurrentIndex(0);
                layoutCards(i);
            });
        }
        nav[0]->setChecked(true);
        side->addStretch();
        l->addWidget(sideFrame);

        // card grid
        auto* cardsPage = new QWidget;
        auto* cl = new QVBoxLayout(cardsPage);
        hubTitle = label("", "title");
        cl->addWidget(hubTitle);
        auto* scroll = new QScrollArea;
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        auto* holder = new QWidget;
        cardGrid = new QGridLayout(holder);
        cardGrid->setAlignment(Qt::AlignTop);
        for (const GameInfo& g : games()) cards.push_back({g.id, buildCard(g)});
        scroll->setWidget(holder);
        cl->addWidget(scroll, 1);
        mid->addWidget(cardsPage);
        l->addWidget(mid, 1);

        l->addWidget(buildQuickSetup());
        layoutCards(0);
        return hubPage;
    }

    QFrame* buildCard(const GameInfo& g) {
        auto* f = new ClickFrame;
        f->setProperty("role", "card");
        f->setCursor(Qt::PointingHandCursor);
        const GameId id = g.id;
        f->onClick = [this, id] { selectGame(id); };
        auto* l = new QVBoxLayout(f);
        auto* icon = new IconWidget(id);
        icon->setFixedHeight(84);
        l->addWidget(icon);
        l->addWidget(label(QString("%1. %2").arg(g.number).arg(g.name), "bold"));
        l->addWidget(label(g.shortRule, "muted"));
        l->addWidget(label(g.group ? "Group game" : (g.number ? "Individual game" : "Warm-up game"), "muted"));
        auto* b = button("LAUNCH GAME", "primary");
        QObject::connect(b, &QPushButton::clicked, this, [this, id] { selectGame(id); launch(); });
        l->addWidget(b);
        f->setMinimumSize(150, 262);
        return f;
    }

    void layoutCards(int filter) {   // 0 all, 1 individual, 2 group
        for (auto& c : cards) { cardGrid->removeWidget(c.second); c.second->hide(); }
        int n = 0;
        for (auto& c : cards) {
            const GameInfo& g = infoOf(c.first);
        if (filter == 1 && g.group) continue;
            if (filter == 2 && !g.group) continue;
            cardGrid->addWidget(c.second, n / 5, n % 5);
            c.second->show();
            ++n;
        }
        hubTitle->setText(QString("BOARD GAME SUITE - SELECT GAME TO PLAY (%1 GAMES)").arg(n));
    }

    QWidget* buildQuickSetup() {
        QVBoxLayout* l;
        auto* f = panel("QUICK MATCH SETUP", l);
        f->setFixedWidth(280);
        preview = new IconWidget(gameId);
        preview->setFixedHeight(110);
        l->addWidget(preview);
        previewName = label("", "bold");
        previewName->setAlignment(Qt::AlignCenter);
        l->addWidget(previewName);
        for (int i = 0; i < 2; ++i) {
            l->addWidget(label(QString("Player %1").arg(i + 1)));
            kindBox[i] = new QComboBox;
            kindBox[i]->addItems({"Human", "Random Computer"});
            nameEdit[i] = new QLineEdit;
            nameEdit[i]->setPlaceholderText(QString("Name (default: Player %1)").arg(i + 1));
            nameEdit[i]->setMaxLength(20);
            l->addWidget(kindBox[i]);
            l->addWidget(nameEdit[i]);
        }
        kindBox[1]->setCurrentIndex(1);
        l->addStretch();
        auto* go = button("LAUNCH GAME ENGINE", "primary");
        QObject::connect(go, &QPushButton::clicked, this, [this] { launch(); });
        l->addWidget(go);
        return f;
    }

    QWidget* buildGame() {
        auto* w = new QWidget;
        auto* v = new QVBoxLayout(w);

        auto* top = new QHBoxLayout;
        for (int i = 0; i < 2; ++i) {
            playerLabel[i] = label("", i == 0 ? "p1" : "p2");
            playerLabel[i]->setFixedWidth(280);
        }
        banner = label("", "banner");
        banner->setAlignment(Qt::AlignCenter);
        banner->setMinimumHeight(68);
        top->addWidget(playerLabel[0]);
        top->addWidget(banner, 1);
        top->addWidget(playerLabel[1]);
        v->addLayout(top);
        infoBar = label("", "info");
        infoBar->setAlignment(Qt::AlignCenter);
        v->addWidget(infoBar);

        auto* h = new QHBoxLayout;
        v->addLayout(h, 1);

        auto* left = new QVBoxLayout;
        QVBoxLayout* rl;
        auto* rules = panel("RULES", rl);
        rulesLabel = label("");
        rulesLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
        rulesLabel->setMinimumHeight(100);
        rl->addWidget(rulesLabel);
        left->addWidget(rules);
        QVBoxLayout* ml;
        auto* logPanel = panel("MOVE LOG", ml);
        auto* sa = logScroll = new QScrollArea;
        sa->setWidgetResizable(true);
        sa->setFrameShape(QFrame::NoFrame);
        moveLog = label("");
        moveLog->setAlignment(Qt::AlignTop | Qt::AlignLeft);
        sa->setWidget(moveLog);
        ml->addWidget(sa);
        left->addWidget(logPanel, 1);
        auto* leftW = new QWidget;
        leftW->setLayout(left);
        leftW->setFixedWidth(260);
        h->addWidget(leftW);

        auto* center = new QVBoxLayout;
        board = new BoardWidget;
        board->clicked = [this](int r, int c) { onCell(r, c); };
        center->addWidget(board, 1);
        auto* pick = new QHBoxLayout;
        pick->addStretch();
        valueCaption = label("");
        valueCaption->setWordWrap(false);
        valueBox = new QComboBox;
        valueBox->setMinimumWidth(90);
        pick->addWidget(valueCaption);
        pick->addWidget(valueBox);
        pick->addStretch();
        center->addLayout(pick);
        h->addLayout(center, 1);

        auto* right = new QVBoxLayout;
        QVBoxLayout* cl;
        auto* controls = panel("ENGINE CONTROLS", cl);
        auto* reset = button("RESET GAME (F5)");
        pauseBtn = button("PAUSE");
        auto* exit = button("EXIT TO MAIN HUB");
        reset->setShortcut(QKeySequence("F5"));
        for (auto* b : {reset, pauseBtn, exit}) cl->addWidget(b);
        QObject::connect(reset, &QPushButton::clicked, this, [this] { startMatch(); });
        QObject::connect(pauseBtn, &QPushButton::clicked, this, [this] { togglePause(); });
        QObject::connect(exit, &QPushButton::clicked, this, [this] {
            ++generation;              // cancels any pending computer move
            pages->setCurrentIndex(0);
        });
        right->addWidget(controls);
        right->addStretch();
        auto* rightW = new QWidget;
        rightW->setLayout(right);
        rightW->setFixedWidth(260);
        h->addWidget(rightW);
        return w;
    }

    // ----------------------------------------------------------------
    //  Match logic
    // ----------------------------------------------------------------
    void selectGame(GameId id) {
        gameId = id;
        preview->setGame(id);
        previewName->setText(QString("%1. %2").arg(infoOf(id).number).arg(infoOf(id).name));
        const bool smart = (id == GameId::SUS && susAiAvailable()) || id == GameId::Word;
        for (auto* box : kindBox) {
            const QString smartName = id == GameId::Word
                ? "Smart AI (WordAI_Player)" : "Smart AI (SUSAIPlayer)";
            if (smart && box->count() == 2) box->addItem(smartName);
            if (smart && box->count() == 3) box->setItemText(2, smartName);
            if (!smart && box->count() == 3) {
                if (box->currentIndex() == 2) box->setCurrentIndex(1);
                box->removeItem(2);
            }
        }
        for (auto& c : cards) {
            c.second->setProperty("selected", c.first == id);
            c.second->style()->unpolish(c.second);
            c.second->style()->polish(c.second);
        }
    }

    // Lets the user pick who plays. Returns false if the dialog is cancelled.
    // The choices are copied back to the Quick Match panel, which startMatch() reads.
    bool choosePlayers() {
        QDialog dlg(this);
        dlg.setWindowTitle("Choose players");
        dlg.setMinimumWidth(360);
        auto* l = new QVBoxLayout(&dlg);
        l->addWidget(label(QString("%1. %2").arg(infoOf(gameId).number).arg(infoOf(gameId).name), "title"));

        QComboBox* kind[2];
        QLineEdit* name[2];
        for (int i = 0; i < 2; ++i) {
            l->addWidget(label(QString("Player %1").arg(i + 1), "bold"));
            kind[i] = new QComboBox;
            for (int k = 0; k < kindBox[i]->count(); ++k)   // includes Smart AI only when offered
                kind[i]->addItem(kindBox[i]->itemText(k));
            kind[i]->setCurrentIndex(kindBox[i]->currentIndex());
            name[i] = new QLineEdit(nameEdit[i]->text());
            name[i]->setPlaceholderText(nameEdit[i]->placeholderText());
            name[i]->setMaxLength(nameEdit[i]->maxLength());
            l->addWidget(kind[i]);
            l->addWidget(name[i]);
        }

        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        buttons->button(QDialogButtonBox::Ok)->setText("Start game");
        QObject::connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
        QObject::connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
        l->addWidget(buttons);

        if (dlg.exec() != QDialog::Accepted) return false;
        for (int i = 0; i < 2; ++i) {
            kindBox[i]->setCurrentIndex(kind[i]->currentIndex());
            nameEdit[i]->setText(name[i]->text());
        }
        return true;
    }

    // Used by the launch buttons. Reset (F5) calls startMatch() and keeps the same players.
    void launch() {
        if (choosePlayers()) startMatch();
    }

    void startMatch() {
        ++generation;
        for (int i = 0; i < 2; ++i) {
            seats[i].kind = Kind(kindBox[i]->currentIndex());
            QString n = nameEdit[i]->text().trimmed();
            if (n.isEmpty())
                n = seats[i].kind == Kind::Human ? QString("Player %1").arg(i + 1)
                  : seats[i].kind == Kind::Random ? QString("Random %1").arg(i + 1)
                                                  : QString("Smart AI %1").arg(i + 1);
            seats[i].name = n;
        }
        state = makeState(gameId);
        turn = 0;
        moveNo = 0;
        turnSeconds = 0;
        over = paused = false;
        log.clear();
        infoBar->setStyleSheet(QString());
        infoBar->setMinimumHeight(0);
        board->id = gameId;
        board->state = state.get();
        board->lastR = board->lastC = -1;
        rulesLabel->setText(infoOf(gameId).rules);
        pauseBtn->setText("PAUSE");
        setWindowTitle(QString("FCAI Cairo University - CS213 Board Game Suite [%1]").arg(infoOf(gameId).name));
        pages->setCurrentIndex(1);
        beginTurn();
    }

    bool humanTurn() const { return !over && seats[turn].kind == Kind::Human; }

    void beginTurn() {
        turnSeconds = 0;
        board->selR = board->selC = -1;
        refresh();
        if (over || paused || seats[turn].kind == Kind::Human) return;
        const int gen = generation;
        QTimer::singleShot(80, this, [this, gen] {
            if (gen == generation) computerMove();
        });
    }

    void computerMove() {
        if (over || paused || seats[turn].kind == Kind::Human) return;
        const std::vector<Mv> mv = state->moves(turn);
        if (mv.empty()) { finish(-1, "No legal moves."); return; }
        Mv m;
        if (seats[turn].kind == Kind::Random) {
            std::uniform_int_distribution<size_t> d(0, mv.size() - 1);
            m = mv[d(extra::rng())];
        } else if (gameId == GameId::Word) {
            WordAI_Player ai(seats[turn].name.toStdString(), symbolFor(gameId, turn));
            attachBoard(ai, state->charBoard(), 0);
            QApplication::setOverrideCursor(Qt::WaitCursor);
            const auto best = ai.choose_move();
            QApplication::restoreOverrideCursor();
            if (!best) return;
            m = {best->get_x(), best->get_y(), best->get_symbol(), -1, -1};
        } else {   // Smart AI is currently offered for SUS and Word
            SUSAIPlayer ai(seats[turn].name.toStdString(), symbolFor(gameId, turn));
            attachBoard(ai, state->charBoard(), 0);
            QApplication::setOverrideCursor(Qt::WaitCursor);
            const auto best = ai.choose_move();
            QApplication::restoreOverrideCursor();
            if (!best) return;
            m = {best->get_x(), best->get_y(), symbolFor(gameId, turn), -1, -1};
        }
        play(m);
    }

    void onCell(int r, int c) {
        if (!humanTurn() || paused) return;
        if (gameId == GameId::FourInARow) r = 0; // the board chooses the lowest open row in this column
        Mv m{r, c, symbolFor(gameId, turn), -1, -1};
        if (gameId == GameId::FourByFour) {
            const int v = state->cell(r, c);
            if (v == symbolFor(gameId, turn)) { board->selR = r; board->selC = c; board->update(); return; }
            if (board->selR < 0) { infoBar->setText("First click one of your own tokens."); return; }
            m.fr = board->selR;
            m.fc = board->selC;
        }
        if (gameId == GameId::Word || gameId == GameId::Numerical) {
            if (valueBox->currentIndex() < 0) return;
            m.value = valueBox->currentData().toInt();
        }
        play(m);
    }

    void play(Mv m) {
        Outcome o;
        if (!state->tryApply(m, turn, o)) {
            infoBar->setText("Illegal move, try another cell.");
            return;
        }
        ++moveNo;
        board->lastR = m.r;
        board->lastC = m.c;
        log << describe(m);
        if (o == Outcome::Win) finish(turn);
        else if (o == Outcome::Loss) finish(1 - turn);
        else if (o == Outcome::Draw) finish(-1);
        else {
            turn = 1 - turn;
            // sliding tokens: a player with no legal move means a draw
            if (state->moves(turn).empty()) finish(-1, "No legal moves.");
            else beginTurn();
        }
    }

    QString describe(const Mv& m) const {
        QString what;
        if (gameId == GameId::Memory) return QString("%1. %2 played (hidden)").arg(moveNo).arg(seats[turn].name);
        if (gameId == GameId::Numerical) what = QString::number(m.value);
        else what = QString(QChar(m.value));
        QString where = QString("(%1,%2)").arg(m.r).arg(m.c);
        if (m.fr >= 0) where = QString("(%1,%2) to %3").arg(m.fr).arg(m.fc).arg(where);
        return QString("%1. %2: %3 at %4").arg(moveNo).arg(seats[turn].name, what, where);
    }

    void finish(int winner, const QString& note = QString()) {
        over = true;
        const QString result = winner < 0
            ? QString("It's a draw!")
            : QString("%1 wins!").arg(seats[winner].name);
        QString msg = result;
        if (!note.isEmpty()) msg = note + " " + result;
        log << msg;
        refresh();
        banner->setText("GAME OVER");
        const QString accent = winner < 0 ? "#d6ad55" : winner == 0 ? "#e84c4c" : "#468ceb";
        infoBar->setStyleSheet(QString(
            "QLabel { background:#1c2636; border:2px solid %1; border-radius:8px; "
            "padding:10px; color:#e8edf4; font-size:22px; font-weight:bold; }").arg(accent));
        infoBar->setMinimumHeight(76);
        infoBar->setText(msg + "\nPress F5 to play again.");
    }

    void togglePause() {
        if (over) return;
        paused = !paused;
        pauseBtn->setText(paused ? "RESUME" : "PAUSE");
        ++generation;
        if (!paused) beginTurn();
        else refresh();
    }

    // ----------------------------------------------------------------
    //  Display
    // ----------------------------------------------------------------
    void updateBanner() {
        if (over) return;
        QString t = QString("%1'S TURN").arg(seats[turn].name.toUpper());
        const QChar sym(symbolFor(gameId, turn));
        if (gameId != GameId::Word && gameId != GameId::Numerical) t += QString(" (%1)").arg(sym);
        banner->setText(QString("%1\nTimer %2:%3   |   Move #%4%5").arg(t)
                        .arg(turnSeconds / 60, 2, 10, QChar('0')).arg(turnSeconds % 60, 2, 10, QChar('0'))
                        .arg(moveNo + 1).arg(paused ? "   |   PAUSED" : ""));
    }

    void refresh() {
        static const char* kinds[] = {"Human", "Random Computer", "Smart AI"};
        for (int i = 0; i < 2; ++i) {
            QString extraLine;
            if (gameId == GameId::SUS)
                extraLine = QString("Letter %1  |  Score: %2").arg(QChar(symbolFor(gameId, i)))
                    .arg(static_cast<SUSBoard*>(state->charBoard())->get_score(i));
            else if (gameId == GameId::Numerical) {
                QStringList nums;
                for (int n : static_cast<NumState*>(state.get())->available(i)) nums << QString::number(n);
                extraLine = "Numbers: " + nums.join(" ");
            } else if (gameId == GameId::Word) extraLine = "Any letter";
            else extraLine = QString("Mark: %1").arg(QChar(symbolFor(gameId, i)));
            playerLabel[i]->setText(QString("%1  (%2)\n%3")
                                    .arg(seats[i].name, kinds[int(seats[i].kind)], extraLine));
        }

        // letter / number picker
        const bool needs = gameId == GameId::Word || gameId == GameId::Numerical;
        valueCaption->setVisible(needs);
        valueBox->setVisible(needs);
        if (needs) {
            const int previous = valueBox->currentData().toInt();
            valueBox->clear();
            if (gameId == GameId::Word) {
                valueCaption->setText("Letter to place:");
                for (char c = 'A'; c <= 'Z'; ++c) valueBox->addItem(QString(QChar(c)), int(c));
            } else {
                valueCaption->setText("Number to place:");
                for (int n : static_cast<NumState*>(state.get())->available(turn))
                    valueBox->addItem(QString::number(n), n);
            }
            valueBox->setCurrentIndex(std::max(0, valueBox->findData(previous)));
            valueBox->setEnabled(humanTurn());
        }

        const bool allComputer = seats[0].kind != Kind::Human && seats[1].kind != Kind::Human;
        pauseBtn->setVisible(allComputer);
        board->reveal = over;
        board->inputEnabled = humanTurn() && !paused;
        board->update();
        moveLog->setText(log.join("\n"));
        QTimer::singleShot(0, this, [this] {   // keep the newest move in view
            logScroll->verticalScrollBar()->setValue(logScroll->verticalScrollBar()->maximum());
        });
        if (!over) {
            QString info = infoOf(gameId).shortRule;
            if (gameId == GameId::FourByFour && humanTurn()) info = "Click your token, then an adjacent empty cell.";
            else if (humanTurn() && moveNo) info = "Your turn. " + info;
            else if (!humanTurn()) info = seats[turn].name + " is thinking...";
            infoBar->setText(info);
            updateBanner();
        }
    }

};

static const char* STYLE = R"(
QWidget { background:#141c2b; color:#e8edf4; font-size:13px; }
QLabel, IconWidget { background:transparent; }
QFrame[role="header"] { background:#1c2636; border-bottom:3px solid #00898c; }
QFrame[role="panel"] { background:#1c2636; border:1px solid #334155; border-radius:8px; }
QFrame[role="card"] { background:#1c2636; border:1px solid #334155; border-radius:8px; }
QFrame[role="card"][selected="true"] { border:2px solid #14b8a6; }
QFrame[role="panel"] QLabel, QFrame[role="card"] QLabel { border:none; }
QLabel[role="title"] { font-size:15px; font-weight:bold; }
QLabel[role="bold"] { font-weight:bold; }
QLabel[role="muted"] { color:#a0aec0; font-size:12px; }
QLabel[role="mono"] { font-family:monospace; }
QLabel[role="logo"] { font-size:20px; font-weight:bold; color:#14b8a6; padding:6px; }
QLabel[role="p1"] { border-left:5px solid #e84c4c; background:#1c2636; padding:8px; font-weight:bold; }
QLabel[role="p2"] { border-right:5px solid #468ceb; background:#1c2636; padding:8px; font-weight:bold; }
QLabel[role="banner"] { border:2px solid #14b8a6; border-radius:8px; padding:8px; font-size:15px; font-weight:bold; }
QLabel[role="info"] { background:#1c2636; border:1px solid #334155; border-radius:6px; padding:6px; }
QPushButton { background:#26344a; border:1px solid #3d4f6b; border-radius:6px; padding:7px; }
QPushButton:hover { background:#31425d; }
QPushButton:disabled { color:#5b6a80; }
QPushButton[role="primary"] { background:#00898c; border:none; font-weight:bold; }
QPushButton[role="primary"]:hover { background:#00a3a6; }
QPushButton[role="nav"] { text-align:left; background:transparent; border:none; padding:10px; }
QPushButton[role="nav"]:checked { background:#00898c; }
QComboBox, QLineEdit { background:#26344a; border:1px solid #3d4f6b; border-radius:5px; padding:5px; }
)";

#ifndef GUI_NO_MAIN
int main(int argc, char** argv) {
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    app.setStyleSheet(STYLE);
    MainWindow w;
    w.resize(1366, 820);
    w.show();
    return app.exec();
}
#endif
