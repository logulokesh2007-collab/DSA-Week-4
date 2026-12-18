#include <iostream>
#include <vector>
using namespace std;

// Memoization
int memoization(int n, vector<int>& dp) {
    if (n <= 1)
        return n;

    if (dp[n] != -1)
        return dp[n];

    dp[n] = memoization(n - 1, dp) +
            memoization(n - 2, dp);

    return dp[n];
}

// Tabulation
int tabulation(int n) {
    if (n <= 1)
        return n;

    vector<int> dp(n + 1);

    dp[0] = 0;
    dp[1] = 1;

    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }

    return dp[n];
}

int main() {
    int n;

    cout << "Enter the value of n: ";
    cin >> n;

    if (n < 0 || n > 45) {
        cout << "Enter a number between 0 and 45.";
        return 0;
    }

    vector<int> dp(n + 1, -1);

    cout << "Fibonacci using Memoization: "
         << memoization(n, dp) << endl;

    cout << "Fibonacci using Tabulation: "
         << tabulation(n) << endl;

    return 0;
}