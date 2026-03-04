#include<iostream>
#include<conio.h>
#include<string>
#include<iomanip>
#include<fstream>
using namespace std;

void decorator()
{
	cout << endl << endl;
	cout << setw(120) << setfill('-') << "-" <<setfill(' ');
	cout <<endl << endl;
	
}

class Person
{
public:
	char name[50];
	int age, gchoice, echoice;
	float height, weight;
	char gender;
	string pgoal[3] = { "Bulk", "Cut", "Maintain" };

	Person(bool Status=false)
	{
		if (Status)
		{
			cout << "\nEnter Name: ";
			cin.getline(name, 50);
			cout << "Enter Age: ";
			cin >> age;
			cout << "Enter M/m for male , F/f for female: ";
			cin >> gender;
			try
			{
				if ((gender != 'F') && (gender != 'f') && (gender != 'M') && (gender != 'm'))
					throw gender;
			}
			catch (...)
			{
				while ((gender != 'F') && (gender != 'f') && (gender != 'M') && (gender != 'm'))
				{
					cout << gender << endl;
					cout << "\nThere exists only 2 Genders. Please provide either of the two...\n\n";
					cout << "Enter M/m for male , F/f for female: ";
					cin >> gender;
				}
			}

			cout << "Enter height(as floating): ";
			cin >> height;
			cout << "Enter weight: ";
			cin >> weight;

			cout << "\n\n1.Bulk\t\t2.Cut\t\t3.Maintain\n\n";
			cout << "What are your fitness goals(select the corresponding number): ";
			cin >> gchoice;
			while (gchoice > 4 && gchoice < 0)
			{
				cout << "\nEntered choice is invalid..\n\nEnter again: ";
				cin >> gchoice;
			}
		}
	}

	void display(bool confm=false)
	{
		cout << endl << endl;
		cout << "Name: " << name << setw(40) << "" << "Age: "<< age << " Years" << endl;
		cout << "Weight: " << weight << " Kg" << setw(40) << "" << "Gender: " << gender << endl;
		cout << "Height: " << height << " feet" <<endl;
		cout << setw(40) << "" << "Fitness Goal: " << pgoal[gchoice - 1] << endl << endl;
	}

	friend class BurnCalorie;
};

class Workout: public Person
{
public:
	Workout(bool Status):Person(Status)
	{

	}
	void display()
	{
		int line = 1 ;
		char ins[250];
		fstream workout("Workout.txt", ios::in);

		cout << "\n\n" << setw(50) << ""  << "Displaying Workout Instructions for " << pgoal[gchoice - 1] << endl << endl;
		if (gchoice == 1)
		{
			while (line < 8)
			{
				workout.getline(ins, 200);
				cout << ins << endl;
				line++;
			}
		}
		else if (gchoice == 2)
		{
			while (line < 8)
			{
				workout.getline(ins, 200);
				line++;
			}
			while (line > 7 && line < 15)
			{
				workout.getline(ins, 200);
				cout << ins << endl ;
				line++;
			}
		}
		else
		{
			while (line < 15)
			{
				workout.getline(ins, 200);
				line++;
			}
			while (!workout.eof())
			{
				workout.getline(ins, 200);
				cout << ins << endl;
				line++;
			}

		}

	}


};

class Excercise : public Person
{
public:
	virtual void display()
	{
		int line = 1;
		char eins[250];
		fstream ex("Excercise.txt", ios::in);

		cout << "\n\n" <<setw(50) << "" << "Excercise for Selected plan: " << pgoal[gchoice - 1] << endl << endl;
		
		if (gchoice == 1)
		{
			while (line < 24)
			{
				ex.getline(eins, 200);
				cout << eins << endl;
				line++;
			}
		}
		else if (gchoice == 2)
		{
			while (line < 27)
			{
				ex.getline(eins, 200);
				line++;
			}
			while (line < 50)
			{
				ex.getline(eins, 200);
				cout << eins << endl;
				line++;
			}
		}
		else
		{
			while (line < 51)
			{
				ex.getline(eins, 200);
				line++;
			}
			while (!ex.eof())
			{
				ex.getline(eins, 200);
				cout << eins << endl;
				line++;
			}

		}
	}
};

class Diet: public Person
{
public:
	virtual void display()
	{
		int line = 1;
		char eins[250];
		fstream ex("Diet.txt", ios::in);

		cout << "\n\n" << setw(50)  << "" << "Diet for Selected plan: " << pgoal[gchoice - 1] << endl << endl;

		if (gchoice == 1)
		{
			while (line < 28)
			{
				ex.getline(eins, 200);
				cout << eins << endl;
				line++;
			}
		}
		else if (gchoice == 2)
		{
			while (line < 28)
			{
				ex.getline(eins, 200);
				line++;
			}
			while (line < 58)
			{
				ex.getline(eins, 200);
				cout << eins << endl;
				line++;
			}
		}
		else
		{
			while (line < 58)
			{
				ex.getline(eins, 200);
				line++;
			}
			while (!ex.eof())
			{
				ex.getline(eins, 200);
				cout << eins << endl;
				line++;
			}

		}
	}
};

class BurnCalorie
{
	int calorie, choice;
	float time, CBM;
	float MET[3] = { 4.0,10.0,6.0 };
	string act[3] = { "Walking", "running", "gym" };
public:
	void get()
	{
		cout << "\n\nEnter the amount of calories to be burned: ";
		cin >> calorie;
		cout << "\n1.Walking\n2.Running\n3.Gym\n";
		cout << "\nSelect a type of activity: ";
		cin >> choice;
	}

	inline float Time(float Val) { return float(calorie) / Val; }

	void calc(Person& P)
	{
		switch (choice)
		{
		case 1:
			CBM = (MET[0] * 3.5 * P.weight) / 200.0;
			time = Time(CBM);
			break;
		case 2:
			CBM = (MET[1] * 3.5 * P.weight) / 200.0;
			time = Time(CBM);
			break;
		case 3:
			CBM = (MET[2] * 3.5 * P.weight) / 200.0;
			time = Time(CBM);
			break;
		default:
			cout << "Wrong choice. \n";
			break;
		}

		display();
	}

	void display()
	{
		cout << setw(40) << "Activity: " << act[choice - 1] << endl;
		cout << setw(40) << "time    : " << setprecision(2) << fixed << time << " Mins" << endl;
		cout << setw(40) << "Calories: " << calorie << endl << endl;
	}
};

int main()
{
	Person *P;
	Workout W(true);
	P = &W;
	P->display(true);
	decorator();
	W.display();
	decorator();

	Excercise E;
	E.gchoice = W.gchoice;
	E.display();
	decorator();

	Diet D;
	D.gchoice = W.gchoice;
	D.display();
	decorator();
	
	int n;
	BurnCalorie B;
	while (1)
	{
		cout <<endl << endl <<  setw(75) << "1.Calorie Burning Calculate\n";
		cout << setw(60) << "2.Exit\n";
		cin >> n;
		switch (n)
		{
		case 1:
			B.get();
			B.calc(W);
			decorator();
			break;
		case 2:
			exit(0);
			break;
		default:
			cout << "Something went wrong...\n";
		}

	}

	_getch();
}

