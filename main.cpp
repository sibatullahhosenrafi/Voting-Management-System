#include "election.h"

int main() {
    cout << "\n==========================================" << endl;
    cout << "   VOTING MANAGEMENT SYSTEM     " << endl;
    cout << "==========================================\n" << endl;

    Election election("General Election 2024");

    int choice;
    do {
        if (election.isAdminLoggedIn()) {
            // Admin menu
            cout << "\n-----------------------------------------" << endl;
            cout << "         ADMIN PANEL                 " << endl;
            cout << " [" << election.getCurrentAdmin()->getUsername()
                 << " - Level " << election.getCurrentAdmin()->getAccessLevel() << "]" << endl;
            cout << "-----------------------------------------" << endl;
            cout << " 1. Display All Voters               " << endl;
            cout << " 2. Display All Candidates           " << endl;
            cout << " 3. Display Election Results         " << endl;
            cout << " 4. View Confidential Voter Info     " << endl;
            cout << " 5. Reset Voter's Vote (Level 3)     " << endl;
            cout << " 6. Adjust Candidate Votes (Level 3) " << endl;
            cout << " 7. Show Statistics                  " << endl;
            cout << " 8. Logout                           " << endl;
            cout << " 0. Exit Program                     " << endl;
            cout << "-----------------------------------------" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            cin.ignore();

            switch (choice) {
                case 1:
                    election.displayAllVoters();
                    break;
                case 2:
                    election.displayAllCandidates();
                    break;
                case 3:
                    election.displayResults();
                    break;
                case 4: {
                    int id;
                    cout << "\nEnter Voter ID: ";
                    cin >> id;
                    cin.ignore();
                    Voter* v = election.get_voter(id);
                    if (v) {
                        election.getCurrentAdmin()->viewVoterSecretInfo(*v);
                    } else {
                        cout << "[ERROR] Voter not found!" << endl;
                    }
                    break;
                }
                case 5: {
                    int id;
                    cout << "\nEnter Voter ID to reset: ";
                    cin >> id;
                    cin.ignore();
                    Voter* v = election.get_voter(id);
                    if (v) {
                        election.getCurrentAdmin()->resetVoterVote(*v);
                    } else {
                        cout << "[ERROR] Voter not found!" << endl;
                    }
                    break;
                }
                case 6: {
                    int id, adjustment;
                    cout << "\nEnter Candidate ID: ";
                    cin >> id;
                    cout << "Enter vote adjustment (+/-): ";
                    cin >> adjustment;
                    cin.ignore();
                    Candidate* c = election.getCandidate(id);
                    if (c) {
                        election.getCurrentAdmin()->adjustCandidateVotes(*c, adjustment);
                    } else {
                        cout << "[ERROR] Candidate not found!" << endl;
                    }
                    break;
                }
                case 7:
                    cout << "\n========== STATISTICS ==========" << endl;
                    cout << "Total Persons: " << Person::getallPerson() << endl;
                    cout << "Total Elections: " << Election::get_total_elections() << endl;
                    cout << "================================\n" << endl;
                    break;
                case 8:
                    election.adminLogout();
                    break;
                case 0:
                    election.saveToFile();
                    cout << "\n>>> Thank you for using the Voting Management System!" << endl;
                    cout << ">>> Data has been saved. Goodbye!\n" << endl;
                    break;
                default:
                    cout << "[ERROR] Invalid choice! Please try again." << endl;
            }
        } else {
            // Public menu
            cout << "\n-----------------------------------------" << endl;
            cout << "          MAIN MENU                  " << endl;
            cout << "-----------------------------------------" << endl;
            cout << " 1. Register Voter                   " << endl;
            cout << " 2. Register Candidate               " << endl;
            cout << " 3. Cast Vote                        " << endl;
            cout << " 4. Display All Candidates           " << endl;
            cout << " 5. Display Election Results         " << endl;
            cout << " 6. Admin Login                      " << endl;
            cout << " 0. Exit                             " << endl;
            cout << "-----------------------------------------" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            cin.ignore();

            switch (choice) {
                case 1: {
                    string name;
                    int id, age;
                    cout << "\nEnter Voter Name: ";
                    getline(cin, name);
                    cout << "Enter Voter ID: ";
                    cin >> id;
                    cout << "Enter Voter Age: ";
                    cin >> age;
                    cin.ignore();
                    election.registerVoter(name, id, age);
                    break;
                }
                case 2: {
                    string name, party;
                    int id, age;
                    cout << "\nEnter Candidate Name: ";
                    getline(cin, name);
                    cout << "Enter Candidate ID: ";
                    cin >> id;
                    cout << "Enter Candidate Age: ";
                    cin >> age;
                    cin.ignore();
                    cout << "Enter Party Name: ";
                    getline(cin, party);
                    election.registerCandidate(name, id, age, party);
                    break;
                }
                case 3: {
                    int voterId, candidateId;
                    cout << "\nEnter Voter ID: ";
                    cin >> voterId;
                    cout << "Enter Candidate ID: ";
                    cin >> candidateId;
                    cin.ignore();
                    election.castVote(voterId, candidateId);
                    break;
                }
                case 4:
                    election.displayAllCandidates();
                    break;
                case 5:
                    election.displayResults();
                    break;
                case 6: {
                    string username, password;
                    cout << "\nEnter Admin Username: ";
                    getline(cin, username);
                    cout << "Enter Password: ";
                    getline(cin, password);
                    election.adminLogin(username, password);
                    break;
                }
                case 0:
                    election.saveToFile();
                    cout << "\n>>> Thank you for using the Voting Management System!" << endl;
                    cout << ">>> Data has been saved. Goodbye!\n" << endl;
                    break;
                default:
                    cout << "[ERROR] Invalid choice! Please try again." << endl;
            }
        }
    } while (choice != 0);

    return 0;
}
