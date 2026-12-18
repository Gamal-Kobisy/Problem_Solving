// ==============================================================================
// AHO-CORASICK AUTOMATON
// ==============================================================================
// Problem it solves: given K patterns, find in a text of length N every occurrence
// of every pattern (overlapping occurrences included).
//
// Build  : O(total pattern length * alphabet size)
// Search : O(text length)  (amortized thanks to memoized transitions)
//
// HOW IT WORKS
//   1) insert()   builds a trie of all patterns.
//   2) build()    computes pi[state] = FAILURE (suffix) link: the longest proper
//                 suffix of the current prefix that is also a prefix of some pattern.
//   3) nextState() is the memoized GO-TO transition: from a state + character it
//                 returns the real state, jumping through fail links when the
//                 direct edge is missing.
//   4) patterns[state] stores the indices of ALL patterns that end at 'state' OR
//                 are suffixes of it (merged during build through the fail links).
//                 So when the scanner stands on 'cur', patterns[cur] is exactly
//                 the set of patterns that end at the current text position.
//
// NOTE: MAKE SURE THE STRINGS IN P ARE UNIQUE.
//
// -------------------------------------------------------------------------------
// NOTATION USED FOR COMPLEXITY (every method below quotes one of these):
//   N = sum of all pattern lengths      (total trie nodes, up to fully-built trie)
//   K = number of patterns
//   M = alphabet size
//   L = length of the scanned text
//   O = total number of reported occurrences
//------------------------------------------------------------------------------

#include <bits/stdc++.h>
using namespace std;

struct AhoCorasick {
    // ==========================================================================
    // CHANGEABLE PART #1 : ALPHABET SIZE 'm'
    //   Default 26 => lowercase 'a'..'z'.
    //   - digits '0'..'9'           => m = 10
    //   - uppercase 'A'..'Z'        => m = 26
    //   - lowercase + digits        => m = 36
    //   - lowercase + uppercase     => m = 52
    //   REMEMBER: change EVERY occurrence of (x - 'a') in insert()/search()
    //   to the matching offset, e.g. (x - '0') for digits.
    // ==========================================================================
    int states = 0;                 // number of nodes so far (node 0 is the root)
    int M;                          // alphabet size (set by init)
    vector<int> pi;                 // fail (suffix) link of each node
    vector<vector<int>> trie;       // trie[node][c] = child node, -1 if none
    vector<vector<int>> patterns;   // indices of all patterns ending/suffixed here
    vector<vector<int>> dp;         // memoization table for nextState()
    vector<int> order;              // BFS order of nodes (filled by build) -> used by count_occurrences
    static const long long MOD = 1e9 + 7;

    // n = TOTAL length of all patterns (sum of sizes) -> array upper bound
    // m = alphabet size (see CHANGEABLE PART #1)
    AhoCorasick(int n, int m = 26) { init(n, m); }

    // p  = the dictionary.   n = sum of p[i].size().   m = alphabet size.
    // This constructor inserts everything and runs build() for you.
    AhoCorasick(vector<string> &p, int n, int m = 26) {
        init(n, m);
        for (int i = 0; i < (int)p.size(); i++) insert(p[i], i);
        build();
    }

    // Allocates the arrays. The +10 margin protects against a slight
    // underestimate of n.
    void init(int n, int m) {
        M = m;
        pi.assign(n + 10, -1);
        patterns.assign(n + 10, {});
        trie.assign(n + 10, vector<int>(m, -1));
        dp.assign(n + 10, vector<int>(m, -1));
    }

    // ==========================================================================
    // CHANGEABLE PART #2 : CHARACTER OFFSET
    //   's[i] - 'a'' and 'it - 'a'' assume lowercase letters.
    //   If you changed 'm' in CHANGEABLE PART #1, update the offset here too.
    // ==========================================================================
    // COMPLEXITY: O(len(s)) — one char per node walk.
    void insert(string &s, int idx) {
        int cur = 0;
        for (char c : s) {
            int id = c - 'a';
            if (trie[cur][id] == -1)
                trie[cur][id] = ++states;
            cur = trie[cur][id];
        }
        patterns[cur].push_back(idx);   // 'idx' is a pattern ending exactly here
    }

