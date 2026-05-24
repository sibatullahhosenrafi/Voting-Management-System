
#include "person.h"
#include <iostream>
using namespace std;

// ==================== PERSON CLASS IMPLEMENTATION ====================
int Person::allPerson = 0;

Person::Person(string n, int i, int a) : name(n), id(i), age(a) {
    allPerson++;
}

// COPY CONSTRUCTOR
Person::Person(const Person& other) : name(other.name), id(other.id), age(other.age) {
    allPerson++;
}

Person::~Person() {
    allPerson--;
}

// ADD THIS MISSING IMPLEMENTATION
string Person::getRole(){
    return "Person";
}

int Person::getallPerson() {
    return allPerson;
}

string Person::getName()  { return name; }
int Person::getId()  { return id; }
int Person::getAge()  { return age; }

bool Person::operator==(Person& other)  {
    return id == other.id;
}
// Voter Class implementation
Voter::Voter(string n, int i, int a, string pwd)
    : Person(n, i, a), hasVoted(false), votedFor(""), password(pwd) {}

    Voter::Voter(const Voter& other)
    : Person(other), hasVoted(other.hasVoted), votedFor(other.votedFor), password(other.password) {}
Voter::~Voter() {}

void Voter::displayInfo()  {
    cout << "Voter ID: " << id << " | Name: " << name
         << " | Age: " << age << " | Status: " << (hasVoted ? "Voted" : "Not Voted") << endl;
}

string Voter::getRole()  {
    return "Voter";
}

void Voter::castVote( const string& candidate) {
    hasVoted = true;
    votedFor = candidate;
}

bool Voter::isEligibleToVote()  {
    return age >= 18;
}

bool Voter::verifyPassword( string& inputPassword)  {
    return password == inputPassword;
}

void Voter::setPassword( string& newPassword) {
    password = newPassword;
}

string Voter::getPassword()  { return password; }
bool Voter::getHasVoted()  { return hasVoted; }
string Voter::getVotedFor()  { return votedFor; }

//Candidate class implementation
Candidate::Candidate(string n, int i, int a, string p)
    : Person(n, i, a), party(p), voteCount(0) {}
Candidate::Candidate(const Candidate& other)
    : Person(other), party(other.party), voteCount(other.voteCount) {}
Candidate::~Candidate() {}

void Candidate::displayInfo()  {
    cout << "Candidate ID: " << id << " | Name: " << name
         << " | Age: " << age << " | Party: " << party << " | Votes: " << voteCount << endl;
}

string Candidate::getRole()  {
    return "Candidate";
}

string Candidate::getParty()  { return party; }
int Candidate::getVoteCount()  { return voteCount; }

bool Candidate::isEligibleToCandidate()  {
    return age >= 25;
}

void Candidate::incrementVote() {
    voteCount++;
}

Candidate& Candidate::operator++() {
    voteCount++;
    return *this;
}

bool Candidate::operator<( Candidate& other)  {
    return voteCount > other.voteCount;
}

ostream& operator<<(ostream& os,  Candidate& c) {
    os << c.name << " (" << c.party << ") - " << c.voteCount << " votes";
    return os;
}

// Admin Class implementation
map<string, pair<string, int>> Admin::adminCredentials = {
    {"admin", {"admin123", 3}}
};

Admin::Admin(string n, int i, int a, string user, string pass, int level)
    : Person(n, i, a), username(user), password(pass), accessLevel(level) {}

    Admin::Admin(const Admin& other)
    : Person(other), username(other.username), password(other.password), accessLevel(other.accessLevel) {}
Admin::~Admin() {}

void Admin::displayInfo()  {
    cout << "Admin ID: " << id << " | Name: " << name
         << " | Age: " << age << " | Username: " << username
         << " | Access Level: " << accessLevel << endl;
}

string Admin::getRole()  {
    return "Admin";
}

void Admin::addAdminCredentials( string& user,  string& pass, int level) {
    adminCredentials[user] = make_pair(pass, level);
}

Admin* Admin::authenticate( string& user,  string& pass) {
    auto it = adminCredentials.find(user);
    if (it != adminCredentials.end() && it->second.first == pass) {
        return new Admin("Admin User", 9999, 30, user, pass, it->second.second);
    }
    return nullptr;
}

int Admin::getAccessLevel()  { return accessLevel; }
string Admin::getUsername()  { return username; }

void Admin::viewVoterSecretInfo( Voter& v)  {
    if (accessLevel >= 2) {
        cout << "\n======= CONFIDENTIAL VOTER INFO =======" << endl;
        cout << "ID: " << v.id << endl;
        cout << "Name: " << v.name << endl;
        cout << "Age: " << v.age << endl;
        cout << "Eligible to Vote: " << (v.isEligibleToVote() ? "Yes" : "No") << endl;
        cout << "Has Voted: " << (v.hasVoted ? "Yes" : "No") << endl;
        if (v.hasVoted && accessLevel >= 3) {
            cout << "Voted For: " << v.votedFor << " [TOP SECRET]" << endl;
        } else if (v.hasVoted) {
            cout << "Voted For: [RESTRICTED - Need Level 3 Access]" << endl;
        }
        cout << "========================================\n" << endl;
    } else {
        cout << "[ERROR] Insufficient access level!" << endl;
    }
}

void Admin::resetVoterVote(Voter& v)  {
    if (accessLevel >= 3) {
        v.hasVoted = false;
        v.votedFor = "";
        cout << "[OK] Voter's vote has been reset!" << endl;
    } else {
        cout << "[ERROR] You need Level 3 access to reset votes!" << endl;
    }
}

void Admin::adjustCandidateVotes(Candidate& c, int adjustment)  {
    if (accessLevel >= 3) {
        c.voteCount += adjustment;
        if (c.voteCount < 0) c.voteCount = 0;
        cout << "[OK] Candidate votes adjusted by " << adjustment << endl;
    } else {
        cout << "[ERROR] You need Level 3 access to adjust votes!" << endl;
    }
}

// Friend function implementation
void displayVoterDetails( Voter& v) {
    cout << "\n--- VOTER DETAILS (Friend Function) ---" << endl;
    cout << "ID: " << v.id << endl;
    cout << "Name: " << v.name << endl;
    cout << "Age: " << v.age << endl;
    cout << "Eligible to Vote: " << (v.isEligibleToVote() ? "Yes" : "No") << endl;
    cout << "Has Voted: " << (v.hasVoted ? "Yes" : "No") << endl;
    cout << "---------------------------------------\n" << endl;
}
