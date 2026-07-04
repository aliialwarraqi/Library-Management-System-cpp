#include <iostream>
#include <vector>
#include <string>
#include <fstream>
using namespace std;

// STRUCT: Book
struct Book {
    int id;
    string title;
    string author;
    int totalCopies;
    int availableCopies;
};

// STRUCT: Member
struct Member {
    int id;
    string name;
};

// Global storage
vector<Book> books;
vector<Member> members;

int nextBookId = 1;
int nextMemberId = 1;
const int ALLOWED_DAYS = 7; // how many days you can keep a book before fines start

void addBook() {
    Book b;
    b.id = nextBookId;
    nextBookId = nextBookId + 1;

    cout << "\n Add New Book \n";
    cin.ignore();
    cout << "Title: ";
    getline(cin, b.title);
    cout << "Author: ";
    getline(cin, b.author);
    cout << "Number of copies: ";
    cin >> b.totalCopies;

    b.availableCopies = b.totalCopies;

    books.push_back(b);
    cout << "Book added! (ID: " << b.id << ")\n";
}

void addMember() {
    Member m;
    m.id = nextMemberId;
    nextMemberId = nextMemberId + 1;

    cout << "\n Add New Member \n";
    cin.ignore();
    cout << "Name: ";
    getline(cin, m.name);

    members.push_back(m);
    cout << "Member added! (ID: " << m.id << ")\n";
}

void searchBook() {
    cout << "\n Search Book \n";
    cin.ignore();
    cout << "Enter title (or part of it): ";
    string query;
    getline(cin, query);

    bool found = false;
    for (int i = 0; i < books.size(); i++) {
        if (books[i].title.find(query) != string::npos) {
            found = true;
            cout << "\n[ID " << books[i].id << "] " << books[i].title
                 << " by " << books[i].author << "\n";
            cout << "Copies available: " << books[i].availableCopies
                 << " / " << books[i].totalCopies << "\n";

            if (books[i].availableCopies > 0)
                cout << "Status: AVAILABLE\n";
            else
                cout << "Status: NOT AVAILABLE\n";
        }
    }

    if (!found) cout << "No matching book found.\n";
}

void borrowBook() {
    cout << "\n Borrow Book \n";
    cout << "Enter Book ID: ";
    int bookId;
    cin >> bookId;

    for (int i = 0; i < books.size(); i++) {
        if (books[i].id == bookId) {
            if (books[i].availableCopies > 0) {
                books[i].availableCopies = books[i].availableCopies - 1;
                cout << "You borrowed \"" << books[i].title << "\"\n";
            } else {
                cout << "Sorry, no copies available.\n";
            }
            return;
        }
    }
    cout << "Book not found.\n";
}


void returnBook() {
    cout << "\n Return Book \n";
    cout << "Enter Book ID: ";
    int bookId;
    cin >> bookId;

    cout << "How many days did you keep it? ";
    int days;
    cin >> days;

    for (int i = 0; i < books.size(); i++) {
        if (books[i].id == bookId) {
            books[i].availableCopies = books[i].availableCopies + 1;

            int daysLate = days - ALLOWED_DAYS;
            double fine = 0;

            if (daysLate <= 0) {
                fine = 0;
            } else if (daysLate <= 7) {
                fine = daysLate * 5;   // 5 EGP per day late (up to a week late)
            } else {
                fine = daysLate * 10;  // 10 EGP per day late (more than a week late)
            }

            cout << "Book returned.\n";
            if (fine > 0)
                cout << "Fine due: " << fine << " EGP\n";
            else
                cout << "No fine, returned on time.\n";

            return;
        }
    }
    cout << "Book not found.\n";
}

void saveData() {
    ofstream out1("books.txt");
    for (int i = 0; i < books.size(); i++) {
        out1 << books[i].id << "\n" << books[i].title << "\n" << books[i].author << "\n"
             << books[i].totalCopies << "\n" << books[i].availableCopies << "\n";
    }
    out1.close();

    ofstream out2("members.txt");
    for (int i = 0; i < members.size(); i++) {
        out2 << members[i].id << "\n" << members[i].name << "\n";
    }
    out2.close();

    cout << "\nData saved.\n";
}

void loadData() {
    ifstream in1("books.txt");
    if (in1) {
        Book b;
        while (in1 >> b.id) {
            in1.ignore(); // skip newline
            getline(in1, b.title);
            getline(in1, b.author);
            in1 >> b.totalCopies >> b.availableCopies;
            books.push_back(b);
            if (b.id >= nextBookId) nextBookId = b.id + 1;
        }
    }
    in1.close();

    ifstream in2("members.txt");
    if (in2) {
        Member m;
        while (in2 >> m.id) {
            in2.ignore();
            getline(in2, m.name);
            members.push_back(m);
            if (m.id >= nextMemberId) nextMemberId = m.id + 1;
        }
    }
    in2.close();
}

int main() {
    loadData();

    int choice;
    do {
        cout << "\n LIBRARY SYSTEM\n";
        cout << "1. Add Book\n";
        cout << "2. Add Member\n";
        cout << "3. Search Book\n";
        cout << "4. Borrow Book\n";
        cout << "5. Return Book\n";
        cout << "6. Save Data\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) addBook();
        else if (choice == 2) addMember();
        else if (choice == 3) searchBook();
        else if (choice == 4) borrowBook();
        else if (choice == 5) returnBook();
        else if (choice == 6) saveData();
        else if (choice == 0) {
            saveData();
            cout << "Goodbye!\n";
        }
        else cout << "Invalid choice.\n";

    } while (choice != 0);

    return 0;
}
