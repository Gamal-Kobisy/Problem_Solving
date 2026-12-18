// ==============================================================================
// FWHT (FAST WALSH-HADAMARD TRANSFORM)
// ==============================================================================
// Transforms vectors under XOR convolution in O(N log N) using integer +/- operations.
// Used in XOR subset problems, game theory, and boolean lattice transforms.

/*
 * fwht(vector<int>& a, bool invert)
 * transform array a using FWHT
 * invert=false: forward transform
 * invert=true: inverse transform (divides by N)
 */
void fwht(vector<int>& a, bool invert) {
    int n = a.size();
    for (int len=2; len<=n; len<<=1) for (int i=0; i<n; i+=len) for (int j=0; j<len/2; j++) {
        int u=a[i+j], v=a[i+j+len/2];
        a[i+j]=u+v; a[i+j+len/2]=u-v;
    }
    if (invert) for (int& x:a) x/=n;
}

/*
 * xor_mul(vector<int> const& a, vector<int> const& b, int limit)
 * XOR convolution: c[k] = sum_{i^j=k} a[i]*b[j]
 *
 * EXACT main() CODE:
 *
 * int main() {
 *     vector<int> a = {1, 0, 1, 0};
 *     vector<int> b = {1, 1, 0, 0};
 *     vector<int> c = xor_mul(a, b, 8);  // c[k] = sum_{i^j=k} a[i]*b[j]
 *     return 0;
 * }
 */

// ==============================================================================
// APPLICATION 1: Count XOR pairs
// ==============================================================================
/*
 * DEFINITION: Given an array arr[0..n-1], compute for each k the number of
 * ordered pairs (i, j) such that arr[i] XOR arr[j] = k.
 *
 * EXACT main() CODE:
 *
 * int main() {
 *     vector<int> arr = {1, 2, 3};
 *     int maxVal = *max_element(arr.begin(), arr.end());
 *     vector<int> freq(maxVal+1, 0);
 *     for (int x:arr) freq[x]++;
 *     fwht(freq, false);
 *     for (int i=0; i<int(freq.size()); ++i) freq[i] *= freq[i];
 *     fwht(freq, true);
 *     // freq[k] = count of ordered pairs (i,j) with XOR = k
 *     return 0;
 * }
 */

// ==============================================================================
// APPLICATION 2: Subset sum / SOS DP (Sum over Subsets)
// ==============================================================================
/*
 * DEFINITION: Given function f[mask] on subsets of {0..K-1}, compute
 * g[mask] = sum_{submask �� ⊆ mask} f[submask] (sum over all subsets).
 *
 * EXACT main() CODE:
 *
 * int main() {
 *     int K = 10;                 // number of bits
 *     vector<int> f(1<<K, 0);
 *     // Example: set f[singleton] = 1
 *     for (int i=0; i<5; ++i) f[1<<i] = 1;
 *     // SOS DP: for each bit, add contributions from subsets without that bit
 *     for (int j=0; j<K; ++j)
 *         for (int mask=0; mask<(1<<K); ++mask)
 *             if (mask & (1<<j)) f[mask] += f[mask^(1<<j)];
 *     // f[mask] now holds sum of f[sub] over all sub �� ⊆ mask
 *     return 0;
 * }
 */

// ==============================================================================
// APPLICATION 3: Modular XOR convolution (mod M)
// ==============================================================================
/*
 * DEFINITION: Compute c[k] = ( Σ_{i^j = k} a[i] * b[j] ) mod M for arbitrary
 * modulus M (not necessarily NTT-friendly). Uses FWHT with modular arithmetic.
 *
 * EXACT main() CODE (template):
 *
 * const int MOD = 1'000'000'007;
 * int modPow(long long a, int e, int mod) {
 *     long long res = 1;
 *     while (e) {
 *         if (e&1) res = res * a % mod;
 *         a = a * a % mod;
 *         e >>= 1;
 *     }
 *     return (int)res;
 * }
 * int modInv(int x, int mod) { return modPow(x, mod-2, mod); } // MOD prime
 *
 * vector<int> mod_xor_mul(const vector<int>& a, const vector<int>& b, int M) {
 *     int need = (int)a.size() + (int)b.size() - 1;
 *     int n = 1; while (n < need) n <<= 1;
 *     vector<int> fa = a, fb = b;
 *     fa.resize(n); fb.resize(n);
 *     auto fwht_mod = [&](vector<int>& v, bool inv){
 *         for (int len=2; len<=n; len<<=1)
 *             for (int i=0; i<n; i+=len)
 *                 for (int j=0; j<len/2; ++j) {
 *                     long long u = v[i+j], v2 = v[i+j+len/2];
 *                     long long x = (u + v2) % M;
 *                     long long y = (u - v2 + M) % M;
 *                     v[i+j] = (int)x; v[i+j+len/2] = (int)y;
 *                 }
 *         if (inv) {
 *             int inv_n = modInv(n, M);
 *             for (int &x : v) x = (int)((long long)x * inv_n % M);
 *         }
 *     };
 *     fwht_mod(fa, false); fwht_mod(fb, false);
 *     for (int i=0; i<n; ++i)
 *         fa[i] = (int)((long long)fa[i] * fb[i] % M);
 *     fwht_mod(fa, true);
 *     if ((int)fa.size() > need) fa.resize(need);
 *     return fa;
 * }
 *
 * // USAGE EXAMPLE:
 * // vector<int> a = {1,2}, b = {3,4};
 * // vector<int> c = mod_xor_mul(a, b, MOD);
 */

