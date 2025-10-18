#include "Library.h"

void addItem(Item*& library, size_t& size, Item item)
{
	Item* tmp = new Item[size + 1];
	for (size_t i = 0; i < size; i++) {
		tmp[i] = library[i];
	}
	tmp[size] = item;
	size++;
	delete[] library;
	library = tmp;
}

void editItem(Item& item)
{
	int type;
	while (true) {
		cout << R"(
		select type:
			1 - Book
			2 - Newspaper
			3 - Magazine
		Enter )";
		cin >> type;
		if (type == 1 or type == 2 or type == 3) {
			break;
		}
	}

	cin.clear();
	cin.ignore();
	cout << R"(
	Enter name: )";
	cin.getline(item.name, SIZE);
	cout << R"(
	Enter year: )";
	cin >> item.year;
	cin.clear();
	cin.ignore();
	switch (type)
	{
	case Type::BOOK:
		item.type = Type::BOOK;
		cout << R"(
	Enter author: )";
		cin.getline(item.author, SIZE);
		cout << R"(
	Enter genre: )";
		cin.getline(item.genre, SIZE);
		break;
	case Type::NEWSPAPER:
		item.type = Type::NEWSPAPER;
		break;
	case Type::MAGAZINE:
		item.type = Type::MAGAZINE;
		break;
	}
}

void fillLibrary(Item*& library, size_t& size, const size_t& count)
{
	for (size_t i = 0; i < count; i++) {
		Item tmp;
		editItem(tmp);
		addItem(library, size, tmp);
	}
}

void deleteItem(Item*& library, size_t& size, const size_t& id)
{
	Item* tmp = new Item[--size];
	for (size_t i = 0; i < size; i++)
	{
		if (i < id) {
			tmp[i] = library[i];
		}
		else {
			tmp[i] = library[i + 1];
		}
	}
	delete[] library;
	library = tmp;
}

string getTyte(Type type)
{
	switch (type)
	{
	case BOOK: 
		return "Book";
	case NEWSPAPER:
		return "Newspaper";
	case MAGAZINE:
		return "Magazine";
	}
}

void printItem(const Item& item)
{
	cout << "======================" << getTyte(item.type) << "======================" << endl;
	cout << "\t Title		:: " << item.name << endl;
	if (item.type == Type::BOOK) {
		cout << "\t Author		:: " << item.author << endl;
		cout << "\t Genre		:: " << item.genre << endl;
	}
	cout << "\t Year		:: " << item.year << endl;
}

void printItems(const Item* library, const size_t& size)
{
	for (size_t i = 0; i < size; i++)
	{
		printItem(library[i]);
	}
}

void read(Item*& library, size_t& size)
{
	ifstream file(path, ios_base::binary);
	if (!file.is_open())
		return;

	file.seekg(0, ios_base::end);
	size = file.tellg() / sizeof(Item);
	file.seekg(0, ios_base::beg);

	library = new Item[size];
	for (size_t i = 0; i < size; i++)
	{
		file.read((char*)&library[i], sizeof(Item));
	}
	file.close();
}

void save(Item*& library, size_t& size)
{
	fstream file(path, ios_base::out | ios_base::binary);
	if (!file.is_open())
		return;
	for (size_t i = 0; i < size; i++)
	{
		file.write((char*)&library[i], sizeof(Item));
	}
	file.close();
}

bool isEqual(const char* a, const char* b)
{
	int i = 0;
	while (a[i] != '\0' and b[i] != '\0') {
		if (a[i] != b[i])
		{
			return false;
		}
		i++;
	}
	return a[i] == b[i];
}

int compareNames(const char* a, const char* b)
{
	int i = 0;
	while (a[i] != '\0' and b[i] != '\0') {
		if (a[i] < b[i])
			return 0;
		if (a[i] > b[i])
			return 1;
		i++;
	}
	if (a[i] == '\0' and b[i] == '\0')
		return 0;
	if (a[i] == '\0') 
		return 0;
	return 1;
}

void sortLibrary(Item* library, size_t size)
{
	for (size_t i = 0; i < size - 1; i++) {
		for (size_t j = 0; j < size - i - 1; j++) {
			if (library[j].type > library[j + 1].type or (library[j].type == library[j + 1].type and compareNames(library[j].name, library[j + 1].name) > 0)) {
				swap(library[j], library[j + 1]);
			}
		}
	}
}

void findBookName(const Item* library, size_t size, const char* name)
{
	bool found = false;
	for (size_t i = 0; i < size; i++) {
		if (library[i].type == BOOK and isEqual(library[i].name, name)) {
			printItem(library[i]);
			found = true;
		}
	}
	if (!found)
	{
		cout << "Book not found!\n";
	}
}

void findBookAuthor(const Item* library, size_t size, const char* author)
{
	bool found = false;
	for (size_t i = 0; i < size; i++) {
		if (library[i].type == BOOK and isEqual(library[i].author, author)) {
			printItem(library[i]);
			found = true;
		}
	}
	if (!found)
	{
		cout << "Book not found!\n";
	}
}

void findBookGenre(const Item* library, size_t size, const char* genre)
{
	bool found = false;
	for (size_t i = 0; i < size; i++) {
		if (library[i].type == BOOK and isEqual(library[i].genre, genre)) {
			printItem(library[i]);
			found = true;
		}
	}
	if (!found)
	{
		cout << "Book not found!\n";
	}
}

void findtMagazinesByName(const Item* library, size_t size, const char* name, int year)
{
	bool found = false;
	cout << "\nMagazines from " << year << ":";
	for (size_t i = 0; i < size; i++) {
		if (library[i].type == MAGAZINE and library[i].year == year and isEqual(library[i].name, name))
			printItem(library[i]);
	}
	if (!found)
	{
		cout << "weren't not found!\n";
	}
}

void findtMagazinesByYear(const Item* library, size_t size, int year)
{
	bool found = false;
	cout << "\nMagazines from " << year << ": ";
	for (size_t i = 0; i < size; i++) {
		if (library[i].type == MAGAZINE and library[i].year == year)
			printItem(library[i]);
	}
	if (!found)
	{
		cout << " weren't not found!\n";
	}
}

void deleteBookAuthor(Item* library, size_t& size, const char* author)
{
	bool found = false;
	for (size_t i = 0; i < size; i++) {
		if (library[i].type == BOOK and isEqual(library[i].author, author)) {
			deleteItem(library, size, i);
			found = true;
		}
	}
	if (!found)
	{
		cout << "Book not found!\n";
	}
}

void deleteBookGenre(Item* library, size_t& size, const char* genre)
{
	bool found = false;
	for (size_t i = 0; i < size; i++) {
		if (library[i].type == BOOK and isEqual(library[i].genre, genre)) {
			deleteItem(library, size, i);
			found = true;
		}
	}
	if (!found)
	{
		cout << "Book not found!\n";
	}
}

void countBookGenre(const Item* library, size_t size, const char* genre)
{
	bool found = false;
	int count = 0;
	for (size_t i = 0; i < size; i++) {
		if (library[i].type == BOOK and isEqual(library[i].genre, genre)) {
			count++;
			found = true;
		}
	}
	if (!found)
	{
		cout << "Book not found!\n";
	}
	else
		cout << "Books in genre " << genre << count << endl;
}

void deleteNewspapersByYear(Item*& library, size_t& size, int year)
{
	size_t i = 0;
	while (i < size) {
		if (library[i].type == NEWSPAPER and library[i].year == year)
		{
			deleteItem(library, size, i);
		}
		else
		{
			i++;
		}
	}
}