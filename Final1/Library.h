#pragma once
#include <iostream>
#include <string>
#include <fstream>
using std::cout;
using std::cin;
using std::ifstream;
using std::fstream;
using std::ios_base;
using std::endl;
using std::string;
using std::getline;
using std::swap;
const string path = "data.txt";

enum Type {
	BOOK = 1, NEWSPAPER, MAGAZINE
};

const size_t SIZE = 50;

struct Item {
	Type type;
	int year;
	char name[SIZE]{ };
	char author[SIZE]{'\0'};
	char genre[SIZE]{'\0' };
};

void addItem(Item*& library, size_t& size, Item item);

void editItem(Item& item);

void fillLibrary(Item*& library, size_t& size, const size_t& count);

void deleteItem(Item*& library, size_t& size, const size_t& index);

string getTyte(Type type);

void printItems(const Item* library, const size_t& size);

void printItem(const Item& item);

void read(Item*& library, size_t& size);

void save(Item*& library, size_t& size);

bool isEqual(const char* a, const char* b);

int compareNames(const char* a, const char* b);

void sortLibrary(Item* library, size_t size);

void findBookName(const Item* library, size_t size, const char* name);

void findBookAuthor(const Item* library, size_t size, const char* author);

void findBookGenre(const Item* library, size_t size, const char* genre);

void findtMagazinesByName(const Item* library, size_t size, const char* name, int year);

void findtMagazinesByYear(const Item* library, size_t size, int year);

void deleteBookAuthor(Item* library, size_t& size, const char* genre);

void deleteBookGenre(Item* library, size_t& size, const char* genre);

void countBookGenre(const Item* library, size_t size, const char* genre);

void deleteNewspapersByYear(Item*& library, size_t& size, int year);