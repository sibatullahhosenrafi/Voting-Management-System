
#ifndef ELECTION_H
#define ELECTION_H

#include "person.h"
#include "utils.h"
#include <fstream>
#include <map>
#include <algorithm>
#include <iomanip>

class Election {
private:
    string electionName;
    vector<Voter> voters;
    vector<Candidate> candidates;
    map<int, string> voteRecord;
    static int totalElections;
    Admin* currentAdmin;

public:
    Election(string name);
    ~Election();
    bool adminLogin(string& username,string& password);
    void adminLogout();
    bool isAdminLoggedIn();
    Admin* getCurrentAdmin();
    void registerVoter( string& name, int id, int age);
    void registerCandidate(string& name, int id, int age,string& party);
    void castVote(int voterId, int candidateId);
    void displayAllVoters();
    void displayAllCandidates();
    void displayResults();
    void saveToFile();
    void loadFromFile();
    static int get_total_elections();
    Voter* get_voter(int id);
    Candidate* getCandidate(int id);
};

#endif
