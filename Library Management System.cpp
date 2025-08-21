#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    int totalCopies;
    int availableCopies;

    Book() {
        id = 0;
        totalCopies = 0;
        availableCopies = 0;
    }
};

class Member {
public:
    int id;
    string name;

    Member() {
        id = 0;
    }
};

class Loan {
public:
    int id;
    int bookId;
    int memberId;
    bool returned;

    Loan() {
        id = 0;
        bookId = 0;
        memberId = 0;
        returned = true;
    }
};

class Library {
private:
    Book books[100];
    Member members[100];
    Loan loans[100];
    int bookCount, memberCount, loanCount;

public:
    Library() {
        bookCount = 0;
        memberCount = 0;
        loanCount = 0;
    }

    void saveBooks() {
        ofstream out("books.txt");
        for (int i = 0; i < bookCount; i++) {
            out << books[i].id << "|" << books[i].title << "|" << books[i].author << "|"
                << books[i].totalCopies << "|" << books[i].availableCopies << "\n";
        }
        out.close();
    }

    void saveMembers() {
        ofstream out("members.txt");
        for (int i = 0; i < memberCount; i++) {
            out << members[i].id << "|" << members[i].name << "\n";
        }
        out.close();
    }

    void saveLoans() {
        ofstream out("loans.txt");
        for (int i = 0; i < loanCount; i++) {
            out << loans[i].id << "|" << loans[i].bookId << "|" << loans[i].memberId
                << "|" << loans[i].returned << "\n";
        }
        out.close();
    }

    void addBook(int id, string title, string author, int copies) {
        for (int i = 0; i < bookCount; i++)
            if (books[i].id == id) {
                cout << "Book ID already exists!\n";
                return;
            }
        books[bookCount].id = id;
        books[bookCount].title = title;
        books[bookCount].author = author;
        books[bookCount].totalCopies = copies;
        books[bookCount].availableCopies = copies;
        bookCount++;
        saveBooks();
        cout << "Book added successfully.\n";
    }

    void listBooks() {
        cout << "\nBooks in Library:\n";
        for (int i = 0; i < bookCount; i++) {
            cout << "ID: " << books[i].id << " | Title: " << books[i].title
                << " | Author: " << books[i].author
                << " | Available: " << books[i].availableCopies
                << "/" << books[i].totalCopies << "\n";
        }
    }

    void addMember(int id, string name) {
        for (int i = 0; i < memberCount; i++)
            if (members[i].id == id) {
                cout << "Member ID already exists!\n";
                return;
            }
        members[memberCount].id = id;
        members[memberCount].name = name;
        memberCount++;
        saveMembers();
        cout << "Member added successfully.\n";
    }

    void listMembers() {
        cout << "\nLibrary Members:\n";
        for (int i = 0; i < memberCount; i++) {
            cout << "ID: " << members[i].id << " | Name: " << members[i].name << "\n";
        }
    }

    void issueBook(int loanId, int bookId, int memberId) {
        int bIndex = -1, mIndex = -1;
        for (int i = 0; i < bookCount; i++)
            if (books[i].id == bookId) bIndex = i;
        for (int i = 0; i < memberCount; i++)
            if (members[i].id == memberId) mIndex = i;
        for (int i = 0; i < loanCount; i++)
            if (loans[i].id == loanId) {
                cout << "Loan ID already exists!\n";
                return;
            }

        if (bIndex == -1 || mIndex == -1) {
            cout << "Invalid Book or Member ID.\n";
            return;
        }
        if (books[bIndex].availableCopies <= 0) {
            cout << "No copies available.\n";
            return;
        }

        books[bIndex].availableCopies--;
        loans[loanCount].id = loanId;
        loans[loanCount].bookId = bookId;
        loans[loanCount].memberId = memberId;
        loans[loanCount].returned = false;
        loanCount++;

        saveBooks();
        saveLoans();
        cout << "Book issued successfully.\n";
    }

    void returnBook(int loanId) {
        for (int i = 0; i < loanCount; i++) {
            if (loans[i].id == loanId && !loans[i].returned) {
                loans[i].returned = true;
                for (int j = 0; j < bookCount; j++)
                    if (books[j].id == loans[i].bookId)
                        books[j].availableCopies++;
                saveBooks();
                saveLoans();
                cout << "Book returned successfully.\n";
                return;
            }
        }
        cout << "Invalid Loan ID or already returned.\n";
    }

    void listLoans() {
        cout << "\nLoans:\n";
        for (int i = 0; i < loanCount; i++) {
            cout << "LoanID: " << loans[i].id
                << " | BookID: " << loans[i].bookId
                << " | MemberID: " << loans[i].memberId
                << " | Status: " << (loans[i].returned ? "Returned" : "Issued") << "\n";
        }
    }
};

int main() {
    Library lib;
    int choice;

    do {
        cout << "\n--- Library Management ---\n";
        cout << "1. Add Book\n";
        cout << "2. List Books\n";
        cout << "3. Add Member\n";
        cout << "4. List Members\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. List Loans\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            int id, c;
            string t, a;
            cout << "Enter Book ID: "; cin >> id; cin.ignore();
            cout << "Enter Title: "; getline(cin, t);
            cout << "Enter Author: "; getline(cin, a);
            cout << "Enter Copies: "; cin >> c;
            lib.addBook(id, t, a, c);
        }
        else if (choice == 2) {
            lib.listBooks();
        }
        else if (choice == 3) {
            int id;
            string n;
            cout << "Enter Member ID: "; cin >> id; cin.ignore();
            cout << "Enter Member Name: "; getline(cin, n);
            lib.addMember(id, n);
        }
        else if (choice == 4) {
            lib.listMembers();
        }
        else if (choice == 5) {
            int lid, bid, mid;
            cout << "Enter Loan ID: "; cin >> lid;
            cout << "Enter Book ID: "; cin >> bid;
            cout << "Enter Member ID: "; cin >> mid;
            lib.issueBook(lid, bid, mid);
        }
        else if (choice == 6) {
            int lid;
            cout << "Enter Loan ID: "; cin >> lid;
            lib.returnBook(lid);
        }
        else if (choice == 7) {
            lib.listLoans();
        }
    } while (choice != 0);
	cout << "Exiting the program.\n";
    return 0;
}
