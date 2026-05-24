#include "election.h"
#include <iostream>
#include <fstream>
using namespace std;

int Election::totalElections = 0;

Election::Election(string name) : electionName(name), currentAdmin(nullptr) {
    totalElections++;
    loadFromFile();
}

Election::~Election() {
    cout << "[INFO] Saving data before exit..." << endl;
    saveToFile();
    if (currentAdmin) delete currentAdmin;
    totalElections--;
}

bool Election::adminLogin( string& username,  string& password) {
    if (currentAdmin) {
        cout << "[INFO] An admin is already logged in. Logout first." << endl;
        return false;
    }

    currentAdmin = Admin::authenticate(username, password);
    if (currentAdmin) {
        cout << "\n Admin login successful!" << endl;
        cout << "Welcome, " << currentAdmin->getUsername()
             << " (Level " << currentAdmin->getAccessLevel() << ")" << endl;
        return true;
    } else {
        cout << "[ERROR] Invalid credentials!" << endl;
        return false;
    }
}

void Election::adminLogout() {
    if (currentAdmin) {
        cout << " Admin " << currentAdmin->getUsername() << " logged out." << endl;
        delete currentAdmin;
        currentAdmin = nullptr;
    } else {
        cout << "[ERROR] No admin is currently logged in." << endl;
    }
}

bool Election::isAdminLoggedIn()  {
    return currentAdmin != nullptr;
}

Admin* Election::getCurrentAdmin()  {
    return currentAdmin;
}

void Election::registerVoter( string& name, int id, int age) {
    for ( auto& voter : voters) {
        if (voter.getId() == id) {
            cout << "[ERROR] Voter ID already exists!" << endl;
            return;
        }
    }

    if (age < 18) {
        cout << "[ERROR] Voter must be at least 18 years old to register!" << endl;
        return;
    }

    string password;
    cout << "Set password for voter " << name << " (ID: " << id << "): ";
    password = getHiddenPassword();

    Voter v(name, id, age, password);
    voters.push_back(v);
    cout << " Voter registered successfully!" << endl;
}

void Election::registerCandidate( string& name, int id, int age,  string& party) {
    for ( auto& candidate : candidates) {
        if (candidate.getId() == id) {
            cout << "[ERROR] Candidate ID already exists!" << endl;
            return;
        }
    }

    if (age < 25) {
        cout << "[ERROR] Candidate must be at least 25 years old to register!" << endl;
        return;
    }

    Candidate c(name, id, age, party);
    candidates.push_back(c);
    cout << " Candidate registered successfully!" << endl;
}

void Election::castVote(int voterId, int candidateId) {
    auto voterIt = find_if(voters.begin(), voters.end(),
        [voterId]( Voter& v) { return v.getId() == voterId; });

    if (voterIt == voters.end()) {
        cout << "[ERROR] Voter ID not found!" << endl;
        return;
    }

    if (!voterIt->isEligibleToVote()) {
        cout << "[ERROR] Voter is not eligible to vote! Minimum age is 18." << endl;
        return;
    }

    if (voterIt->getHasVoted()) {
        cout << "[ERROR] This voter has already voted!" << endl;
        return;
    }

    auto candidateIt = find_if(candidates.begin(), candidates.end(),
        [candidateId]( Candidate& c) { return c.getId() == candidateId; });

    if (candidateIt == candidates.end()) {
        cout << "[ERROR] Candidate ID not found!" << endl;
        return;
    }

    cout << "\n=== VOTE VERIFICATION ===" << endl;
    cout << "Voter: " << voterIt->getName() << " (ID: " << voterId << ", Age: " << voterIt->getAge() << ")" << endl;
    cout << "Candidate: " << candidateIt->getName() << " (" << candidateIt->getParty() << ", Age: " << candidateIt->getAge() << ")" << endl;
    cout << "---------------------------" << endl;

    string password = getHiddenPassword("Enter your password to confirm vote: ");

    if (!voterIt->verifyPassword(password)) {
        cout << "[ERROR] Invalid password! Vote cancelled." << endl;
        cout << "[SECURITY] Unauthorized voting attempt detected!" << endl;
        return;
    }

    voterIt->castVote(candidateIt->getName());
    candidateIt->incrementVote();
    voteRecord[voterId] = candidateIt->getName();

    cout << "\n[SUCCESS] Vote cast successfully for " << candidateIt->getName() << "!" << endl;
    cout << "Thank you for voting!" << endl;
}

void Election::displayAllVoters()  {
    if (!currentAdmin) {
        cout << "\n[ERROR] ACCESS DENIED!" << endl;
        cout << "Only administrators can view the voter list." << endl;
        cout << "Please login as admin first.\n" << endl;
        return;
    }

    if (currentAdmin->getAccessLevel() < 2) {
        cout << "\n[ERROR] INSUFFICIENT ACCESS LEVEL!" << endl;
        cout << "You need at least Level 2 access to view voter list.\n" << endl;
        return;
    }

    cout << "\n========== REGISTERED VOTERS ==========" << endl;
    cout << "[Admin: " << currentAdmin->getUsername() << " - Level "
         << currentAdmin->getAccessLevel() << "]" << endl;

    cout << left << setw(12) << "Voter ID"
         << setw(20) << "Name"
         << setw(8) << "Age"
         << setw(15) << "Status" << endl;
    cout << setfill('-') << setw(55) << "" << setfill(' ') << endl;

    // Using template function
    displayAllItems(voters);

    cout << "Total Voters: " << voters.size() << endl;
    cout << "======================================\n" << endl;
}