// ==============================================================================
// APPLICATION 4: Game theory / Nim analysis (Grundy numbers)
// ==============================================================================
/*
 * DEFINITION: For impartial combinatorial games, the Grundy number (nimber)
 * of a disjunctive sum is the XOR of the Grundy numbers of components.
 * Given frequencies of Grundy numbers, FWHT gives the distribution of XOR-sums
 * of any number of independent games.
 *
 * EXACT main() CODE:
 *
 * int main() {
 *     vector<int> grundy = {0,1,2,3};          // example Grundy numbers
 *     int maxG = *max_element(grundy.begin(), grundy.end());
 *     vector<int> cnt(maxG+1, 0);
 *     for (int g:grundy) ++cnt[g];
 *     fwht(cnt, false);
 *     for (int i=0; i<int(cnt.size()); ++i)
 *         cnt[i] = (int)((long long)cnt[i] * cnt[i] % (int)cnt.size()); // square for 2 games
 *     fwht(cnt, true);
 *     // cnt[k] = number of ways to choose two games with XOR-sum = k
 *     // cnt[0] > 0 indicates a losing position exists for the player to move
 *     return 0;
 * }
 */

// ==============================================================================
// APPLICATION 5: Boolean lattice Möbius inversion
// ==============================================================================
/*
 * DEFINITION: Given f[S] for S �� ⊆ [K], compute the Möbius transform
 * g[T] = Σ_{S �� ⊆ T} (-1)^{|T|-|S|} f[S]. Equivalent to applying FWHT
 * with alternating signs in the butterfly operation.
 *
 * EXACT main() CODE:
 *
 * int main() {
 *     int K = 4;                 // 4 bits → 16 subsets
 *     vector<int> f(1<<K, 0);
 *     // Example: f[mask] = 1 if mask has even parity, else 0
 *     for (int mask=0; mask<(1<<K); ++mask) {
 *         int bits = __builtin_popcount(mask);
 *         f[mask] = (bits % 2 == 0) ? 1 : 0;
 *     }
 *     // Möbius transform via subset differences (like SOS DP with subtraction)
 *     for (int i=0; i<K; ++i)
 *         for (int mask=0; mask<(1<<K); ++mask)
 *             if (mask & (1<<i)) f[mask] -= f[mask ^ (1<<i)];
 *     // f[mask] now holds the Möbius transform g[mask]
 *     return 0;
 * }
 */

// ==============================================================================
// APPLICATION 6: Multiple polynomial XOR multiplication (k-fold)
// ==============================================================================
/*
 * DEFINITION: Compute the XOR convolution of k polynomials:
 *   result = a1 *_xor a2 *_xor ... *_xor ak
 *   where (p *_xor q)[k] = Σ_{i^j=k} p[i] * q[j].
 *   Use repeated binary convolution or transform‑pointwise‑multiply‑invert.
 *
 * EXACT main() CODE:
 *
 * int main() {
 *     vector<vector<int>> polys = {
 *         {1,0,1,0},   // 1 + x^2
 *         {0,1,1,1},   // x + x^2 + x^3
 *         {1,1,0,0}    // 1 + x
 *     };
 *     int limit = 8;   // desired length of result
 *     vector<int> res(limit, 0); res[0] = 1; // start with multiplicative identity 1
 *     for (const auto& p : polys) {
 *         vector<int> tmp = xor_mul(res, p, limit);
 *         res.swap(tmp);
 *     }
 *     // res[k] = coefficient of x^k in the XOR‑product of all polys
 *     return 0;
 * }
 */

