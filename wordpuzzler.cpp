#include <iostream>
#include <string>
using namespace std;
void builtInWords()
{
    string builtInWords[6] = {"HAPPY", "CHEERFUL", "CHIPPER", "EFFERVESCENT", "JAUNTY", "JOLLY"};
    cout << '\n'
         << "--- BUILT-IN WORDS ----" << std::endl;
    for (int i = 0; i < 6; i++)
    {
        cout << i + 1 << ") " << builtInWords[i] << std::endl;
    }
}
void customWords()
{
    int maxWords;
AGAIN:
    cout << "Enter the number of words: " << std::endl;
    if (!(cin >> maxWords) || (maxWords < 6 || maxWords > 10))
    {
        cout << "Invalid Choice" << std::endl;
        goto AGAIN;
    }

    string customWords[10]{};

    for (int i = 0; i < maxWords; i++)
    {
        cout << "Enter the WORD: " << i + 1 << std::endl;
        cin >> customWords[i];
    }
    
    cout<< "--- CUSTOM WORDS ----" << std::endl;
    for (int i = 0; i < maxWords; i++)
    {
        cout << i + 1 << ") " << customWords[i] << std::endl;
    }
}
int main()
{
    bool validChoice = true;

    while (validChoice)
    {
        cout << "==== WORD PUZZLER GAME ===" << std::endl;
        cout << "\n1)Bulit-in Words" << std::endl;
        cout << "2)Custome Words" << std::endl;
        cout << "0)EXIT" << std::endl;
        int choice;
        cout << "Enter a choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            builtInWords();
            validChoice = false;
            break;
        case 2:
            customWords();
            validChoice = false;
            break;
        case 0:
            validChoice = false;
            cout << "Good Bye" << std::endl;
            break;
        default:
            cout << "Invalid Choice!" << std::endl;
        }
    }
    return 0;
}