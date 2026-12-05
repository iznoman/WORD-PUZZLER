
#include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include <iomanip>
#include <cstdlib>

using namespace std;


int rows()
{
    bool isValid = true;
    int row;

    do
    {
        cout << "Enter the number of rows (12-20): ";

        if (!(cin >> row) ||
            row < 12 || row > 20 ||
            (!isspace(cin.peek()) && cin.peek() != EOF))
        {
            cout << "Invalid number of rows!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else
        {
            isValid = false;
        }

    } while (isValid);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return row;
}

int cols()
{
    bool isValid = true;
    int col;

    do
    {
        cout << "Enter the number of columns (12-20): ";

        if (!(cin >> col) ||
            col < 12 || col > 20 ||
            (!isspace(cin.peek()) && cin.peek() != EOF))
        {
            cout << "Invalid number of columns!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else
        {
            isValid = false;
        }

    } while (isValid);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return col;
}



void builtInWords(string word[])
{
    string words[6] =
    {
        "HAPPY",
        "CHEERFUL",
        "CHIPPER",
        "EFFERVESCENT",
        "JAUNTY",
        "JOLLY"
    };

    cout << "\n--- BUILT-IN WORDS ---\n";

    for (int i = 0; i < 6; i++)
    {
        word[i] = words[i];
        cout << i + 1 << ") " << words[i] << endl;
    }
}

bool validWord(string word, int maxLength)
{
    if (word.length() == 0)
        return false;

    int count = 0;

    for (int i = 0; i < word.length(); i++)
    {
        if ((word[i] >= 'A' && word[i] <= 'Z') ||
            (word[i] >= 'a' && word[i] <= 'z'))
        {
            count++;
        }
        else
        {
            return false;
        }
    }

    return count >= 3 && count <= maxLength;
}

string toUpperCase(string word)
{
    for (int i = 0; i < word.length(); i++)
    {
        if (word[i] >= 'a' && word[i] <= 'z')
        {
            word[i] = word[i] - 32;
        }
    }

    return word;
}

bool isUnique(string word, string words[], int count)
{
    for (int i = 0; i < count; i++)
    {
        if (word == words[i])
            return false;
    }

    return true;
}

void customWords(string word[], int maxLength, int &count)
{
    int maxWords;
    bool isValid = true;

    do
    {
        cout << "Enter the number of words (6-10): ";

        if (!(cin >> maxWords) ||
            maxWords < 6 || maxWords > 10 ||
            (!isspace(cin.peek()) && cin.peek() != EOF))
        {
            cout << "Invalid choice!\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else
        {
            isValid = false;
        }

    } while (isValid);

    count = maxWords;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string finalWords[10]{};

    int i = 0;

    while (i < maxWords)
    {
        string inputWord;

        cout << "Enter word " << i + 1 << ": ";
        getline(cin, inputWord);

        if (!validWord(inputWord, maxLength))
        {
            cout << "Invalid word. Try again.\n";
            continue;
        }

        string upper = toUpperCase(inputWord);

        if (!isUnique(upper, finalWords, i))
        {
            cout << "Word already exists. Try again.\n";
            continue;
        }

        finalWords[i] = upper;
        i++;
    }

    cout << "\n--- CUSTOM WORDS ---\n";

    for (int i = 0; i < maxWords; i++)
    {
        word[i] = finalWords[i];
        cout << i + 1 << ") " << word[i] << endl;
    }
}



void createGrid(char grid[20][20], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            grid[i][j] = '-';
        }
    }
}

void displayGrid(char grid[20][20], int rows, int cols)
{
    cout << "     ";

    for (int j = 0; j < cols; j++)
    {
        cout << setw(4) << j + 1;
    }

    cout << '\n';

    for (int i = 0; i < rows; i++)
    {
        cout << setw(4) << i + 1 << " ";

        for (int j = 0; j < cols; j++)
        {
            cout << setw(4) << grid[i][j];
        }

        cout << '\n';
    }
}

void fillGrid(char grid[20][20], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (grid[i][j] == '-')
            {
                grid[i][j] = 'A' + rand() % 26;
            }
        }
    }
}



