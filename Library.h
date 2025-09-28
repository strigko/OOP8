#pragma once
#include <iostream>
#include <string>
using namespace std;

const int maxBooks = 100;
const int maxVisitors = 100;

class Visitor {
	string name;
	string id;
	int booksTaken;
public:
	Visitor();
	Visitor(string n, string i);
	string getName() const;
	string getId() const;
	int getBooksTaken() const;
	void incrementBooksTaken();
};

class Book {
	string title;
	string author;
	string genre;
	bool onHands;
	Visitor* takenBy;
public:
	Book();
	Book(string t, string a, string g);
	string getTitle() const;
	string getAuthor() const;
	string getGenre() const;
	bool isOnHands() const;
	Visitor* getTakenBy() const;
	void giveTo(Visitor* v);
	void returnBack();
	void printInfo() const;
};

class Library
{
	Book books[maxBooks];
	Visitor visitors[maxVisitors];
	int bookCount;
	int visitorCount;
public:
	Library();

	void addBook();
	void addVisitor();
	void listBooks() const;
	void findByTitle() const;
	void findByAuthor() const;
	void findByGenre() const;
	void giveBook();
	void returnBook();
	void mostActiveVisitor() const;

	Visitor* findVisitorById(const string& id);
	
};

