#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* 
 * 核心原版 Next 数组 (下标从 1 开始)
 * 物理意义：nxt[i] 表示 t[1...i] 这个前缀子串中，最长公共真前后缀（Border）的长度。
 * 特点：
 *   1. 不再需要 -1，未匹配或回跳到尽头就是 0。
 *   2. nxt[1] 恒为 0（单个字符没有真前后缀）。
 *   3. 整串 t[1...n] 的最长 Border 长度直接查 nxt[n]。
 */
void get_next(string t, vector<int>& nxt) {
    int n = t.size();
    t = " " + t; // 垫一个字符，使有效下标为 1 ~ n
    nxt.assign(n + 1, 0);

    // i 从 2 开始推进（因为长度为 1 的串 nxt[1] 必定是 0）
    // j 维护当前已经匹配成功的公共前后缀长度
    for (int i = 2, j = 0; i <= n; i++) {
        while (j > 0 && t[i] != t[j + 1]) {
            j = nxt[j]; // 失配则沿着前缀链回跳
        }
        if (t[i] == t[j + 1]) {
            j++;
        }
        nxt[i] = j;
    }
}

/*
 * 优化版 NextVal 数组 (下标从 1 开始)
 * 适用场景：仅限单纯的模式串匹配加速（跳过连续相同字符）。
 */
void get_nextVal(string t, vector<int>& nxtVal) {
    int n = t.size();
    t = " " + t;
    nxtVal.assign(n + 1, 0);

    vector<int> nxt(n + 1, 0); // 先算出普通 next
    for (int i = 2, j = 0; i <= n; i++) {
        while (j > 0 && t[i] != t[j + 1]) {
            j = nxt[j];
        }
        if (t[i] == t[j + 1]) {
            j++;
        }
        nxt[i] = j;
    }

    // 基于普通 nxt 优化为 nxtVal
    for (int i = 2; i <= n; i++) {
        if (nxt[i] > 0 && t[i + 1] == t[nxt[i] + 1]) {
            // 如果失配后跳到的下一个字符跟当前将要比较的字符一样，继续顺延跳
            nxtVal[i] = nxtVal[nxt[i]];
        } else {
            nxtVal[i] = nxt[i];
        }
    }
}

/*
 * 标准 KMP 匹配 (下标从 1 开始)
 * 返回值：若匹配成功，返回在文本串 s 中的【起始下标】（从 1 开始计数）；若失败返回 -1。
 */
int KMP(string s, string t) {
    int n = s.size(), m = t.size();
    if (m == 0) return 1; // 空串特判
    if (n < m) return -1;

    s = " " + s;
    t = " " + t;

    vector<int> nxt;
    get_next(t.substr(1), nxt); // 计算模式串 t 的 next 数组

    int j = 0; // 当前已经匹配的模式串长度
    for (int i = 1; i <= n; i++) {
        while (j > 0 && s[i] != t[j + 1]) {
            j = nxt[j];
        }
        if (s[i] == t[j + 1]) {
            j++;
        }
        // 完全匹配成功
        if (j == m) {
            return i - m + 1; // 返回 1-based 的起始位置
        }
    }
    return -1;
}

int main() {
    // 1. 测试子串匹配
    string s = "ababcabcacbab", t = "aaaab";
    cout << "首次匹配位置 (1-based): " << KMP(s, t) << "\n"; // 输出 -1

    t = "abcac";
    cout << "首次匹配位置 (1-based): " << KMP(s, t) << "\n"; // 输出 6

    // 2. 演示：求最短循环节 (必须用原版 get_next)
    string period_str = "abababab";
    vector<int> nxt;
    get_next(period_str, nxt);

    int len = period_str.size();
    // 公式：len - nxt[len]。当整除且 nxt[len] > 0 时成立
    int circle_len = len - nxt[len];
    if (nxt[len] > 0 && len % circle_len == 0) {
        cout << period_str << " 的最短循环节长度为: " << circle_len << "\n"; // 输出 2
    }

    return 0;
}