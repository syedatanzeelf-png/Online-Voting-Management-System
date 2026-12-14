#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

const int MAX_CANDIDATES = 100;
const int MAX_VOTERS = 200;

struct Candidate
{
    int id;
    string name;
    string party;
    int votes;
};

struct Voter
{
    int id;
    string name;
    int age;
    bool hasVoted;
};

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

int candidateCount = 0;
int voterCount = 0;

// Function Declarations
int displayMainMenu();
int adminMenu();
bool adminLogin();

void addCandidate();
void updateCandidate();
void deleteCandidate();
void viewCandidates();

void registerVoter();
void updateVoter();
void deleteVoter();

int voterLogin();
void castVote(int voterIndex);

void displayResults();

void loadCandidatesFromFile();
void saveCandidatesToFile();
void loadVotersFromFile();
void saveVotersToFile();

int findCandidateById(int id);
int findVoterById(int id);

// Main Function
int main()
{
    loadCandidatesFromFile();
    loadVotersFromFile();

    int choice;

    do
    {
        choice = displayMainMenu();

        switch (choice)
        {
        case 1:
            if (adminLogin())
            {
                int adminChoice;

                do
                {
                    adminChoice = adminMenu();

                    switch (adminChoice)
                    {
                    case 1: addCandidate(); break;
                    case 2: updateCandidate(); break;
                    case 3: deleteCandidate(); break;
                    case 4: viewCandidates(); break;
                    case 5: registerVoter(); break;
                    case 6: updateVoter(); break;
                    case 7: deleteVoter(); break;
                    case 8: displayResults(); break;
                    }
                } while (adminChoice != 9);
            }
            break;

        case 2:
        {
            int voterIndex = voterLogin();

            if (voterIndex != -1)
            {
                castVote(voterIndex);
            }
            break;
        }

        case 3:
            displayResults();
            break;
        }

    } while (choice != 4);

    cout << "\nThank you for using Online Voting System!\n";

    return 0;
}

// Menu Functions
int displayMainMenu()
{
    int choice;

    do
    {
        cout << "\n=====================================\n";
        cout << "      ONLINE VOTING SYSTEM\n";
        cout << "=====================================\n";
        cout << "1. Admin Login\n";
        cout << "2. Voter Login\n";
        cout << "3. View Results\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

    } while (choice < 1 || choice > 4);

    return choice;
}

int adminMenu()
{
    int choice;

    do
    {
        cout << "\n---------- ADMIN PANEL ----------\n";
        cout << "1. Add Candidate\n";
        cout << "2. Update Candidate\n";
        cout << "3. Delete Candidate\n";
        cout << "4. View Candidates\n";
        cout << "5. Register Voter\n";
        cout << "6. Update Voter\n";
        cout << "7. Delete Voter\n";
        cout << "8. View Results\n";
        cout << "9. Logout\n";
        cout << "Enter choice: ";

        cin >> choice;

    } while (choice < 1 || choice > 9);

    return choice;
}

// Admin Login
bool adminLogin()
{
    string user, pass;
    int attempts = 3;

    while (attempts--)
    {
        cout << "\nAdmin Username: ";
        cin >> user;

        cout << "Admin Password: ";
        cin >> pass;

        if (user == "admin" && pass == "1234")
        {
            cout << "Login Successful!\n";
            return true;
        }
        else
        {
            cout << "Invalid credentials. Attempts left: "
                 << attempts << endl;
        }
    }

    return false;
}

// Candidate Functions
void addCandidate()
{
    Candidate c;

    cout << "Enter Candidate ID: ";
    cin >> c.id;

    if (findCandidateById(c.id) != -1 || c.id < 0)
    {
        cout << "Invalid or Duplicate ID!\n";
        return;
    }

    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, c.name);

    cout << "Enter Party: ";
    getline(cin, c.party);

    c.votes = 0;

    candidates[candidateCount++] = c;

    saveCandidatesToFile();

    cout << "Candidate Added Successfully!\n";
}

void updateCandidate()
{
    int id;

    cout << "Enter Candidate ID to Update: ";
    cin >> id;

    int index = findCandidateById(id);

    if (index == -1)
    {
        cout << "Candidate not found!\n";
        return;
    }

    cin.ignore();

    cout << "New Name: ";
    getline(cin, candidates[index].name);

    cout << "New Party: ";
    getline(cin, candidates[index].party);

    saveCandidatesToFile();

    cout << "Candidate Updated!\n";
}

void deleteCandidate()
{
    int id;

    cout << "Enter Candidate ID to Delete: ";
    cin >> id;

    int index = findCandidateById(id);

    if (index == -1)
    {
        cout << "Candidate not found!\n";
        return;
    }

    for (int i = index; i < candidateCount - 1; i++)
    {
        candidates[i] = candidates[i + 1];
    }

    candidateCount--;

    saveCandidatesToFile();

    cout << "Candidate Deleted!\n";
}