    // Returns the state we reach after consuming character 'nxt' from 'trieNode',
    // following fail links if the direct edge does not exist.
    // Memoized in dp => each (node, char) is computed once.
    // COMPLEXITY: O(1) amortized per call (total O(N*M) over the whole automaton).
    int nextState(int trieNode, int nxt) {
        int &ret = dp[trieNode][nxt];
        if (~ret) return ret;
        if (trie[trieNode][nxt] != -1)
            return ret = trie[trieNode][nxt];
        if (trieNode == 0)              // root has no fail link
            return ret = 0;
        return ret = nextState(pi[trieNode], nxt);
    }

    // Computes fail links (BFS over the trie) and merges suffix patterns:
    // patterns[v] += patterns[fail[v]], so each node knows every pattern that
    // ends at itself or is a suffix of the current prefix.
    // COMPLEXITY: O(N*M) time, O(N + K) memory for fail links + pattern lists.
    void build() {
        queue<int> q;
        for (int i = 0; i < M; i++) {
            if (trie[0][i] != -1) {
                pi[trie[0][i]] = 0;
                q.push(trie[0][i]);
            } else {
                trie[0][i] = 0;                     // missing root edge = stay at root
            }
        }
        while (q.size()) {
            int cur = q.front();
            q.pop();
            order.push_back(cur);                   // BFS order for fail-tree propagation
            for (int i = 0; i < M; i++) {
                if (trie[cur][i] == -1) continue;
                int f = nextState(pi[cur], i);
                pi[trie[cur][i]] = f;
                // merge the patterns of the fail node (all suffixes end here too)
                patterns[trie[cur][i]].insert(patterns[trie[cur][i]].end(),
                                              patterns[f].begin(), patterns[f].end());
                q.push(trie[cur][i]);
            }
        }
    }

    // ==========================================================================
    // CHANGEABLE PART #3 : SEARCH RETURN TYPE  (READ THIS)
    //   There are 3 common things you may want back from a search:
    //
    //   (A) vector<int>   -> ret[idx] = 0-based start index of the FIRST
    //                        occurrence of pattern idx, or -1 if it never appears.
    //   (B) vector<bool>  -> ret[idx] = true if pattern idx appears at all.
    //   (C) vector<vector<int>> -> ret[idx] = ALL 0-based start positions of
    //                        pattern idx (useful for overlapping/counting).
    //
    //   The active implementation below is (A). The other two are written
    //   as commented code right under it - just swap which one is active.
    //   In every variant the heavy work is identical: scan the text once,
    //   moving through the automaton, and for each visited node look at
    //   patterns[node] (the patterns that end here).
    //
    //   COMPLEXITY (all three variants): O(L) amortized for the scan itself
    //     (memoized nextState), plus O(1) per pattern stored in the result.
    //     Worst case O(L*K) if many patterns pile up in a single node that is
    //     revisited often (rare in practice).
    // ==========================================================================

