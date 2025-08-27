#include <bits/stdc++.h>
using namespace std;

vector<int> get_order(int len, const vector<int>& d) {
    vector<int> order;
    vector<bool> filled(len, false);
    bool leftToRight = true;
    int round = 0;

    while (round < (int)d.size() && (int)order.size() < len) {
        int step = d[round];
        if (leftToRight) {
            int count = 0;
            for (int i = 0; i < len; i++) {
                if (!filled[i]) {
                    count++;
                    if (count == step) {
                        order.push_back(i);
                        filled[i] = true;
                        count = 0;
                        if ((int)order.size() == len) break;
                    }
                }
            }
        } else {
            int count = 0;
            for (int i = len - 1; i >= 0; i--) {
                if (!filled[i]) {
                    count++;
                    if (count == step) {
                        order.push_back(i);
                        filled[i] = true;
                        count = 0;
                        if ((int)order.size() == len) break;
                    }
                }
            }
        }
        leftToRight = !leftToRight;
        round++;
    }

    // Remaining letters (d = 1)
    if ((int)order.size() < len) {
        if (leftToRight) {
            for (int i = 0; i < len; i++) if (!filled[i]) order.push_back(i);
        } else {
            for (int i = len - 1; i >= 0; i--) if (!filled[i]) order.push_back(i);
        }
    }
    return order;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    char mode;
    string key;
    string text;
    cin >> mode >> key;
    cin.ignore();
    getline(cin, text);

    // Convert key to steps
    vector<int> d;
    for (char c : key) d.push_back((c - 'a') + 2);

    if (mode == 'E') {
        // 1. Clean plaintext
        string clean;
        for (char c : text) {
            if (isalpha(c)) clean.push_back(tolower(c));
        }

        int len = clean.size();
        vector<int> order = get_order(len, d);
        string cipher(len, '?');

        for (int i = 0; i < len; i++) {
            cipher[order[i]] = clean[i];
        }
        cout << cipher << "\n";
    } else { // Decrypt
        int len = text.size();
        vector<int> order = get_order(len, d);
        string plain(len, '?');

        for (int i = 0; i < len; i++) {
            plain[i] = text[order[i]];
        }
        cout << plain << "\n";
    }

    return 0;
}

