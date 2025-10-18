#include <iostream>
#include "Library.h"
using namespace std;

int main()
{
    Item* library = nullptr;
    size_t size = 0;
    read(library, size);
    int choice;

	do {
		cout << "=================================================" << endl;
		cout << "\t\tLIBRARY MENU" << endl;
		cout << "=================================================" << endl;
		cout << R"(
	1. Fill Library
	2. Delete Item by ID;
	3. Sort Library
	4. Print All Items
	5. Find Book by Name
	6. Find Book by Author
	7. Find Book by Genre
	8. Find Magazines by Name and Year
	9. Find Magazines by Year
	10. Count Books by Genre
	11. Delete Books by Author
	12. Delete Books by Genre
	13. Delete Newspapers by Year
	0. Exit and Save)";
		cout << "\nEnter choice: " << endl;
		cin >> choice;
		char buffer[SIZE];
		size_t id;
		size_t count;
		int year;

		switch (choice) {
		case 1: 
			cout << "How many items do you want to add? ";
			cin >> count;
			if (count > 0) {
				fillLibrary(library, size, count);
			}
			else {
				cout << "Invalid count.\n";
			}
			break;
		case 2:
			cout << "Enter ID of item to delete (0 to " << (size > 0 ? size - 1 : 0) << "): ";
			if (cin >> id and id < size) {
				deleteItem(library, size, id);
				cout << "Item id " << id << " deleted. ";
			}
			else {
				cout << "Invalid id ";
			}
			break;
		case 3:
			sortLibrary(library, size);
			break;
		case 4:
			printItems(library, size);
			break;
		case 5:
			cout << "Enter book name to find " << endl;
			cin.clear();
			cin.ignore();
			cin.getline(buffer, SIZE);
			findBookName(library, size, buffer);
			break;
		case 6:
			cout << "Enter author name to find " << endl;
			cin.clear();
			cin.ignore();
			cin.getline(buffer, SIZE);
			findBookAuthor(library, size, buffer);
			break;
		case 7:
			cout << "Enter genre to find " << endl;
			cin.clear();
			cin.ignore();
			cin.getline(buffer, SIZE);
			findBookGenre(library, size, buffer);
			break;
		case 8:
			cout << "Enter magazine name: " << endl;
			cin.clear();
			cin.ignore();
			cin.getline(buffer, SIZE);
			cout << "Enter year: ";
			if (cin >> year) {
				findtMagazinesByName(library, size, buffer, year);
			}
			else {
				cout << "Invalid year" << endl;
			}
			break;
		case 9:
			cout << "Enter year for magazines " << endl;
			if (cin >> year) {
				findtMagazinesByYear(library, size, year);
			}
			else {
				cout << "Invalid year " << endl;
			}
			break;
		case 10:
			cout << "Enter genre to count " << endl;
			cin.clear();
			cin.ignore();
			cin.getline(buffer, SIZE);
			countBookGenre(library, size, buffer);
			break;
		case 11:
			cout << "Enter author name to delete all books " << endl;
			cin.clear();
			cin.ignore();
			cin.getline(buffer, SIZE);
			deleteBookAuthor(library, size, buffer);
			break;
		case 12:
			cout << "Enter genre to delete all books " << endl;
			cin.clear();
			cin.ignore();
			cin.getline(buffer, SIZE);
			deleteBookGenre(library, size, buffer);
			break;
		case 13:
			cout << "Enter year to delete newspapers " << endl;
			if (cin >> year) {
				deleteNewspapersByYear(library, size, year);
			}
			else {
				cout << "Invalid year";
			}
			break;
		case 0:
			break;
		default:
			cout << "Invalid choice" << endl;
		}
	} while (choice != 0);

    save(library, size);
    delete[] library;
}
