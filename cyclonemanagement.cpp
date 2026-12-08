#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <iomanip>
#include <limits>
using namespace std;

// ---------- INPUT FUNCTIONS ----------

int getInt(string message) {
    int value;
    cout << message;
    while (!(cin >> value)) {
        cout << "Enter a valid number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

string getString(string message) {
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

// ---------- CYCLONE MONITORING ----------

class Cyclone {
public:
    int id;
    string name;
    double windSpeed;
    string intensity;

    Cyclone(int i, string n, double w) {
        id = i;
        name = n;
        windSpeed = w;

        if (windSpeed < 63)
            intensity = "Low";
        else if (windSpeed < 89)
            intensity = "Moderate";
        else if (windSpeed < 118)
            intensity = "High";
        else
            intensity = "Very High";
    }

    void display() const {
        cout << left << setw(8) << id
             << setw(20) << name
             << setw(15) << windSpeed
             << intensity << endl;
    }
};

// ---------- LOCATION AND RISK ASSESSMENT ----------

class Location {
public:
    string name;
    double windSpeed;
    string riskLevel;

    Location(string n, double w) {
        name = n;
        windSpeed = w;

        if (windSpeed < 63)
            riskLevel = "Low";
        else if (windSpeed < 89)
            riskLevel = "Moderate";
        else if (windSpeed < 118)
            riskLevel = "High";
        else
            riskLevel = "Very High";
    }

    void display() const {
        cout << left << setw(22) << name
             << setw(18) << windSpeed
             << riskLevel << endl;
    }
};

// ---------- SHELTER MANAGEMENT ----------

class Shelter {
private:
    int id;
    string name;
    string location;
    int capacity;
    int occupied;

public:
    Shelter(int i, string n, string l, int c) {
        id = i;
        name = n;
        location = l;
        capacity = c;
        occupied = 0;
    }

    bool evacuate(int people) {
        if (people <= 0 || people > capacity - occupied)
            return false;

        occupied += people;
        return true;
    }

    void display() const {
        cout << left << setw(8) << id
             << setw(20) << name
             << setw(18) << location
             << setw(12) << capacity
             << occupied << "/" << capacity << endl;
    }

    int getId() const {
        return id;
    }
};

// ---------- RESOURCE MANAGEMENT ----------

class Resource {
private:
    int id;
    string name;
    int quantity;

public:
    Resource(int i, string n, int q) {
        id = i;
        name = n;
        quantity = q;
    }

    bool allocate(int amount) {
        if (amount <= 0 || amount > quantity)
            return false;

        quantity -= amount;
        return true;
    }

    void display() const {
        cout << left << setw(8) << id
             << setw(22) << name
             << quantity << endl;
    }

    int getId() const {
        return id;
    }
};

// ---------- ABSTRACT RESPONSE UNIT ----------

class ResponseUnit {
protected:
    int id;
    string name;

public:
    ResponseUnit(int i, string n) {
        id = i;
        name = n;
    }

    virtual void respond() const = 0;

    virtual void display() const {
        cout << "ID: " << id
             << " | Name: " << name;
    }

    virtual ~ResponseUnit() {}
};

// ---------- RESCUE TEAM ----------

class RescueTeam : public ResponseUnit {
public:
    RescueTeam(int i, string n) : ResponseUnit(i, n) {}

    void respond() const override {
        cout << "Rescue Team " << name
             << " is conducting rescue operations." << endl;
    }

    void display() const override {
        cout << "Rescue Team | ID: " << id
             << " | Name: " << name << endl;
    }
};

// ---------- MEDICAL TEAM ----------

class MedicalTeam : public ResponseUnit {
public:
    MedicalTeam(int i, string n) : ResponseUnit(i, n) {}

    void respond() const override {
        cout << "Medical Team " << name
             << " is providing emergency medical assistance." << endl;
    }

    void display() const override {
        cout << "Medical Team | ID: " << id
             << " | Name: " << name << endl;
    }
};

// ---------- RECOVERY MANAGEMENT ----------

class Recovery {
public:
    int id;
    string location;
    string damage;
    int progress;

    Recovery(int i, string l, string d) {
        id = i;
        location = l;
        damage = d;
        progress = 0;
    }

    void updateProgress(int value) {
        if (value < 0 || value > 100) {
            cout << "Progress must be between 0 and 100.\n";
            return;
        }

        progress = value;
        cout << "Recovery progress updated.\n";
    }

    void display() const {
        cout << left << setw(8) << id
             << setw(20) << location
             << setw(25) << damage
             << progress << "%" << endl;
    }
};

// ---------- MAIN PROJECT SYSTEM ----------

class ProjectPhoenix {
private:
    vector<Cyclone> cyclones;
    vector<Location> locations;
    vector<Shelter> shelters;
    vector<Resource> resources;
    vector<Recovery> recoveries;

    vector<unique_ptr<ResponseUnit>> teams;

    int cycloneId = 1;
    int shelterId = 1;
    int resourceId = 1;
    int recoveryId = 1;

public:

    ProjectPhoenix() {
        // Default response teams
        teams.push_back(unique_ptr<ResponseUnit>(new RescueTeam(1, "Team Alpha")));
		teams.push_back(unique_ptr<ResponseUnit>(new MedicalTeam(2, "Team Beta")));

        // Sample resources
        resources.emplace_back(resourceId++, "Food Packets", 500);
        resources.emplace_back(resourceId++, "Water Bottles", 1000);
        resources.emplace_back(resourceId++, "Medical Kits", 200);

        // Sample shelters
        shelters.emplace_back(shelterId++, "Central Shelter",
                              "Chennai", 500);
        shelters.emplace_back(shelterId++, "Relief Centre",
                              "Cuddalore", 300);
    }

    // 1. Cyclone Monitoring
    void addCyclone() {
        string name = getString("Enter cyclone name: ");
        double speed = getInt("Enter wind speed (km/h): ");

        if (speed < 0) {
            cout << "Wind speed cannot be negative.\n";
            return;
        }

        cyclones.emplace_back(cycloneId++, name, speed);
        cout << "Cyclone registered successfully.\n";
    }

    void showCyclones() const {
        cout << "\n--- CYCLONE RECORDS ---\n";
        cout << left << setw(8) << "ID"
             << setw(20) << "Name"
             << setw(15) << "Wind Speed"
             << "Intensity\n";

        for (const auto& c : cyclones)
            c.display();

        if (cyclones.empty())
            cout << "No cyclone records available.\n";
    }

    // 2. Risk Assessment
    void assessRisk() {
        string name = getString("Enter location name: ");
        double speed = getInt("Enter estimated wind speed (km/h): ");

        if (speed < 0) {
            cout << "Wind speed cannot be negative.\n";
            return;
        }

        locations.emplace_back(name, speed);

        cout << "\nRisk Assessment Result\n";
        locations.back().display();
    }

    void showLocations() const {
        cout << "\n--- LOCATION RISK REPORT ---\n";
        cout << left << setw(22) << "Location"
             << setw(18) << "Wind Speed"
             << "Risk Level\n";

        for (const auto& l : locations)
            l.display();

        if (locations.empty())
            cout << "No locations assessed.\n";
    }

    // 3. Evacuation Management
    void addShelter() {
        string name = getString("Enter shelter name: ");
        string location = getString("Enter location: ");
        int capacity = getInt("Enter shelter capacity: ");

        if (capacity <= 0) {
            cout << "Capacity must be positive.\n";
            return;
        }

        shelters.emplace_back(shelterId++, name, location, capacity);
        cout << "Shelter added successfully.\n";
    }

    void showShelters() const {
        cout << "\n--- SHELTER DETAILS ---\n";
        cout << left << setw(8) << "ID"
             << setw(20) << "Shelter"
             << setw(18) << "Location"
             << setw(12) << "Capacity"
             << "Occupied\n";

        for (const auto& s : shelters)
            s.display();
    }

    void evacuatePeople() {
        showShelters();

        int id = getInt("\nEnter shelter ID: ");
        int people = getInt("Enter number of people: ");

        for (auto& s : shelters) {
            if (s.getId() == id) {
                if (s.evacuate(people))
                    cout << "Evacuation registered successfully.\n";
                else
                    cout << "Invalid number or insufficient capacity.\n";
                return;
            }
        }

        cout << "Shelter not found.\n";
    }

    // 4. Rescue Coordination
    void showTeams() const {
        cout << "\n--- RESPONSE TEAMS ---\n";

        for (const auto& team : teams)
            team->display();
    }

    void dispatchTeam() const {
        showTeams();

        int id = getInt("\nEnter team ID to dispatch: ");

        for (const auto& team : teams) {
            // Team IDs are 1 and 2 in this version.
            if ((id == 1 && dynamic_cast<RescueTeam*>(team.get())) ||
                (id == 2 && dynamic_cast<MedicalTeam*>(team.get()))) {
                team->respond();
                return;
            }
        }

        cout << "Team not found.\n";
    }

    // 5. Resource Management
    void showResources() const {
        cout << "\n--- AVAILABLE RESOURCES ---\n";
        cout << left << setw(8) << "ID"
             << setw(22) << "Resource"
             << "Quantity\n";

        for (const auto& r : resources)
            r.display();
    }

    void allocateResource() {
        showResources();

        int id = getInt("\nEnter resource ID: ");
        int amount = getInt("Enter quantity to allocate: ");

        for (auto& r : resources) {
            if (r.getId() == id) {
                if (r.allocate(amount))
                    cout << "Resource allocated successfully.\n";
                else
                    cout << "Invalid quantity or insufficient stock.\n";
                return;
            }
        }

        cout << "Resource not found.\n";
    }

    // 6. Recovery Management
    void addRecoveryRecord() {
        string location = getString("Enter affected location: ");
        string damage = getString("Enter damage description: ");

        recoveries.emplace_back(recoveryId++, location, damage);
        cout << "Recovery record created.\n";
    }

    void showRecovery() const {
        cout << "\n--- RECOVERY REPORT ---\n";
        cout << left << setw(8) << "ID"
             << setw(20) << "Location"
             << setw(25) << "Damage"
             << "Progress\n";

        for (const auto& r : recoveries)
            r.display();

        if (recoveries.empty())
            cout << "No recovery records available.\n";
    }

    void updateRecovery() {
        showRecovery();

        int id = getInt("\nEnter recovery record ID: ");

        for (auto& r : recoveries) {
            if (r.id == id) {
                int progress = getInt("Enter recovery progress (0-100): ");
                r.updateProgress(progress);
                return;
            }
        }

        cout << "Recovery record not found.\n";
    }

    // MAIN MENU
    void run() {
        int choice;

        do {
            cout << "\n========================================\n";
            cout << "       PROJECT PHOENIX\n";
            cout << " CYCLONE MANAGEMENT SYSTEM\n";
            cout << "========================================\n";

            cout << "1.  Register Cyclone\n";
            cout << "2.  View Cyclone Records\n";
            cout << "3.  Assess Location Risk\n";
            cout << "4.  View Risk Assessment\n";
            cout << "5.  Add Emergency Shelter\n";
            cout << "6.  View Shelters\n";
            cout << "7.  Register Evacuation\n";
            cout << "8.  View Response Teams\n";
            cout << "9.  Dispatch Response Team\n";
            cout << "10. View Available Resources\n";
            cout << "11. Allocate Resources\n";
            cout << "12. Add Recovery Record\n";
            cout << "13. View Recovery Records\n";
            cout << "14. Update Recovery Progress\n";
            cout << "0.  Exit\n";

            cout << "----------------------------------------\n";

            choice = getInt("Enter your choice: ");

            switch (choice) {
                case 1: addCyclone(); break;
                case 2: showCyclones(); break;
                case 3: assessRisk(); break;
                case 4: showLocations(); break;
                case 5: addShelter(); break;
                case 6: showShelters(); break;
                case 7: evacuatePeople(); break;
                case 8: showTeams(); break;
                case 9: dispatchTeam(); break;
                case 10: showResources(); break;
                case 11: allocateResource(); break;
                case 12: addRecoveryRecord(); break;
                case 13: showRecovery(); break;
                case 14: updateRecovery(); break;
                case 0:
                    cout << "\nThank you for using Project Phoenix!\n";
                    break;
                default:
                    cout << "Invalid choice. Try again.\n";
            }

        } while (choice != 0);
    }
};

// ---------- MAIN FUNCTION ----------

int main() {
    ProjectPhoenix system;
    system.run();
    return 0;
}
