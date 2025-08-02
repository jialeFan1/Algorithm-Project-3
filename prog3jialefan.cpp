#include <iostream>
#include <vector>
#include <algorithm>
#include "prog3jialefan.h"


istream &operator>>(istream &is, Applicant &a);

ostream &operator<<(ostream &os, Applicant &a);

pair<int, vector<Applicant> > pickTeam(int budget, vector<vector<Applicant> > &alist) {
    int P = alist.size();
    vector<vector<int>> dp(P + 1, vector<int>(budget + 1, 0));// 2D array 5 x 71
    // Stores the maximum benefit it can get when it has a budget of j and are only considering the first i positions.
    vector<vector<bool>> chosen(P + 1, vector<bool>(budget + 1, false)); // // 2D array 5 x 71
    //when chosen[i][j] is true, it means that an applicant has been selected for position i when the budget is j.
    for (int i = 1; i <= P; ++i) { // i = 1 - 5,  iterate through all the positions
        for (int j = 0; j <= budget; ++j) { // j = 0 - 71,  iterate through all possible budgets
            dp[i][j] = dp[i - 1][j]; //  assuming that do not hire an applicant for the current position, then maximum benefit under the current budget equal to the element on top of it
            for (int k = 0; k < alist[i - 1].size(); ++k) { //k = 0 - 1
                Applicant &app = alist[i - 1][k];
                if (app.cost <= j && app.benefit + dp[i - 1][j - app.cost] > dp[i][j]) {// checking if there's enough budget to hire this applicant and if his benefit plus the maximum benefit possible with the remaining budget (after deducting his cost) is greater than the current maximum benefit.
                    dp[i][j] = app.benefit + dp[i - 1][j - app.cost];
                    // If true, update dp[i][j] with the new maximum benefit.
                    chosen[i][j] = true;
                }
            }
        }
    }
    vector<Applicant> team; // Creates a vector named team to hold the chosen applicants
    for (int i = P, j = budget; i > 0; --i) {// 'i' represents the current position and 'j' represents the current budget.
        // starts from the last position (i = P) and the total budget (j = budget)
        if (chosen[i][j]) {
            for (Applicant &app: alist[i - 1]) { // iterates over all applicants of the current position.
                if (app.cost <= j && app.benefit + dp[i - 1][j - app.cost] == dp[i][j]) {
                    // check if the cost of the applicant app.cost is less than or equal to remaining budget j, and if choosing this applicant was part of optimal solution.
                    team.push_back(app);
                    j -= app.cost;
                    break;
                }
            }
        }
    }
    return {dp[P][budget], team};//maximum benefit, the team of applicants
}


pair<int, vector<Applicant>> pickTeam_2(int budget, vector<vector<Applicant>> &alist) {
    int P = alist.size();
    vector<vector<int>> dp(P + 1, vector<int>(budget + 1, 0));
    vector<vector<pair<int, int>>> chosen(P + 1, vector<pair<int, int>>(budget + 1, {-1, -1}));
    // Initialize the vector with {-1, -1}, indicating that no applicants were initially selected. If only one applicant is selected, then the second index will be -1.
    for (int i = 1; i <= P; ++i) { // iterates over each position from 1 to P
        for (int j = 0; j <= budget; ++j) { // iterates over all possible budget amounts from 0 to the budget maximum.
            dp[i][j] = dp[i - 1][j];
            for (int k = 0; k < alist[i - 1].size(); ++k) { // iterates over all applicants for the current position. k is the index of the applicant being considered.
                Applicant &app = alist[i - 1][k];
                if (app.cost <= j && app.benefit + dp[i - 1][j - app.cost] > dp[i][j]) {// checks if the current budget is enough to hire the applicant, and if hiring the applicant would result in a higher total benefit than not hiring them.
                    dp[i][j] = app.benefit + dp[i - 1][j - app.cost]; // if true,  updates the dp[i][j] to the new maximum benefit with the current applicant hired.
                    chosen[i][j] = {k, -1};
                }
                for (int l = k + 1; l < alist[i - 1].size(); ++l) { //  iterates over the remaining applicants for the current position, to consider choosing a second applicant.
                    Applicant &app2 = alist[i - 1][l]; // gets a reference to the second applicant being considered.
                    int totalCost = app.cost + app2.cost;
                    if (totalCost <= j && app.benefit + app2.benefit + dp[i - 1][j - totalCost] > dp[i][j]) { // checks if the current budget is enough to hire both applicants, and if it has a higher total benefit.
                        dp[i][j] = app.benefit + app2.benefit + dp[i - 1][j - totalCost]; // if true, update.
                        chosen[i][j] = {k, l};
                    }
                }
            }
        }
    }
    vector<Applicant> team;
    for (int i = P, j = budget; i > 0; --i) { // goes backward from the total number of positions to 1.
        if (chosen[i][j].first != -1) { //  checks if an applicant has been chosen
            team.push_back(alist[i - 1][chosen[i][j].first]); // if true, add in team
            j -= alist[i - 1][chosen[i][j].first].cost;
            if (chosen[i][j].second != -1) {
                team.push_back(alist[i - 1][chosen[i][j].second]);
                j -= alist[i - 1][chosen[i][j].second].cost;
            }
        }
    }
    return {dp[P][budget], team};
}





