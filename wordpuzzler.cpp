#include <iostream>
using namespace std;

int main() 
{
    bool validChoice= true;
    
    while(validChoice){
        cout << "==== WORD PUZZLER GAME ===" << std::endl;
        cout << "\n1)Bulit-in Words" << std::endl;
        cout << "2)Custome Words" << std::endl;
        cout << "0)EXIT" << std::endl;
        int choice;
        cout << "Enter a choice: ";
        if(!(cin>>choice))
        {
            cout << "integer required!" << std::endl;
            continue;
        }

        switch(choice){
            case 1:validChoice=false; break;
            case 2: validChoice=false; break;
            case 0: validChoice=false; cout << "Good Bye" << std::endl;break;
            default: cout << "Invalid Choice!" << std::endl;
        }


    }
    return 0;
}