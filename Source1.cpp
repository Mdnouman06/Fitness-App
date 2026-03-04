#include <iostream>
#include <conio.h>
#include <string>
#include <iomanip>
#include <fstream>
using namespace std;

class Person {
public:
	char name[50];
	int age, gchoice;
	float height, weight;
	char gender;

	void inputData() {
		cout << "Enter Name: ";
		cin.ignore(); // Clear input buffer
		cin.getline(name, 50);
		cout << "Enter Age: ";
		cin >> age;
		cout << "Enter M/m for male, F/f for female: ";
		cin >> gender;
		while ((gender != 'F') && (gender != 'f') && (gender != 'M') && (gender != 'm')) {
			cout << "\nInvalid gender. Enter M/m for male, F/f for female: ";
			cin >> gender;
		}

		cout << "Enter height (as floating): ";
		cin >> height;
		cout << "Enter weight: ";
		cin >> weight;

		cout << "\nFitness Goals:\n1. Bulk\n2. Cut\n3. Maintain\n";
		cout << "Select your fitness goal (1, 2, or 3): ";
		cin >> gchoice;
		while (gchoice < 1 || gchoice > 3) {
			cout << "\nInvalid choice. Enter again: ";
			cin >> gchoice;
		}
	}
};

class Workout : public Person {
public:
	string pgoal[3] = { "Bulk", "Cut", "Maintain" };

	void displayWorkoutPlan() {
		int line = 1;
		char ins[250];
		fstream workout("Workout.txt", ios::in);

		if (!workout) {
			cout << "Workout.txt file not found.\n";
			return;
		}

		cout << "\nWorkout Instructions for " << pgoal[gchoice - 1] << ":\n";
		if (gchoice == 1) { // Bulk
			while (line < 8 && workout.getline(ins, 250)) {
				cout << ins << endl;
				line++;
			}
		}
		else if (gchoice == 2) { // Cut
			while (line++ < 8) workout.getline(ins, 250); // Skip first 7 lines
			while (line++ < 15 && workout.getline(ins, 250)) {
				cout << ins << endl;
			}
		}
		else { // Maintain
			while (line++ < 15) workout.getline(ins, 250); // Skip first 14 lines
			while (workout.getline(ins, 250)) {
				cout << ins << endl;
			}
		}
		workout.close();
	}
};

class Exercise : public Workout {
public:
	void displayExercisePlan() {
		int line = 1;
		char eins[250];
		fstream ex("Exercise.txt", ios::in);

		if (!ex) {
			cout << "Exercise.txt file not found.\n";
			return;
		}

		cout << "\nExercise Plan for " << pgoal[gchoice - 1] << ":\n";
		if (gchoice == 1) { // Bulk
			while (line++ < 24 && ex.getline(eins, 250)) {
				cout << eins << endl;
			}
		}
		else if (gchoice == 2) { // Cut
			while (line++ < 27) ex.getline(eins, 250); // Skip lines
			while (line++ < 50 && ex.getline(eins, 250)) {
				cout << eins << endl;
			}
		}
		else { // Maintain
			while (line++ < 51) ex.getline(eins, 250); // Skip lines
			while (ex.getline(eins, 250)) {
				cout << eins << endl;
			}
		}
		ex.close();
	}
};

class Diet : public Workout {
public:
	void displayDietPlan() {
		int line = 1;
		char dins[250];
		fstream diet("Diet.txt", ios::in);

		if (!diet) {
			cout << "Diet.txt file not found.\n";
			return;
		}

		cout << "\nDiet Plan for " << pgoal[gchoice - 1] << ":\n";
		if (gchoice == 1) { // Bulk
			while (line++ < 28 && diet.getline(dins, 250)) {
				cout << dins << endl;
			}
		}
		else if (gchoice == 2) { // Cut
			while (line++ < 28) diet.getline(dins, 250); // Skip lines
			while (line++ < 58 && diet.getline(dins, 250)) {
				cout << dins << endl;
			}
		}
		else { // Maintain
			while (line++ < 58) diet.getline(dins, 250); // Skip lines
			while (diet.getline(dins, 250)) {
				cout << dins << endl;
			}
		}
		diet.close();
	}
};

class BurnCalorie {
	int calorie, choice;
	float time, CBM;
	float MET[3] = { 4.0, 10.0, 6.0 };
	string act[3] = { "Walking", "Running", "Gym" };

public:
	void getActivityData() {
		cout << "\nEnter the calories to burn: ";
		cin >> calorie;
		cout << "\nSelect activity type:\n1. Walking\n2. Running\n3. Gym\nChoice: ";
		cin >> choice;
		while (choice < 1 || choice > 3) {
			cout << "Invalid choice. Enter again: ";
			cin >> choice;
		}
	}

	void calculateCalories(const Person& P) {
		CBM = (MET[choice - 1] * 3.5 * P.weight) / 200.0;
		time = float(calorie) / CBM;
		display();
	}

	void display() const {
		cout << setw(20) << "Activity: " << act[choice - 1] << endl;
		cout << setw(20) << "Time    : " << setprecision(2) << fixed << time << " Mins" << endl;
		cout << setw(20) << "Calories: " << calorie << endl << endl;
	}
};

int main() {
	Person user;
	BurnCalorie burn;
	Workout workout;
	Exercise exercise;
	Diet diet;
	int n;

	while (true) {
		cout << "\nMenu:\n";
		cout << "1. Input Personal Data\n";
		cout << "2. Display Workout Plan\n";
		cout << "3. Display Exercise Plan\n";
		cout << "4. Display Diet Plan\n";
		cout << "5. Calculate Calories Burned\n";
		cout << "6. Exit\n";
		cout << "Enter choice: ";
		cin >> n;

		switch (n) {
		case 1:
			user.inputData();
			break;
		case 2:
			workout.gchoice = user.gchoice;
			workout.displayWorkoutPlan();
			break;
		case 3:
			exercise.gchoice = user.gchoice;
			exercise.displayExercisePlan();
			break;
		case 4:
			diet.gchoice = user.gchoice;
			diet.displayDietPlan();
			break;
		case 5:
			burn.getActivityData();
			burn.calculateCalories(user);
			break;
		case 6:
			exit(0);
		default:
			cout << "Invalid choice. Please try again.\n";
		}
	}

	_getch();
	return 0;
}
