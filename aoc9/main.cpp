#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <queue>
#include <set>
#include <algorithm>
#include <map>
#include <bitset>

using namespace std;

int n, m;
int num_zeros = 0, num_walls = 0;
vector<string> grids;

map<int, char> block_to_shape;
map<int, char> conn_to_shape;

map<char, int> shape_to_cost;
map<char, string> shape_to_cons;

vector<pair<int, int> > changes;

int is_block(char dir, int i, int j)
{
    if (!(0 <= i && i < n && 0 <= j && j < m))
        return 1;

    if (grids[i][j] == '.') return 0;
    return (shape_to_cons[grids[i][j]].find(dir) == -1);
}

int is_conn(char dir, int i, int j)
{
    if (!(0 <= i && i < n && 0 <= j && j < m))
        return 0;
    
    return (shape_to_cons[grids[i][j]].find(dir) != -1);
}

int deduce()
{
    int revealed = 0; 

    changes = vector<pair<int, int> >();
    vector<string> new_grid = grids;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grids[i][j] != '.') continue;

            // UDLR
            int block = (is_block('U', i - 1, j) << 3) | (is_block('D', i + 1, j) << 2) | (is_block('L', i, j - 1) << 1) | (is_block('R', i, j + 1) << 0);
            int conn = (is_conn('U', i - 1, j) << 3) | (is_conn('D', i + 1, j) << 2) | (is_conn('L', i, j - 1) << 1) | (is_conn('R', i, j + 1) << 0);

            char c_block = (block_to_shape.count(block)) ? block_to_shape[block] : '.';
            char c_conn = (conn_to_shape.count(conn)) ? conn_to_shape[conn] : '.';

            char c = '.';
            if (c_block != '.') c = c_block;
            if (c_conn != '.') c = c_conn;

            new_grid[i][j] = c;
            if (new_grid[i][j] != '.') {
                revealed++;
                changes.push_back(make_pair(i, j));
            } else num_zeros++;
        }
    }

    grids = new_grid;

    return revealed;
}

long long get_cost()
{
    long long cost = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            long long factor = 1 + i + 1000 * j;
            cost += factor * shape_to_cost[grids[i][j]];
        }
    }

    return cost;
}

void revert(vector<pair<int, int> > lchanges) {
    for (pair<int, int> ch : lchanges) {
        grids[ch.first][ch.second] = '.';
        num_zeros++;
    }
}

set<char> valid_options(int r, int c)
{
    set<char> options({'|', 'J', '7', 'L', 'F', '-'});
    if (is_block('U', r - 1, c)) {
        options.erase('|');
        options.erase('J');
        options.erase('L');
    }
    if (is_block('D', r + 1, c)) {
        options.erase('|');
        options.erase('7');
        options.erase('F');
    }
    if (is_block('L', r, c - 1)) {
        options.erase('-');
        options.erase('J');
        options.erase('7');
    }
    if (is_block('R', r, c + 1)) {
        options.erase('-');
        options.erase('L');
        options.erase('F');
    }

    if (is_conn('U', r - 1, c)) {
        options.erase('F');
        options.erase('-');
        options.erase('7');
    }
    if (is_conn('D', r + 1, c)) {
        options.erase('-');
        options.erase('L');
        options.erase('J');
    }
    if (is_conn('L', r, c - 1)) {
        options.erase('|');
        options.erase('L');
        options.erase('F');
    }
    if (is_conn('R', r, c + 1)) {
        options.erase('|');
        options.erase('7');
        options.erase('J');
    }

    return options;
}

map<pair<int, int>, char> dir_to_char;
map<pair<int, int>, char> char_to_dir;

pair<int, int> get_next(char dir, int r, int c) {
    // dir i went to to enter the current cell.

    dir + value -> new dir
    new dir -> letter dir

    char dir;

    pair<int, int> newdir = char_to_dir[dir];

    return make_pair(r + newdir.first, c+ newdir.second)
}

bool is_solution()
{
    set<pair<int, int> > visited;

    int r = 0, c = 0;
    while (grids[r][c] == '#') { r = r + (c + 1) / m; c = (c + 1) % m; }

    while (visited.count(make_pair(r, c)) == 0) {
        visited.insert(make_pair(r, c));
        pair<int, int> next_step = get_next(r, c);
        r = next_step.first;
        c = next_step.second;
    }

    if (visited.size() == n * m - num_walls) return 1;
    return 0;
}

bool find_solution(int r, int c)
{
    if (r == n) return 1;

    if (grids[r][c] != '.') {
        return find_solution(r + (c + 1) / m, (c + 1) % m);
    }

    set<char> options = valid_options(r, c);
    if (options.size() == 0) return 0;

    for (char option : options) {
        grids[r][c] = option;
        num_zeros--;

        vector<pair<int, int> > lchanges;
        while (deduce() > 0) lchanges.insert(lchanges.end(), changes.begin(), changes.end()); 
        
        bool success = 0;
        if (num_zeros == 0) return 1; // EARLY STOP, DON'T HAVE TO HAVE
        else success = find_solution(r + (c + 1) / m, (c + 1) % m);
        if (success) return 1;
        
        revert(lchanges);

        grids[r][c] = '.';
        num_zeros++;
    }

    return 0;
}

int main()
{
    ifstream fin("d9-1.txt");

    // the block is UDLR
    conn_to_shape[0b0011]='-';
    conn_to_shape[0b0101]='F';
    conn_to_shape[0b1001]='L';
    conn_to_shape[0b0110]='7';
    conn_to_shape[0b1010]='J';
    conn_to_shape[0b1100]='|';

    block_to_shape[0b0011]='|';
    block_to_shape[0b0101]='J';
    block_to_shape[0b1001]='7';
    block_to_shape[0b0110]='L';
    block_to_shape[0b1010]='F';
    block_to_shape[0b1100]='-';
    
    shape_to_cost['-'] = 3;
    shape_to_cost['F'] = 5;
    shape_to_cost['L'] = 11;
    shape_to_cost['7'] = 7;
    shape_to_cost['J'] = 13;
    shape_to_cost['|'] = 2;
    shape_to_cost['#'] = 0;
    shape_to_cost['.'] = 0;

    shape_to_cons['-'] = "RL";
    shape_to_cons['F'] = "UL";
    shape_to_cons['L'] = "DL";
    shape_to_cons['7'] = "UR";
    shape_to_cons['J'] = "RD";
    shape_to_cons['|'] = "UD";
    shape_to_cons['#'] = "";
    shape_to_cons['.'] = "";

    shape_to_cons['-'] = "RL";
    shape_to_cons['F'] = "UL";
    shape_to_cons['L'] = "DL";
    shape_to_cons['7'] = "UR";
    shape_to_cons['J'] = "RD";
    shape_to_cons['|'] = "UD";

    string line;
    while (fin >> line) grids.push_back(line);
    n = grids.size();
    m = line.length();

    // cout << is_conn('L', 2, 0) << endl;
    // cout << is_conn('U', 2, 0) << endl;

    num_walls = 0;
    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++) num_walls += (grids[i][j] == '#');
    }

    while (deduce() > 0);

    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++) cout << grids[i][j];
        cout << endl;
    }

    find_solution(0, 0);

    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++) cout << grids[i][j];
        cout << endl;
    }

    long long cost = get_cost();

    cout << cost << endl;

    return 0;
}
