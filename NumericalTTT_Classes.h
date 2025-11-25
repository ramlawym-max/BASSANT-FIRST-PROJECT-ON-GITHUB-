#ifndef NUMERICALTTT_CLASSES_H
#define NUMERICALTTT_CLASSES_H

#include "BoardGame_Classes.h"
#include <iostream>
#include <vector>
using namespace std;

class NumericalTTT_Board : public Board<int> {
private:
    int size;

public:
    NumericalTTT_Board(int s = 3) : Board<int>(s), size(s) {
        for (int i = 0; i < size; i++)
            for (int j = 0; j < size; j++)
                grid[i][j] = 0;
    }

    bool update_board(Move<int> move, Player<int>* player) override {
        int x = move.get_x();
        int y = move.get_y();
        int val = move.get_val();

        if (x < 0 || x >= size || y < 0 || y >= size || grid[x][y] != 0)
            return false;

        grid[x][y] = val;
        return true;
    }

    bool is_winner(Player<int>* player) override {
        
        for (int i = 0; i < size; i++) {
            if (grid[i][0] + grid[i][1] + grid[i][2] == 15)
                return true;
            if (grid[0][i] + grid[1][i] + grid[2][i] == 15)
                return true;
        }

        if (grid[0][0] + grid[1][1] + grid[2][2] == 15)
            return true;
        if (grid[0][2] + grid[1][1] + grid[2][0] == 15)
            return true;

        return false;
    }

    bool is_full() const override {
        for (auto& row : grid)
            for (int cell : row)
                if (cell == 0) return false;
        return true;
    }

    void display() const override {
        cout << "\nCurrent Board:\n";
        for (auto& row : grid) {
            for (int cell : row) {
                if (cell == 0)
                    cout << "- ";
                else
                    cout << cell << " ";
            }
            cout << endl;
        }
        cout << endl;
    }
};

// ===================== NumericalTTT_Player =====================
class NumericalTTT_Player : public Player<int> {
public:
    NumericalTTT_Player(string n, int s, Board<int>* b)
        : Player<int>(n, s, b) {}

    Move<int> get_move() override {
        int x, y, val;
        cout << name << ", enter your move (row col number): ";
        cin >> x >> y >> val;
        return Move<int>(x, y, val);
    }
};

// ===================== NumericalTTT_UI =====================
class NumericalTTT_UI : public UI<int> {
public:
    Move<int> get_move(Player<int>* player) override {
        int x, y, val;
        cout << player->get_name() << ", enter your move (row col number): ";
        cin >> x >> y >> val;
        return Move<int>(x, y, val);
    }

    void display_board(Board<int>* board) override {
        board->display();
    }

    void display_winner(Player<int>* player) override {
        cout << "\n🎉 " << player->get_name() << " wins! 🎉\n";
    }
};

#endif

