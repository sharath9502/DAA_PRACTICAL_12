#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

const int INF = 1e9;

// Recursive DP function with memoization
int tsp(int mask, int pos, const vector<vector<int>>& dist, vector<vector<int>>& dp) {
    int n = dist.size();

    // Base case: all cities have been visited; return cost back to city 0
    if (mask == (1 << n) - 1) {
        return dist[pos][0];
    }

    // Return already computed state
    if (dp[mask][pos] != -1) {
        return dp[mask][pos];
    }

    int ans = INF;

    // Try visiting every unvisited city
    for (int city = 0; city < n; city++) {
        if ((mask & (1 << city)) == 0) {
            int newAns = dist[pos][city] + tsp(mask | (1 << city), city, dist, dp);
            ans = min(ans, newAns);
        }
    }

    return dp[mask][pos] = ans;
}

int main() {
    // Example distance matrix for 4 cities (0, 1, 2, 3)
    vector<vector<int>> dist = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };

    int n = dist.size();
    
    // DP table initialized to -1: dimensions [2^n][n]
    vector<vector<int>> dp(1 << n, vector<int>(n, -1));

    // Start at city 0 with bitmask 1 (0001 in binary, meaning city 0 is visited)
    int minCost = tsp(1, 0, dist, dp);

    cout << "Minimum travelling cost: " << minCost << endl;

    return 0;
}
