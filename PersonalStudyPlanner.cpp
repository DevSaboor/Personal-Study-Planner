#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <iomanip>

using namespace std;

// --- Helper Functions for UI Flow ---
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseProgress() {
    cout << "\nPress Enter to return to the menu...";
    cin.ignore();
    cin.get();
}

// ==========================================
// 1. Core Structures & Authentication Classes
// ==========================================

class User {
public:
    string username;
    string rollNumber;
    string password;

    User(string un = "", string rn = "", string pw = "") 
        : username(un), rollNumber(rn), password(pw) {}
};

class AuthSystem {
private:
    const string userFile = "users.txt";

public:
    bool registerUser(const User& newUser) {
        if (userExists(newUser.rollNumber)) {
            cout << "\nError: User with this Roll Number already exists!\n";
            return false;
        }

        ofstream outFile(userFile, ios::app);
        if (outFile.is_open()) {
            outFile << newUser.username << "," << newUser.rollNumber << "," << newUser.password << "\n";
            outFile.close();
            return true;
        }
        return false;
    }

    bool loginUser(string rollNum, string pass, User& loggedInUser) {
        ifstream inFile(userFile);
        if (!inFile.is_open()) return false;

        string line;
        while (getline(inFile, line)) {
            stringstream ss(line);
            string un, rn, pw;
            if (getline(ss, un, ',') && getline(ss, rn, ',') && getline(ss, pw, ',')) {
                if (rn == rollNum && pw == pass) {
                    loggedInUser = User(un, rn, pw);
                    inFile.close();
                    return true;
                }
            }
        }
        inFile.close();
        return false;
    }

private:
    bool userExists(string rollNum) {
        ifstream inFile(userFile);
        if (!inFile.is_open()) return false;
        string line;
        while (getline(inFile, line)) {
            stringstream ss(line);
            string un, rn;
            getline(ss, un, ',');
            getline(ss, rn, ',');
            if (rn == rollNum) {
                inFile.close();
                return true;
            }
        }
        inFile.close();
        return false;
    }
};

// ==========================================
// 2. Study Planner Architecture
// ==========================================

struct Subject {
    string name;
    int totalHours;
    int completedHours;
    int daysToDeadline;

    Subject(string n = "", int h = 0, int d = 0, int comp = 0)
        : name(n), totalHours(h), daysToDeadline(d), completedHours(comp) {}
};

// Base Class demonstrating Strategy Pattern / Polymorphism foundations
class Planner {
protected:
    string rollNumber;
    vector<Subject> subjects;
    string getFilename() const { return "planner_" + rollNumber + ".txt"; }

public:
    Planner(string rn) : rollNumber(rn) { loadPlannerData(); }
    virtual ~Planner() {}

    void addSubject(const Subject& sub) {
        subjects.push_back(sub);
        savePlannerData();
        cout << "\nSubject added successfully!\n";
    }

    void removeSubject(int index) {
        if (index >= 0 && index < subjects.size()) {
            subjects.erase(subjects.begin() + index);
            savePlannerData();
            cout << "\nSubject removed successfully!\n";
        } else {
            cout << "\nInvalid index selection.\n";
        }
    }

    void updateProgress(int index, int hours) {
        if (index >= 0 && index < subjects.size()) {
            subjects[index].completedHours += hours;
            if (subjects[index].completedHours > subjects[index].totalHours) {
                subjects[index].completedHours = subjects[index].totalHours;
            }
            savePlannerData();
            cout << "\nProgress updated successfully!\n";
        }
    }

    void trackProgress() const {
        cout << "\n================ CURRENT PROGRESS ================\n";
        if (subjects.empty()) {
            cout << "No subjects added yet!\n";
            return;
        }
        cout << left << setw(5) << "ID" << setw(20) << "Subject" << setw(15) << "Hours (C/T)" << setw(12) << "Deadline" << "Status\n";
        cout << string(60, '-') << "\n";
        for (size_t i = 0; i < subjects.size(); ++i) {
            int pending = subjects[i].totalHours - subjects[i].completedHours;
            cout << left << setw(5) << i 
                 << setw(20) << subjects[i].name 
                 << setw(5) << to_string(subjects[i].completedHours) + "/" + to_string(subjects[i].totalHours)
                 << setw(10) << ""
                 << setw(12) << to_string(subjects[i].daysToDeadline) + " Days"
                 << (pending == 0 ? "Completed" : "Pending") << "\n";
        }
    }

