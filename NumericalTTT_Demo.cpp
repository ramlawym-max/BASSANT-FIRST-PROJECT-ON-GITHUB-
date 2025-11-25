//#include <iostream>
//#include "BoardGame_Classes.h"
//#include "NumericalTTT_Classes.h"
//using namespace std;
//
//int main() {
//  
//    NumericalTTT_Board* board = new NumericalTTT_Board();
//    NumericalTTT_UI* ui = new NumericalTTT_UI();
//
//    NumericalTTT_Player* p1 = new NumericalTTT_Player("Player1", 1, board);
//    NumericalTTT_Player* p2 = new NumericalTTT_Player("Player2", 2, board);
//
//    GameManager<int> game(board, p1, p2, ui);
//
//    game.run();
//
//    
//    delete ui;
//    delete p1;
//    delete p2;
//    delete board;
//
//    return 0;
//}



#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
//#include "XO_Classes.h"  <-- حذفناه
#include "BoardGame_Classes.h"
#include "NumericalTTT_Classes.h" // Numerical Tic-Tac-Toe

using namespace std;

int main() {
    srand(static_cast<unsigned int>(time(0)));

    while (true) {
        cout << "\n======= Welcome to FCAI Games Hub =======\n";
        cout << "1. Play X-O (Tic-Tac-Toe)\n";
        cout << "2. Play Numerical Tic-Tac-Toe\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (choice == 1) {
            cout << "X-O Game temporarily disabled (XO_Classes.h removed).\n";
        }
        else if (choice == 2) {
            // Numerical Tic-Tac-Toe
            NumericalTTT_Board* board = new NumericalTTT_Board();
            NumericalTTT_UI* ui = new NumericalTTT_UI();

            NumericalTTT_Player* p1 = new NumericalTTT_Player("Player1", 1, board);
            NumericalTTT_Player* p2 = new NumericalTTT_Player("Player2", 2, board);

            GameManager<int> game(board, p1, p2, ui);
            game.run();

            delete board;
            delete ui;
            delete p1;
            delete p2;
        }
        else if (choice == 3) {
            cout << "Exiting. Goodbye.\n";
            break;
        }
        else {
            cout << "Invalid choice, please try again.\n";
        }

        cout << "\nReturn to menu? (y/n): ";
        char again;
        cin >> again;
        if (!(again == 'y' || again == 'Y')) {
            cout << "Thanks for playing! Goodbye.\n";
            break;
        }
    }

    return 0;
}
