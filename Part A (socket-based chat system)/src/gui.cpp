#include <iostream>
#include <cstdlib>
#include <unistd.h>

using namespace std;

void clearScreen() {
    system("cls"); 
}

void printTitle() {
    cout << "\033[1;36m";  // Cyan color
    cout << "=====================================\n";
    cout << "       🖥️  OS PROJECT MENU GUI       \n";
    cout << "=====================================\n";
    cout << "\033[0m";   // Reset color
}

int main() {
    int choice;

    while (true) {
        clearScreen();
        printTitle();

        cout << "\033[1;33m";  // Yellow
        cout << "1) Chat Using Sockets\n";
        cout << "0) Exit\n";
        cout << "\033[0m";   // Reset

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                system("server.exe");
                system("client.exe");
                break;

    

            case 0:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice! Press Enter...";
                cin.ignore();
                cin.get();
        }
    }

    return 0;
}