    // Pure virtual function demonstrating Polymorphism
    virtual void generateSchedule() = 0;

    void savePlannerData() const {
        ofstream outFile(getFilename());
        if (!outFile.is_open()) return;
        for (const auto& sub : subjects) {
            outFile << sub.name << "," << sub.totalHours << "," << sub.daysToDeadline << "," << sub.completedHours << "\n";
        }
        outFile.close();
    }

    void loadPlannerData() {
        subjects.clear();
        ifstream inFile(getFilename());
        if (!inFile.is_open()) return;
        string line;
        while (getline(inFile, line)) {
            stringstream ss(line);
            string name, th, dd, ch;
            if (getline(ss, name, ',') && getline(ss, th, ',') && getline(ss, dd, ',') && getline(ss, ch, ',')) {
                subjects.push_back(Subject(name, stoi(th), stoi(dd), stoi(ch)));
            }
        }
        inFile.close();
    }

    bool hasSubjects() const { return !subjects.empty(); }
    size_t getSubjectCount() const { return subjects.size(); }
};

// --- Inheritance and Polymorphism Implementations ---

// Strategy 1: Standard Daily Schedule Strategy
class DailyPlanner : public Planner {
public:
    DailyPlanner(string rn) : Planner(rn) {}

    void generateSchedule() override {
        cout << "\n================ BALANCED DAILY SCHEDULE ================\n";
        if (subjects.empty()) {
            cout << "Add subjects first to generate a workload schedule.\n";
            return;
        }

        for (const auto& sub : subjects) {
            int pendingHours = sub.totalHours - sub.completedHours;
            if (pendingHours <= 0) continue;

            // Simple load balancing math calculation
            double hoursPerDay = (sub.daysToDeadline > 0) ? (double)pendingHours / sub.daysToDeadline : pendingHours;
            cout << " -> " << sub.name << ": Dedicate " << fixed << setprecision(1) << hoursPerDay 
                 << " hours/day for the next " << sub.daysToDeadline << " days.\n";
        }
    }
};

// Strategy 2: Exam Sprint / High-priority Strategy (Inheritance Level 2)
class ExamPlanner : public Planner {
public:
    ExamPlanner(string rn) : Planner(rn) {}

    void generateSchedule() override {
        cout << "\n================ CRITICAL EXAM SPRINT SCHEDULE ================\n";
        if (subjects.empty()) {
            cout << "No upcoming exams tracks defined.\n";
            return;
        }

        for (const auto& sub : subjects) {
            int pendingHours = sub.totalHours - sub.completedHours;
            if (pendingHours <= 0) continue;

            // Exam logic flags items with short deadlines (< 5 days) as CRITICAL
            cout << " -> " << sub.name << " [Deadline: " << sub.daysToDeadline << " days left]\n";
            if (sub.daysToDeadline <= 5) {
                cout << "    *** CRITICAL: High Intensity required! Focus " << (pendingHours / 2.0) 
                     << " hours immediately over weekends.\n";
            } else {
                cout << "    Standard review tracking pace: Study " << (pendingHours / 4.0) << " hours per block.\n";
            }
        }
    }
};

// ==========================================
// 3. User Interface Application Execution Flow
// ==========================================

