#include <iostream>
#include"Library.h"
using namespace std;
int main() {
	Library lib;
	while (true) {
		cout << "What we`re doing? \n"
            << "1. Add book\n"
            << "2. Add visitor\n"
            << "3. List all books\n"
            << "4. Find by title\n"
            << "5. Find by author\n"
            << "6. Find by genre\n"
            << "7. Give book\n"
            << "8. Return book\n"
            << "9. Most active visitor\n"
            << "0. Exit\n"
            << "Choice: ";

        string choice;
        getline(cin, choice);

        if (choice == "1") lib.addBook();
        else if (choice == "2") lib.addVisitor();
        else if (choice == "3") lib.listBooks();
        else if (choice == "4") lib.findByTitle();
        else if (choice == "5") lib.findByAuthor();
        else if (choice == "6") lib.findByGenre();
        else if (choice == "7") lib.giveBook();
        else if (choice == "8") lib.returnBook();
        else if (choice == "9") lib.mostActiveVisitor();
        else if (choice == "0") break;
        else cout << "Invalid choice!\n";
    }
}