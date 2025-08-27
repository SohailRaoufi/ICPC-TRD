#include <bits/stdc++.h>

using namespace std;
using int64 = long long;

long long mygcd(long long a, long long b) {
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();
    vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = s[i] - '0';

    vector<int> prevGreater(n, -1), nextGreater(n, n);
    stack<int> st;

    // prevGreater
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.top()] <= a[i]) st.pop();
        if (!st.empty()) prevGreater[i] = st.top();
        st.push(i);
    }

    while (!st.empty()) st.pop();

    // nextGreater
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && a[st.top()] < a[i]) st.pop();
        if (!st.empty()) nextGreater[i] = st.top();
        st.push(i);
    }

    __int128 totalSum = 0;
    for (int i = 0; i < n; i++) {
        long long left = i - prevGreater[i];
        long long right = nextGreater[i] - i;
        totalSum += (__int128)a[i] * left * right;
    }

    long long totalSubstrings = (long long)n * (n + 1) / 2;

    long long num = (long long)totalSum;
    long long den = totalSubstrings;

    long long g = mygcd(num, den);
    num /= g;
    den /= g;

    if (num % den == 0) {
        cout << num / den << "\n";
    } else if (num > den) {
        cout << num / den << " " << (num % den) << "/" << den << "\n";
    } else {
        cout << num << "/" << den << "\n";
    }

    return 0;
}

