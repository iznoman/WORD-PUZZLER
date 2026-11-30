#include <iostream>
#include <string>
#include <limits>
#include <cctype>
using namespace std;


void builtInWords()
{
    string words[6] = {"HAPPY", "CHEERFUL", "CHIPPER", "EFFERVESCENT", "JAUNTY", "JOLLY"};
    cout << '\n'
         << "--- BUILT-IN WORDS ----" << std::endl;
    for (int i = 0; i < 6; i++)
    {
        cout << i + 1 << ") " << words[i] << std::endl;
    }
}


bool validWord(string word)
{
    int count = 0;
    int i = 0;

    if (word.length() == 0)
    {
        return false;
    }

    while (i < word.length())
    {
        if ((word[i] >= 65 && word[i] <= 90) ||
            (word[i] >= 97 && word[i] <= 122))
        {
            count++;
            i++;
        }
        else
        {
            return false;
        }
    }

    if (count < 3)
    {
        return false;
    }
    return true;
}


string toUpperCase(string word)
{
    string uppercase = "";
    for (int i = 0; i < word.length(); i++)
    {
        if (word[i] >= 97 && word[i] <= 122)
        {
            word[i] = word[i] - 32;
            uppercase += word[i];
        }
        else
            uppercase += word[i];
    }
    return uppercase;
}


void customWords()
{
    int maxWords;
    bool isValid = true;
    do
    {
        cout << "Enter the number of words: " << std::endl;
        if (!(cin >> maxWords) ||
            (maxWords < 6 || maxWords > 10) ||
            (!isspace(cin.peek()) && cin.peek() != EOF))
        {
            cout << "Invalid Choice" << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else
            isValid = false;

    } while (isValid);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string words[10]{};
    string finalWords[10]{};
    int i = 0;
    while (i < maxWords)
    {
        cout << "Enter the WORD: " << i + 1 << std::endl;
        getline(cin, words[i]);
        if (validWord(words[i]))
        {
            finalWords[i] = toUpperCase(words[i]);
            i++;
        }
        else
        {
            cout << "Invalid Word Please enter valid word" << std::endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
    }

    cout << "--- CUSTOM WORDS ----" << std::endl;
    for (int i = 0; i < maxWords; i++)
    {
        cout << i + 1 << ") " << finalWords[i] << std::endl;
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