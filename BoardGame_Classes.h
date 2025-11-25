#ifndef BOARDGAME_CLASSES_H
#define BOARDGAME_CLASSES_H

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// التصريحات المبدئية (Forward Declarations)
template <typename T> class Player;
template <typename T> class Move;
template <typename T> class Board;
template <typename T> class UI;
template <typename T> class GameManager;

// ===================== Move =====================
template <typename T>
class Move {
private:
    int x, y;
    T val;

public:
    Move(int _x, int _y, T _val) : x(_x), y(_y), val(_val) {}
    int get_x() const { return x; }
    int get_y() const { return y; }
    T get_val() const { return val; }
};

// ===================== Player =====================
template <typename T>
class Player {
protected:
    string name;
    T symbol;
    Board<T>* board;

public:
    Player(string n, T s, Board<T>* b) : name(n), symbol(s), board(b) {}
    virtual Move<T> get_move() = 0;
    string get_name() const { return name; }
    T get_symbol() const { return symbol; }
};

// ===================== Board =====================
template <typename T>
class Board {
protected:
    vector<vector<T>> grid;

public:
    Board(int size = 3) {
        grid.resize(size, vector<T>(size));
    }

    virtual bool update_board(Move<T> move, Player<T>* player) = 0;
    virtual bool is_winner(Player<T>* player) = 0;
    virtual bool is_full() const = 0;
    virtual void display() const = 0;
    virtual ~Board() {}
};

// ===================== UI =====================
template <typename T>
class UI {
public:
    virtual Move<T> get_move(Player<T>* player) = 0;
    virtual void display_board(Board<T>* board) = 0;
    virtual void display_winner(Player<T>* player) = 0;
};

// ===================== GameManager =====================
template <typename T>
class GameManager {
private:
    Board<T>* board;
    Player<T>* player1;
    Player<T>* player2;
    UI<T>* ui;

public:
    GameManager(Board<T>* b, Player<T>* p1, Player<T>* p2, UI<T>* u)
        : board(b), player1(p1), player2(p2), ui(u) {
    }

    void run() {
        Player<T>* current = player1;
        while (true) {
            ui->display_board(board);
            Move<T> move = ui->get_move(current);
            board->update_board(move, current);

            if (board->is_winner(current)) {
                ui->display_board(board);
                ui->display_winner(current);
                break;
            }

            if (board->is_full()) {
                ui->display_board(board);
                cout << "It's a draw!\n";
                break;
            }

            current = (current == player1) ? player2 : player1;
        }
    }
};

#endif
