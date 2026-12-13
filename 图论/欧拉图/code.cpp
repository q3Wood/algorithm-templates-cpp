#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> eulerPath(int M, vector<vector<int>>& edges) {
        unordered_map<int, vector<int>> g;
        unordered_map<int, int> deg; // 记录 出度 - 入度

        // 1. 建图与统计度数
        for (auto& e : edges) {
            int u = e[0], v = e[1];
            g[u].push_back(v);
            deg[u]++;
            deg[v]--;
        }

        // (可选变体A：如果要求字典序最小，将每个点的出边【降序】排序，配合 pop_back)
        // for (auto& [u, list] : g) {
        //     sort(list.rbegin(), list.rend());
        // }

        // 2. 找起点（半欧拉图找 deg == 1，欧拉图默认取第一条边的起点）
        int start = edges[0][0];
        for (auto& [u, d] : deg) {
            if (d == 1) {
                start = u;
                break;
            }
        }

        // 3. Hierholzer 算法（【推荐】迭代版：防止数据量大时递归爆栈）
        vector<int> path;
        vector<int> stk = {start};
        while (!stk.empty()) {
            int u = stk.back();
            auto it = g.find(u);
            if (it != g.end() && !it->second.empty()) {
                int v = it->second.back();
                it->second.pop_back(); // 删边
                stk.push_back(v);
            } else {
                path.push_back(u);     // 死胡同/回溯时记录节点
                stk.pop_back();
            }
        }

        reverse(path.begin(), path.end());
        
        // (可选变体B：如果题目没保证有解，需检查 path.size() == M + 1 判断是否连通)
        return path;
    }
};