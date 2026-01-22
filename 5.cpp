#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Abstract Base Class
class Person {
public:
    virtual void input() = 0;
    virtual void display() = 0;
    virtual int getID() = 0;
    virtual ~Person() {}
};

// Helper function for validated integer input
int getValidatedInt(const string& prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cout << "Invalid input! Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

// Patient Class
class Patient : public Person {
private:
    int id;
    string name;
    int age;
    string gender;
    string diagnosis;

public:
    void input() override {
        id = getValidatedInt("Enter Patient ID: ");
        cout << "Enter Patient Name: ";
        getline(cin, name);
        age = getValidatedInt("Enter Age: ");
        cout << "Enter Gender: ";
        getline(cin, gender);
        cout << "Enter Diagnosis: ";
        getline(cin, diagnosis);
    }

    void display() override {
        cout << "Patient ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Gender: " << gender << endl;
        cout << "Diagnosis: " << diagnosis << endl;
    }

    int getID() override {
        return id;
    }

    string getDiagnosis() const {
        return diagnosis;
    }
};

// Doctor Class
class Doctor {
private:
    string name;
    int age;
    string department;
    string qualification;

public:
    void input() {
        cout << "Enter Doctor Name: ";
        getline(cin, name);
        age = getValidatedInt("Enter Doctor Age: ");
        cout << "Enter Department (e.g., Dermatology, Andrology): ";
        getline(cin, department);
        cout << "Enter Educational Qualification (e.g., MBBS, MD, FCPS): ";
        getline(cin, qualification);
    }

    void display() const {
        cout << "Doctor Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Department: " << department << endl;
        cout << "Qualification: " << qualification << endl;
    }

    string getDepartment() const {
        return department;
    }
};

// Hospital Class
class Hospital {
private:
    Person* patients[100];
    int patientCount;

    Doctor doctors[10];
    int doctorCount;

public:
    Hospital() {
        patientCount = 0;
        doctorCount = 0;
    }

    // Patient Segment
    void addPatient() {
        if (patientCount >= 100) {
            cout << "Patient limit reached!\n";
            return;
        }
        patients[patientCount] = new Patient();
        patients[patientCount]->input();
        patientCount++;
        cout << " Patient added successfully!\n";
    }

    void displayPatients() {
        if (patientCount == 0) {
            cout << "No patient records found.\n";
            return;
        }
        for (int i = 0; i < patientCount; i++) {
            cout << "\n--- Patient " << i + 1 << " ---\n";
            patients[i]->display();
        }
    }

    void searchPatient() {
        int id = getValidatedInt("Enter Patient ID to search: ");
        for (int i = 0; i < patientCount; i++) {
            if (patients[i]->getID() == id) {
                patients[i]->display();
                return;
            }
        }
        cout << "Patient with ID " << id << " not found.\n";
    }

    void deletePatient() {
        int id = getValidatedInt("Enter Patient ID to delete: ");
        for (int i = 0; i < patientCount; i++) {
            if (patients[i]->getID() == id) {
                delete patients[i];
                for (int j = i; j < patientCount - 1; j++) {
                    patients[j] = patients[j + 1];
                }
                patientCount--;
                cout << "Patient with ID " << id << " deleted successfully.\n";
                return;
            }
        }
        cout << "Patient with ID " << id << " not found.\n";
    }

    // Doctor Segment
    void addDoctors() {
        int count = getValidatedInt("Enter number of doctors to add (max 10): ");
        if (count + doctorCount > 10) {
            cout << "Cannot add more than 10 doctors in total.\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            cout << "\n--- Enter details for Doctor " << doctorCount + 1 << " ---\n";
            doctors[doctorCount].input();
            doctorCount++;
        }
        cout << "Doctors added successfully!\n";
    }

    void displayDoctorsByDepartment() {
        if (doctorCount == 0) {
            cout << "No doctors available.\n";
            return;
        }

        string dept;
        cout << "Enter department to view doctors (e.g., Dermatology): ";
        getline(cin, dept);

        if (dept.empty()) {
            cout << "No input received. Please enter a valid department.\n";
            return;
        }

        bool found = false;
        for (int i = 0; i < doctorCount; i++) {
            if (doctors[i].getDepartment() == dept) {
                cout << "\n--- Doctor " << i + 1 << " ---\n";
                doctors[i].display();
                found = true;
            }
        }

        if (!found) {
            cout << "No doctor available for this department.\n";
        }
    }

    ~Hospital() {
        for (int i = 0; i < patientCount; i++) {
            delete patients[i];
        }
    }
};

// Main Function with Segmented Menu
int main() {
    Hospital hospital;
    int choice;

    while (true) {
        cout << "\n==============================\n";
        cout << " Hospital Management System\n";
        cout << "==============================\n";

        // Patient Segment
        cout << "\n--- Patient Segment ---\n";
        cout << "1. Add Patient\n";
        cout << "2. Display Patients\n";
        cout << "3. Search Patient\n";
        cout << "4. Delete Patient\n";

        // Doctor Segment
        cout << "\n--- Doctor Segment ---\n";
        cout << "5. Add Doctors\n";
        cout << "6. View Doctors by Department\n";

        // Exit
        cout << "\n7. Exit\n";
        choice = getValidatedInt("Enter your choice: ");

        switch (choice) {
            // Patient Segment
            case 1: hospital.addPatient(); break;
            case 2: hospital.displayPatients(); break;
            case 3: hospital.searchPatient(); break;
            case 4: hospital.deletePatient(); break;

            // Doctor Segment
            case 5: hospital.addDoctors(); break;
            case 6: hospital.displayDoctorsByDepartment(); break;

            // Exit
            case 7:
                cout << "\n Thank you for using the system, Iftekher. Stay healthy!\n";
                return 0;

            default:
                cout << " Invalid choice! Please try again.\n";
        }
    }
}
