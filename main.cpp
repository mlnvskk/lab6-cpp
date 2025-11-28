#include <iostream>
#include "guess_coroutine.h"

int main() {
    cout << "Гра \"Вгадай число\" (1-100)" << endl;
    cout << "Спробуйте вгадати число." << endl;

    GuessCoroutine game = guess_game();
    game.start();

    int attempts = 0;
    int answer = -2;

    while (answer != 0) {
        int guess;
        cout << "Ваш варіант: ";
        if (!(cin >> guess)) {
            cout << "Некоректне введення, завершення гри." << endl;
            return 0;
        }

        attempts++;
        answer = game.send(guess);

        cout << "Відповідь сопрограми: " << answer << endl;

        if (answer == -1) {
            cout << "Загадане число більше." << endl;
        } 
        else if (answer == 1) {
            cout << "Загадане число менше." << endl;
        } 
        else {
            cout << "Ви вгадали за " << attempts << " спроб!" << endl;
        }
    }

    cout << "Гру завершено." << endl;
    return 0;
}