bool isValidPlacement(char grid[20][20], int rows, int cols,
                      string word, int startRow, int startCol,
                      int rowChange, int colChange)
{
    for (int i = 0; i < word.length(); i++)
    {
        int row = startRow + i * rowChange;
        int col = startCol + i * colChange;

        if (row < 0 || row >= rows ||
            col < 0 || col >= cols)
        {
            return false;
        }

        if (grid[row][col] != '-' &&
            grid[row][col] != word[i])
        {
            return false;
        }
    }

    return true;
}

void placeWord(char grid[20][20], string word,
               int startRow, int startCol,
               int rowChange, int colChange)
{
    for (int i = 0; i < word.length(); i++)
    {
        int row = startRow + i * rowChange;
        int col = startCol + i * colChange;

        grid[row][col] = word[i];
    }
}



void getDirection(int &rowChange, int &colChange)
{
    int direction = 1 + rand() % 8;

    switch (direction)
    {
        case 1:
            rowChange = -1;
            colChange = -1;
            break;

        case 2:
            rowChange = -1;
            colChange = 0;
            break;

        case 3:
            rowChange = -1;
            colChange = 1;
            break;

        case 4:
            rowChange = 0;
            colChange = -1;
            break;

        case 5:
            rowChange = 0;
            colChange = 1;
            break;

        case 6:
            rowChange = 1;
            colChange = -1;
            break;

        case 7:
            rowChange = 1;
            colChange = 0;
            break;

        case 8:
            rowChange = 1;
            colChange = 1;
            break;
    }
}

void sortWords(string words[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - 1 - i; j++)
        {
            if (words[j].length() < words[j + 1].length())
            {
                string temp = words[j];

                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}



void placeWords(char grid[20][20], int rows, int cols,
                string words[], int count,
                int startRows[], int startCols[],
                int endRows[], int endCols[],
                bool placed[])
{
    int directions[8][2] =
    {
        {-1,-1}, {-1,0}, {-1,1},
        {0,-1},           {0,1},
        {1,-1},  {1,0},   {1,1}
    };

    for (int i = 0; i < count; i++)
    {
        placed[i] = false;

       
        for (int attempt = 0; attempt < 200 && !placed[i]; attempt++)
        {
            int startRow = rand() % rows;
            int startCol = rand() % cols;

            int rowChange, colChange;

            getDirection(rowChange, colChange);

            if (isValidPlacement(grid, rows, cols, words[i],
                                 startRow, startCol,
                                 rowChange, colChange))
            {
                placeWord(grid, words[i], startRow, startCol,
                          rowChange, colChange);

                startRows[i] = startRow;
                startCols[i] = startCol;

                endRows[i] =
                    startRow + (words[i].length() - 1) * rowChange;

                endCols[i] =
                    startCol + (words[i].length() - 1) * colChange;

                placed[i] = true;
            }
        }

       
        for (int r = 0; r < rows && !placed[i]; r++)
        {
            for (int c = 0; c < cols && !placed[i]; c++)
            {
                for (int d = 0; d < 8 && !placed[i]; d++)
                {
                    int rowChange = directions[d][0];
                    int colChange = directions[d][1];

                    if (isValidPlacement(grid, rows, cols, words[i],
                                         r, c, rowChange, colChange))
                    {
                        placeWord(grid, words[i], r, c,
                                  rowChange, colChange);

                        startRows[i] = r;
                        startCols[i] = c;

                        endRows[i] =
                            r + (words[i].length() - 1) * rowChange;

                        endCols[i] =
                            c + (words[i].length() - 1) * colChange;

                        placed[i] = true;
                    }
                }
            }
        }
    }
}

void displayWords(string words[], int count, bool placed[])
{
    string alphabetical[10];
    int total = 0;

    for (int i = 0; i < count; i++)
    {
        if (placed[i])
        {
            alphabetical[total] = words[i];
            total++;
        }
    }

    
    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - 1 - i; j++)
        {
            if (alphabetical[j] > alphabetical[j + 1])
            {
                string temp = alphabetical[j];
                alphabetical[j] = alphabetical[j + 1];
                alphabetical[j + 1] = temp;
            }
        }
    }

    cout << "\n--- WORDS TO FIND ---\n";

    for (int i = 0; i < total; i++)
    {
        cout << i + 1 << ") " << alphabetical[i] << '\n';
    }
}

