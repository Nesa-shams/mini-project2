#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Player {
public:
    string name;
    char mark;
    Player() : name(""), mark(' ') {}
    Player(const string& n, char m) : name(n), mark(m) {}
};

class Board {
private:
    vector<char> cells;
public:
    Board() : cells(9, ' ') {}

    void drawBoard() const {
        cout << endl;
        for (int r = 0; r < 3; ++r) {
            cout << " ";
            for (int c = 0; c < 3; ++c) {
                int i = r * 3 + c;
                char ch = (cells[i] == ' ') ? char('1' + i) : cells[i];
                cout << " " << ch << " ";
                if (c < 2) cout << "|";
            }
            cout << endl;
            if (r < 2) cout << " ---+---+---" << endl;
        }
        cout << endl;
    }

    bool isValidMove(int pos) const {
        if (pos < 0 || pos >= 9) return false;
        return cells[pos] == ' ';
    }

    bool makeMove(int pos, char mark) {
        if (!isValidMove(pos)) return false;
        cells[pos] = mark;
        return true;
    }

    bool checkWin(char mark) const {
        for (int r = 0; r < 3; ++r)
            if (cells[r*3] == mark && cells[r*3+1] == mark && cells[r*3+2] == mark)
                return true;
        for (int c = 0; c < 3; ++c)
            if (cells[c] == mark && cells[c+3] == mark && cells[c+6] == mark)
                return true;
        if (cells[0] == mark && cells[4] == mark && cells[8] == mark) return true;
        if (cells[2] == mark && cells[4] == mark && cells[6] == mark) return true;
        return false;
    }

    bool isFull() const {
        for (char ch : cells) if (ch == ' ') return false;
        return true;
    }
};

class Dooz {
private:
    Board board;
    Player p1, p2;

    int readMoveFromUser(const Player& p) {
        int pos;
        while (true) {
            cout << p.name << " (" << p.mark << ") enter move (1-9): ";
            if (!(cin >> pos)) {
                cin.clear();
                string junk;
                getline(cin, junk);
                cout << "Invalid input. Please type a number 1-9." << endl;
                continue;
            }
            pos = pos - 1;
            if (!board.isValidMove(pos)) {
                cout << "Move not valid or spot taken. Try again." << endl;
                continue;
            }
            return pos;
        }
    }

public:
    Dooz() {}

    void setupPlayers() {
        cout << "Enter name for Player 1 (X): ";
        getline(cin, p1.name);
        if (p1.name.empty()) getline(cin, p1.name);
        p1.mark = 'X';

        cout << "Enter name for Player 2 (O): ";
        getline(cin, p2.name);
        if (p2.name.empty()) getline(cin, p2.name);
        p2.mark = 'O';

       
    }

    void play() {
        board = Board();
        cout << "Starting Tic-Tac-Toe!" << endl;
        board.drawBoard();

        Player* cur = &p1;
        while (true) {
            int move = readMoveFromUser(*cur);
            board.makeMove(move, cur->mark);
            board.drawBoard();

            if (board.checkWin(cur->mark)) {
                cout << cur->name << " wins!" << endl;
                break;
            }
            if (board.isFull()) {
                cout << "Draw game." << endl;
                break;
            }
            if (cur == &p1) cur = &p2; else cur = &p1;
        }
    }
};

int main() {
    Dooz game;
    game.setupPlayers();
    game.play();
    cout << "Game finished." << endl;
    return 0;
}
