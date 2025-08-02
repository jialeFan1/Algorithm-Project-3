#include <iostream>
#include <fstream>  // Include this to handle file streams
#include <vector>
#include <algorithm>
#include "prog3jialefan.h"

using namespace std;

// This is used for sorting list of applicants
struct CompareId {
    bool operator()(const Applicant &a1, const Applicant &a2) { return (a1.id < a2.id); };
} compare1;

// input of applicants
istream &operator>>(istream &is, Applicant &a) {
    is >> a.id >> a.cost >> a.benefit;
    return is;
}

// output of applicants
ostream &operator<<(ostream &os, Applicant &a) {
    os << a.id << " (" << a.cost << " " << a.benefit << ")";
    return os;
}


pair<int, vector<Applicant> > pickTeam(int budget, vector<vector<Applicant> > &alist);

pair<int, vector<Applicant> > pickTeam_2(int budget, vector<vector<Applicant> > &alist);

int main() {
    ifstream inputFile("../prog3input.txt");  // Open the file

    // Check if the file was opened successfully
    if (!inputFile) {
        cerr << "Unable to open file prog4test.txt";
        exit(1);
    }

    int budget;
    int p, k;
    vector<vector<Applicant> > alist;

    //  read data from input
    inputFile >> budget >> p >> k;
    for (int i = 0; i < p; i++) {
        vector<Applicant> curlist;
        for (int j = 0; j < k; j++) {
            Applicant app;
            inputFile >> app;
            curlist.push_back(app);
        }
        alist.push_back(curlist);
    }
    //budget = 70
    //p = 4
    //k = 2
    //alist = [  [ Applicant(1, 10, 20), Applicant(20, 15, 31) ],
    //  [ Applicant(3, 8, 14), Applicant(40, 17, 22) ],
    //  [ Applicant(5, 13, 5), Applicant(60, 20, 8) ],
    //  [ Applicant(7, 13, 25), Applicant(80, 30, 60) ]
    //]

    // Close the file
    inputFile.close();

    // display list of applicants
    cout << "Budget : " << budget << endl;
    for (int i = 0; i < alist.size(); i++) {
        for (int j = 0; j < alist[i].size(); j++)
            cout << alist[i][j] << " ";
        cout << endl;
    }

    // finding the optimal team
    pair<int, vector<Applicant> > res = pickTeam(budget, alist);

    // sort the list of selected applicants by id
    sort(res.second.begin(), res.second.end(), compare1);

    // output the results
    cout << "(at most one) =========\n";
    cout << "Base : ";
    cout << res.first << " | ";
    for (int i = 0; i < res.second.size(); i++)
        cout << res.second[i] << " ";
    cout << endl;

    pair<int, vector<Applicant> > res2 = pickTeam_2(budget, alist);
    sort(res2.second.begin(), res2.second.end(), compare1);

    // output the results
    cout << "(with two) =========\n";
    cout << "Extra : ";
    cout << res2.first << " | ";
    for (int i = 0; i < res2.second.size(); i++)
        cout << res2.second[i] << " ";
    cout << endl;

    return (0);
}
