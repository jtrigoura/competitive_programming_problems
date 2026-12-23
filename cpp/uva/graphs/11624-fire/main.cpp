// UVa 11624 - Fire!
// Multi-source BFS for the fire, then BFS for Joe, who may only enter a cell before the fire
// does.
#include <bits/stdc++.h>
using namespace std;

const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tests;
    cin >> tests;
    while (tests--) {
        int rows, cols;
        cin >> rows >> cols;
        vector<string> g(rows);
        for (string& line : g) cin >> line;
        const int INF = 1e9;
        vector<vector<int>> fire(rows, vector<int>(cols, INF)), joe = fire;
        queue<pair<int, int>> q, start;
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < cols; c++) {
                if (g[r][c] == 'F') { fire[r][c] = 0; q.push({r, c}); }
                if (g[r][c] == 'J') { joe[r][c] = 0; start.push({r, c}); }
            }
        while (!q.empty()) {
            int r = q.front().first, c = q.front().second;
            q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + DR[d], nc = c + DC[d];
                if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
                if (g[nr][nc] == '#' || fire[nr][nc] != INF) continue;
                fire[nr][nc] = fire[r][c] + 1;
                q.push({nr, nc});
            }
        }
        int answer = -1;
        q = start;
        while (!q.empty() && answer < 0) {
            int r = q.front().first, c = q.front().second;
            q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + DR[d], nc = c + DC[d], time = joe[r][c] + 1;
                if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                    answer = time;
                    break;
                }
                if (g[nr][nc] == '#' || joe[nr][nc] != INF || time >= fire[nr][nc]) continue;
                joe[nr][nc] = time;
                q.push({nr, nc});
            }
        }
        if (answer < 0) cout << "IMPOSSIBLE\n";
        else cout << answer << '\n';
    }
}
