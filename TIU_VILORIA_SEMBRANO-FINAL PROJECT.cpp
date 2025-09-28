#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

/* Program to generate Student Report Card with advanced features
A. GPA Converter: Convert the average grade to a 1.0-5.0 scale (GWA) based 
   on a provided conversion chart and display it.
B. DL Check: Check if the student's GWA qualifies them for the Director's List (≥1.5)
   and display a congratulatory message.
C. Input Validation: Ensure all entered grades are between 0 and 100.
   If not, prompt the user to re-enter the value until it is valid.
   
GROUP 4
Grade 8 - Sampaguita
*/

// Function prototypes
float calculateAverage(float g1, float g2, float g3, float g4, float g5);
float findHighest(float g1, float g2, float g3, float g4, float g5);
float findLowest(float g1, float g2, float g3, float g4, float g5);
float getGrade(float average);
int countPassing(float g1, float g2, float g3, float g4, float g5);
void inputGrades(float &grade, const string &subject);

int main() {
	string studentName, studentID;
	int studentAge = 0, gradeLevel = 0;
	float mathGrade = 0, scienceGrade = 0, englishGrade = 0, historyGrade = 0, artGrade = 0;

	cout << "========================================" << endl;
	cout << "       STUDENT GRADE CALCULATOR" << endl;
	cout << "========================================" << endl;

	// Student Profile Setup
	cout << "\n=== STUDENT PROFILE SETUP ===" << endl;
	cout << "Enter student name: ";
	getline(cin, studentName);
	cout << "Enter student ID: ";
	getline(cin, studentID);

	// age and grade level (validate numeric)
	while (true) {
		cout << "Enter student age: ";
		if (!(cin >> studentAge)) {
			cout << "Invalid input. Please enter a valid integer for age.\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}
		if (studentAge <= 0) {
			cout << "Please enter a positive age.\n";
			continue;
		}
		break;
	}

	while (true) {
		cout << "Enter grade level: ";
		if (!(cin >> gradeLevel)) {
			cout << "Invalid input. Please enter a valid integer for grade level.\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}
		if (gradeLevel <= 0) {
			cout << "Please enter a positive grade level.\n";
			continue;
		}
		break;
	}

	// clear rest of line before any getline (not strictly necessary here but safe)
	cin.ignore(numeric_limits<streamsize>::max(), '\n');

	cout << "\nProfile created successfully!\n";

	// Grade Entry
	cout << "\n=== GRADE ENTRY ===" << endl;
	inputGrades(mathGrade, "Math");
	inputGrades(scienceGrade, "Science");
	inputGrades(englishGrade, "English");
	inputGrades(historyGrade, "History");
	inputGrades(artGrade, "Art");

	cout << "\nGrades recorded successfully!\n";

	// Calculate statistics
	float average = calculateAverage(mathGrade, scienceGrade, englishGrade, historyGrade, artGrade);
	float highest = findHighest(mathGrade, scienceGrade, englishGrade, historyGrade, artGrade);
	float lowest = findLowest(mathGrade, scienceGrade, englishGrade, historyGrade, artGrade);
	int passingCount = countPassing(mathGrade, scienceGrade, englishGrade, historyGrade, artGrade);
	float gradeEquivalent = getGrade(average);

	int birthYear = 2025 - studentAge; // estimate using 2025 as current year

	// Display report
	cout << "\n========================================" << endl;
	cout << "           STUDENT REPORT CARD" << endl;
	cout << "========================================" << endl;

	cout << "\nSTUDENT INFORMATION:" << endl;
	cout << "Name: " << studentName << endl;
	cout << "ID: " << studentID << endl;
	cout << "Age: " << studentAge << " years old" << endl;
	cout << "Grade Level: " << gradeLevel << "th Grade" << endl;
	cout << "Birth Year: " << birthYear << endl;

	cout << "\nSUBJECT GRADES:" << endl;
	cout << fixed << setprecision(1);
	cout << "Math: " << mathGrade << "%" << endl;
	cout << "Science: " << scienceGrade << "%" << endl;
	cout << "English: " << englishGrade << "%" << endl;
	cout << "History: " << historyGrade << "%" << endl;
	cout << "Art: " << artGrade << "%" << endl;

	cout << "\nGRADE STATISTICS:" << endl;
	cout << "Average Grade: " << fixed << setprecision(1) << average << "%" << endl;
	cout << "Grade Equivalent: " << fixed << setprecision(2) << gradeEquivalent << endl;
	cout << "Highest Grade: " << fixed << setprecision(1) << highest << "%";

    // Added code to show subject(s) with highest grade
	cout << " ( ";
	bool foundH = false;
	if (mathGrade == highest) {
		cout << "Math ";
		foundH = true;
	}
	if (scienceGrade == highest) {
		cout << "Science ";
		foundH = true;
	}
	if (englishGrade == highest) {
		cout << "English ";
		foundH = true;
	}
	if (historyGrade == highest) {
		cout << "History ";
		foundH = true;
	}
	if (artGrade == highest) {
		cout << "Art ";
		foundH = true;
	}
	if (!foundH) {
		cout << "None";
	}
	cout << ")" << endl;

	cout << "Lowest Grade: " << fixed << setprecision(1) << lowest << "%";

    // Added code to show subject(s) with lowest grade
	cout << " ( ";
	bool foundL = false;
	if (mathGrade == lowest) {
		cout << "Math ";
		foundL = true;
	}
	if (scienceGrade == lowest) {
		cout << "Science ";
		foundL = true;
	}
	if (englishGrade == lowest) {
		cout << "English ";
		foundL = true;
	}
	if (historyGrade == lowest) {
		cout << "History ";
		foundL = true;
	}
	if (artGrade == lowest) {
		cout << "Art ";
		foundL = true;
	}
	if (!foundL) {
		cout << "None";
	}
	cout << ")" << endl;

	cout << "Subjects Passing: " << passingCount << " out of 5" << endl;

	cout << "\nGWA: " << fixed << setprecision(2) << gradeEquivalent << endl;

/* B. DL Check: Check if the student's GWA qualifies them for the Director's List (≥1.5)
   and display a congratulatory message. */
   
	if (gradeEquivalent <= 1.5) {
		cout << "Director's List Status: YES (Congratulations!)" << endl;
	} else {
		cout << "Director's List Status: NO" << endl;
	}

	cout << "\n========================================" << endl;
	return 0;
}

// ===== Function Definitions =====

float calculateAverage(float g1, float g2, float g3, float g4, float g5) {
	return (g1 + g2 + g3 + g4 + g5) / 5.0f;
}

#include <algorithm> 

float findHighest(float g1, float g2, float g3, float g4, float g5) {
	return max({g1, g2, g3, g4, g5});
}

#include <algorithm> 

float findLowest(float g1, float g2, float g3, float g4, float g5) {
    return min({g1, g2, g3, g4, g5});
}

/*
A. GPA Converter Function:
-Convert the average grade to a 1.0-5.0 scale (GWA) based on a provided conversion chart */

float getGrade(float average) {
	if (average >= 96.0f) return 1.0f;
	else if (average >= 94.0f) return 1.25f;
	else if (average >= 92.0f) return 1.5f;
	else if (average >= 90.0f) return 1.75f;
	else if (average >= 88.0f) return 2.0f;
	else if (average >= 86.0f) return 2.25f;
	else if (average >= 84.0f) return 2.5f;
	else if (average >= 82.0f) return 2.75f;
	else if (average >= 80.0f) return 3.0f;
	else return 5.0f;
}

int countPassing(float g1, float g2, float g3, float g4, float g5) {
	int count = 0;
	if (g1 >= 60.0f) count++;
	if (g2 >= 60.0f) count++;
	if (g3 >= 60.0f) count++;
	if (g4 >= 60.0f) count++;
	if (g5 >= 60.0f) count++;
	return count;
}

/* C. Input Validation: Ensure all entered grades are between 0 and 100.
If not, prompt the user to re-enter the value until it is valid. */

void inputGrades(float &grade, const string &subject) {
	while (true) {
		cout << "Enter " << subject << " grade (0-100): ";
		if (!(cin >> grade)) {
			cout << "Invalid input. Please enter a numeric value.\n";
			cin.clear(); // clear error flags
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
			continue;
		}
		if (grade < 0.0f || grade > 100.0f) {
			cout << "Invalid input. Please enter a grade between 0 and 100.\n";
			continue;
		}
		break;
	}
}