void runDashboard(User user) {
    Planner* planner = nullptr;
    int choice;

    while (true) {
        clearScreen();
        cout << "==================================================\n";
        cout << "   WELCOME TO YOUR STUDY PLANNER, " << user.username << "!\n";
        cout << "==================================================\n";
        cout << "1. View Progress & Track Subjects\n";
        cout << "2. Add a New Subject\n";
        cout << "3. Update Study Progress Hours\n";
        cout << "4. Drop/Remove a Subject\n";
        cout << "5. Generate Balanced Daily Schedule\n";
        cout << "6. Generate Critical Exam Sprint Schedule\n";
        cout << "7. Logout\n";
        cout << "Select an option: ";
        cin >> choice;

        // Initialize matching strategy object profiles dynamically
        if (choice == 5) {
            if (planner) delete planner;
            planner = new DailyPlanner(user.rollNumber);
        } else if (choice == 6) {
            if (planner) delete planner;
            planner = new ExamPlanner(user.rollNumber);
        } else if (!planner) {
            planner = new DailyPlanner(user.rollNumber); // Default operational instance
        }

        switch (choice) {
            case 1:
                clearScreen();
                planner->trackProgress();
                pauseProgress();
                break;
            case 2: {
                clearScreen();
                string sName;
                int hours, days;
                cout << "--- Add Subject Structure ---\n";
                cout << "Enter Subject Name: ";
                cin.ignore();
                getline(cin, sName);
                cout << "Enter Total Planned Study Hours: ";
                cin >> hours;
                cout << "Enter Days Remaining until Deadline: ";
                cin >> days;
                planner->addSubject(Subject(sName, hours, days));
                pauseProgress();
                break;
            }
            case 3: {
                clearScreen();
                planner->trackProgress();
                if (planner->hasSubjects()) {
                    int id, hours;
                    cout << "\nEnter Subject ID to update: ";
                    cin >> id;
                    cout << "Enter hours completed in this session: ";
                    cin >> hours;
                    planner->updateProgress(id, hours);
                }
                pauseProgress();
                break;
            }
            case 4: {
                clearScreen();
                planner->trackProgress();
                if (planner->hasSubjects()) {
                    int id;
                    cout << "\nEnter Subject ID to remove: ";
                    cin >> id;
                    planner->removeSubject(id);
                }
                pauseProgress();
                break;
            }
            case 5:
            case 6:
                clearScreen();
                planner->generateSchedule();
                pauseProgress();
                break;
            case 7:
                delete planner;
                cout << "\nLogging out context profiles successfully...\n";
                return;
            default:
                cout << "\nInvalid system configuration index selection!\n";
                pauseProgress();
        }
    }
}

int main() {
    AuthSystem auth;
    int mainMenuChoice;

    while (true) {
        clearScreen();
        cout << "=============================================\n";
        cout << "         PERSONAL STUDY PLANNER APP          \n";
        cout << "=============================================\n";
        cout << "1. User Registration\n";
        cout << "2. Account Login\n";
        cout << "3. Exit System Applications\n";
        cout << "Choose Action option: ";
        cin >> mainMenuChoice;

        if (mainMenuChoice == 3) {
            cout << "\nShutting down system planner pipeline. Goodbye!\n";
            break;
        }

        switch (mainMenuChoice) {
            case 1: {
                clearScreen();
                string un, rn, pw;
                cout << "--- Register Account Identity ---\n";
                cout << "Enter Username: ";
                cin.ignore();
                getline(cin, un);
                cout << "Enter Unique Roll Number: ";
                cin >> rn;
                cout << "Enter Security Password: ";
                cin >> pw;

                if (auth.registerUser(User(un, rn, pw))) {
                    cout << "\nRegistration successful! Profiling saved to files.\n";
                }
                pauseProgress();
                break;
            }
            case 2: {
                clearScreen();
                string rn, pw;
                User activeSessionUser;
                cout << "--- Login Gateway Interface ---\n";
                cout << "Enter Roll Number: ";
                cin >> rn;
                cout << "Enter Password: ";
                cin >> pw;

                if (auth.loginUser(rn, pw, activeSessionUser)) {
                    cout << "\nAccess Verified! Redirecting to user environment dashboard...\n";
                    pauseProgress();
                    runDashboard(activeSessionUser);
                } else {
                    cout << "\nAuthentication Denied: Invalid Credentials matched.\n";
                    pauseProgress();
                }
                break;
            }
            default:
                cout << "\nUnknown context selected!\n";
                pauseProgress();
        }
    }
    return 0;
}
