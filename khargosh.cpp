#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

class Tortoise {
public:
    int pos;

    Tortoise() {
        pos = 1;
    }

    void move() {
        int r = rand() % 100 + 1;

        if (r <= 50)
            pos += 3;
        else if (r <= 70)
            pos -= 6;
        else
            pos += 1;

        if (pos < 1) pos = 1;
        if (pos > 70) pos = 70;
    }
};

class Hare {
public:
    int pos;

    Hare() {
        pos = 1;
    }

    void move() {
        int r = rand() % 100 + 1;

        if (r <= 20)
            pos = pos;
        else if (r <= 40)
            pos += 9;
        else if (r <= 50)
            pos -= 12;
        else if (r <= 80)
            pos += 1;
        else
            pos -= 2;

        if (pos < 1) pos = 1;
        if (pos > 70) pos = 70;
    }
};

class Race {
public:
    Tortoise t;
    Hare h;

    Race() {}

    void printTrack() {
        for (int i = 1; i <= 70; i++) {
            if (i == t.pos && i == h.pos)
                cout << "B";
            else if (i == t.pos)
                cout << "T";
            else if (i == h.pos)
                cout << "H";
            else
                cout << ".";
        }
        cout << endl;
    }

    void start() {
        while (true) {
            t.move();
            h.move();
            printTrack();

            if (t.pos == 70 && h.pos < 70) {
                cout << "TORTOISE WINS!" << endl;
                break;
            }
            if (h.pos == 70 && t.pos < 70) {
                cout << "HARE WINS!" << endl;
                break;
            }
            if (t.pos == 70 && h.pos == 70) {
                cout << "TIE!" << endl;
                break;
            }
        }
    }
};

int main() {
    srand(time(0));
    Race r;
    r.start();
    return 0;
}
