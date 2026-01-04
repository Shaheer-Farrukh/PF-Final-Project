#include <iostream>
#include<string>
#include <fstream>
#include<iomanip>
#include <vector>
using namespace std;


struct Patient {
	int IDPatient;
	string NameP;
	int AgeP;
	string DiseaseP;
	float TimeP;
	int BillP = 0;
};

struct Doctor {
	string NameD;
	float TimeIn;
	float TimeOut;
	float salaryD;
	vector<Patient> patients;
};
struct Appointment {
    int IDPatient;
    string NameP;
    string NameD;
    float TimeA;
};


vector<Patient> AllPatients;
int Pcount = 0;
int DayCount = 0;
vector<Doctor> AllDoctors;
int Dcount = 0;
vector<Appointment> AllAppointments;
int Acount = 0;

bool AssignDoctor(Patient P) {
    for (int i = 0; i < Dcount; i++) {
        if (P.TimeP > AllDoctors[i].TimeIn && P.TimeP < AllDoctors[i].TimeOut) {
            AllDoctors[i].patients.push_back(P);
            return true;
        }
    }
    return false;
}

void addPatient() {
	Patient P1;
    cin.ignore();
	cout << "Enter Patient Name: \n";
    getline(cin, P1.NameP);
	cout << "Enter Patient ID: \n";
	cin >> P1.IDPatient;
	cout << "Enter Patient Age: \n";
	cin >> P1.AgeP;
	cout << "Enter Patient Disease: \n";
    cin.ignore();
    getline(cin, P1.DiseaseP);
	cout << "Enter Time: (Format e.g: 12.20)\n";
	cin >> P1.TimeP;
    if (AssignDoctor(P1) == true) {
        AllPatients.push_back(P1);
        Pcount++;
        cout << "Doctor Assigned \n";

    }
    else { cout << "Doctor not available \n"; }
}
void addAppointment() {
    Appointment A1;


    cout << "Enter Patient Name: \n";
    cin.ignore();
    getline(cin, A1.NameP);

    cout << "Enter Patient ID: \n";
    cin >> A1.IDPatient;


    cout << "Enter Doctor Name: \n";
    cin.ignore();
    getline(cin, A1.NameD);

    cout << "Enter Appointment Time: \n";
    cin >> A1.TimeA;
    if (A1.TimeA > 23.59 || A1.TimeA < 0.00) {
        cout << "Invalid time. Please re enter time: ";
    }

    AllAppointments.push_back(A1);
    Acount++;

    ofstream file("appointments.txt", ios::app);
    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    file << A1.NameP << " "
        << A1.IDPatient << " "
        << A1.NameD << " "
        << A1.TimeA << endl;

    file.close();

    cout << "Appointment Added Successfully!\n";
}

void DisplayAppointments() {
    ifstream file("appointments.txt");

    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    Appointment A;
    bool found = false;

    cout << "\n--- Appointment List ---\n";

    while (file >> A.NameP >> A.IDPatient >> A.NameD >> A.TimeA) {
        found = true;

        cout << "\nPatient Name: " << A.NameP << endl;
        cout << "Patient ID: " << A.IDPatient << endl;
        cout << "Doctor Name: " << A.NameD << endl;
        cout << "Appointment Time: " << A.TimeA << endl;
    }

    if (!found) {
        cout << "No Appointments Found!\n";
    }

    file.close();
}

void Billing() {
    ifstream file("billing.txt");

    if (!file) {
        cout << "Error opening file!" << endl;
        return ;
    }

    int totalBill = 0;
    int NoB;
    string SelectedB;

    cout << "Enter number of services patient used: ";
    cin >> NoB;
    cin.ignore();
    for (int i = 0; i < NoB; i++) {
        cout << "Enter service name from the list below: \n X-Ray \n Blood Test \n CT Scan \n Minor Surgery \n Heart Surgery \n Kidney Transplant \n OPD Charges \n Full Body Scan \n ";
        getline(cin, SelectedB);

        
        file.clear(); //clears eof flags so that it can be read again
        file.seekg(0); //returns to line 0 ->start of file

        string line;
        bool found = false;

        while (getline(file, line)) {
            
            if (line.find(SelectedB) != string::npos) { //npos returned if SelectedB not found & line index ret if found
                int amount = stoi(line.substr(line.find_last_of(' ') + 1)); //string to int conv -> file has nums as strings 
                totalBill += amount;
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Service not found!" << endl;
        }
    }

    file.close();

    cout << "\nTotal Bill of Patient: " << totalBill << endl;

}

//Billing Patient List Doctor List
void Pdischarge(int ID) {
    for (int i = 0; i < Pcount; i++) {
        if (AllPatients[i].IDPatient == ID) {
            AllPatients.erase(AllPatients.begin() + i);
            cout << "Patient discharged!" << endl;
            Pcount--;
        }
        else { cout << "Patient not found!! \n"; }
    }
}

void DisplaySalary() {
    for (int i = 0; i < Dcount; i++) {
        cout << "Doctors Name: " << AllDoctors[i].NameD << endl << "Doctors Salary: $" << AllDoctors[i].salaryD << endl << endl;

    }
        
}
void addDoctor() {
    Doctor D1;
    cin.ignore();

    cout << "Enter Doctor Name: \n";
    getline(cin, D1.NameD);

    cout << "Enter Time In: \n";
    cin >> D1.TimeIn;
    if (D1.TimeIn > 23.59 || D1.TimeIn < 0.00) {
        cout << "Invalid time. Please re enter time: ";
    }

    cout << "Enter Time Out: \n";
    cin >> D1.TimeOut;
    if (D1.TimeOut > 23.59 || D1.TimeOut < 0.00) {
        cout << "Invalid time. Please re enter time: ";
    }
    
    AllDoctors.push_back(D1);
    Dcount++;

    ofstream file("doctorschedule.txt", ios::app);
    if (!file) {
        cout << "Error opening file\n";
        return;
    }

    file << D1.NameD << " "
        << D1.TimeIn << " "
        << D1.TimeOut << " "
        << D1.salaryD << endl;

    file.close();

    cout << "Doctor Added \n";
}

void Doctors() {
    cout << "Doctors " << endl << endl;
    for (int i = 0; i < Dcount; i++) {
        cout << "Doctors Name: " << AllDoctors[i].NameD << ": " << AllDoctors[i].TimeIn << " to " << AllDoctors[i].TimeOut << endl;
    }
}

int main() {
    cout << fixed << setprecision(2);
    int choice;
    do {
        cout << "-------- HOSPITAL MANAGEMENT SYSTEM --------\n\n";
        cout << "1. Add Patient \n";
        cout << "2. Discharge Patient \n";
        cout << "3. Generate Bill \n";
        cout << "4. View Salaries \n";
        cout << "5. Add Doctor \n";
        cout << "6. View Doctors \n";
        cout << "7. Add Appointment \n";
        cout << "8. View Appointments \n";
        cout << "9. Exit \n\n";
        cin >> choice;

        switch (choice) {
        case 1:
            addPatient();
            break;

        case 2: {
            int id;
            cout << "Enter Patient ID: ";
            cin >> id;
            Pdischarge(id);
            break;
        }

        
        

        case 3:
            Billing();
            break;

        case 4:
            DisplaySalary();
            break;
        
        case 5: 
            addDoctor();
            break;


        case 6:
            Doctors();
            break;

        case 7:
            addAppointment();
            break;

        case 8:
            DisplayAppointments();
            break;

        case 9:
            break;

        default:
            cout << "Invalid Choice!\n";
        }
    } while (choice != 9);
            return 0;
    } 