// ==============================================================================
// APPLICATION 7: Tropical (min‑plus) XOR convolution
// ==============================================================================
/*
 * DEFINITION: Replace the semiring (+,×) with (min,+): compute
 *   c[k] = min_{i^j=k} (a[i] + b[j]).
 *   The same FWHT butterfly works if we replace (u+v, u‑v) by
 *   (min(u,v), max(u,v)) and pointwise multiplication by pointwise addition.
 *
 * EXACT main() CODE (min‑plus variant):
 *
 * int main() {
 *     const int INF = 1'000'000'000;
 *     vector<int> a = {0, 5, 2, INF};   // length 4 (power of two)
 *     vector<int> b = {INF, 1, 3, 4};
 *     int n = 4;
 *     vector<int> fa = a, fb = b;
 *     auto fwht_tropical = [&](vector<int>& v, bool inv){
 *         for (int len=2; len<=n; len<<=1)
 *             for (int i=0; i<n; i+=len)
 *                 for (int j=0; j<len/2; ++j) {
 *                     int u = v[i+j], v2 = v[i+j+len/2];
 *                     v[i+j] = min(u, v2);
 *                     v[i+j+len/2] = max(u, v2);
 *                 }
 *         if (inv) for (int &x : v) x /= n; // scaling if needed
 *     };
 *     fwht_tropical(fa, false); fwht_tropical(fb, false);
 *     for (int i=0; i<n; ++i)
 *         fa[i] = min(fa[i], fb[i]);   // pointwise min after transform
 *     fwht_tropical(fa, true);
 *     // fa[k] = min_{i^j=k} (a[i] + b[j])
 *     return 0;
 * }
 */

// ==============================================================================
// APPLICATION 8: Subset counting / characteristic vector sums
// ==============================================================================
/*
 * DEFINITION: Given a set A, count the number of subsets S �� ⊆ A whose XOR‑sum
 * equals k. Let freq[x] = multiplicity of x in A; then the answer is obtained
 * by transforming freq, squaring (or raising to power 2) pointwise, and
 * inverse transforming.
 *
 * EXACT main() CODE:
 *
 * int main() {
 *     vector<int> A = {1, 2, 3};                // original multiset
 *     int maxV = *max_element(A.begin(), A.end());
 *     vector<int> freq(maxV+1, 0);
 *     for (int x:A) ++freq[x];
 *     fwht(freq, false);
 *     for (int i=0; i<int(freq.size()); ++i)
 *         freq[i] = 1 << freq[i];               // 2^{freq[i]}
 *     fwht(freq, true);
 *     // freq[k] = number of subsets of A with XOR = k
 *     return 0;
 * }
 */

// ==============================================================================
// APPLICATION 9: 2D XOR operations on grids
// ==============================================================================
/*
 * DEFINITION: Apply the XOR‑FWHT independently to each row and then each column
 * (or vice‑versa) of a binary grid. Useful for 2D pattern matching under XOR,
 * computing XOR‑convolutions on images, etc.
 *
 * EXACT main() CODE:
 *
 * int main() {
 *     int R = 3, C = 4;                         // rows, columns
 *     vector<vector<int>> grid = {
 *         {1,0,1,0},
 *         {0,1,0,1},
 *         {1,0,1,0}
 *     };
 *     // 1) Transform each row
 *     for (int r=0; r<R; ++r) fwht(grid[r], false);
 *     // 2) Transform each column: transpose → transform columns → transpose back
 *     vector<vector<int>> trans(C, vector<int>(R));
 *     for (int i=0; i<R; ++i)
 *         for (int j=0; j<C; ++j)
 *             trans[j][i] = grid[i][j];       // grid[i][j] -> trans[j][i]
 *     for (int c=0; c<C; ++c) fwht(trans[c], false);
 *     // 3) (Optional) inverse transform: apply fwht(..., true) row-wise then col-wise
 *     return 0;
 * }
 */


vector<int> poly_pow(vector<int> a, int p, int M) {
 int n = 1;
 while (n < a.size()) n <<= 1; // Pad to nearest power of 2
 a.resize(n, 0);

 auto fwht_mod = [&](vector<int>& v, bool inv) {
  for (int len = 2; len <= n; len <<= 1) {
   for (int i = 0; i < n; i += len) {
    for (int j = 0; j < len / 2; ++j) {
     long long u = v[i + j];
     long long v2 = v[i + j + len / 2];
     v[i + j] = (u + v2) % M;
     v[i + j + len / 2] = (u - v2 + M) % M;
    }
   }
  }
  if (inv) {
   int inv_n = modInv(n, M);
   for (int &x : v) x = (int)(1LL * x * inv_n % M);
  }
 };

 // 1. Forward transform
 fwht_mod(a, false);

 // 2. Pointwise exponentiation
 for (int i = 0; i < n; ++i) {
  a[i] = modPow(a[i], p, M);
 }

 // 3. Inverse transform
 fwht_mod(a, true);

 return a;
}