void playGame(string words[], int count, int rows, int cols,
              int startRows[], int startCols[],
              int endRows[], int endCols[], bool placed[])
{
    bool found[10]{};
    int placedCount = 0;
    int foundCount = 0;

    for (int i = 0; i < count; i++)
        if (placed[i])
            placedCount++;

    if (placedCount == 0)
    {
        cout << "\nNo words were placed. Game over!\n";
        return;
    }

    cout << "\nEnter WORD startRow startCol endRow endCol\n";
    cout << "Example: HAPPY 2 3 2 7\n";
    cout << "Enter QUIT to stop.\n";

    while (foundCount < placedCount)
    {
        string guess;
        cout << "\nYour guess: ";
        cin >> guess;

        guess = toUpperCase(guess);

        if (guess == "QUIT")
            break;

        int sr, sc, er, ec;

        if (!(cin >> sr >> sc >> er >> ec))
        {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (sr < 1 || sr > rows || er < 1 || er > rows ||
            sc < 1 || sc > cols || ec < 1 || ec > cols)
        {
            cout << "Coordinates out of bounds!\n";
            continue;
        }

        bool correct = false;

        for (int i = 0; i < count; i++)
        {
            if (words[i] == guess && placed[i])
            {
                if (found[i])
                    cout << "Already found!\n";

                else if (sr == startRows[i] + 1 &&
                         sc == startCols[i] + 1 &&
                         er == endRows[i] + 1 &&
                         ec == endCols[i] + 1)
                {
                    found[i] = true;
                    foundCount++;
                    cout << "Correct! Word found.\n";
                }
                else
                    cout << "Incorrect coordinates!\n";

                correct = true;
                break;
            }
        }

        if (!correct)
            cout << "Word not found in puzzle!\n";
    }

    cout << "\n===== GAME SUMMARY =====\n";
    cout << "Placed words: " << placedCount << endl;
    cout << "Found words: " << foundCount << endl;
    cout << "Remaining words: " << placedCount - foundCount << endl;
}

int main()
{
    cout << "==== WORD SEARCH CHALLENGE ====\n";

    int choice;

    do
    {
        cout << "\n1) Built-in Words\n";
        cout << "2) Custom Words\n";
        cout << "0) EXIT\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        if (choice < 0 || choice > 2)
        {
            cout << "Invalid choice!\n";
        }

    } while (choice < 0 || choice > 2);

    if (choice == 0)
    {
        cout << "Good Bye!\n";
        return 0;
    }

    int row = rows();
    int col = cols();

    int maxLength = (row < col) ? row : col;

    string words[10];
    int count = 0;

    if (choice == 1)
    {
        count = 6;
        builtInWords(words);
    }
    else
    {
        customWords(words, maxLength, count);
    }

   
    sortWords(words, count);

   
    char grid[20][20]{};
    createGrid(grid, row, col);

    int startRows[10]{};
    int startCols[10]{};
    int endRows[10]{};
    int endCols[10]{};
    bool placed[10]{};

   
    int seed;

    cout << "\nEnter random seed: ";
    cin >> seed;

    srand(seed);


    placeWords(grid, row, col, words, count,startRows, startCols,endRows, endCols, placed);

    
    fillGrid(grid, row, col);

    
    cout << "\n--- WORD SEARCH GRID ---\n";
    displayGrid(grid, row, col);
    displayWords(words, count, placed);
    playGame(words, count, row, col,startRows, startCols, endRows, endCols, placed);

    return 0;
}
