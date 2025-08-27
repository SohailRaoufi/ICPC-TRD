// 2D Prefix Sum (Matrix)
vector<vector<long long>> prefixSum2D(const vector<vector<int>>& mat) {
    int n = mat.size(), m = mat[0].size();
    vector<vector<long long>> pref(n + 1, vector<long long>(m + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            pref[i][j] = mat[i-1][j-1] 
                       + pref[i-1][j] 
                       + pref[i][j-1] 
                       - pref[i-1][j-1];
        }
    }
    return pref;
}

// Query sum of submatrix [(x1,y1)..(x2,y2)] (0-indexed)
long long rangeSum2D(const vector<vector<long long>>& pref, int x1, int y1, int x2, int y2) {
    return pref[x2+1][y2+1] 
         - pref[x1][y2+1] 
         - pref[x2+1][y1] 
         + pref[x1][y1];
}

// Usage
vector<vector<int>> mat = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9}
};
auto pref = prefixSum2D(mat);
cout << rangeSum2D(pref, 1, 1, 2, 2); // sum of submatrix [(1,1)..(2,2)] = 5+6+8+9 = 28