void Election::displayAllCandidates()  {
    cout << "\n======== REGISTERED CANDIDATES ========" << endl;
    cout << left << setw(12) << "Candidate ID"
         << setw(20) << "Name"
         << setw(8) << "Age"
         << setw(15) << "Party"
         << setw(8) << "Votes" << endl;
    cout << setfill('-') << setw(63) << "" << setfill(' ') << endl;

    // Using template function
    displayAllItems(candidates);
    cout << "Total Candidates: " << candidates.size() << endl;
    cout << "=======================================\n" << endl;
}

void Election::displayResults()  {
    cout << "\n============ ELECTION RESULTS ============" << endl;
    cout << "Election: " << electionName << endl;
    cout << "==========================================\n" << endl;

    vector<Candidate> sortedCandidates = candidates;
    sort(sortedCandidates.begin(), sortedCandidates.end());

    int rank = 1;
    for (auto& candidate : sortedCandidates) {
        cout << rank++ << ". " << candidate << endl;
    }

    if (!sortedCandidates.empty()) {
        cout << "\n*** WINNER: " << sortedCandidates[0].getName()
             << " (" << sortedCandidates[0].getParty() << ") ***" << endl;
    }

    int totalVotes = 0;
    for (auto& c : candidates) {
        totalVotes += c.getVoteCount();
    }

    cout << "\nTotal votes cast: " << totalVotes << endl;
    cout << "Total registered voters: " << voters.size() << endl;
    cout << "Voter turnout: " << fixed << setprecision(2)
         << (voters.empty() ? 0.0 : (totalVotes * 100.0 / voters.size())) << "%" << endl;
    cout << "==========================================\n" << endl;
}

void Election::saveToFile()  {
    ofstream outFile("election_data.txt");
    if (!outFile) {
        cerr << "Error: Cannot create file!" << endl;
        return;
    }

    outFile << "VOTERS:" << endl;
    for (auto& voter : voters) {
        outFile << voter.getId() << ","
                << voter.getName() << ","
                << voter.getAge() << ","
                << voter.getHasVoted() << ","
                << voter.getVotedFor() << ","
                << voter.getPassword() << endl;
    }

    outFile << "CANDIDATES:" << endl;
    for (auto& candidate : candidates) {
        outFile << candidate.getId() << ","
                << candidate.getName() << ","
                << candidate.getAge() << ","
                << candidate.getParty() << ","
                << candidate.getVoteCount() << endl;
    }

    outFile.close();
    cout << " Data saved to file successfully!" << endl;
}

void Election::loadFromFile() {
    ifstream inFile("election_data.txt");
    if (!inFile) {
        return;
    }

    voters.clear();
    candidates.clear();

    string line;
    bool readingVoters = false;
    bool readingCandidates = false;

    while (getline(inFile, line)) {
        if (line == "VOTERS:") {
            readingVoters = true;
            readingCandidates = false;
            continue;
        }
        if (line == "CANDIDATES:") {
            readingVoters = false;
            readingCandidates = true;
            continue;
        }

        if (readingVoters && !line.empty()) {
            try {
                auto pos1 = line.find(',');
                auto pos2 = line.find(',', pos1 + 1);
                auto pos3 = line.find(',', pos2 + 1);
                auto pos4 = line.find(',', pos3 + 1);
                auto pos5 = line.find(',', pos4 + 1);

                if (pos1 == string::npos || pos2 == string::npos ||
                    pos3 == string::npos || pos4 == string::npos || pos5 == string::npos) {
                    continue;
                }

                int id = stoi(line.substr(0, pos1));
                string name = line.substr(pos1 + 1, pos2 - pos1 - 1);
                int age = stoi(line.substr(pos2 + 1, pos3 - pos2 - 1));
                bool hasVoted = stoi(line.substr(pos3 + 1, pos4 - pos3 - 1));
                string votedFor = line.substr(pos4 + 1, pos5 - pos4 - 1);
                string password = line.substr(pos5 + 1);

                Voter v(name, id, age, password);
                if (hasVoted && !votedFor.empty()) {
                    v.castVote(votedFor);
                }
                voters.push_back(v);
            } catch ( exception& e) {
                cerr << "[WARNING] Skipping corrupted voter data: " << line << endl;
            }
        }

        if (readingCandidates && !line.empty()) {
            try {
                auto pos1 = line.find(',');
                auto pos2 = line.find(',', pos1 + 1);
                auto pos3 = line.find(',', pos2 + 1);
                auto pos4 = line.find(',', pos3 + 1);

                if (pos1 == string::npos || pos2 == string::npos ||
                    pos3 == string::npos || pos4 == string::npos) {
                    continue;
                }

                int id = stoi(line.substr(0, pos1));
                string name = line.substr(pos1 + 1, pos2 - pos1 - 1);
                int age = stoi(line.substr(pos2 + 1, pos3 - pos2 - 1));
                string party = line.substr(pos3 + 1, pos4 - pos3 - 1);
                int voteCount = stoi(line.substr(pos4 + 1));

                Candidate c(name, id, age, party);
                for (int i = 0; i < voteCount; i++) {
                    c.incrementVote();
                }
                candidates.push_back(c);
            } catch ( exception& e) {
                cerr << "[WARNING] Skipping corrupted candidate data: " << line << endl;
            }
        }
    }

    inFile.close();
}

int Election::get_total_elections() {
    return totalElections;
}

Voter* Election::get_voter(int id) {
    auto it = find_if(voters.begin(), voters.end(),
        [id]( Voter& v) { return v.getId() == id; });
    return (it != voters.end()) ? &(*it) : nullptr;
}

Candidate* Election::getCandidate(int id) {
    auto it = find_if(candidates.begin(), candidates.end(),
        [id]( Candidate& c) { return c.getId() == id; });
    return (it != candidates.end()) ? &(*it) : nullptr;
}
