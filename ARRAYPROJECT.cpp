#include <iostream>
#include <string>
using namespace std;

#define MAX 100    // maximum number of students
#define SUB 5      // number of subjects

string names[MAX];
int marks[MAX][SUB];
int total[MAX];
float avg[MAX];
int n = 0;   // current student count

// ---------------------- ADD STUDENT ------------------------
void addStudent() {
    if (n >= MAX) {
        cout << "Limit reached!\n";
        return;
    }

    cout << "\nEnter student name: ";
    cin.ignore();
    getline(cin, names[n]);

    cout << "Enter marks of " << SUB << " subjects:\n";
    total[n] = 0;
    for (int i = 0; i < SUB; i++) {
        cout << "Subject " << i + 1 << ": ";
        cin >> marks[n][i];
        total[n] += marks[n][i];
    }

    avg[n] = total[n] / (float)SUB;

    cout << "Student added successfully!\n";
    n++;
}

// ---------------------- DISPLAY ONE ------------------------
void displayStudent(int i) {
    cout << "\nName: " << names[i] << endl;
    cout << "Marks: ";
    for (int j = 0; j < SUB; j++)
        cout << marks[i][j] << " ";
    cout << "\nTotal: " << total[i];
    cout << "\nAverage: " << avg[i] << endl;
}

// ---------------------- SEARCH STUDENT ---------------------
void searchStudent() {
    string s;
    cout << "\nEnter name to search: ";
    cin.ignore();
    getline(cin, s);

    for (int i = 0; i < n; i++) {
        if (names[i] == s) {
            cout << "\n--- Student Found ---\n";
            displayStudent(i);
            return;
        }
    }
    cout << "Student not found!\n";
}

// ---------------------- SORT BY TOTAL ---------------------
void sortByTotal() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (total[j] > total[i]) {
                swap(names[i], names[j]);
                swap(total[i], total[j]);
                swap(avg[i], avg[j]);

                for (int k = 0; k < SUB; k++)
                    swap(marks[i][k], marks[j][k]);
            }
        }
    }
    cout << "Students ranked (sorted by total marks)!\n";
}

// ---------------------- CLASS TOPPER -----------------------
void topper() {
    if (n == 0) {
        cout << "No students added!\n";
        return;
    }

    int top = 0;
    for (int i = 1; i < n; i++)
        if (total[i] > total[top])
            top = i;

    cout << "\n--- CLASS TOPPER ---\n";
    displayStudent(top);
}

// ---------------------- HIGHEST & LOWEST -------------------
void highestLowest() {
    int subj;
    cout << "\nEnter subject number (1-" << SUB << "): ";
    cin >> subj;
    subj--;

    if (subj < 0 || subj >= SUB) {
        cout << "Invalid subject!\n";
        return;
    }

    int high = 0, low = 0;
    for (int i = 1; i < n; i++) {
        if (marks[i][subj] > marks[high][subj]) high = i;
        if (marks[i][subj] < marks[low][subj]) low = i;
    }

    cout << "\nHighest in Subject " << subj + 1 << ": " << marks[high][subj];
    cout << " (" << names[high] << ")\n";

    cout << "Lowest in Subject " << subj + 1 << ": " << marks[low][subj];
    cout << " (" << names[low] << ")\n";
}

// ---------------------- DISPLAY ALL ------------------------
void displayAll() {
    if (n == 0) {
        cout << "No students to display!\n";
        return;
    }

    cout << "\n--- STUDENT LIST ---\n";
    for (int i = 0; i < n; i++) {
        cout << "\nRoll No: " << i + 1;
        displayStudent(i);
    }
}

// ---------------------- MAIN MENU --------------------------
int main() {
    int choice;

    while (1) {
        cout << "\n\n==== STUDENT REPORT CARD SYSTEM ====\n";
        cout << "1. Add Student\n";
        cout << "2. Search Student\n";
        cout << "3. Sort by Marks (Ranking)\n";
        cout << "4. Show Class Topper\n";
        cout << "5. Highest & Lowest in a Subject\n";
        cout << "6. Display All Students\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: searchStudent(); break;
            case 3: sortByTotal(); break;
            case 4: topper(); break;
            case 5: highestLowest(); break;
            case 6: displayAll(); break;
            case 7: return 0;
            default: cout << "Invalid choice!\n";
        }
    }
}
