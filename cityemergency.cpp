#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <limits>

using namespace std;

// Emergency structure
struct Emergency {
    int id;
    string type;
    string location;
    string description;
    int priority;          
    float distance;        
    int responseTime;      
    string teamAssigned;   
    int rating;            
    string feedback;       
    string status;
};

int globalID = 0;

// Assign priority
int assignPriority(string type) {
    if (type == "Fire" || type == "Medical")
        return 1;
    else if (type == "Accident" || type == "Police")
        return 2;
    else
        return 3;
}

// Comparator for priority queue
struct ComparePriority {
    bool operator()(Emergency const& e1, Emergency const& e2) {

        if (e1.priority != e2.priority)
            return e1.priority > e2.priority;

        if (e1.distance != e2.distance)
            return e1.distance > e2.distance;

        return e1.id > e2.id;
    }
};

int main() {

    priority_queue<Emergency, vector<Emergency>, ComparePriority> pq;
    vector<Emergency> logs;

    int choice;

    do {
        cout << "\n===== CITY EMERGENCY RESPONSE DISPATCHER =====\n";
        cout << "1. Add New Emergency\n";
        cout << "2. View Next Emergency\n";
        cout << "3. View All Emergency Logs\n";
        cout << "4. Resolve Emergency\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Try again.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // ---------------- ADD EMERGENCY ----------------
        if (choice == 1) {

            Emergency e;
            e.id = ++globalID;

            cout << "Enter Emergency Type (Fire/Medical/Accident/Police/Minor): ";
            getline(cin, e.type);

            cout << "Enter Location: ";
            getline(cin, e.location);

            cout << "Enter Description: ";
            getline(cin, e.description);

            cout << "Enter Distance from Control Room (in km): ";
            cin >> e.distance;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid distance input!\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            e.priority = assignPriority(e.type);
            e.status = "Pending";
            e.responseTime = 0;
            e.teamAssigned = "";
            e.rating = 0;
            e.feedback = "";

            pq.push(e);
            logs.push_back(e);

            cout << "Emergency added successfully!\n";
        }

        // ---------------- VIEW NEXT ----------------
        else if (choice == 2) {

            if (pq.empty()) {
                cout << "No emergency available.\n";
            } else {
                Emergency e = pq.top();
                cout << "\n--- Next Emergency ---\n";
                cout << "ID: " << e.id << endl;
                cout << "Type: " << e.type << endl;
                cout << "Location: " << e.location << endl;
                cout << "Description: " << e.description << endl;
                cout << "Distance: " << e.distance << " km\n";
                cout << "Priority: " << e.priority << endl;
                cout << "Status: " << e.status << endl;
            }
        }

        // ---------------- VIEW LOGS ----------------
        else if (choice == 3) {

            if (logs.empty()) {
                cout << "No emergency logs available.\n";
            } else {
                cout << "\n--- All Emergency Logs ---\n";
                for (size_t i = 0; i < logs.size(); i++) {

                    cout << logs[i].id << ". "
                         << logs[i].type << " | "
                         << logs[i].location << " | "
                         << logs[i].distance << " km | "
                         << logs[i].status;

                    if (logs[i].status == "Resolved") {
                        cout << " | Team: " << logs[i].teamAssigned
                             << " | Response Time: "
                             << logs[i].responseTime << " mins"
                             << " | Rating: " << logs[i].rating
                             << " | Feedback: " << logs[i].feedback;
                    }

                    cout << endl;
                }
            }
        }

        // ---------------- RESOLVE ----------------
        else if (choice == 4) {

            if (pq.empty()) {
                cout << "No emergency to resolve.\n";
            } else {

                Emergency e = pq.top();
                pq.pop();

                // Calculate response time
                e.responseTime = e.distance * 5;

                // Assign team
                if (e.type == "Fire")
                    e.teamAssigned = "Fire Brigade Team";
                else if (e.type == "Medical")
                    e.teamAssigned = "Ambulance Team";
                else if (e.type == "Accident")
                    e.teamAssigned = "Traffic Police Team";
                else if (e.type == "Police")
                    e.teamAssigned = "Police Patrol Team";
                else
                    e.teamAssigned = "General Response Team";

                cout << "\nEmergency ID " << e.id << " resolved successfully!\n";
                cout << "Team Assigned: " << e.teamAssigned << endl;
                cout << "Estimated Response Time: "
                     << e.responseTime << " minutes\n";

                // Take feedback
                int userRating;
                cout << "Rate the service (1 to 5): ";
                cin >> userRating;

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                string userFeedback;
                cout << "Enter feedback comment: ";
                getline(cin, userFeedback);

                // Update log
                for (size_t i = 0; i < logs.size(); i++) {
                    if (logs[i].id == e.id) {
                        logs[i].status = "Resolved";
                        logs[i].responseTime = e.responseTime;
                        logs[i].teamAssigned = e.teamAssigned;
                        logs[i].rating = userRating;
                        logs[i].feedback = userFeedback;
                        break;
                    }
                }

                cout << "Thank you for your feedback!\n";
            }
        }

        else if (choice == 5) {
            cout << "Exiting system...\n";
        }

        else {
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}