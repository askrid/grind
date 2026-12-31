// BFS and DFS.
//
// BFS:  shortest paths when every edge costs the same. Mark a node visited
//       when you PUSH it, not when you pop it, or it enters the queue twice.
// DFS:  reachability, components, cycles, anything about structure.
// Multi-source BFS: start with all sources in the queue at distance 0. It
//       behaves like one extra node connected to all of them.
// Cost: O(V + E); on a grid O(rows * cols).
#pragma once
#include "../../leetcode.h"

// Shortest path from s to t as a list of nodes, empty if unreachable. The
// parent of each node is enough to walk back.
vector<int> bfsPath(const vector<vector<int>>& g, int s, int t) {
    vector<int> parent(g.size(), -1);
    parent[s] = s;  // also serves as "visited"
    queue<int> q;
    q.push(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : g[u]) {
            if (parent[v] != -1) continue;
            parent[v] = u;
            q.push(v);
        }
    }
    if (parent[t] == -1) return {};
    vector<int> path{t};
    while (path.back() != s) path.push_back(parent[path.back()]);
    ranges::reverse(path);
    return path;
}

// 542. Distance from every cell to the nearest 0 (multi-source BFS on a
// grid), -1 if there is no 0.
vector<vector<int>> nearestZero(const vector<vector<int>>& grid) {
    int rows = grid.size(), cols = grid[0].size();
    vector<vector<int>> dist(rows, vector<int>(cols, -1));
    queue<pair<int, int>> q;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] != 0) continue;
            dist[r][c] = 0;
            q.push({r, c});
        }
    }
    const int dirs[] = {0, 1, 0, -1, 0};  // (dirs[k], dirs[k+1]) = a direction
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int k = 0; k < 4; k++) {
            int nr = r + dirs[k], nc = c + dirs[k + 1];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (dist[nr][nc] != -1) continue;
            dist[nr][nc] = dist[r][c] + 1;
            q.push({nr, nc});
        }
    }
    return dist;
}

// 200. Number of islands, with an explicit stack: a recursive DFS can go
// rows * cols deep. Sinks each island (sets it to '0') so it counts once.
int numIslands(vector<vector<char>> grid) {
    int rows = grid.size(), cols = grid[0].size(), islands = 0;
    vector<pair<int, int>> st;
    auto visit = [&](int r, int c) {
        if (r < 0 || r >= rows || c < 0 || c >= cols) return;
        if (grid[r][c] != '1') return;
        grid[r][c] = '0';
        st.push_back({r, c});
    };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] != '1') continue;
            islands++;
            visit(i, j);
            while (!st.empty()) {
                auto [r, c] = st.back();
                st.pop_back();
                visit(r + 1, c);
                visit(r - 1, c);
                visit(r, c + 1);
                visit(r, c - 1);
            }
        }
    }
    return islands;
}

// 785. Can the nodes be split in two groups with no edge inside a group?
// Color neighbors in alternating colors. Fails iff there is an odd cycle.
bool isBipartite(const vector<vector<int>>& g) {
    vector<int> color(g.size(), -1);
    for (int s = 0; s < (int)g.size(); s++) {  // every component
        if (color[s] != -1) continue;
        color[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : g[u]) {
                if (color[v] == color[u]) return false;
                if (color[v] != -1) continue;
                color[v] = 1 - color[u];
                q.push(v);
            }
        }
    }
    return true;
}