void viewCandidates()
{
    cout << "\nID\tName\tParty\tVotes\n";

    for (int i = 0; i < candidateCount; i++)
    {
        cout << candidates[i].id << "\t"
             << candidates[i].name << "\t"
             << candidates[i].party << "\t"
             << candidates[i].votes << endl;
    }
}

// Voter Functions
void registerVoter()
{
    Voter v;

    cout << "Enter Voter ID: ";
    cin >> v.id;

    if (findVoterById(v.id) != -1 || v.id < 0)
    {
        cout << "Invalid or Duplicate ID!\n";
        return;
    }

    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, v.name);

    cout << "Enter Age: ";
    cin >> v.age;

    if (v.age < 18)
    {
        cout << "Voter must be 18 or above!\n";
        return;
    }

    v.hasVoted = false;

    voters[voterCount++] = v;

    saveVotersToFile();

    cout << "Voter Registered Successfully!\n";
}

void updateVoter()
{
    int id;

    cout << "Enter Voter ID: ";
    cin >> id;

    int index = findVoterById(id);

    if (index == -1)
    {
        cout << "Voter not found!\n";
        return;
    }

    cin.ignore();

    cout << "New Name: ";
    getline(cin, voters[index].name);

    cout << "New Age: ";
    cin >> voters[index].age;

    saveVotersToFile();

    cout << "Voter Updated!\n";
}

void deleteVoter()
{
    int id;

    cout << "Enter Voter ID to Delete: ";
    cin >> id;

    int index = findVoterById(id);

    if (index == -1)
    {
        cout << "Voter not found!\n";
        return;
    }

    for (int i = index; i < voterCount - 1; i++)
    {
        voters[i] = voters[i + 1];
    }

    voterCount--;

    saveVotersToFile();

    cout << "Voter Deleted!\n";
}

// Voting Functions
int voterLogin()
{
    int id;

    cout << "Enter Voter ID: ";
    cin >> id;

    int index = findVoterById(id);

    if (index == -1)
    {
        cout << "Voter not registered!\n";
        return -1;
    }

    if (voters[index].hasVoted)
    {
        cout << "You have already voted!\n";
        return -1;
    }

    return index;
}

void castVote(int voterIndex)
{
    viewCandidates();

    int cid;

    cout << "Enter Candidate ID to Vote: ";
    cin >> cid;

    int cindex = findCandidateById(cid);

    if (cindex == -1)
    {
        cout << "Invalid Candidate!\n";
        return;
    }

    candidates[cindex].votes++;

    voters[voterIndex].hasVoted = true;

    saveCandidatesToFile();
    saveVotersToFile();

    cout << "Vote Cast Successfully!\n";
}

// Results Function
void displayResults()
{
    int maxVotes = -1;

    for (int i = 0; i < candidateCount; i++)
    {
        if (candidates[i].votes > maxVotes)
        {
            maxVotes = candidates[i].votes;
        }
    }

    cout << "\n===== FINAL RESULTS =====\n";

    for (int i = 0; i < candidateCount; i++)
    {
        cout << candidates[i].name << " - "
             << candidates[i].votes << " votes\n";
    }
}

// File Handling Functions
void saveCandidatesToFile()
{
    ofstream file("candidates.txt");

    for (int i = 0; i < candidateCount; i++)
    {
        file << candidates[i].id << endl
             << candidates[i].name << endl
             << candidates[i].party << endl
             << candidates[i].votes << endl;
    }

    file.close();
}

void loadCandidatesFromFile()
{
    ifstream file("candidates.txt");

    if (!file) return;

    while (file >> candidates[candidateCount].id)
    {
        file.ignore();

        getline(file, candidates[candidateCount].name);
        getline(file, candidates[candidateCount].party);

        file >> candidates[candidateCount].votes;

        candidateCount++;
    }

    file.close();
}

void saveVotersToFile()
{
    ofstream file("voters.txt");

    for (int i = 0; i < voterCount; i++)
    {
        file << voters[i].id << endl
             << voters[i].name << endl
             << voters[i].age << endl
             << voters[i].hasVoted << endl;
    }

    file.close();
}

void loadVotersFromFile()
{
    ifstream file("voters.txt");

    if (!file) return;

    while (file >> voters[voterCount].id)
    {
        file.ignore();

        getline(file, voters[voterCount].name);

        file >> voters[voterCount].age;
        file >> voters[voterCount].hasVoted;

        voterCount++;
    }

    file.close();
}

// Utility Functions
int findCandidateById(int id)
{
    for (int i = 0; i < candidateCount; i++)
    {
        if (candidates[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

int findVoterById(int id)
{
    for (int i = 0; i < voterCount; i++)
    {
        if (voters[i].id == id)
        {
            return i;
        }
    }

    return -1;
}
