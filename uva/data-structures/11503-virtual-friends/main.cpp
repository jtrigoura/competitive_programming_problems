// UVa 11503 - Virtual Friends
// Union-find that keeps the size of each set, with a map from names to ids.
#include <bits/stdc++.h>
using namespace std;

vector<int> parent_, size_;

int find(int x) {
    while (parent_[x] != x) x = parent_[x] = parent_[parent_[x]];
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tests;
    cin >> tests;
    while (tests--) {
        int f;
        cin >> f;
        unordered_map<string, int> id;
        parent_.clear();
        size_.clear();
        auto getId = [&](const string& name) {
            auto it = id.find(name);
            if (it != id.end()) return it->second;
            int k = parent_.size();
            id[name] = k;
            parent_.push_back(k);
            size_.push_back(1);
            return k;
        };
        while (f--) {
            string a, b;
            cin >> a >> b;
            int x = find(getId(a)), y = find(getId(b));
            if (x != y) {
                if (size_[x] < size_[y]) swap(x, y);
                parent_[y] = x;
                size_[x] += size_[y];
            }
            cout << size_[x] << '\n';
        }
    }
}
