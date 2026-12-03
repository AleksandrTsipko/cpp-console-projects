#include <iostream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

const int CODE_LEN = 5;
const int MAXGUESS = 10;

void Select_Secret(char secnum[])
{
    const char secnum1[] = "84632";
    const char secnum2[] = "47385";
    const char secnum3[] = "16420";
    const char secnum4[] = "92601";
    const char secnum5[] = "36147";
    const char secnum6[] = "73901";

    int r = rand() % 6;
    switch (r)
    {
    case 0:
        strcpy(secnum, secnum1);
        break;
    case 1:
        strcpy(secnum, secnum2);
        break;
    case 2:
        strcpy(secnum, secnum3);
        break;
    case 3:
        strcpy(secnum, secnum4);
        break;
    case 4:
        strcpy(secnum, secnum5);
        break;
    case 5:
        strcpy(secnum, secnum6);
        break;
    }
}

void Evaluate_Guess(const char secnum[], const char guess[], char resp[])
{
    bool secUsed[CODE_LEN] = { false, false, false, false, false };
    bool guessUsed[CODE_LEN] = { false, false, false, false, false };
    int resppos = 0;

    // Pass 1: exact digit in exact position ('B')
    for (int i = 0; i < CODE_LEN; i++)
    {
        if (secnum[i] == guess[i])
        {
            resp[resppos++] = 'B';
            secUsed[i] = true;
            guessUsed[i] = true;
        }
    }

    // Pass 2: correct digit in wrong position ('W')
    for (int i = 0; i < CODE_LEN; i++)
    {
        if (!secUsed[i])
        {
            for (int j = 0; j < CODE_LEN; j++)
            {
                if (!guessUsed[j] && secnum[i] == guess[j])
                {
                    resp[resppos++] = 'W';
                    guessUsed[j] = true;
                    break;
                }
            }
        }
    }

    // Pad remaining positions with '_'
    while (resppos < CODE_LEN)
    {
        resp[resppos++] = '_';
    }
    resp[CODE_LEN] = '\0';
}

bool Ask_Play_Again()
{
    char answer[16];
    cout << "\nWant to play one more time?"
         << "\nType y for yes\nType n for no"
         << "\nAnswer: ";
    if (!(cin >> setw(16) >> answer))
    {
        return false;
    }
    return (strcmp(answer, "y") == 0 || strcmp(answer, "Y") == 0);
}

int main()
{
    srand(static_cast<unsigned int>(time(0)));

    char secnum[CODE_LEN + 1];
    char guess[64];
    char resp[CODE_LEN + 1];
    int attempt = 0;
    bool quit = false;

    Select_Secret(secnum);

    cout << "Welcome to the Mastermind game!"
         << "\nResponse characters:"
         << "\nB: correct digit in correct position"
         << "\nW: correct digit in incorrect position"
         << "\n_: incorrect digit\n"
         << "\nOrder of response characters does not necessarily match digits!"
         << "\nGood Luck!"
         << "\n!You got " << MAXGUESS << " attempts!\n";

    while (!quit)
    {
        if (attempt == MAXGUESS)
        {
            cout << "\nYou have wasted all your attempts!"
                 << "\nYou have lost! The secret number was: " << secnum << "\n";
            if (Ask_Play_Again())
            {
                Select_Secret(secnum);
                attempt = 0;
            }
            else
            {
                cout << "Bye bye!\n";
                quit = true;
            }
        }
        else
        {
            cout << "\nEnter a 5-digit guess (q to quit): ";
            if (!(cin >> setw(64) >> guess))
            {
                break;
            }

            if (strcmp(guess, "q") == 0 || strcmp(guess, "Q") == 0)
            {
                cout << "You lost after " << attempt << " guesses. "
                     << "Thanks for playing! Better luck next time!\n";
                quit = true;
            }
            else if (strlen(guess) == CODE_LEN)
            {
                int nonDigits = 0;
                for (int i = 0; guess[i] != '\0'; i++)
                {
                    if (!(guess[i] >= '0' && guess[i] <= '9'))
                    {
                        nonDigits++;
                    }
                }

                if (nonDigits == 0)
                {
                    Evaluate_Guess(secnum, guess, resp);
                    attempt++;

                    if (strcmp(resp, "BBBBB") == 0)
                    {
                        cout << "\nYou won on try " << attempt << "! Congratulations!";
                        if (Ask_Play_Again())
                        {
                            Select_Secret(secnum);
                            attempt = 0;
                        }
                        else
                        {
                            cout << "Bye bye!\n";
                            quit = true;
                        }
                    }
                    else
                    {
                        cout << "\nOn try number: " << attempt << ", response: " << resp << "\n";
                    }
                }
                else
                {
                    cout << "Your guess must contain only digits. Guess again.\n";
                }
            }
            else
            {
                cout << "\nYour guess must be 5-digits long. Guess again.\n";
            }
        }
    }

    return 0;
}
