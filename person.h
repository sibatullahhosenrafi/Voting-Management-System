#ifndef PERSON_H
#define PERSON_H
#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;

// Forward declaration
class Admin;

// ABSTRACT BASE CLASS
class Person {
protected:
    string name;
    int id;
    int age;
    static int allPerson;

public:
    Person(string n = "", int i = 0, int a = 0);
    Person(const Person& other); // ADD COPY CONSTRUCTOR
    virtual ~Person();
    virtual void displayInfo() = 0;
    virtual string getRole();
    static int getallPerson();
    string getName();
    int getId();
    int getAge();
    bool operator==(Person& other);
};

//  VOTER CLASS
class Voter : public Person {
private:
    bool hasVoted;
    string votedFor;
    string password;

public:
    Voter(string n = "", int i = 0, int a = 0, string pwd = "1234");
    Voter(const Voter& other);  // ADD COPY CONSTRUCTOR
    ~Voter();
    void displayInfo();
    string getRole();
    void castVote(const string& candidate);
    bool isEligibleToVote();
    bool verifyPassword(string& inputPassword);
    void setPassword(string& newPassword);
    string getPassword();
    bool getHasVoted();
    string getVotedFor();
    friend void displayVoterDetails(Voter& v);
    friend class Admin;
};
// CANDIDATE CLASS
class Candidate : public Person {
private:
    string party;
    int voteCount;

public:
    Candidate(string n = "", int i = 0, int a = 0, string p = "");
        Candidate(const Candidate& other);  // ADD THIS COPY CONSTRUCTOR DECLARATION
    ~Candidate();
    void displayInfo();
    string getRole();
    string getParty() ;
    int getVoteCount() ;
    bool isEligibleToCandidate() ;
    void incrementVote();
    Candidate& operator++();
    bool operator<( Candidate& other) ;
    friend ostream& operator<<(ostream& os,  Candidate& c);
    friend class Admin;
};

// ADMIN CLASS
class Admin : public Person {
private:
    string username;
    string password;
    int accessLevel;
    static map<string, pair<string, int>> adminCredentials;

public:
    Admin(string n = "", int i = 0, int a = 0, string user = "", string pass = "", int level = 1);
    Admin(const Admin& other);  // ADD COPY CONSTRUCTOR

    ~Admin();
    void displayInfo() ;
    string getRole() ;
    static void addAdminCredentials( string& user,  string& pass, int level);
    static Admin* authenticate( string& user,  string& pass);
    int getAccessLevel() ;
    string getUsername() ;
    void viewVoterSecretInfo( Voter& v) ;
    void resetVoterVote(Voter& v) ;
    void adjustCandidateVotes(Candidate& c, int adjustment) ;
};

// Friend function declaration
void displayVoterDetails( Voter& v);

#endif
