#include <iostream>
#include <vector>
#include <fstream>
// #include <utiliy>

using namespace std;

int n, m;
vector<string> grids;

// bool isfine_normal(vector<string> grid, int r1, int c1, int r2, int c2) 
// {
//     if (grid[r1][c1] != '#') return 0;
//     if (grid[r1][c2] != '#') return 0;
//     if (grid[r2][c1] != '#') return 0;
//     if (grid[r2][c2] != '#') return 0;
//     return 1;
// }

bool isfine(vector<string> grid, int r, int c, int l, int o) {
    if (!(r + o < n && c + l < m)) return 0;
    if (!(r + l < n && c - o >= 0)) return 0;
    if (!(r + l + o < n && c + l - o >= 0)) return 0;

    if (grid[r][c] != '#') return 0;
    if (grid[r + o][c + l] != '#') return 0;
    if (grid[r + l + o][c + l - o] != '#') return 0;
    if (grid[r + l][c - o] != '#') return 0;
    return 1;
}

int main()
{
    ifstream fin("d3.txt");
    
    string row;
    
    // vector<pair<int, int> > cells;
    while (fin >> row) {
        grids.push_back(row);
    }

    int cnt = 0;
    n = grids.size();
    m = grids[0].size();
    // cout << n << " " << m << endl;
    // for (int r = 0; r < n; r++) {
    //     for (int c = 0; c < m; c++) {
    //         for (int l = 1; (r + l) < n && (c + l) < m; l++) {
                
    //             cnt += isfine(grid, r, c, r + l, c + l);
    //             // if (isfine(grid, r, c, r + l, c + l)) {
    //             //     cout << r << " " << c << " " << l << endl;
    //             // }

    //         }
    //     }
    // }

    // cout << cnt << endl;

    // -----

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < m; c++) {
            if (grids[r][c] != '#') continue;
            for (int l = 1; (r + l) < n && (c + l) < m; l++) {
                for (int o = 0; o < min(n, m); o++) {
                    cnt += isfine(grids, r, c, l, o);
                }
                // if (isfine(grid, r, c, r + l, c + l)) {
                //     cout << r << " " << c << " " << l << endl;
                // }

            }
        }
    }
    cout << cnt << endl;

    return 0;
}
