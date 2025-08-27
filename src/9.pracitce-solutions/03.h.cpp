#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int r, c;
    cin >> r >> c;
    vector<string> grid(r);
    for (int i = 0; i < r; i++) {
        cin >> grid[i];
    }

    // Directions for the 8 neighbors
    int dr[8] = {-1,-1,-1,0,0,1,1,1};
    int dc[8] = {-1,0,1,-1,1,-1,0,1};

    int countLocations = 0;
    int ansRow = -1, ansCol = -1;

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (grid[i][j] == '0') { // possible treasure center
                bool surrounded = true;
                for (int k = 0; k < 8; k++) {
                    int ni = i + dr[k], nj = j + dc[k];
                    if (ni < 0 || nj < 0 || ni >= r || nj >= c || grid[ni][nj] != 'O') {
                        surrounded = false;
                        break;
                    }
                }
                if (surrounded) {
                    countLocations++;
                    ansRow = i + 1; // convert to 1-based indexing
                    ansCol = j + 1;
                }
            }
        }
    }

    if (countLocations == 0) {
        cout << "Oh no!\n";
    } else if (countLocations == 1) {
        cout << ansRow << " " << ansCol << "\n";
    } else {
        cout << "Oh no! " << countLocations << " locations\n";
    }
    return 0;
}

