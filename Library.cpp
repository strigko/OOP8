#include "Library.h"

Visitor::Visitor() : name(""), id(""), booksTaken(0) {}
Visitor::Visitor(string n, string i) : name(n), id(i), booksTaken(0) {}
string Visitor::getName() const { return name; }
string Visitor::getId() const { return id; }
int Visitor::getBooksTaken() const { return booksTaken; }
void Visitor::incrementBooksTaken() { booksTaken++; }

Book::Book() : title(""), author(""), genre(""), onHands(false), takenBy(nullptr) {}
Book::Book(string t, string a, string g) : title(t), author(a), genre(g), onHands(false), takenBy(nullptr) {}
string Book::getTitle() const { return title; }
string Book::getAuthor() const { return author; }
string Book::getGenre() const { return genre; }
bool Book::isOnHands() const { return onHands; }
Visitor* Book::getTakenBy() const { return takenBy; }

void Book::giveTo(Visitor* v)
{
	onHands = true;
	takenBy = v;
	if (v) v->incrementBooksTaken();
}

void Book::returnBack()
{
	onHands = false;
	takenBy = nullptr;
}

void Book::printInfo() const
{
	cout << title << " | " << author << " | " << genre;
	if (onHands && takenBy)
		cout << " |  Taken by: " << takenBy->getName() << " (" << takenBy->getId() << " )";
	else
		cout << " |  Available";
	cout << "\n";
}

Library::Library() : bookCount(0), visitorCount(0) {}

Visitor* Library::findVisitorById(const string& id) 
{
	for (int i = 0; i < visitorCount; i++) {
		if (visitors[i].getId() == id) return &visitors[i];
	}
	return nullptr;
}

void Library::addBook()
{
	if (bookCount >= maxBooks) 
	{
		cout << "Library is full!\n";
		return;
	}
	string t, a, g;
	cout << "Enter title: "; getline(cin, t);
	cout << "Enter author: "; getline(cin, a);
	cout << "Enter genre: "; getline(cin, g);
	books[bookCount++] = Book(t, a, g);
	cout << "Book added!\n";
}

void Library::addVisitor() 
{
	if (visitorCount >= maxVisitors) {
		cout << "Too many visitors!\n";
		return;
	}
	string n, i;
	cout << "Enter name: "; getline(cin, n);
	cout << "Enter ID: "; getline(cin, i);
	visitors[visitorCount++] = Visitor(n,i);
	cout << "Visitor added!\n";
}

void Library::listBooks() const
{
	for (int i = 0; i < bookCount; i++) {
		books[i].printInfo();
	}
}

void Library::findByTitle() const
{
	string q;
	cout << "Enter title: "; getline(cin, q);
	for (int i = 0; i < bookCount; i++) {
		if (books[i].getTitle() == q) {
			books[i].printInfo();
			return;
		}
	}
	cout << "Not found\n";
}

void Library::findByAuthor() const
{
	string q;
	cout << "Enter author: "; getline(cin, q);
	for (int i = 0; i < bookCount; i++) {
		if (books[i].getAuthor() == q)
			cout << books[i].getTitle() << " | " << books[i].getGenre() << "\n";
	}
}

void Library::findByGenre() const
{
	string q;
	cout << "Enter genre: "; getline(cin, q);
	for (int i = 0; i < bookCount; i++) {
		if (books[i].getGenre() == q)
			cout << books[i].getTitle() << " | " << books[i].getAuthor() << "\n";
	}
}

void Library::giveBook()
{
	string title, id;
	cout << "Enter book title: "; getline(cin, title);
	cout << "Enter visitor id: "; getline(cin, id);

	Visitor* v = findVisitorById(id);
	if (!v) { cout << "Visitor not found\n"; return; }

	int cnt = 0;
	for (int i = 0; i < bookCount; i++) {
		if (books[i].getTakenBy() == v) cnt++;
	}
	if (cnt >= 3) {
		cout << "Visitor already has 3 books!\n";
		return;
	}

	for (int i = 0; i < bookCount; i++) {
		if (books[i].getTitle() == title && !books[i].isOnHands()) {
			books[i].giveTo(v);
			cout << "Book given!\n";
			return;
		}
	}
	cout << "Book not available\n";
}

void Library::returnBook()
{
	string title;
	cout << "Enter book title: "; getline(cin, title);
	for (int i = 0; i < bookCount; i++) {
		if (books[i].getTitle() == title && books[i].isOnHands()) {
			books[i].returnBack();
			cout << "Returned!\n";
			return;
		}
	}
	cout << "Book not found on hands\n";
}

void Library::mostActiveVisitor() const
{
	if (visitorCount == 0) {
		cout << "No visitors.\n";
		return;
	}
	const Visitor* best = &visitors[0];
	for (int i = 1; i < visitorCount; i++) {
		if (visitors[i].getBooksTaken() > best->getBooksTaken()) {
			best = &visitors[i];
		}
	}
	cout << "Most active: " << best->getName() << " (" << best->getId() << "), took " << best->getBooksTaken() << " books total\n";
}