    // ---- VARIANT (A) : first occurrence (ACTIVE) ------------------------------
    vector<int> search(string &s, vector<string> &p) {
        vector<int> ret(p.size(), -1);
        int cur = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            cur = nextState(cur, s[i] - 'a');
            if (cur == 0 || patterns[cur].empty()) continue;
            // 'i' is where the match ends (0-based); start = i - len + 1.
            for (int idx : patterns[cur])
                if (ret[idx] == -1)
                    ret[idx] = i - (int)p[idx].size() + 1;  // keep the FIRST one
        }
        return ret;
    }

    // ---- VARIANT (B) : existence as bool ---------------------------
    // vector<bool> search(string &s, vector<string> &p) {
    //     vector<bool> ret(p.size(), false);
    //     int cur = 0;
    //     for (int i = 0; i < (int)s.size(); i++) {
    //         cur = nextState(cur, s[i] - 'a');
    //         if (cur == 0 || patterns[cur].empty()) continue;
    //         for (int idx : patterns[cur])
    //             ret[idx] = true;          // mark as seen
    //     }
    //     return ret;
    // }

    // ---- VARIANT (C) : all occurrences -----------------------------
    // vector<vector<int>> search(string &s, vector<string> &p) {
    //     vector<vector<int>> ret(p.size());
    //     int cur = 0;
    //     for (int i = 0; i < (int)s.size(); i++) {
    //         cur = nextState(cur, s[i] - 'a');
    //         if (cur == 0 || patterns[cur].empty()) continue;
    //         for (int idx : patterns[cur])
    //             ret[idx].push_back(i - (int)p[idx].size() + 1);  // every start
    //     }
    //     return ret;
    // }

    // ==========================================================================
    // BLACK BOX #1 : count_occurrences(text, patterns)
    //   ret[idx] = how many times pattern idx appears in text (overlapping counted).
    //   Trick: every time the scanner lands on a node we add +1 to that node, then
    //   push the counts up the FAIL TREE (deepest node first). After propagation,
    //   cnt[v] = occurrences of the string represented by node v.
    //   COMPLEXITY: O(L + N) time, O(N + K) memory
    //     (L = scan, N = fail-tree propagation over all nodes, K = final array).
    // ==========================================================================
    // EXAMPLE:
    //   p = {"a","aa"}, s = "aaa"
    //   count_occurrences -> "a": 3, "aa": 2
    //
    // HOW TO USE IN MAIN:
    //   vector<string> p = {"a","aa"};
    //   AhoCorasick ac(p, 3);
    //   string s = "aaa";
    //   auto occ = ac.count_occurrences(s, p);   // occ[0]=3, occ[1]=2
    vector<long long> count_occurrences(string &s, vector<string> &p) {
        // the unique end-node of each pattern
        vector<int> end_node(p.size());
        for (int idx = 0; idx < (int)p.size(); idx++) {
            int cur = 0;
            for (char c : p[idx]) cur = trie[cur][c - 'a'];
            end_node[idx] = cur;
        }
        vector<long long> cnt(states + 1, 0);
        int cur = 0;
        for (char c : s) { cur = nextState(cur, c - 'a'); cnt[cur]++; }
        // propagate counts up the fail tree (reverse BFS order = deepest first)
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            int v = order[i];
            if (pi[v] >= 0) cnt[pi[v]] += cnt[v];
        }
        vector<long long> ret(p.size());
        for (int idx = 0; idx < (int)p.size(); idx++) ret[idx] = cnt[end_node[idx]];
        return ret;
    }

    // ==========================================================================
    // BLACK BOX #2 : find_all_occurrences(text, patterns)
    //   ret[idx] = vector of ALL 0-based start indices of pattern idx.
    //   Same scan as search() but keeps every match instead of only the first.
    //   COMPLEXITY: O(L + O) time, O(K + O) memory, where O = total number of
    //     reported occurrences (O can be as large as L*K in the worst case).
    // ==========================================================================
    // EXAMPLE:
    //   p = {"aa"}, s = "aaaaa"
    //   find_all_occurrences -> "aa": {0, 1, 2, 3}
    vector<vector<int>> find_all_occurrences(string &s, vector<string> &p) {
        vector<vector<int>> ret(p.size());
        int cur = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            cur = nextState(cur, s[i] - 'a');
            if (cur == 0 || patterns[cur].empty()) continue;
            for (int idx : patterns[cur])
                ret[idx].push_back(i - (int)p[idx].size() + 1);
        }
        return ret;
    }

    // ==========================================================================
    // BLACK BOX #3 : count_strings_avoiding(len, patterns)
    //   ret = number of strings of length 'len' over the alphabet that contain
    //         NONE of the patterns (mod 1e9+7). Classic "DNA sequence" problem.
    //   A node is "bad" if it ends a pattern (or a suffix of one) => landing on it
    //   is forbidden. dp[state] = ways to be on that state without hitting a bad one.
    //   COMPLEXITY: O(len * N * M) time, O(N + K) memory
    //     (states <= N, so the state dimension is bounded by N).
    // ==========================================================================
    // EXAMPLE:
    //   p = {"ab"}, alphabet = 2 ("a","b")
    //   count_strings_avoiding(2) -> "aa","bb","ba" survive (3), "ab" dies
    //
    // HOW TO USE IN MAIN:
    //   vector<string> p = {"ab"};
    //   AhoCorasick ac(p, 2, 2);              // alphabet size = 2
    //   cout << ac.count_strings_avoiding(2, p) << "\n";   // 3
    long long count_strings_avoiding(int len, vector<string> &p) {
        vector<bool> bad(states + 1, false);
        for (int v = 0; v <= states; v++) if (!patterns[v].empty()) bad[v] = true;
        vector<long long> dp(states + 1, 0), ndp(states + 1, 0);
        dp[0] = 1;
        for (int step = 0; step < len; step++) {
            fill(ndp.begin(), ndp.end(), 0);
            for (int v = 0; v <= states; v++) {
                if (!dp[v]) continue;
                for (int c = 0; c < M; c++) {
                    int nv = nextState(v, c);
                    if (!bad[nv]) ndp[nv] = (ndp[nv] + dp[v]) % MOD;
                }
            }
            dp = ndp;
        }
        long long ans = 0;
        for (int v = 0; v <= states; v++) ans = (ans + dp[v]) % MOD;
        return ans;
    }

    // ==========================================================================
    // BLACK BOX #4 : count_strings_containing_at_least_one(len, patterns)
    //   ret = number of strings of length 'len' that contain AT LEAST ONE pattern.
    //   Same DP as count_strings_avoiding but with a "already matched" flag (f):
    //   once a bad node is reached we are free and just multiply the rest.
    //   COMPLEXITY: O(len * N * M) time, O(N + K) memory
    //     (same as #3, just 2 "matched" states instead of 1).
    // ==========================================================================
    // EXAMPLE:
    //   p = {"ab"}, alphabet = 2
    //   count_strings_containing_at_least_one(2) -> "ab" only => 1
    long long count_strings_containing_at_least_one(int len, vector<string> &p) {
        vector<bool> bad(states + 1, false);
        for (int v = 0; v <= states; v++) if (!patterns[v].empty()) bad[v] = true;
        vector<array<long long, 2>> dp(states + 1), ndp(states + 1);
        for (auto &a : dp) a = {0, 0};
        dp[0][0] = 1;
        for (int step = 0; step < len; step++) {
            for (auto &a : ndp) a = {0, 0};
            for (int v = 0; v <= states; v++)
                for (int f = 0; f < 2; f++) {
                    if (!dp[v][f]) continue;
                    for (int c = 0; c < M; c++) {
                        int nv = nextState(v, c);
                        int nf = f | (bad[nv] ? 1 : 0);
                        ndp[nv][nf] = (ndp[nv][nf] + dp[v][f]) % MOD;
                    }
                }
            dp = ndp;
        }
        long long ans = 0;
        for (int v = 0; v <= states; v++) ans = (ans + dp[v][1]) % MOD;
        return ans;
    }

    // ==========================================================================
    // BLACK BOX #5 : shortest_string_containing_all(patterns)
    //   Returns the SHORTEST string that contains every pattern as a substring.
    //   BFS over (state, matched-mask); the mask grows whenever we pass through a
    //   node whose patterns[] were not seen before. First state to reach
    //   mask == (1<<K)-1 gives the minimal length, then we walk back the path.
    //   NOTE: K = number of patterns, mask needs 2^K bits => keep K <= 20.
    //   COMPLEXITY: O(N * M * 2^K) time, O(N * 2^K) memory
    //     (BFS visits (state, mask) pairs; states <= N).
    // ==========================================================================
    // EXAMPLE:
    //   p = {"ab", "bc"} -> shortest answer: "abc"
    //
    // HOW TO USE IN MAIN:
    //   vector<string> p = {"ab", "bc"};
    //   AhoCorasick ac(p, 4);
    //   cout << ac.shortest_string_containing_all(p) << "\n";   // "abc"
    string shortest_string_containing_all(vector<string> &p) {
        int K = p.size();
        int full = (1 << K) - 1;

        vector<int> mask_at(states + 1, 0);
        for (int v = 0; v <= states; v++)
            for (int idx : patterns[v]) mask_at[v] |= (1 << idx);

        // dist[v][mask], parent state+mask+char for reconstruction
        vector<vector<int>> dist(states + 1, vector<int>(full + 1, -1));
        vector<vector<int>> parv(states + 1, vector<int>(full + 1, -1));
        vector<vector<int>> parm(states + 1, vector<int>(full + 1, -1));
        vector<vector<char>> parch(states + 1, vector<char>(full + 1, 0));
        queue<pair<int, int>> q;
        dist[0][0] = 0;
        q.push({0, 0});

        int end_v = -1, end_m = -1;
        while (q.size()) {
            auto [v, mask] = q.front();
            q.pop();
            if (mask == full) { end_v = v; end_m = mask; break; }
            for (int c = 0; c < M; c++) {
                int nv = nextState(v, c);
                int nm = mask | mask_at[nv];
                if (dist[nv][nm] != -1) continue;
                dist[nv][nm] = dist[v][mask] + 1;
                parv[nv][nm] = v;
                parm[nv][nm] = mask;
                parch[nv][nm] = char(c + 'a');
                q.push({nv, nm});
            }
        }
        if (end_v == -1) return "";                 // impossible (empty patterns set)

        string ans;
        int v = end_v, mask = end_m;
        while (!(v == 0 && mask == 0)) {
            ans.push_back(parch[v][mask]);
            int nv = parv[v][mask];
            int nm = parm[v][mask];
            v = nv; mask = nm;
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }

    // ==========================================================================
    // BLACK BOX #6 : lexicographically_smallest_string(len, need, patterns)
    //   Returns the lexicographically smallest string of exactly 'len' letters that
    //   contains at least 'need' DISTINCT patterns (or "" if impossible).
    //   Greedy + counting DP: cnt(rem, state, mask) = number of valid continuations
    //   of length 'rem'. At each position we try 'a'..'z' and keep the first char
    //   whose continuation count is > 0.
    //   NOTE: needs 2^K mask bits => keep K <= 20. Works for any alphabet via M.
    //   COMPLEXITY: O(len * N * M * 2^K) time, O(len * N * 2^K) memory
    //     (memo table indexed by [remaining length][state][mask]).
    // ==========================================================================
    // EXAMPLE:
    //   p = {"ab"}, need = 1, len = 3, alphabet = 2
    //   answer: "aab" (smallest length-3 string containing "ab")
    //
    // HOW TO USE IN MAIN:
    //   vector<string> p = {"ab"};
    //   AhoCorasick ac(p, 2, 2);
    //   cout << ac.lexicographically_smallest_string(3, 1, p) << "\n";  // "aab"
    string lexicographically_smallest_string(int len, int need, vector<string> &p) {
        int K = p.size();
        int full = (1 << K) - 1;

        vector<int> mask_at(states + 1, 0);
        for (int v = 0; v <= states; v++)
            for (int idx : patterns[v]) mask_at[v] |= (1 << idx);

        vector<vector<vector<long long>>> memo(len + 1,
            vector<vector<long long>>(states + 1, vector<long long>(full + 1, -1)));
        function<long long(int, int, int)> cnt = [&](int rem, int v, int mask) -> long long {
            if (__builtin_popcount(mask) >= need) {         // constraint already met
                long long ways = 1;
                for (int i = 0; i < rem; i++) ways = ways * M % MOD;
                return ways;
            }
            if (rem == 0) return 0;
            long long &res = memo[rem][v][mask];
            if (res != -1) return res;
            res = 0;
            for (int c = 0; c < M; c++) {
                int nv = nextState(v, c);
                res = (res + cnt(rem - 1, nv, mask | mask_at[nv])) % MOD;
            }
            return res;
        };

        if (cnt(len, 0, 0) == 0) return "";                 // impossible

        string ans;
        int v = 0, mask = 0;
        for (int rem = len; rem > 0; rem--) {
            for (int c = 0; c < M; c++) {
                int nv = nextState(v, c);
                int nm = mask | mask_at[nv];
                if (cnt(rem - 1, nv, nm) > 0) {
                    ans.push_back(char('a' + c));
                    v = nv; mask = nm;
                    break;
                }
            }
        }
        return ans;
    }
};
