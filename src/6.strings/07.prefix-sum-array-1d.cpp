// Prefix Sum Array (1D)
vector<long long> prefixSum(const vector<int>& arr) {
    int n = arr.size();
    vector<long long> pref(n + 1, 0); // pref[0] = 0
    for (int i = 1; i <= n; i++) {
        pref[i] = pref[i - 1] + arr[i - 1];
    }
    return pref;
}

// Query sum of arr[l..r] in O(1) (0-indexed)
long long rangeSum(const vector<long long>& pref, int l, int r) {
    return pref[r + 1] - pref[l];
}

// Usage
vector<int> arr = {1, 2, 3, 4, 5};
auto pref = prefixSum(arr);
cout << rangeSum(pref, 1, 3); // sum of arr[1..3] = 2+3+4 = 9
