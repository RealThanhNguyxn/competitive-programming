#include <bits/stdc++.h>
using namespace std;

class Person {
public:
    string firstName;
    string lastName;
    int idNumber;

    Person(string firstName, string lastName, int identification)
        : firstName(firstName), lastName(lastName), idNumber(identification) {}

    void printPerson() {
        cout << "Name: " << lastName << ", " << firstName << "\n";
        cout << "ID: " << idNumber << "\n";
    }
};

class Student : public Person {
public:
    vector<int> testScores;

    Student(string firstName, string lastName, int identification, vector<int> scores)
        : Person(firstName, lastName, identification), testScores(scores) {}

    char calculate() {
        int sum = 0;
        for (int s : testScores) sum += s;
        int avg = sum / (int)testScores.size();

        if (avg >= 90) return 'O';
        if (avg >= 80) return 'E';
        if (avg >= 70) return 'A';
        if (avg >= 55) return 'P';
        if (avg >= 40) return 'D';
        return 'T';
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string firstName, lastName;
    int idNumber;
    cin >> firstName >> lastName >> idNumber;

    int numScores;
    cin >> numScores;

    vector<int> scores(numScores);
    for (int i = 0; i < numScores; i++) cin >> scores[i];

    Student s(firstName, lastName, idNumber, scores);
    s.printPerson();
    cout << "Grade: " << s.calculate() << "\n";

    return 0;
}
