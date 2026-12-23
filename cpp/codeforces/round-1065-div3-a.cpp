// Codeforces Round 1065 (Div. 3), problem A.
// Chickens have 2 legs and cows have 4. Count the ways to get n legs in total.
#include <iostream>

int main()
{
    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        // Pick 0 to n / 4 cows. Chickens fill the rest if n is even.
        std::cout << (n % 2 ? 0 : n / 4 + 1) << '\n';
    }
}
