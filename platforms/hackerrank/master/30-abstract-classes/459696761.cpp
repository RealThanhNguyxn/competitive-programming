#include <bits/stdc++.h>
using namespace std;

class Book {
protected:
    string title;
    string author;
public:
    Book(string t, string a) : title(t), author(a) {}
    virtual void display() = 0; // pure virtual
};

class MyBook : public Book {
private:
    int price;
public:
    MyBook(string t, string a, int p) : Book(t, a), price(p) {}

    void display() override {
        cout << "Title: " << title << "\n";
        cout << "Author: " << author << "\n";
        cout << "Price: " << price << "\n";
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string title, author;
    getline(cin, title);
    getline(cin, author);
    int price;
    cin >> price;

    MyBook novel(title, author, price);
    novel.display();

    return 0;
}
