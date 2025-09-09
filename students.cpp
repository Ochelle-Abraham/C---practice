#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <limits>
using namespace std;

char calculateGrade(int score) {
    if (score >= 90) return 'A';
    else if (score >= 80) return 'B';
    else if (score >= 70) return 'C';
    else if (score >= 60) return 'D';
    else return 'F';
}

int main() {
    int n;
    cout << "Enter number of students: ";
    
    // Input validation for number of students
    while (!(cin >> n) || n <= 0) {
        cout << "Please enter a positive integer: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    vector<string> names(n);
    vector<int> scores(n);
    vector<char> grades(n);

    // Input student data
    for (int i = 0; i < n; i++) {
        cout << "\nEnter name of student " << i + 1 << ": ";
        cin.ignore();
        getline(cin, names[i]);
        
        cout << "Enter score for " << names[i] << " (0-100): ";
        while (!(cin >> scores[i]) || scores[i] < 0 || scores[i] > 100) {
            cout << "Please enter a valid score (0-100): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        grades[i] = calculateGrade(scores[i]);
    }

    // Open file to save results
    ofstream outFile("grades.txt");
    if (!outFile) {
        cerr << "Error opening file for writing.\n";
        return 1;
    }

    // Display and save results
    cout << "\n---- Student Grades ----\n";
    cout << left << setw(20) << "Name" << setw(10) << "Score" << "Grade\n";
    cout << "-----------------------------\n";
    
    outFile << "---- Student Grades ----\n";
    outFile << left << setw(20) << "Name" << setw(10) << "Score" << "Grade\n";
    outFile << "-----------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << left << setw(20) << names[i] << setw(10) << scores[i] << grades[i] << "\n";
        outFile << left << setw(20) << names[i] << setw(10) << scores[i] << grades[i] << "\n";
    }

    outFile.close();
    
    if (outFile.fail()) {
        cerr << "Error writing to file.\n";
        return 1;
    }

    cout << "\nResults have been saved to 'grades.txt'.\n";
    return 0;
}