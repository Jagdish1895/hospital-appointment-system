#include <iostream>
#include <string>
#include <queue>
#include <vector>
using namespace std;

struct Patient {
    int id, age;
    string name, problem;
    Patient* next;
};

struct Appointment {
    int id, age, priority;
    string name, problem;
};

struct Compare {
    bool operator()(Appointment a, Appointment b) {
        if (a.priority == b.priority)
            return a.id > b.id;
        return a.priority > b.priority;
    }
};

Patient* head = NULL;
queue<Appointment> normalQueue;
priority_queue<Appointment, vector<Appointment>, Compare> emergencyQueue;

Patient* searchById(int id) {
    Patient* temp = head;
    while (temp != NULL) {
        if (temp->id == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

bool appointmentExists(int id) {
    queue<Appointment> q = normalQueue;
    while (!q.empty()) {
        if (q.front().id == id)
            return true;
        q.pop();
    }

    priority_queue<Appointment, vector<Appointment>, Compare> p = emergencyQueue;
    while (!p.empty()) {
        if (p.top().id == id)
            return true;
        p.pop();
    }
    return false;
}

void registerPatient() {
    Patient* p = new Patient;

    cout << "Enter patient ID: ";
    cin >> p->id;

    if (searchById(p->id) != NULL) {
        cout << "This ID is already registered.\n";
        delete p;
        return;
    }

    cout << "Enter patient name: ";
    getline(cin >> ws, p->name);
    cout << "Enter age: ";
    cin >> p->age;
    cout << "Enter health problem: ";
    getline(cin >> ws, p->problem);

    p->next = NULL;

    if (head == NULL) {
        head = p;
    } else {
        Patient* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = p;
    }

    cout << "Patient registered successfully.\n";
}

void bookAppointment() {
    int id, choice;
    cout << "Enter registered patient ID: ";
    cin >> id;

    Patient* p = searchById(id);
    if (p == NULL) {
        cout << "Patient not found. Register first.\n";
        return;
    }

    if (appointmentExists(id)) {
        cout << "This patient already has a waiting appointment.\n";
        return;
    }

    Appointment a;
    a.id = p->id;
    a.name = p->name;
    a.age = p->age;
    a.problem = p->problem;

    cout << "1. Emergency\n2. Normal\nChoose appointment type: ";
    cin >> choice;

    if (choice == 1) {
        a.priority = 1;
        emergencyQueue.push(a);
        cout << "Emergency appointment booked.\n";
    } else if (choice == 2) {
        a.priority = 2;
        normalQueue.push(a);
        cout << "Normal appointment booked.\n";
    } else {
        cout << "Invalid choice.\n";
    }
}

void viewPatients() {
    if (head == NULL) {
        cout << "No patients registered.\n";
        return;
    }

    Patient* temp = head;
    cout << "\n--- Registered Patients ---\n";
    while (temp != NULL) {
        cout << "ID: " << temp->id
             << " | Name: " << temp->name
             << " | Age: " << temp->age
             << " | Problem: " << temp->problem << "\n";
        temp = temp->next;
    }
}

void viewAppointments() {
    if (normalQueue.empty() && emergencyQueue.empty()) {
        cout << "No waiting appointments.\n";
        return;
    }

    cout << "\n--- Emergency Appointments ---\n";
    priority_queue<Appointment, vector<Appointment>, Compare> p = emergencyQueue;
    if (p.empty())
        cout << "None\n";
    while (!p.empty()) {
        Appointment a = p.top();
        cout << "ID: " << a.id << " | Name: " << a.name
             << " | Problem: " << a.problem << "\n";
        p.pop();
    }

    cout << "\n--- Normal Appointments ---\n";
    queue<Appointment> q = normalQueue;
    if (q.empty())
        cout << "None\n";
    while (!q.empty()) {
        Appointment a = q.front();
        cout << "ID: " << a.id << " | Name: " << a.name
             << " | Problem: " << a.problem << "\n";
        q.pop();
    }
}

void searchPatient() {
    int id;
    cout << "Enter patient ID: ";
    cin >> id;

    Patient* p = searchById(id);
    if (p == NULL) {
        cout << "Patient not found.\n";
    } else {
        cout << "ID: " << p->id << "\n";
        cout << "Name: " << p->name << "\n";
        cout << "Age: " << p->age << "\n";
        cout << "Problem: " << p->problem << "\n";
    }
}

void cancelAppointment() {
    int id;
    bool found = false;

    cout << "Enter patient ID to cancel appointment: ";
    cin >> id;

    queue<Appointment> q;
    while (!normalQueue.empty()) {
        Appointment a = normalQueue.front();
        normalQueue.pop();
        if (a.id == id)
            found = true;
        else
            q.push(a);
    }
    normalQueue = q;

    priority_queue<Appointment, vector<Appointment>, Compare> p;
    while (!emergencyQueue.empty()) {
        Appointment a = emergencyQueue.top();
        emergencyQueue.pop();
        if (a.id == id)
            found = true;
        else
            p.push(a);
    }
    emergencyQueue = p;

    if (found)
        cout << "Appointment cancelled.\n";
    else
        cout << "Waiting appointment not found.\n";
}

void callNextPatient() {
    if (!emergencyQueue.empty()) {
        Appointment a = emergencyQueue.top();
        emergencyQueue.pop();
        cout << "Calling emergency patient: " << a.name
             << " (ID: " << a.id << ")\n";
    } else if (!normalQueue.empty()) {
        Appointment a = normalQueue.front();
        normalQueue.pop();
        cout << "Calling normal patient: " << a.name
             << " (ID: " << a.id << ")\n";
    } else {
        cout << "No patients are waiting.\n";
    }
}

void deletePatients() {
    while (head != NULL) {
        Patient* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    int choice;

    do {
        cout << "\n=== Hospital Appointment Scheduling System ===\n";
        cout << "1. Register Patient\n";
        cout << "2. Book Appointment\n";
        cout << "3. View Registered Patients\n";
        cout << "4. View Waiting Appointments\n";
        cout << "5. Search Patient\n";
        cout << "6. Cancel Appointment\n";
        cout << "7. Call Next Patient\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: registerPatient(); break;
            case 2: bookAppointment(); break;
            case 3: viewPatients(); break;
            case 4: viewAppointments(); break;
            case 5: searchPatient(); break;
            case 6: cancelAppointment(); break;
            case 7: callNextPatient(); break;
            case 8: cout << "Thank you!\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 8);

    deletePatients();
    return 0;
}
