#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <vector>
#include <windows.h>
using namespace std;

void setColor(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

struct Patient {
    int IDPatient;
    string NameP;
    int AgeP;
    string DiseaseP;
    int hour, minute;
    int BillP = 0;
};

struct Doctor {
    string NameD;
    int inHour, inMin;
    int outHour, outMin;
    float salaryD;
    vector<Patient> patients;
};

struct Appointment {
    int IDPatient;
    string NameP;
    string NameD;
    int hour, minute;
};

vector<Patient> AllPatients;
int Pcount = 0;
vector<Doctor> AllDoctors;
int Dcount = 0;
vector<Appointment> AllAppointments;
int Acount = 0;

bool AssignDoctor(Patient P) {
    int patientTime = P.hour * 60 + P.minute;
    for (int i = 0; i < Dcount; i++) {
        int doctorIn = AllDoctors[i].inHour * 60 + AllDoctors[i].inMin;
        int doctorOut = AllDoctors[i].outHour * 60 + AllDoctors[i].outMin;
        if (patientTime >= doctorIn && patientTime <= doctorOut) {
            AllDoctors[i].patients.push_back(P);
            return true;
        }
    }
    return false;
}

void addPatient() {
    Patient P1;
    cin.ignore();
    setColor(11);
    cout << "Enter Patient Name: \n";
    setColor(7);
    getline(cin, P1.NameP);
    cout << "Enter Patient ID: \n";
    cin >> P1.IDPatient;
    cout << "Enter Patient Age: \n";
    cin >> P1.AgeP;
    cout << "Enter Patient Disease: \n";
    cin.ignore();
    getline(cin, P1.DiseaseP);
    cout << "Enter Time (HH MM): \n";
    cin >> P1.hour >> P1.minute;

    if (AssignDoctor(P1)) {
        AllPatients.push_back(P1);
        Pcount++;
        setColor(10);
        cout << "Doctor Assigned \n";
    } else {
        setColor(12);
        cout << "Doctor not available \n";
    }
    setColor(7);
}

void addAppointment() {
    Appointment A1;
    setColor(11);
    cout << "Enter Patient Name: \n";
    setColor(7);
    cin.ignore();
    getline(cin, A1.NameP);
    cout << "Enter Patient ID: \n";
    cin >> A1.IDPatient;
    cout << "Enter Doctor Name: \n";
    cin.ignore();
    getline(cin, A1.NameD);
    cout << "Enter Appointment Time (HH MM): \n";
    cin >> A1.hour >> A1.minute;

    AllAppointments.push_back(A1);
    Acount++;

    ofstream file("appointments.txt", ios::app);
    if (!file) {
        setColor(12);
        cout << "Error opening file!\n";
        setColor(7);
        return;
    }

    file << A1.NameP << " "
         << A1.IDPatient << " "
         << A1.NameD << " "
         << A1.hour << ":" << A1.minute << endl;

    file.close();
    setColor(10);
    cout << "Appointment Added Successfully!\n";
    setColor(7);
}

void DisplayAppointments() {
    ifstream file("appointments.txt");
    if (!file) {
        setColor(12);
        cout << "Error opening file!\n";
        setColor(7);
        return;
    }

    string nameP, nameD, time;
    int id;
    bool found = false;

    setColor(14);
    cout << "\n--- Appointment List ---\n";
    setColor(7);

    while (file >> nameP >> id >> nameD >> time) {
        found = true;
        cout << "\nPatient Name: " << nameP << endl;
        cout << "Patient ID: " << id << endl;
        cout << "Doctor Name: " << nameD << endl;
        cout << "Appointment Time: " << time << endl;
    }

    if (!found) {
        setColor(12);
        cout << "No Appointments Found!\n";
        setColor(7);
    }
    file.close();
}

void Billing() {
    ifstream file("billing.txt");
    if (!file) {
        setColor(12);
        cout << "Error opening file!" << endl;
        setColor(7);
        return;
    }

    int totalBill = 0;
    int NoB;
    string SelectedB;

    cout << "Enter number of services patient used: ";
    cin >> NoB;
    cin.ignore();

    for (int i = 0; i < NoB; i++) {
        cout << "Enter service name:\n";
        getline(cin, SelectedB);

        file.clear();
        file.seekg(0);

        string line;
        while (getline(file, line)) {
            if (line.find(SelectedB) != string::npos) {
                int amount = stoi(line.substr(line.find_last_of(' ') + 1));
                totalBill += amount;
                break;
            }
        }
    }

    file.close();
    setColor(10);
    cout << "\nTotal Bill of Patient: " << totalBill << endl;
    setColor(7);
}

void Pdischarge(int ID) {
    for (int i = 0; i < Pcount; i++) {
        if (AllPatients[i].IDPatient == ID) {
            AllPatients.erase(AllPatients.begin() + i);
            Pcount--;
            setColor(10);
            cout << "Patient discharged!" << endl;
            setColor(7);
            return;
        }
    }
    setColor(12);
    cout << "Patient not found!! \n";
    setColor(7);
}

void DisplaySalary() {
    for (int i = 0; i < Dcount; i++) {
        setColor(11);
        cout << "Doctors Name: " << AllDoctors[i].NameD << endl;
        setColor(7);
        cout << "Doctors Salary: $" << AllDoctors[i].salaryD << endl << endl;
    }
}

void addDoctor() {
    Doctor D1;
    cin.ignore();
    setColor(11);
    cout << "Enter Doctor Name: \n";
    setColor(7);
    getline(cin, D1.NameD);
    cout << "Enter Doctor Salary: \n";
    cin >> D1.salaryD;
    cout << "Enter Time In (HH MM): \n";
    cin >> D1.inHour >> D1.inMin;
    cout << "Enter Time Out (HH MM): \n";
    cin >> D1.outHour >> D1.outMin;

    AllDoctors.push_back(D1);
    Dcount++;

    ofstream file("doctorschedule.txt", ios::app);
    if (!file) {
        setColor(12);
        cout << "Error opening file\n";
        setColor(7);
        return;
    }

    file << D1.NameD << " "
         << D1.inHour << ":" << D1.inMin << " "
         << D1.outHour << ":" << D1.outMin << " "
         << D1.salaryD << endl;

    file.close();
    setColor(10);
    cout << "Doctor Added \n";
    setColor(7);
}

void Doctors() {
    setColor(14);
    cout << "Doctors \n\n";
    setColor(7);
    for (int i = 0; i < Dcount; i++) {
        cout << "Doctors Name: " << AllDoctors[i].NameD << ": "
             << AllDoctors[i].inHour << ":" << AllDoctors[i].inMin
             << " to "
             << AllDoctors[i].outHour << ":" << AllDoctors[i].outMin << endl;
    }
}

int main() {
    cout << fixed << setprecision(2);
    int choice;
    do {
        setColor(11);
        cout << "-------- HOSPITAL MANAGEMENT SYSTEM --------\n\n";
        setColor(7);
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
        case 1: addPatient(); break;
        case 2: {
            int id;
            cout << "Enter Patient ID: ";
            cin >> id;
            Pdischarge(id);
            break;
        }
        case 3: Billing(); break;
        case 4: DisplaySalary(); break;
        case 5: addDoctor(); break;
        case 6: Doctors(); break;
        case 7: addAppointment(); break;
        case 8: DisplayAppointments(); break;
        case 9: break;
        default:
            setColor(12);
            cout << "Invalid Choice!\n";
            setColor(7);
        }
    } while (choice != 9);
    return 0;
}
